/* picture_transfers.c: what is seen of the menus: the parts of the pages that are shown, what changes from line to
   line, the mixing of the layers, the windows' shading, and the lines that glide. */
#include <string.h>

#include "menu/menu_core.h"
#include "menu/menu_party.h"

MenuMix menu_mix;
MenuLines menu_lines[MENU_LINES];
u8 menu_lines_on;
s16 menu_line_values[LINE_VALUES];
RunList slide_table, slide_table_before, edge_table;
MenuShading shading_plan;

/* What the engine shows of each page. */
static TileMap menu_maps[MENU_PAGES] = {
    MAP(MENU_ROW, PAGE_ROWS), MAP(MENU_ROW, PAGE_ROWS), MAP(MENU_ROW, PAGE_ROWS)
};

/* ---- the parts of the pages ---- */

/* The page's row that each row of a layer is to show from this frame on. */
enum { ROW_STAYS = -1 };
static s8 row_shown[MENU_PAGES][PAGE_ROWS];

typedef struct ShownPart { u8 layer, first_row, rows, seen_row; } ShownPart;
static const ShownPart shown_parts[MENU_PARTS] = {
    [SHOW_LAYER_1] = { 0, 0, 48, 0 }, [SHOW_LAYER_1_SCREEN] = { 0, 0, 32, 0 }, [SHOW_LAYER_1_PARTY] = { 0, 16, 9, 16 },
    [SHOW_LAYER_1_TEXT] = { 0, 2, 25, 2 }, [SHOW_LAYER_1_LOWER] = { 0, 32, 32, 32 },
    [SHOW_LAYER_1_MIDDLE] = { 0, 24, 24, 24 }, [SHOW_LAYER_1_TARGETS] = { 0, 2, 8, 2 },
    [SHOW_LAYER_1_SECOND] = { 0, 32, 16, 32 }, [SHOW_LAYER_2] = { 1, 0, 64, 0 },
    [SHOW_LAYER_2_SCREEN] = { 1, 2, 26, 2 }, [SHOW_LAYER_2_LOWER] = { 1, 32, 32, 32 },
    [SHOW_LAYER_2_TOP] = { 1, 2, 12, 2 }, [SHOW_LAYER_3] = { 2, 0, 64, 0 }, [SHOW_LAYER_3_SCREEN] = { 2, 0, 26, 0 },
    [SHOW_LAYER_3_MIDDLE] = { 2, 4, 18, 4 }, [SHOW_LAYER_3_SLOTS] = { 2, 3, 17, 3 },
    [SHOW_LAYER_3_BELOW] = { 2, 16, 16, 16 }, [SHOW_LAYER_3_BOTTOM] = { 2, 60, 4, 60 },
    [SHOW_LAYER_3_TITLE] = { 2, 0, 2, 62 }, [SHOW_LAYER_3_SETTINGS] = { 2, 0, 16, 48 }
};

/*
 * @routine C2:8385 MenuQueueTransfer
 * @routine C2:838E MenuQueueTransferFromRam
 * WHAT IT DOES: Has rows of a page shown, all as they are when the tasks have had their turns in this frame.
 * HOW: Where two ask for the same row the first one counts.
 */
void MenuShowRows(int layer, int first_row, int rows, int seen_row)
{
    for (int row = 0; row < rows; row++) {
        s8 *shown = &row_shown[layer][(seen_row + row) % PAGE_ROWS];

        if (*shown == ROW_STAYS) {
            *shown = (s8)((first_row + row) % PAGE_ROWS);
        }
    }
}

void MenuShow(MenuPart part)
{
    const ShownPart *of = &shown_parts[part];

    MenuShowRows(of->layer, of->first_row, of->rows, of->seen_row);
}

/*
 * @routine C2:8663 MenuSendQueue
 * WHAT IT DOES: Copies the rows that were asked for to what is seen.
 */
static void show_rows(void)
{
    for (unsigned layer = 0; layer < MENU_PAGES; layer++) {
        for (unsigned row = 0; row < PAGE_ROWS; row++) {
            if (row_shown[layer][row] == ROW_STAYS) {
                continue;
            }
            memcpy(map_at(&menu_maps[layer], 0, row),
                   &menu_cells[menu_at((int)layer, 0, row_shown[layer][row])], MENU_ROW * sizeof(Cell));
            map_changed(&menu_maps[layer], row, 1);
            row_shown[layer][row] = ROW_STAYS;
        }
    }
}

/* ---- lines ---- */

