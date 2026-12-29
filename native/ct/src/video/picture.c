/* picture.c: the picture as the game sets it (picture.h). It is drawn from there in picture_draw.c. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "system/state.h"
#include "video/picture.h"
#include "video/picture_handles.h"
#include "video/picture_lines.h"

Picture picture;
STATE_LINKS(picture.layer, tiles);
STATE_LINKS(picture.layer, map);
STATE_LINKS(picture.layer, side_scroll_y);
STATE_LINK(picture.mode7.tiles);
STATE_LINK(picture.mode7.map);
STATE_LINK(picture.ground.tiles);
STATE_LINK(picture.ground.map);
STATE_LINK(picture.figures);
STATE_LINK(picture.sprite_tiles);
STATE_LINK(picture.more_sprite_tiles);
STATE_LINK(picture.side_sprites);
STATE_LINK(picture.side_picture);

/* ---- tiles ---- */

/* All that have been made, here and with the maps below. */
static TileSet *sets_made[SETS_MOST];
static TileMap *maps_made[MAPS_MOST];
static u16 set_count, map_count;
STATE_LINK(sets_made);
STATE_LINK(maps_made);

static void tiles_make(TileSet *set)
{
    if (set->tiles == NULL) {
        if (set->count > TILE_ROWS * TILES_SENT || set_count == SETS_MOST) {
            abort();
        }
        state_room(&set->tiles, set->count * sizeof *set->tiles);
        set->handle = picture_tiles_handle(set);
        sets_made[set_count++] = set;
    }
}

Tile *tile_at(TileSet *set, u32 tile)
{
    tiles_make(set);
    return &set->tiles[tile];
}

static bool row_changed(const TileSet *set, u32 row)
{
    return row * TILES_SENT < set->count && (set->changed[row / 64] >> row % 64 & 1) != 0;
}

void tiles_changed(TileSet *set, u32 first, u32 count)
{
    if (count == 0) {
        return;
    }
    for (u32 row = first / TILES_SENT; row <= (first + count - 1) / TILES_SENT; row++) {
        set->changed[row / 64] |= (u64)1 << row % 64;
    }
    set->version = picture_version();
}

void tiles_write(TileSet *set, u32 first, const Tile *tiles, u32 count)
{
    memcpy(tile_at(set, first), tiles, count * sizeof *tiles);
    tiles_changed(set, first, count);
}

void tiles_clear(TileSet *set, u32 first, u32 count)
{
    memset(tile_at(set, first), 0, count * sizeof *set->tiles);
    tiles_changed(set, first, count);
}

/* Only the rows that changed are sent, those that follow one another together: what changes in one update may lie at
   both ends of a set. */
static void tiles_send(TileSet *set)
{
    tiles_make(set);
    for (u32 row = 0; row * TILES_SENT < set->count; row++) {
        u32 first = row * TILES_SENT, end;

        if (!row_changed(set, row)) {
            continue;
        }
        while (row_changed(set, row + 1)) {
            row++;
        }
        end = (row + 1) * TILES_SENT < set->count ? (row + 1) * TILES_SENT : set->count;
        nshvc_tiles_write(set->handle, first, &set->tiles[first], end - first, NSHVC_TILES_PACKED);
    }
    memset(set->changed, 0, sizeof set->changed);
}

/* ---- maps ---- */

static void map_make(TileMap *map)
{
    if (map->cells == NULL) {
        if (map_count == MAPS_MOST) {
            abort();
        }
        state_room(&map->cells, (size_t)map->width * map->height * sizeof *map->cells);
        map->handle = picture_map_handle(map);
        maps_made[map_count++] = map;
    }
}

Cell *map_at(TileMap *map, u32 x, u32 y)
{
    map_make(map);
    return &map->cells[(y % map->height) * map->width + x % map->width];
}

void map_changed(TileMap *map, u32 y, u32 rows)
{
    u32 from = y % map->height;
    u32 to = from + rows;

    if (rows == 0) {
        return;
    }
    map->version = picture_version();
    if (to > map->height) {             /* round the edge: all of it */
        from = 0;
        to = map->height;
    }
    if (map->changed_from == map->changed_to) {
        map->changed_from = (u16)from;
        map->changed_to = (u16)to;
        return;
    }
    if (from < map->changed_from) {
        map->changed_from = (u16)from;
    }
    if (to > map->changed_to) {
        map->changed_to = (u16)to;
    }
}

