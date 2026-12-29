/* screen_frame.c: a frame of a battle's screen: what is moved on, and how all of it lies over the field's picture. */
#include "btlgfx/btlgfx_figures.h"
#include "btlgfx/btlgfx_menus.h"
#include "btlgfx/btlgfx_screen.h"
#include "field/field.h"
#include "input/pads.h"
#include "menu/menu.h"

/* ---- the buttons ---- */

/*
 * @routine CD:0340 BattleGfxRepeatButtons
 * WHAT IT DOES: Makes held buttons repeat, and collects the presses for the battle menu.
 * HOW: A button counts when it is newly held. When any button stays held a countdown runs, 15 frames at first, and from
 *   its end on all held buttons count again every frame. After a frame in which the button that confirms counted the
 *   countdown is 24. The presses are added to those not yet dealt with.
 */
static void BattleGfxRepeatButtons(void)
{
    enum { FIRST_PAUSE = 15, NEXT_PAUSE = 1, LONG_PAUSE = 24 };
    u16 before = battle_buttons.held, held = buttons.held;
    u16 count = (u16)(held & ~before);

    battle_buttons.held = held;
    if ((held | before) == 0) {
        battle_buttons.repeat = FIRST_PAUSE;
        return;
    }
    if ((held & before) != 0 && --battle_buttons.repeat == 0) {
        battle_buttons.repeat = NEXT_PAUSE;
        count = held;
    }
    battle_buttons.presses |= count;
    if ((count & BUTTON_A) != 0) {
        battle_buttons.repeat = LONG_PAUSE;
    }
}

static void other_layout(void)
{
    battle_screen.windows_low = !battle_screen.windows_low;
    battle_screen.windows_low_wanted = battle_screen.windows_low;
}

/* The player can put the battle's windows to the other edge with a button, once for each press; what the menus ask for
   goes first. */
static void choose_layout(void)
{
    if ((battle_screen.frames & 1) != 0 || battle_screen.windows_move != WINDOWS_STAND) {
        return;
    }
    if (battle_screen.windows_low_wanted != battle_screen.windows_low) {
        other_layout();
    }
    if (battle_screen.demo || (battle_buttons.held & BUTTON_Y) == 0) {
        battle_screen.window_button_held = false;
        return;
    }
    if (!battle_screen.window_button_held) {
        other_layout();
        battle_screen.window_button_held = true;
    }
}

/* ---- the place's moving colours ---- */

/*
 * @routine CD:0ADE BattleGfxStepSceneCount
 * WHAT IT DOES: Counts from 13 down to 0 and round again, a step whenever the first of the place's moving colours takes
 *   one.
 */
static void BattleGfxStepSceneCount(void)
{
    if (moving_colours[0].clock != 0) {
        return;
    }
    living_scene.count = living_scene.count == 0 ? SCENE_SET_COLOURS - 1 : (u8)(living_scene.count - 1);
}

/*
 * @routine CD:0B1E BattleGfxLimitColourChanges
 * WHAT IT DOES: In a battle with a special enemy, keeps the changes of colours below those that the enemy has for
 *   itself.
 * HOW: The battle's own four. One that would reach past the limit gets fewer colours; those of the sprites are left
 *   alone. A turn of colours has one more than its count says.
 */
static void BattleGfxLimitColourChanges(void)
{
    if (special_enemy.kind == 0 || special_enemy.ends) {
        return;
    }
    for (unsigned n = BATTLE_MOVES; n < MOVING_COLOURS; n++) {
        MovingColours *move = &moving_colours[n];
        int limit = special_enemy.first_colour
                    - (move->kind == COLOURS_TURN_LEFT || move->kind == COLOURS_TURN_RIGHT ? 1 : 0);

        if (move->kind == COLOURS_REST || move->first >= SPRITE_COLOURS || move->first + move->count <= limit) {
            continue;
        }
        move->count = move->first < limit ? (u8)(limit - move->first) : 0;
        if (move->count == 0) {
            move->kind = COLOURS_REST;
        }
    }
}

static void move_colours(void)
{
    BattleGfxLimitColourChanges();
    BattleGfxHoldPaletteAnimations();
    FieldMoveColours();
    BattleGfxStepSceneCount();
}

/* ---- the picture ---- */

/* The fixed colour's three parts alike. */
static u16 white(unsigned level)
{
    return field_tint_colour((Tint){ .parts = TINT_RED | TINT_GREEN | TINT_BLUE, .strength = (u8)level });
}