/* So many runs into those of one of the lists; whatever is behind them stays. */
void MenuLinesPut(u8 lines, u8 first, const RunList *from, u8 runs)
{
    RunList *to = &menu_lines[lines].runs;

    for (unsigned n = 0; n < runs && first + n < LINE_RUNS; n++) {
        to->run[first + n] = from->run[n];
    }
    if (to->count < first + runs) {
        to->count = first + runs < LINE_RUNS ? first + runs : LINE_RUNS;
    }
}

/* The fields that lines can change here, but for the layers that are seen. */
static const nshvc_line_field line_fields[] = {
    NSHVC_LINE_SCROLL_X + LAYER_1, NSHVC_LINE_SCROLL_X + LAYER_2, NSHVC_LINE_SCROLL_X + LAYER_3,
    NSHVC_LINE_SCROLL_Y + LAYER_1, NSHVC_LINE_SCROLL_Y + LAYER_2, NSHVC_LINE_SCROLL_Y + LAYER_3,
    NSHVC_LINE_MODE, NSHVC_LINE_BG3_PRIORITY, NSHVC_LINE_WIN1_LEFT, NSHVC_LINE_WIN1_RIGHT, NSHVC_LINE_WIN2_LEFT,
    NSHVC_LINE_WIN2_RIGHT, NSHVC_LINE_SUBTRACT, NSHVC_LINE_HALF, NSHVC_LINE_BLEND_LAYERS, NSHVC_LINE_FIXED
};

enum { MATHS_LAYERS = 0x3F, GREY = 0x0421 };    /* 1 of each colour */

/* A line's mathematics; `light` less than 0 leaves the picture's own. */
static void maths_on_line(unsigned line, u8 maths, int light)
{
    picture_lines(NSHVC_LINE_BLEND_LAYERS)[line] = maths & MATHS_LAYERS;
    picture_lines(NSHVC_LINE_HALF)[line] = (maths & MATHS_HALF) != 0;
    picture_lines(NSHVC_LINE_SUBTRACT)[line] = (maths & MATHS_DARKER) != 0;
    if (light >= 0) {
        picture_lines(NSHVC_LINE_FIXED)[line] = light * GREY;
    }
}

/* What a run says for one line. */
static void line_is(u8 kind, unsigned line, const s16 *value)
{
    enum { MODE_WITH_FRONT = 1 };

    switch (kind) {
    case LINES_SCROLL_X_1: case LINES_SCROLL_X_2: case LINES_SCROLL_X_3:
        picture_lines(NSHVC_LINE_SCROLL_X + (kind - LINES_SCROLL_X_1) / 2)[line] = value[0];
        break;
    case LINES_SCROLL_Y_1: case LINES_SCROLL_Y_2: case LINES_SCROLL_Y_3:
        picture_lines(NSHVC_LINE_SCROLL_Y + (kind - LINES_SCROLL_Y_1) / 2)[line] = value[0];
        break;
    case LINES_SCROLLS_1:
        picture_lines(NSHVC_LINE_SCROLL_X + LAYER_1)[line] = value[0];
        picture_lines(NSHVC_LINE_SCROLL_Y + LAYER_1)[line] = value[1];
        break;
    case LINES_MODE:
        picture_lines(NSHVC_LINE_MODE)[line] = value[0];
        picture_lines(NSHVC_LINE_BG3_PRIORITY)[line] = value[0] == MODE_WITH_FRONT;
        break;
    case LINES_LAYERS:
        picture_line_set(LINE_SET_MAIN, line, (u8)value[0]);
        break;
    case LINES_EDGES:
        picture_lines(NSHVC_LINE_WIN1_LEFT)[line] = value[0];
        picture_lines(NSHVC_LINE_WIN1_RIGHT)[line] = value[1];
        picture_lines(NSHVC_LINE_WIN2_LEFT)[line] = value[2];
        picture_lines(NSHVC_LINE_WIN2_RIGHT)[line] = value[3];
        break;
    case LINES_SECOND_RIGHT:
        picture_lines(NSHVC_LINE_WIN2_RIGHT)[line] = value[0];
        break;
    case LINES_MATHS:
        maths_on_line(line, (u8)value[0], -1);
        break;
    case LINES_MATHS_LIGHT:
        maths_on_line(line, (u8)value[0], value[1]);
        break;
    default:
        break;
    }
}