void map_put(TileMap *map, u32 x, u32 y, Cell cell)
{
    *map_at(map, x, y) = cell;
    map_changed(map, y, 1);
}

void map_fill(TileMap *map, u32 x, u32 y, u32 width, u32 height, Cell cell)
{
    for (u32 row = 0; row < height; row++) {
        for (u32 column = 0; column < width; column++) {
            *map_at(map, x + column, y + row) = cell;
        }
    }
    map_changed(map, y, height);
}

static void map_send(TileMap *map)
{
    map_make(map);
    if (map->changed_from != map->changed_to) {
        nshvc_map_write(map->handle, 0, map->changed_from, map->width, (u32)(map->changed_to - map->changed_from),
                        &map->cells[(size_t)map->changed_from * map->width]);
        map->changed_from = 0;
        map->changed_to = 0;
    }
}

/* ---- lines ---- */

s32 *line_values[LINE_FIELDS];
bool line_on[LINE_FIELDS];
s32 *beside_values[LINE_FIELDS];
bool beside_on[LINE_FIELDS];
bool tall_on[LINE_FIELDS];

s32 line_present_value(nshvc_line_field field)
{
    if (field >= NSHVC_LINE_PALETTE) {
        return picture.colours[field - NSHVC_LINE_PALETTE];
    }
    if (field >= NSHVC_LINE_SCROLL_X && field < NSHVC_LINE_SCROLL_X + LAYERS) {
        return picture.layer[field - NSHVC_LINE_SCROLL_X].scroll_x;
    }
    if (field >= NSHVC_LINE_SCROLL_Y && field < NSHVC_LINE_SCROLL_Y + LAYERS) {
        return picture.layer[field - NSHVC_LINE_SCROLL_Y].scroll_y;
    }
    if (field >= NSHVC_LINE_MAIN && field < NSHVC_LINE_MAIN + LAYERS) {
        return (picture.main >> (field - NSHVC_LINE_MAIN)) & 1;
    }
    if (field >= NSHVC_LINE_SUB && field < NSHVC_LINE_SUB + LAYERS) {
        return (picture.sub >> (field - NSHVC_LINE_SUB)) & 1;
    }
    if (field >= NSHVC_LINE_MOSAIC && field < NSHVC_LINE_MOSAIC + LAYERS) {
        return picture.layer[field - NSHVC_LINE_MOSAIC].mosaic;
    }
    if (field >= NSHVC_LINE_TILE_SIZE && field < NSHVC_LINE_TILE_SIZE + LAYERS) {
        return picture.layer[field - NSHVC_LINE_TILE_SIZE].big_tiles ? 16 : 8;
    }
    if (field >= NSHVC_LINE_WIN_USE && field < NSHVC_LINE_WIN_USE + 6) {
        return picture.window_use[field - NSHVC_LINE_WIN_USE];
    }
    if (field >= NSHVC_LINE_MASK_MAIN && field < NSHVC_LINE_MASK_MAIN + 5) {
        return (picture.window_main >> (field - NSHVC_LINE_MASK_MAIN)) & 1;
    }
    if (field >= NSHVC_LINE_MASK_SUB && field < NSHVC_LINE_MASK_SUB + 5) {
        return (picture.window_sub >> (field - NSHVC_LINE_MASK_SUB)) & 1;
    }
    switch (field) {
    case NSHVC_LINE_WIN1_LEFT: return picture.window[0].left;
    case NSHVC_LINE_WIN1_RIGHT: return picture.window[0].right;
    case NSHVC_LINE_WIN2_LEFT: return picture.window[1].left;
    case NSHVC_LINE_WIN2_RIGHT: return picture.window[1].right;
    case NSHVC_LINE_FIXED: return picture.fixed_colour;
    case NSHVC_LINE_BRIGHTNESS: return picture.brightness;
    case NSHVC_LINE_MODE: return picture.mode;
    case NSHVC_LINE_M7_A: return picture.mode7.a;
    case NSHVC_LINE_M7_B: return picture.mode7.b;
    case NSHVC_LINE_M7_C: return picture.mode7.c;
    case NSHVC_LINE_M7_D: return picture.mode7.d;
    case NSHVC_LINE_M7_CENTRE_X: return picture.mode7.centre_x;
    case NSHVC_LINE_M7_CENTRE_Y: return picture.mode7.centre_y;
    case NSHVC_LINE_M7_SCROLL_X: return picture.mode7.scroll_x;
    case NSHVC_LINE_M7_SCROLL_Y: return picture.mode7.scroll_y;
    case NSHVC_LINE_M7_OUTSIDE: return picture.mode7.outside;
    case NSHVC_LINE_M7_FLIP_X: return picture.mode7.flip_x;
    case NSHVC_LINE_M7_FLIP_Y: return picture.mode7.flip_y;
    case NSHVC_LINE_M7_EXTBG: return picture.mode7.two_priorities;
    case NSHVC_LINE_BLANK: return picture.off;
    case NSHVC_LINE_BG3_PRIORITY: return picture.layer_3_front;
    case NSHVC_LINE_SUBTRACT: return picture.math_subtract;
    case NSHVC_LINE_HALF: return picture.math_half;
    case NSHVC_LINE_USE_FIXED: return !picture.math_with_sub;
    case NSHVC_LINE_BLEND_LAYERS: return picture.math_layers;
    case NSHVC_LINE_CLIP: return picture.math_black;
    case NSHVC_LINE_PREVENT: return picture.math_off;
    case NSHVC_LINE_SPRITES_MAIN: return (picture.main >> LAYER_SPRITES) & 1;
    case NSHVC_LINE_SPRITES_SUB: return (picture.sub >> LAYER_SPRITES) & 1;
    default: return 0;
    }
}