/* What the battle has made of the place, the same on all lines. */
static void show_look(void)
{
    picture.brightness = battle_look.brightness;
    picture.off = battle_look.brightness == 0;
    picture.main = battle_look.main;
    picture.sub = battle_look.sub;
    picture.layer_3_front = battle_look.layer_3_front;
    picture.math_with_sub = battle_look.with_sub;
    picture.math_layers = battle_look.math_layers;
    picture.math_subtract = battle_look.subtract;
    picture.math_half = battle_look.half;
    picture.math_black = battle_look.black;
    picture.math_off = battle_look.unmixed;
    picture.fixed_colour = field_tint_colour(battle_look.tint);
    picture.window_main = battle_look.window_main;
    picture.window_sub = battle_look.window_sub;
    for (unsigned use = 0; use < WINDOW_USES; use++) {
        picture.window_use[use] = battle_look.window_use[use] | battle_look.window_join[use];
    }
    for (unsigned layer = 0; layer < FIELD_LAYERS; layer++) {
        picture.layer[layer].mosaic = battle_look.mosaic_layers >> layer & 1 ? battle_look.mosaic + 1 : 0;
    }
    if (screen_effect.layers_taken) {
        picture.layer[LAYER_3].tiles = &effect_layer_tiles;
        picture.layer[LAYER_3].map = &effect_layer_map;
    } else {
        picture.layer[LAYER_3].tiles = &field_over_tiles;
        picture.layer[LAYER_3].map = &field_maps[LAYER_3];
    }
}

/* The band that repeats itself down the picture: a line's entry sets one part of the colour or all three, and the
   others are as the lines above it have set them. */
static void show_colour_band(void)
{
    static const u8 parts[] = { TINT_RED, TINT_GREEN, TINT_BLUE };
    enum { PARTS = sizeof parts };
    s32 *fixed = picture_lines_tall(NSHVC_LINE_FIXED);
    u8 strength[PARTS] = { 0 };

    picture.math_layers = colour_band_layers;
    picture.math_with_sub = picture.math_subtract = picture.math_half = false;
    picture.math_black = picture.math_off = REGION_NEVER;
    for (int line = picture_first_line() - BAND_LINES; line <= picture_last_line(); line++) {
        int entry = (line - field_slide_y) % BAND_LINES;
        Tint tint = colour_band[entry < 0 ? entry + BAND_LINES : entry];
        u16 colour = 0;

        for (unsigned part = 0; part < PARTS; part++) {
            if ((tint.parts & parts[part]) != 0) {
                strength[part] = tint.strength;
            }
            colour |= field_tint_colour((Tint){ .parts = parts[part], .strength = strength[part] });
        }
        if (line >= picture_first_line()) {
            fixed[line] = colour;
        }
    }
}

static bool layout_has_shapes(void)
{
    return battle_screen.layout != LAYOUT_OPENING && battle_screen.layout != LAYOUT_CLOSING
        && battle_screen.layout != LAYOUT_LEAVING;
}

/* An edge of the battle's, where it is in the picture. */
static WindowEdge edge_in_picture(WindowEdge edge)
{
    if (window_empty(edge)) {
        return EDGE_NOTHING;
    }
    return (WindowEdge){ edge.left <= PICTURE_LEFT ? PICTURE_LEFT : edge.left + (float)field_slide_x,
                         edge.right >= PICTURE_RIGHT ? PICTURE_RIGHT : edge.right + (float)field_slide_x };
}

static void show_shape(unsigned window)
{
    WindowRow *rows = picture_window_rows(window);

    for (int line = picture_first_line(); line <= picture_last_line(); line++) {
        const WindowRow *own = window_row(window, line - field_slide_y);

        rows[line] = (WindowRow){ edge_in_picture(own->upper), edge_in_picture(own->lower) };
    }
}

/* Without shapes a window is what the battle's own lines have: all of the picture, or nothing. */
static void show_rest(unsigned window)
{
    WindowEdge edge = battle_look.rest[window];

    if (window_empty(edge)) {
        picture.window[window] = (nshvc_window){ .left = 1, .right = 0 };
    } else {
        picture.window[window] = (nshvc_window){ .left = (s16)edge.left, .right = (s16)(edge.right - 1) };
    }
}

/* ---- the battle's own windows ---- */