/* The last run's value goes on to the picture's foot; but the mathematics are the windows' shading again from there. */
static void show_lines_of(const MenuLines *of)
{
    unsigned line = 0, each = 0;
    s16 value[4] = { 0 };

    if (of->runs.count == 0) {
        return;
    }
    for (unsigned n = 0; n < of->runs.count; n++) {
        const LineRun *run = &of->runs.run[n];

        memcpy(value, run->value, sizeof value);
        for (unsigned i = 0; i < run->lines && line < SCREEN_LINES; i++, line++) {
            if (run->each) {
                value[0] = menu_line_values[each++ % LINE_VALUES];
            }
            line_is(of->kind, line, value);
        }
    }
    if (of->kind == LINES_MATHS && (menu_lines_on & 1 << LINES_SHADING) != 0) {
        return;
    }
    for (; line < SCREEN_LINES; line++) {
        line_is(of->kind, line, value);
    }
}

/* ---- shading ---- */

/* A window is cut into so many strips, from the lightest to the darkest. */
enum { SHADES = 16, LIGHTEST = 8 };
static s8 line_light[SCREEN_LINES];     /* light that is added to layer 2 on each line, or taken away */

static void light_on_line(unsigned line, int light)
{
    maths_on_line(line, SHOW_2 | (light < 0 ? MATHS_DARKER : 0), light < 0 ? -light : light);
}

/*
 * @routine C2:86DD MenuBuildWindowShading
 * WHAT IT DOES: Shades the menus' windows, light at the top and dark at the bottom, by shading_plan.
 * HOW: A window is cut into sixteen strips by adding up sixteenths of its height, each a shade darker than the one
 * above; the gaps between windows are as they are.
 */
void MenuBuildWindowShading(void)
{
    unsigned line = 0, sixteenths = 0;

    memset(line_light, 0, sizeof line_light);
    for (unsigned n = 0; n < shading_plan.count; n++) {
        const ShadedPart *part = &shading_plan.part[n];

        if (!part->window) {
            line += part->lines;
            continue;
        }
        for (int shade = 0; shade < SHADES; shade++) {
            sixteenths += part->lines;
            for (; sixteenths >= SHADES; sixteenths -= SHADES, line++) {
                if (line < SCREEN_LINES) {
                    line_light[line] = (s8)(LIGHTEST - shade);
                }
            }
        }
    }
}

/* The ground round the screen has no shade: the windows alone are shaded, and on the screen itself it has none either. */
static void shade_ground(void)
{
    static const nshvc_line_field fields[] = {
        NSHVC_LINE_BLEND_LAYERS, NSHVC_LINE_HALF, NSHVC_LINE_SUBTRACT, NSHVC_LINE_FIXED
    };

    for (unsigned n = 0; n < COUNT(fields); n++) {
        s32 *beside = picture_lines_beside(fields[n]);

        for (int line = -picture_rows_above(); line < SCREEN_LINES + picture_rows_below(); line++) {
            beside[line] = 0;
        }
    }
}

/* ---- lines that glide ---- */

enum { TILE = 8 };
typedef struct ShiftedColumn { u8 layers; s16 scroll; } ShiftedColumn;
static ShiftedColumn shifted[SHIFT_ROWS][2][SCREEN_COLUMNS];

void MenuShiftColumns(ShiftRow row, bool across, u8 first, u8 count, u8 layers, s16 scroll)
{
    for (unsigned column = first; column < first + count && column < SCREEN_COLUMNS; column++) {
        shifted[row][across][column] = (ShiftedColumn){ .layers = layers, .scroll = scroll };
    }
}

void MenuShiftsOff(ShiftRow row, bool across)
{
    memset(shifted[row][across], 0, sizeof shifted[row][across]);
}

/* Which of the rows of columns a line goes by; SHIFT_ROWS: none. */
static ShiftRow shift_row(const s32 *mode, const s32 *front_scroll, unsigned line)
{
    enum { MODE_WITH_SHIFTS = 2, ROW_DOTS = 0x10, SCROLLS = 0x200 };

    if (mode[line] != MODE_WITH_SHIFTS) {
        return SHIFT_ROWS;
    }
    switch ((front_scroll[line] & (SCROLLS - 1)) / ROW_DOTS * ROW_DOTS) {
    case SCROLL_SHIFTS_SETTINGS: return SHIFTS_SETTINGS;
    case SCROLL_SHIFTS_FIRST: return SHIFTS_FIRST;
    case SCROLL_SHIFTS_SECOND: return SHIFTS_SECOND;
    case SCROLL_SHIFTS_THIRD: return SHIFTS_THIRD;
    default: return SHIFT_ROWS;
    }
}