static void lines_make(s32 **values)
{
    if (*values == NULL) {
        state_room(values, LINES_KEPT * sizeof(s32));
    }
}

s32 *picture_lines(nshvc_line_field field)
{
    lines_make(&line_values[field]);
    if (!line_on[field]) {
        s32 value = line_present_value(field);

        for (unsigned line = 0; line < SCREEN_LINES; line++) {
            line_values[field][MARGIN_ROWS_MOST + line] = value;
        }
        line_on[field] = true;
    }
    return line_values[field] + MARGIN_ROWS_MOST;
}

s32 *picture_lines_tall(nshvc_line_field field)
{
    s32 *values = picture_lines(field);

    if (!tall_on[field]) {
        for (int line = LINES_FIRST; line < 0; line++) {
            values[line] = values[0];
        }
        for (int line = SCREEN_LINES; line <= LINES_LAST; line++) {
            values[line] = values[SCREEN_LINES - 1];
        }
        tall_on[field] = true;
    }
    return values;
}

s32 *picture_lines_beside(nshvc_line_field field)
{
    lines_make(&beside_values[field]);
    if (!beside_on[field]) {
        memcpy(beside_values[field] + MARGIN_ROWS_MOST, picture_lines(field), SCREEN_LINES * sizeof(s32));
        beside_on[field] = true;
    }
    return beside_values[field] + MARGIN_ROWS_MOST;
}

void picture_lines_off(nshvc_line_field field)
{
    line_on[field] = false;
    beside_on[field] = false;
    tall_on[field] = false;
}

s16 middle_left = MIDDLE_LEFT, middle_right = MIDDLE_RIGHT;

void picture_middle(int left, int right)
{
    middle_left = (s16)left;
    middle_right = (s16)right;
}

void picture_lines_off_all(void)
{
    picture_middle(MIDDLE_LEFT, MIDDLE_RIGHT);
    memset(line_on, 0, sizeof line_on);
    memset(beside_on, 0, sizeof beside_on);
    memset(tall_on, 0, sizeof tall_on);
}