/* What the lines of a window have in the middle of the picture, whatever the place has there and beside it. */
static const nshvc_line_field window_fields[] = {
    NSHVC_LINE_SCROLL_X + LAYER_1, NSHVC_LINE_SCROLL_X + LAYER_3, NSHVC_LINE_SCROLL_Y + LAYER_1,
    NSHVC_LINE_SCROLL_Y + LAYER_3, NSHVC_LINE_MAIN + LAYER_1, NSHVC_LINE_MAIN + LAYER_2, NSHVC_LINE_MAIN + LAYER_3,
    NSHVC_LINE_SPRITES_MAIN, NSHVC_LINE_SUB + LAYER_1, NSHVC_LINE_SUB + LAYER_2, NSHVC_LINE_SUB + LAYER_3,
    NSHVC_LINE_SPRITES_SUB, NSHVC_LINE_MASK_MAIN + LAYER_1, NSHVC_LINE_MASK_MAIN + LAYER_3,
    NSHVC_LINE_MASK_SUB + LAYER_1, NSHVC_LINE_MASK_SUB + LAYER_3, NSHVC_LINE_MOSAIC + LAYER_1,
    NSHVC_LINE_MOSAIC + LAYER_3, NSHVC_LINE_FIXED, NSHVC_LINE_SUBTRACT, NSHVC_LINE_HALF, NSHVC_LINE_USE_FIXED,
    NSHVC_LINE_BLEND_LAYERS, NSHVC_LINE_CLIP, NSHVC_LINE_PREVENT, NSHVC_LINE_BG3_PRIORITY
};

/* The place's own values stay at the sides of the picture. */
static void open_window_fields(void)
{
    picture_middle(0, SCREEN_WIDTH - 1);        /* the windows go to the screen's edges */
    for (unsigned n = 0; n < sizeof window_fields / sizeof window_fields[0]; n++) {
        const s32 *middle = picture_lines_tall(window_fields[n]);
        s32 *beside = picture_lines_beside(window_fields[n]);

        for (int line = picture_first_line(); line <= picture_last_line(); line++) {
            beside[line] = middle[line];
        }
    }
}

static void put(nshvc_line_field field, int line, s32 value) { picture_lines_tall(field)[line] = value; }

/* A line of a window: which rows of dots of the frames' map and of the letters' it shows, both from FIELD_BATTLE_ROWS
   on, and what is mixed into the frame. */
static void show_window_line(int line, int frame_row, int text_row, u16 light, bool darker, bool mixed)
{
    enum { ROWS = FIELD_BATTLE_ROWS * 8, EFFECT_ROWS = EFFECT_WINDOW_ROWS * 8 };

    for (unsigned n = 0; n < sizeof window_fields / sizeof window_fields[0]; n++) {
        put(window_fields[n], line, 0);
    }
    put(NSHVC_LINE_SCROLL_Y + LAYER_1, line, ROWS + frame_row - line - 1);
    put(NSHVC_LINE_SCROLL_Y + LAYER_3, line,
        (screen_effect.layers_taken ? EFFECT_ROWS : ROWS) + text_row - line - 1);
    put(NSHVC_LINE_MAIN + LAYER_1, line, 1);
    put(NSHVC_LINE_MAIN + LAYER_3, line, 1);
    put(NSHVC_LINE_SUB + LAYER_1, line, 1);
    put(NSHVC_LINE_SUB + LAYER_3, line, 1);
    put(NSHVC_LINE_FIXED, line, light);
    put(NSHVC_LINE_SUBTRACT, line, darker);
    put(NSHVC_LINE_USE_FIXED, line, 1);
    put(NSHVC_LINE_BLEND_LAYERS, line, mixed ? SHOW_1 : 0);
    put(NSHVC_LINE_BG3_PRIORITY, line, 1);
}

/* A window's row, 0 the uppermost: lit in its upper half, less from row to row, and darkened in its lower one, more
   from row to row; the last row is as it is. */
static void show_shaded_line(int line, int row, int rows, int frame_row, int text_row)
{
    int half = rows / 2, step = 0x55 * WINDOW_LINES / rows;
    int level = row < half ? 0x900 - step - row * step : step + (row - half) * step;

    show_window_line(line, frame_row, text_row, white((unsigned)level >> 8), row >= half, row < rows - 1);
}

/* The row of the letters' map that is seen on a row of the command windows: the letters are closer together than their
   cells, so four rows are left out behind each line. */
static int text_row_of(int row)
{
    enum { FIRST = MAP_ROW_TEXT - FIELD_BATTLE_ROWS, FIRST_LINE = 19, LINE = 12, LEFT_OUT = 4 };
    int line = row < FIRST_LINE ? 0 : 1 + (row - FIRST_LINE) / LINE;

    return FIRST * 8 + row + (line - 1) * LEFT_OUT + 1;
}

static bool line_is_seen(int line) { return line >= picture_first_line() && line <= picture_last_line(); }