/* Lines that go by the same row, and in it the columns that have the same scroll, are shifted as one. */
static void shift_lines(ShiftRow row, bool across, unsigned first, unsigned end)
{
    const ShiftedColumn *columns = shifted[row][across];

    for (unsigned column = 0, next; column < SCREEN_COLUMNS; column = next) {
        for (next = column + 1; next < SCREEN_COLUMNS && columns[next].layers == columns[column].layers
             && columns[next].scroll == columns[column].scroll; next++) {
        }
        if (columns[column].layers != 0) {
            picture_shift_lines((int)first, (int)end, columns[column].layers, (int)column * TILE, (int)next * TILE,
                                across, columns[column].scroll);
        }
    }
}

static void show_shifts(void)
{
    const s32 *mode = picture_lines(NSHVC_LINE_MODE);
    const s32 *front_scroll = picture_lines(NSHVC_LINE_SCROLL_Y + LAYER_3);

    for (unsigned line = 0, next; line < SCREEN_LINES; line = next) {
        ShiftRow row = shift_row(mode, front_scroll, line);

        for (next = line + 1; next < SCREEN_LINES && shift_row(mode, front_scroll, next) == row; next++) {
        }
        if (row != SHIFT_ROWS) {
            shift_lines(row, false, line, next);
            shift_lines(row, true, line, next);
        }
    }
}

/* ---- the whole ---- */

static void show_mix(void)
{
    memcpy(picture.window_use, menu_mix.window_use, sizeof picture.window_use);
    for (unsigned n = 0; n < COUNT(picture.window); n++) {
        picture.window[n] = (nshvc_window){ .left = menu_mix.window[n][0], .right = menu_mix.window[n][1] };
    }
    picture.main = menu_mix.main;
    picture.sub = menu_mix.sub;
    picture.window_main = menu_mix.window_main;
    picture.window_sub = menu_mix.window_sub;
    picture.math_off = (ColourRegion)menu_mix.math_off;
    picture.math_with_sub = menu_mix.math_with_sub;
    picture.math_layers = menu_mix.maths & MATHS_LAYERS;
    picture.math_half = (menu_mix.maths & MATHS_HALF) != 0;
    picture.math_subtract = (menu_mix.maths & MATHS_DARKER) != 0;
    picture.fixed_colour = (u16)(menu_mix.light * GREY);
}

/*
 * @routine C2:85D6 MenuSendFrame
 * WHAT IT DOES: Makes the picture as the screens have left all that says what is on it.
 */
void MenuCommit(void)
{
    show_rows();
    show_mix();
    picture_line_sets_off(LINE_SET_MAIN);
    for (unsigned n = 0; n < COUNT(line_fields); n++) {
        picture_lines_off(line_fields[n]);
    }
    if ((menu_lines_on & 1u << LINES_SHADING) != 0) {
        for (unsigned line = 0; line < SCREEN_LINES; line++) {
            light_on_line(line, line_light[line]);
        }
    }
    for (unsigned n = LINES_SHADING + 1; n < MENU_LINES; n++) {
        if ((menu_lines_on >> n & 1) != 0) {
            show_lines_of(&menu_lines[n]);
        }
    }
    shade_ground();
    picture_shifts_off();
    show_shifts();
    MenuPartyLines();
}

/*
 * @routine C2:940D MenuResetPicture
 * WHAT IT DOES: The picture as every menu begins with: dark, three empty pages, layer 3 in front, nothing that changes
 * from line to line, and black round the screen.
 */
void MenuTransfersReset(void)
{
    enum { SMALL = 8, LARGE = 16 };

    picture_reset();
    picture.off = false;
    picture.brightness = 0;
    picture.mode = 1;
    picture.layer_3_front = true;
    picture.sprite_small = SMALL;
    picture.sprite_large = LARGE;
    picture.sprite_tiles = &menu_sprite_tiles;
    for (unsigned layer = 0; layer < MENU_PAGES; layer++) {
        picture.layer[layer].tiles = layer == LAYER_3 ? &menu_front_tiles : &menu_tiles;
        picture.layer[layer].map = &menu_maps[layer];
        picture.layer[layer].scroll_y = SCROLL_TOP;
        map_fill(&menu_maps[layer], 0, 0, MENU_ROW, PAGE_ROWS, (Cell){ 0 });
    }
    memset(menu_cells, 0, sizeof menu_cells);
    memset(row_shown, ROW_STAYS, sizeof row_shown);
    memset(menu_lines, 0, sizeof menu_lines);
    memset(shifted, 0, sizeof shifted);
    memset(line_light, 0, sizeof line_light);
    memset(menu_line_values, 0, sizeof menu_line_values);
    slide_table = slide_table_before = edge_table = (RunList){ 0 };
    shading_plan = (MenuShading){ 0 };
    menu_mix = (MenuMix){ 0 };
    menu_lines_on = 0;
    menu_base = 0;
}
