/*
 * scroll_tables.c: where the layers stand, line by line: the place, its shaking and its waves, and the picture of a
 * screen effect.
 *
 * All sums are scrolls on the battle's own screen. The picture has them on its lines, which begin above that screen,
 * and the slide that keeps a place's edge at the picture's edge taken off.
 */
#include <stdlib.h>

#include "btlgfx/btlgfx_screen.h"
#include "data/field_numbers_tables.h"
#include "field/field_map.h"

/* ---- numbers that look random ---- */

/*
 * @routine CD:0B16 BattleGfxScatteredByte
 * WHAT IT DOES: A number that looks random and changes every frame.
 */
u8 BattleGfxScatteredByte(u8 at)
{
    return random_numbers[(u8)(at + battle_screen.frames)];
}

/* ---- the layers of the place ---- */

static s32 *scroll_across(int layer) { return picture_lines_tall((nshvc_line_field)(NSHVC_LINE_SCROLL_X + layer)); }

static s32 *scroll_down(int layer) { return picture_lines_tall((nshvc_line_field)(NSHVC_LINE_SCROLL_Y + layer)); }

/* How far a layer's wave has moved a line. */
static int wave_on_line(int layer, int line)
{
    bool tall = layer == LAYER_3 && scroll_way == SCROLL_TALL_WAVES && battle_screen.layout == LAYOUT_TALL_WAVES;

    if ((scroll_way != SCROLL_WAVES && scroll_way != SCROLL_TALL_WAVES) || !layer_waves[layer]) {
        return 0;
    }
    return line_waves[(line - field_slide_y) & ((tall ? TALL_WAVE_LINES : WAVE_LINES) - 1)];
}

/* A layer of the place: where the field has it, with the shaking, its waves, and the drift of layer 1. */
static void place_lines(int layer)
{
    enum { DOTS = FIELD_MAP_CELLS * 8 };
    bool goes_along = !field_map.layers[layer].on_its_own;
    s32 across = field_screen.scroll_x[layer] - FieldLayerSlideX(layer) + screen_shake.x[layer];
    s32 down = field_screen.scroll_y[layer] - FieldLayerSlideY(layer) + screen_shake.y[layer];
    s32 *lines_across = scroll_across(layer), *lines_down = scroll_down(layer);

    if (goes_along) {
        across += field_screen.shake_x;
        down += field_screen.shake_y;
    }
    if (layer == LAYER_1) {
        across += place_drift_x;
        down += place_drift_y;
    }
    for (int line = picture_first_line(); line <= picture_last_line(); line++) {
        lines_across[line] = (across + wave_on_line(layer, line)) & (DOTS - 1);
        lines_down[line] = FieldRowScroll(down, line, FIELD_MAP_CELLS);
    }
}

/* Whether layer 2 is the living background of the last battle on its own waves now. */
bool BattleGfxSceneWavesNow(void)
{
    return living_scene.darkened && battle_screen.layout != LAYOUT_OPENING && battle_screen.layout != LAYOUT_LEAVING
        && battle_screen.layout != LAYOUT_CLOSING;
}

/* That background goes round after 256 dots and stands with its corner at the screen's: the place's map is shown from
   the nearest corner of such a square. */
static s32 nearest_corner(s32 scroll) { return (scroll + SCREEN_WIDTH / 2) & ~(SCREEN_WIDTH - 1); }

static void scene_lines(void)
{
    enum { DOTS = FIELD_MAP_CELLS * 8 };
    s32 across = nearest_corner(field_screen.scroll_x[LAYER_2]) - FieldLayerSlideX(LAYER_2);
    s32 down = nearest_corner(field_screen.scroll_y[LAYER_2]) - FieldLayerSlideY(LAYER_2);
    s32 *lines_across = scroll_across(LAYER_2), *lines_down = scroll_down(LAYER_2);

    for (int line = picture_first_line(); line <= picture_last_line(); line++) {
        LineScroll wave = living_scene.waves[(line - field_slide_y) & (WAVE_LINES - 1)];

        lines_across[line] = (across + wave.x) & (DOTS - 1);
        lines_down[line] = FieldRowScroll(down + wave.y, line, FIELD_MAP_CELLS);
    }
}

/* ---- the effect's picture ---- */

/* Layer 3 with the picture of an effect: where the first script has it, shaken and waving, or in the layout for that
   where each line has been put by itself. A line that has drifted away further than any wave goes comes round again and
   again, as all of them did on the original's layer: those have rows of their own in the map. */
static void effect_lines(void)
{
    enum { DOTS = EFFECT_MAP_CELLS * 8, WAVES_MOST = 96 };
    const ScreenScript *first = &screen_scripts[0];
    s32 across = first->layer_x + first->moved_x, down = first->layer_y + first->moved_y;
    s32 *lines_across = scroll_across(LAYER_3), *lines_down = scroll_down(LAYER_3);
    bool by_line = battle_screen.layout == LAYOUT_LINES;

    BattleGfxSpreadEffectPicture(across, down, by_line);
    across += screen_shake.x[LAYER_3];
    down += screen_shake.y[LAYER_3];
    for (int line = picture_first_line(); line <= picture_last_line(); line++) {
        LineScroll scroll = { .x = (s16)(across + wave_on_line(LAYER_3, line)), .y = (s16)down };

        int rows = 0;

        if (by_line) {
            scroll = *effect_line_scroll(line - field_slide_y);
            rows = abs(scroll.x - across) > WAVES_MOST ? EFFECT_ROUND_ROWS * 8 : 0;
        }
        lines_across[line] = (scroll.x - field_slide_x) & (DOTS - 1);
        lines_down[line] = rows + FieldRowScroll(scroll.y - field_slide_y, line, EFFECT_PICTURE_ROWS);
    }
}