/*
 * @routine CE:EE6E BattleGfxLoadLineTables, D1:F83D BattleGfxMakeShading
 * WHAT IT DOES: Lays the battle's windows over the lines they stand on: the command windows, as far as they are open,
 *   and the band of a message.
 * HOW: Each line shows the rows of the frames and of the letters from the battle's rows of the field's maps, or those
 *   of the effect's own map while an effect has layer 3. Neither sprites nor the place are seen in the middle of these
 *   lines, and no window of an effect cuts them. Beside the middle the place and everybody on it go on.
 */
static void show_windows(void)
{
    enum {
        FRAME_ROW = (MAP_ROW_FRAME - FIELD_BATTLE_ROWS) * 8,
        BAND_FRAME_ROW = (MAP_ROW_MESSAGE_FRAME - FIELD_BATTLE_ROWS) * 8,
        BAND_TEXT_ROW = (MAP_ROW_MESSAGE - FIELD_BATTLE_ROWS) * 8 + 6
    };
    WindowPlaces places = battle_window_places();
    bool moving = battle_screen.layout == LAYOUT_OPENING || battle_screen.layout == LAYOUT_CLOSING;
    int rows = moving ? battle_screen.windows_rows : WINDOW_LINES;
    int first = (WINDOW_LINES - rows) / 2;

    if (battle_screen.layout == LAYOUT_LEAVING || battle_screen.layout == LAYOUT_NO_WINDOWS) {
        return;
    }
    if (rows == 0 && !battle_screen.band_shown) {
        return;
    }
    open_window_fields();
    for (int row = first; row < first + rows; row++) {
        if (line_is_seen(places.windows + row)) {
            show_shaded_line(places.windows + row, row, WINDOW_LINES, FRAME_ROW + row, text_row_of(row));
        }
    }
    for (int row = 0; row < BAND_WINDOW_LINES && battle_screen.band_shown && !moving; row++) {
        if (line_is_seen(places.band + row)) {
            show_shaded_line(places.band + row, row, BAND_WINDOW_LINES, BAND_FRAME_ROW + row, BAND_TEXT_ROW + row);
        }
    }
}

/*
 * @routine CD:0AEE BattleGfxSetWindowChannel, D1:FE4C BattleGfxChangeLayout
 * WHAT IT DOES: Shows the frame: the place as the field has it, what the battle and its effects change of that on every
 *   line, and the battle's windows over both.
 */
void BattleGfxShowScreen(void)
{
    FieldBattlePicture();
    if (battle_screen.stage != STAGE_WHOLE) {
        FieldBattleLines();
    }
    show_look();
    if (battle_screen.stage == STAGE_WHOLE) {
        BattleGfxBuildScrollTables();
        if (battle_screen.layout == LAYOUT_BAND) {
            show_colour_band();
        }
        for (unsigned window = 0; window < 2; window++) {
            if (layout_has_shapes()) {
                show_shape(window);
            } else {
                show_rest(window);
            }
        }
        show_windows();
    }
    FieldCutShow();
    picture.layer[LAYER_2].stays = BattleGfxSceneWavesNow();
    picture.layer[LAYER_3].stays = screen_effect.layers_taken;
    picture.glides = GLIDES_PLACE;
}

/* ---- the frame's work ---- */

/*
 * @routine CD:088D BattleGfxScreenFrame
 * WHAT IT DOES: A battle's work in each frame: the windows move, the picture shakes, the figures, the sprites and the
 *   scripts of a screen effect go on, and then the place's colours.
 * HOW: The battle with the living scene has its own waves and colours. The sprites stand still in the frame after one
 *   in which the effect has asked for it.
 */
static void BattleGfxScreenFrame(void)
{
    BattleGfxMoveWindows();
    BattleGfxMoveWindows();
    BattleGfxShakeScreen();
    choose_layout();
    if (living_scene.darkened) {
        BattleGfxSceneWaves();
        if ((battle_screen.frames & living_scene.pace) == 0) {
            BattleGfxRunSceneColours();
        }
    }
    BattleGfxFrameSprites();
    window_rows_note();
    BattleGfxRunScreenScripts();
    figure_show.sprites_held = battle_screen.effect_holds_figures;
    move_colours();
}

/*
 * @routine CD:0C95 BattleGfxFrameByKind, CD:09F1 BattleGfxFirstFrame
 * WHAT IT DOES: The frame's work, by how far the battle's screen is: only the place with its colours before it stands
 *   and when it has gone, and else the whole.
 */
void BattleGfxFrameByKind(void)
{
    switch ((ScreenStage)battle_screen.stage) {
    case STAGE_SETTING_UP:
        move_colours();
        break;
    case STAGE_WHOLE:
        BattleGfxRepeatButtons();
        BattleTouchStep();
        BattleGfxScreenFrame();
        break;
    case STAGE_LEAVING:
        FieldMoveColours();
        break;
    }
}
