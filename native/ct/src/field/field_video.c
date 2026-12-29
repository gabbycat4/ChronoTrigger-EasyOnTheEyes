/* field_video.c: the tiles, the maps and the state that a place's picture is made of, and their way into `picture`. The
   battles that are fought in a place show it through the same routines. */
#include <string.h>

#include "field/field_colours.h"
#include "field/field_map.h"
#include "field/field_video.h"
#include "system/game.h"

TileSet field_ground_tiles = TILES(16, FIELD_GROUND_TILES);
TileSet field_over_tiles = TILES(4, FIELD_OVER_TILES);
TileSet field_sprite_tiles = TILES(16, FIELD_SPRITE_TILES);
TileMap field_maps[FIELD_LAYERS] = {
    MAP(FIELD_MAP_CELLS, FIELD_MAP_ROWS), MAP(FIELD_MAP_CELLS, FIELD_MAP_ROWS), MAP(FIELD_MAP_CELLS, FIELD_MAP_ROWS)
};

FieldScreen field_screen;
Sprite field_sprites[FIELD_SPRITES];
u16 field_sprite_count;
s16 field_slide_x, field_slide_y;
FieldCut field_cut;

/* The colour mathematics as the original's register has it: bits 0 to 5 the layers, 6 half, 7 take away. */
enum { MIXED_LAYERS = 0x3F, MIXED_HALF = 0x40, MIXED_SUBTRACTS = 0x80 };

ColourMixing FieldMixingOf(u8 setting)
{
    return (ColourMixing){
        .layers = setting & MIXED_LAYERS, .subtract = (setting & MIXED_SUBTRACTS) != 0, .half = (setting & MIXED_HALF)
    != 0 };
}

u8 FieldMixingByte(ColourMixing mixing)
{
    return (u8)(mixing.layers | (mixing.subtract ? MIXED_SUBTRACTS : 0) | (mixing.half ? MIXED_HALF : 0));
}

/*
 * @routine FD:C0D7 FieldSetScreenRegisters
 * WHAT IT DOES: Sets the picture up for the field: mode 1 with layer 3 in front, one set of tiles for the first two
 *   layers and one for the third, sprites of 8 and of 16 dots. What is in the maps stays.
 */
void FieldPictureStart(void)
{
    picture_reset();
    picture.wide = true;
    picture.tall = true;
    picture.mode = 1;
    picture.layer_3_front = true;
    for (unsigned layer = 0; layer < FIELD_LAYERS; layer++) {
        picture.layer[layer].tiles = layer == LAYER_3 ? &field_over_tiles : &field_ground_tiles;
        picture.layer[layer].map = &field_maps[layer];
    }
    picture.sprite_tiles = &field_sprite_tiles;
    picture.sprite_small = 8;
    picture.sprite_large = 16;
    picture.window[0] = picture.window[1] = (nshvc_window){ .left = 1, .right = 0 };
    picture.math_with_sub = true;
}

/* What a layer's true place is more than its whole dots, in 256ths of a dot: what it has still to go, and the half of a dot
   that one of half speed can stand at. Nothing where something else than the map has placed it. */
static s16 fine_place(const MapLayer *of, s32 place, s8 rest, s32 shown_at)
{
    enum { PARTS_A_STEP = 256 / STEP_DOT };
    s32 parts = of->half_speed ? (place & 1) * 128 + rest * PARTS_A_STEP / 2 : rest * PARTS_A_STEP;

    return shown_at == (of->half_speed ? place >> 1 : place) ? (s16)parts : 0;
}

/* How much of the shown camera's ease a layer has: as much as it goes along with the view. */
static int layer_ease(const MapLayer *of, int ease)
{
    return of->on_its_own ? 0 : of->half_speed ? ease / 2 : ease;
}

/* A layer's scroll. The rows of the windows lie below the place's own in the same map, so that the place can not go round
   at the map's foot by itself: where it does within the picture, each line has a scroll of its own. */