/*
 * @routine CD:06B4 BattleGfxBuildScrollTables, CD:06C4 BattleGfxScrollPlain, CD:0706 BattleGfxFillScrollTables,
 *   CD:076C BattleGfxScrollWithEffect, CD:07B9 BattleGfxScrollTallWaves, CD:07E2 BattleGfxScrollWaves
 * WHAT IT DOES: Gives the three layers their scroll on every line of the picture.
 */
void BattleGfxBuildScrollTables(void)
{
    place_lines(LAYER_1);
    if (BattleGfxSceneWavesNow()) {
        scene_lines();
    } else {
        place_lines(LAYER_2);
    }
    if (screen_effect.layers_taken) {
        effect_lines();
    } else {
        place_lines(LAYER_3);
    }
}

/* ---- the shake ---- */

/* One step of the strength toward what is wanted. A shake that has come down to nothing is over. */
static void step_strength(Shake *shake)
{
    if (shake->strength < shake->goal) {
        shake->strength++;
    } else if (shake->strength > shake->goal) {
        shake->strength--;
        shake->on = shake->strength != 0;
    }
}

/* How far one direction of the shake is off in this frame. The new distance is read at the number of frames that have
   passed, or at a place of its own. */
static s16 step_shake(Shake *shake, int place)
{
    shake->count++;
    if (shake->count >= shake->period) {
        shake->distance = BattleGfxScatteredByte((u8)((place < 0 ? shake->count : place) + 1));
        shake->count = 0;
    }
    shake->fade_count++;
    if (shake->fade_count >= shake->fade_period) {
        shake->fade_count = 0;
        step_strength(shake);
    }
    return (s16)(shake->distance * shake->strength >> 8);
}

/* The ordered changes of colours go to the battle's own slots, a fade first and alone. */
static void hand_over_colours(void)
{
    if (fade_ordered) {
        moving_colours[FADE_MOVE] = ordered_fade;
        fade_ordered = false;
    } else if (flash_ordered) {
        for (unsigned n = 0; n < COUNT(ordered_flash); n++) {
            moving_colours[FLASH_MOVE + n] = ordered_flash[n];
        }
        flash_ordered = false;
    }
}

/*
 * @routine CD:0B51 BattleGfxShakeScreen
 * WHAT IT DOES: Shakes the picture: every few frames a new random distance across and one down, times a strength that
 *   swells or fades. It also hands ordered changes of colours over to the place's moving colours.
 * HOW: The distances go to the layers that the shake names; when a direction is over all layers stand still in it. The
 *   two records of a flash begin with clocks of their own, so that their steps fall on different frames.
 */
void BattleGfxShakeScreen(void)
{
    enum { PLACE_DOWN = 0x40 };
    static const u8 marks_across[FIELD_LAYERS] = { SHAKE_1_X, SHAKE_2_X, SHAKE_3_X };
    static const u8 marks_down[FIELD_LAYERS] = { SHAKE_1_Y, SHAKE_2_Y, SHAKE_3_Y };
    bool across_on = screen_shake.across.on, down_on = screen_shake.down.on;
    s16 across = across_on ? step_shake(&screen_shake.across, -1) : 0;
    s16 down = down_on ? step_shake(&screen_shake.down, PLACE_DOWN) : 0;

    for (unsigned layer = 0; layer < FIELD_LAYERS; layer++) {
        if (!across_on || (screen_shake.layers & marks_across[layer])) {
            screen_shake.x[layer] = across;
        }
        if (!down_on || (screen_shake.layers & marks_down[layer])) {
            screen_shake.y[layer] = down;
        }
    }
    hand_over_colours();
}

/* ---- as the place has it ---- */

/*
 * @routine CD:0CF6 BattleGfxSetLayerDefaults, CD:0CA1 BattleGfxSetScreenDefaults
 * WHAT IT DOES: Shows the layers, their windows and the mixing of colours as the place has them, at full brightness and
 *   without a tint.
 */
void BattleGfxSetLayerDefaults(void)
{
    enum { FULL = 15 };

    battle_look.main = field_screen.main;
    battle_look.sub = field_screen.sub;
    battle_look.window_main = battle_look.window_sub = 0;
    battle_look.with_sub = true;
    battle_look.black = battle_look.unmixed = REGION_NEVER;
    battle_look.math_layers = field_screen.mixing.layers;
    battle_look.subtract = field_screen.mixing.subtract;
    battle_look.half = field_screen.mixing.half;
    battle_look.layer_3_front = true;
    battle_look.mosaic = battle_look.mosaic_layers = 0;
    battle_look.tint = (Tint){ .parts = TINT_RED | TINT_GREEN | TINT_BLUE, .strength = 0 };
    battle_look.brightness = FULL;
}