/* The engine's field for a layer's bit in one of the sets. */
static nshvc_line_field set_field(LineSet set, unsigned layer)
{
    switch (set) {
    case LINE_SET_MAIN:
        return layer == LAYER_SPRITES ? NSHVC_LINE_SPRITES_MAIN : (nshvc_line_field)(NSHVC_LINE_MAIN + layer);
    case LINE_SET_SUB:
        return layer == LAYER_SPRITES ? NSHVC_LINE_SPRITES_SUB : (nshvc_line_field)(NSHVC_LINE_SUB + layer);
    case LINE_SET_WINDOW_MAIN:
        return (nshvc_line_field)(NSHVC_LINE_MASK_MAIN + layer);
    default:
        return (nshvc_line_field)(NSHVC_LINE_MASK_SUB + layer);
    }
}

void picture_line_set(LineSet set, unsigned line, u8 layers)
{
    for (unsigned layer = 0; layer <= LAYER_SPRITES; layer++) {
        picture_lines(set_field(set, layer))[line] = (layers >> layer) & 1;
    }
}

void picture_line_set_tall(LineSet set, int line, u8 layers)
{
    for (unsigned layer = 0; layer <= LAYER_SPRITES; layer++) {
        picture_lines_tall(set_field(set, layer))[line] = (layers >> layer) & 1;
    }
}

void picture_line_set_beside(LineSet set, int line, u8 layers)
{
    for (unsigned layer = 0; layer <= LAYER_SPRITES; layer++) {
        picture_lines_beside(set_field(set, layer))[line] = (layers >> layer) & 1;
    }
}

void picture_line_sets_off(LineSet set)
{
    for (unsigned layer = 0; layer <= LAYER_SPRITES; layer++) {
        picture_lines_off(set_field(set, layer));
    }
}

/* ---- parts that glide ---- */

/* More than a screen can have: one for every tile of it, across and down, on both layers. */
enum { SHIFTS_MOST = 4 * SCREEN_COLUMNS * SCREEN_LINES / 8 };
PictureShift *picture_shifts;
u32 picture_shift_count;

static s16 within(int value, int most)
{
    return (s16)(value < 0 ? 0 : value > most ? most : value);
}

void picture_shift_lines(int first_line, int end_line, u8 layers, int first_dot, int end_dot, bool across, s16 scroll)
{
    if (picture_shifts == NULL) {
        state_room(&picture_shifts, SHIFTS_MOST * sizeof *picture_shifts);
    }
    if (picture_shift_count == SHIFTS_MOST) {
        abort();
    }
    picture_shifts[picture_shift_count++] = (PictureShift){
        .first_line = within(first_line, SCREEN_LINES), .end_line = within(end_line, SCREEN_LINES),
        .first_dot = within(first_dot, SCREEN_WIDTH), .end_dot = within(end_dot, SCREEN_WIDTH),
        .scroll = scroll, .layers = layers, .across = across
    };
}

void picture_shifts_off(void)
{
    picture_shift_count = 0;
}

/* ---- windows with edges between the columns ---- */

static WindowEdge *window_edges[2];
static WindowRow *window_rows[2];

WindowEdge *picture_window_edges(unsigned window)
{
    if (window_edges[window] == NULL) {
        state_room(&window_edges[window], (LINES_KEPT + 1) * sizeof *window_edges[window]);
    }
    picture.window_has_edges[window] = WINDOW_HAS_EDGES;
    return window_edges[window] + MARGIN_ROWS_MOST;
}

WindowRow *picture_window_rows(unsigned window)
{
    if (window_rows[window] == NULL) {
        state_room(&window_rows[window], LINES_KEPT * sizeof *window_rows[window]);
    }
    picture.window_has_edges[window] = WINDOW_HAS_ROWS;
    return window_rows[window] + MARGIN_ROWS_MOST;
}

/* Where a shape ends within the row it comes to a point there. */
static WindowRow pointed(WindowRow row)
{
    bool above = row.upper.left < row.upper.right, below = row.lower.left < row.lower.right;

    if (above && !below) {
        row.lower.left = row.lower.right = (row.upper.left + row.upper.right) / 2;
    } else if (below && !above) {
        row.upper.left = row.upper.right = (row.lower.left + row.lower.right) / 2;
    }
    return row;
}