static void show_layer(int layer)
{
    enum { ROWS = FIELD_MAP_CELLS * 8 };
    Layer *shown = &picture.layer[layer];
    int first = picture_first_line(), last = picture_last_line();
    bool shakes = !field_map.layers[layer].on_its_own;
    s32 across = field_screen.scroll_x[layer] + (shakes ? field_screen.shake_x : 0) - FieldLayerSlideX(layer);
    s32 down = field_screen.scroll_y[layer] + (shakes ? field_screen.shake_y : 0) - FieldLayerSlideY(layer);
    s32 scroll = FieldRowScroll(down, first, FIELD_MAP_CELLS);

    shown->scroll_x = (s16)(across & (ROWS - 1));
    shown->scroll_y = (s16)scroll;
    shown->stays = false;
    shown->fine_x = (s16)(fine_place(&field_map.layers[layer], field_map.layers[layer].x, field_map.layers[layer].rest_x,
                                     field_screen.scroll_x[layer]) + layer_ease(&field_map.layers[layer], field_ease.x));
    shown->fine_y = (s16)(fine_place(&field_map.layers[layer], field_map.layers[layer].y, field_map.layers[layer].rest_y,
                                     field_screen.scroll_y[layer]) + layer_ease(&field_map.layers[layer], field_ease.y));
    if (scroll + last + 1 >= ROWS) {
        s32 *lines = picture_lines_tall((nshvc_line_field)(NSHVC_LINE_SCROLL_Y + layer));

        for (int line = first; line <= last; line++) {
            lines[line] = FieldRowScroll(down, line, FIELD_MAP_CELLS);
        }
    }
}

/*
 * WHAT IT DOES: Shows field_screen: the layers' scrolls, what is on each screen, the mathematics, the tint, the
 *   brightness and the colours. What was by line or in a window the frame before is gone; whoever has some sets it anew
 *   after this.
 */
void FieldScreenShow(void)
{
    picture_lines_off_all();
    for (LineSet set = LINE_SET_MAIN; set <= LINE_SET_WINDOW_SUB; set++) {
        picture_line_sets_off(set);
    }
    for (unsigned window = 0; window < 2; window++) {
        picture.window[window] = (nshvc_window){ .left = 1, .right = 0 };
        picture_window_edges_off(window);
    }
    memset(picture.window_use, 0, sizeof picture.window_use);
    picture.window_main = picture.window_sub = 0;
    picture.cut_on = false;
    picture.glides = GLIDES_NOT;

    FieldViewFit();
    FieldCameraGoesOn();
    for (int layer = 0; layer < FIELD_LAYERS; layer++) {
        show_layer(layer);
    }
    picture.off = field_screen.brightness == 0;
    picture.brightness = field_screen.brightness;
    picture.main = field_screen.main;
    picture.sub = field_screen.sub;
    picture.math_with_sub = true;
    picture.math_layers = field_screen.mixing.layers;
    picture.math_subtract = field_screen.mixing.subtract;
    picture.math_half = field_screen.mixing.half;
    picture.math_black = REGION_NEVER;
    picture.math_off = field_screen.unmixed;
    picture.fixed_colour = field_tint_colour(field_screen.tint);
    memcpy(picture.colours, shown_colours, sizeof picture.colours);
}

/*
 * @routine C0:ECA3 FieldSendSprites
 * WHAT IT DOES: Shows the frame's sprites, with the objects' own palettes.
 */
void FieldSpritesShow(void)
{
    enum { OWN = (FIELD_FIGURE_PALETTES - 8) * 16 };
    int right = field_slide_x - field_screen.shake_x, down = field_slide_y - field_screen.shake_y;

    picture.sprite_tiles = &field_sprite_tiles;
    picture.sprite_small = 8;
    picture.sprite_large = 16;
    for (unsigned n = 0; n < SPRITES; n++) {
        Sprite *sprite = &picture.sprites[n];

        if (n >= field_sprite_count) {
            sprite->shown = false;
            continue;
        }
        *sprite = field_sprites[n];
        sprite->x = (s16)(sprite->x + right);
        sprite->y = (s16)(sprite->y + down);
        sprite->stands_x = (s16)(sprite->stands_x + right);
        sprite->stands_y = (s16)(sprite->stands_y + down);
        sprite->fine_x = (s16)(sprite->fine_x - picture.layer[LAYER_1].fine_x);     /* the ground's */
        sprite->fine_y = (s16)(sprite->fine_y - picture.layer[LAYER_1].fine_y);
    }
    picture.side_sprite_count = 0;
    for (unsigned object = 0; object < FIELD_OBJECTS; object++) {
        memcpy(&picture.more_colours[OWN + object * 16], object_palettes[object].shown,
               sizeof object_palettes[object].shown);
    }
}

void FieldCutShow(void)
{
    const FieldCut *more = &field_ease.cut;

    picture.cut = (PictureCut){
        field_cut.left, field_cut.right, field_cut.top, field_cut.foot, more->left, more->right, more->top, more->foot
    };
    picture.cut_on = (more->left | more->right | more->top | more->foot) != 0 || field_cut.left > picture_first_column() || field_cut.right < picture_last_column()
                     || field_cut.top > picture_first_line() || field_cut.foot < picture_last_line();
}