WindowRow picture_window_row(unsigned window, int row)
{
    const WindowEdge *edge;

    if (picture.window_has_edges[window] == WINDOW_HAS_ROWS) {
        return pointed(window_rows[window][MARGIN_ROWS_MOST + row]);
    }
    edge = window_edges[window] + MARGIN_ROWS_MOST + row;
    return pointed((WindowRow){ edge[0], edge[1] });
}

void picture_window_edges_off(unsigned window)
{
    picture.window_has_edges[window] = WINDOW_HAS_COLUMNS;
}

/* ---- what is turned, tilted or scaled ---- */

GroundEdge *ground_edges;

GroundEdge *picture_ground(TileSet *tiles, TileMap *map, int first, int end)
{
    if (ground_edges == NULL) {
        state_room(&ground_edges, (LINES_KEPT + 1) * sizeof *ground_edges);
    }
    picture.ground.on = true;
    picture.ground.tiles = tiles;
    picture.ground.map = map;
    picture.ground.first = (s16)(first < LINES_FIRST ? LINES_FIRST : first);
    picture.ground.end = (s16)(end > LINES_LAST + 1 ? LINES_LAST + 1 : end);
    tile_at(tiles, 0);
    map_at(map, 0, 0);
    return ground_edges + MARGIN_ROWS_MOST;
}

void picture_ground_off(void)
{
    picture.ground.on = false;
}

Figure picture_figure(const TileSet *tiles, unsigned tile, unsigned wide, unsigned high, unsigned palette, float x, float y,
                      float size, float turn)
{
    Figure figure = {
        .tiles = tiles, .tile = (u16)tile, .wide = (u8)wide, .high = (u8)high, .first_colour = (u8)(128 + 16 * palette)
    };
    float across = 4.0f * (float)wide * size, down = 4.0f * (float)high * size;
    float along = cosf(turn), aside = sinf(turn);

    for (unsigned i = 0; i < 4; i++) {
        float right = i & 1 ? across : -across, below = i & 2 ? down : -down;

        figure.corner[i].x = x + right * along - below * aside;
        figure.corner[i].y = y + right * aside + below * along;
    }
    return figure;
}

void figure_flip(Figure *figure, bool across, bool down)
{
    Figure from = *figure;

    for (unsigned i = 0; i < 4; i++) {
        figure->corner[i] = from.corner[i ^ (across ? 1u : 0u) ^ (down ? 2u : 0u)];
    }
}

/* ---- the whole ---- */

void picture_reset(void)
{
    static u16 scene;

    memset(&picture, 0, sizeof picture);
    picture.scene = ++scene;
    picture.off = true;
    picture.mode = 1;
    picture.sprite_small = 8;
    picture.sprite_large = 16;
    for (unsigned w = 0; w < 2; w++) {
        picture.window[w] = (nshvc_window){ 1, 0 };
    }
    picture_lines_off_all();
    picture_shifts_off();
}

void picture_send(void)
{
    for (unsigned i = 0; i < LAYERS; i++) {
        const Layer *layer = &picture.layer[i];

        if (layer->tiles != NULL && layer->map != NULL) {
            tiles_send(layer->tiles);
            map_send(layer->map);
        }
    }
    if (picture.mode7.tiles != NULL && picture.mode7.map != NULL) {
        tiles_send(picture.mode7.tiles);
        map_send(picture.mode7.map);
    }
    if (picture.sprite_tiles != NULL) {
        tiles_send(picture.sprite_tiles);
    }
    for (unsigned i = 0; i < SPRITE_SETS_MORE; i++) {
        if (picture.more_sprite_tiles[i] != NULL) {
            tiles_send(picture.more_sprite_tiles[i]);
        }
    }
}

/* ---- a quick save ---- */

/* The handles in it are another run's. */
void picture_came_back(void)
{
    for (unsigned i = 0; i < set_count; i++) {
        sets_made[i]->handle = picture_tiles_handle(sets_made[i]);
        tiles_changed(sets_made[i], 0, sets_made[i]->count);
    }
    for (unsigned i = 0; i < map_count; i++) {
        maps_made[i]->handle = picture_map_handle(maps_made[i]);
        map_changed(maps_made[i], 0, maps_made[i]->height);
    }
}
