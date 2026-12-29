/*
 * btlgfx_screen.h: the picture a battle is seen in: how the place's layers are shown, the windows' two places, and the
 * effects that go over the whole screen, which are run by scripts of their own.
 *
 * The place is the field's (field/field_video.h). Its frame work and field_screen go on; what the battle changes of it
 * is `battle_look` here, which begins as the place has it (BattleGfxSetLayerDefaults) and which screen scripts change.
 * BattleGfxShowScreen (screen_frame.c) lays it over `picture` once a frame, line by line, and puts the battle's windows
 * on top: nobody else of the battle writes to `picture`, but for the sprites (battle_sprite_list.c).
 *
 * A screen effect has tiles, maps and colours of its own on layer 3 (btlgfx_art.h: nothing of the place is written
 * over, so nothing has to be brought back), up to two scripts (`screen_scripts`), and draws with the two windows of the
 * picture: shapes whose edges are worked out for each line (`window_row`).
 *
 * Everything of a battle has its place on the original's screen: columns 0 to 255 and lines 0 to 223, which is the part
 * that the game's rules know. The picture shows more of the same field on all sides, so columns and lines go on below 0
 * and above those, from battle_first_column to battle_last_column and from battle_first_line to battle_last_line. What
 * goes to the edge of the original's screen goes to those here. Where the whole stands in the window is nobody's care:
 * BattleGfxShowScreen and the sprite list add field_slide_x and field_slide_y. The command windows and the messages
 * alone are places of the picture (battle_window_places). docs/ct/native/WIDE_VIEW.md, "Battles".
 */
#ifndef CT_BTLGFX_SCREEN_H
#define CT_BTLGFX_SCREEN_H

#include "btlgfx/btlgfx_art.h"
#include "btlgfx/btlgfx_ways.h"
#include "data/btlgfx_effects_tables.h"
#include "field/field_colours.h"
#include "field/field_video.h"
#include "system/flow.h"

/* What of the field the picture shows. */
static inline int battle_first_column(void) { return picture_first_column() - field_slide_x; }
static inline int battle_last_column(void) { return picture_last_column() - field_slide_x; }
static inline int battle_first_line(void) { return picture_first_line() - field_slide_y; }
static inline int battle_last_line(void) { return picture_last_line() - field_slide_y; }

/* ---- how the place is shown now ---- */

/* What a window has inside on one row of dots: how far it reaches at the row's upper edge and at its lower one, in
   columns and their fractions (WindowEdge of picture.h: 0 is the left side of column 0; left not under right: nothing).
   In between it goes on evenly, so a slanting or a round shape has no steps: it is drawn in the window's own dots,
   which are smaller than the game's. A shape gives for each row n its edge at height n and at height n + 1:
   WindowRow of picture.h, { upper, lower }. */
#define EDGE_WHOLE ((WindowEdge){ PICTURE_LEFT, PICTURE_RIGHT })
#define EDGE_NOTHING ((WindowEdge){ 0, 0 })
static inline WindowRow window_straight(WindowEdge edge) { return (WindowRow){ edge, edge }; }
static inline bool window_empty(WindowEdge edge) { return edge.left >= edge.right; }
/* The dots from one to another, both inside, as the original's edges are: at 0 and at 255 it goes on to the picture's
   edge. */
static inline WindowEdge window_dots(int first, int last)
{
    return (WindowEdge){ first <= 0 ? PICTURE_LEFT : (float)first,
                         last >= SCREEN_WIDTH - 1 ? PICTURE_RIGHT : (float)(last + 1) };
}

/* A corner of a shape, between the dots. */
typedef struct FinePoint { float x, y; } FinePoint;

enum { WINDOW_USES = 6 };               /* the layers, the sprites, the colours (LAYER_BACKDROP) */

typedef struct BattleLook {
    u8 main, sub;                       /* SHOW_ bits: $7EBE89 */
    u8 window_main, window_sub;         /* where windows cut: $7EBE8B */
    /* the mathematics, $7EBE91 */
    bool with_sub;                      /* else with the tint */
    ColourRegion black, unmixed;
    u8 math_layers;                     /* SHOW_ bits */
    bool subtract, half;
    Tint tint;                          /* $7EC866 */
    bool layer_3_front;                 /* its cells of priority 1 lie over everything: $7EBE99, bit 3. The mode is
                                           always 1 */
    u8 mosaic;                          /* 0 to 15 dots more than one: $7EBE9A */
    u8 mosaic_layers;                   /* SHOW_ bits */
    u8 window_use[WINDOW_USES];         /* NSHVC_WIN1 to NSHVC_WIN2_INVERT: $7EC861 */
    u8 window_join[WINDOW_USES];        /* NSHVC_WIN_OR to NSHVC_WIN_XNOR: $7EC864 */
    WindowEdge rest[2];                 /* both windows in the lines of the battle's own windows: $7EC155 */
    u8 brightness;                      /* $7EBB00 */
} BattleLook;
extern BattleLook battle_look;
extern u8 look_layers_allowed;         /* SHOW_ bits: what scripts can switch on ($7ECD46) */

/* The registers' bytes that scripts have as operands. */
void look_take_control(u8 control);    /* 0x02 with the sub screen; bits 4, 5 where not mixed, 6, 7 where black */
void look_take_math(u8 math);          /* bits 0 to 5 the layers, 6 half, 7 subtract */
void look_take_tint(u8 tint);          /* bits 0 to 4 the strength, 5 red, 6 green, 7 blue */
void look_take_windows(int first_layer, u8 use);   /* four bits each for this layer and the next */

/* How the effect moves layer 3 and what waves. */
typedef enum ScrollWay { SCROLL_PLACE, SCROLL_EFFECT, SCROLL_WAVES, SCROLL_TALL_WAVES } ScrollWay;
enum { WAVE_LINES = 32, TALL_WAVE_LINES = 64 };
extern u8 scroll_way;                   /* $7ECA92: set back to SCROLL_EFFECT before each frame's scripts */
extern bool layer_waves[FIELD_LAYERS];  /* $7ECC91 */
extern s16 line_waves[TALL_WAVE_LINES]; /* the way across, by line & (WAVE_LINES - 1), or layer 3 in SCROLL_TALL_WAVES
                                           by line & (TALL_WAVE_LINES - 1): $7E0A00 */
extern u8 wave_angle;                   /* $7ECC90 */
extern s8 edge_waves[256];              /* the same place in its other use: BattleGfxBendWindows */
extern s16 place_drift_x, place_drift_y;    /* of layer 1: $7EBB01 */

/* Layer 3 with a scroll of its own on each line, in the layout LAYOUT_LINES; -$7EC15D. */
typedef struct LineScroll { s16 x, y; } LineScroll;
LineScroll *effect_line_scroll(int line);
/* How far lines have drifted by themselves, by line & 255: $7EE500, $7EE850. */
enum { DRIFT_LINES = 256 };
extern s16 line_drifts[DRIFT_LINES];
extern bool line_drifts_on[DRIFT_LINES];

/* The colour band, LAYOUT_BAND: a fixed colour that changes from line to line, over and over. An entry gives one of the
   three parts of the colour, which stays until another entry gives the same one. */
enum { BAND_THIRD = 32, BAND_LINES = 3 * BAND_THIRD };
extern Tint colour_band[BAND_LINES];    /* by line: blue, green, red: $7EBB06 */
extern u8 colour_band_layers;           /* SHOW_ bits */
extern u8 colour_band_dimming;          /* $7ECD04 */

/* A shake, across or down. */
typedef struct Shake {
    bool on;
    u8 distance;                        /* the scattered one */
    u8 count, period;                   /* frames between two distances */
    u8 fade_count, fade_period;         /* and between two steps of the strength */
    u8 strength, goal;
} Shake;
typedef enum ShakeLayers {
    SHAKE_1_X = 0x80, SHAKE_1_Y = 0x40, SHAKE_2_X = 0x20, SHAKE_2_Y = 0x10, SHAKE_3_X = 0x08, SHAKE_3_Y = 0x04
} ShakeLayers;
typedef struct ScreenShake {
    Shake across, down;                 /* $7ECCB0, $7ECCB8 */
    u8 layers;                          /* ShakeLayers: $7ECCC0 */
    s16 x[FIELD_LAYERS], y[FIELD_LAYERS];   /* now: $7ECCA4 */
} ScreenShake;
extern ScreenShake screen_shake;

/* ---- the frame ---- */

/* battle_request.setup beside SETUP_SHOW (battle/fighters.h). */
enum BattleSetup {
    SETUP_NO_VICTORY_POSE = 0x01,
    SETUP_WINDOWS_LOW = 0x02,           /* the command windows begin at the foot */
    SETUP_PARTY_SQUARES_FREE = 0x04,
    SETUP_SPRITES_FRONT = 0x10,         /* everybody lies before all of the place */
    SETUP_NO_ESCAPE = 0x80              /* and the battle says so to whoever tries */
};
/* battle_request.scene_marks */
enum SceneMarks {
    SCENE_LIVING = 0x01,                /* the last battle's background: LivingScene */
    SCENE_KEEPS_COLOUR_MOVES = 0x02,    /* moving colours of the sprites' half go on */
    SCENE_SPECIAL_END = 0x10,
    SCENE_SONG_ENDS = 0x80              /* BATTLE_MUSIC_PLAYS_ON does not count */
};

typedef enum ScreenLayout {             /* the original's numbers, which a script's command gives
                                           (BattleGfxScreenLayout) */
    LAYOUT_OPENING = 0,                 /* the command windows open from their middle: BattleScreen.windows_rows */
    LAYOUT_PLAIN = 2,
    LAYOUT_BAND = 4,                    /* the colour band */
    LAYOUT_TALL_WAVES = 6,              /* layer 3 waves over 64 lines */
    LAYOUT_LEAVING = 8,                 /* the place alone, without windows of either kind */
    LAYOUT_LINES = 10,                  /* effect_line_scroll */
    LAYOUT_CLOSING = 12,                /* and close to it */
    LAYOUT_NO_WINDOWS = 14              /* the effect has the whole picture */
} ScreenLayout;

/* WINDOWS_START is the order to open; the frame's work makes WINDOWS_OPEN of it. */
typedef enum WindowsMove { WINDOWS_STAND, WINDOWS_OPEN, WINDOWS_CLOSE, WINDOWS_START } WindowsMove;
enum { WINDOWS_MOVE_STEPS = 23, WINDOWS_ROWS_FIRST = 2 };       /* two steps a frame, each a row at each edge */

typedef enum ScreenStage {
    STAGE_SETTING_UP,                   /* the picture alone */
    STAGE_WHOLE,                        /* the whole of a frame's work */
    STAGE_LEAVING                       /* the place is back; the battle's picture has gone */
} ScreenStage;

typedef struct BattleScreen {
    u8 stage;                           /* ScreenStage: $7E007E */
    u8 frames;                          /* goes round. Scripts set it: $7E007C */
    u8 layout;                          /* ScreenLayout: $7ECA25 */
    bool windows_low;                   /* the command windows stand at the foot, messages at the head: $7ECA21 */
    bool windows_low_wanted;            /* what the menus ask for: $7E00EC */
    bool window_button_held;            /* $7ECA23 */
    u8 windows_move;                    /* WindowsMove: $7ECA1E */
    u8 windows_steps;                   /* steps that are left: $7ECA1F */
    u8 windows_rows;                    /* the rows of dots that are open in LAYOUT_OPENING and LAYOUT_CLOSING, as many
                                           above the windows' middle as below: 2 to WINDOW_LINES, 0 for none */
    bool band_shown;                    /* the message's band: $7ECCEC */

    bool demo;                          /* the title's: nobody plays. SETUP_SHOW as the battle was asked for with;
                                           battle_request.setup has it only once the display stands */
    bool demo_ends;                     /* a button was pressed: the picture darkens, and the game begins again */

    /* what an effect asks of the frame's work */
    bool effect_holds_figures;          /* $7ECD29: becomes figure_show.sprites_held after the scripts */
    bool effect_keeps_sprites;          /* $7ECD2D: the sprites of the frame before are not taken away */
    bool holds_place_colours;           /* $7ECFFF: the place's cycling colours stand still */
    bool place_colours_held;            /* and that has been done: $7ECE12 */
} BattleScreen;
extern BattleScreen battle_screen;

/* Where the battle's windows stand. A window at the head goes up with the picture's upper edge and one at the foot down
   with its lower one, so that they are as far from the edge as in the original's 224 lines. */
enum { WINDOW_LINES = 48, BAND_WINDOW_LINES = 24 };
typedef struct WindowPlaces { s16 windows, band; } WindowPlaces;    /* the picture's line that each begins on */
WindowPlaces battle_window_places(void);

/* ---- the windows' shapes ---- */

/* Both windows on every row, for the frame that is made. They stay until they are drawn again. The frame's work gives
   them to the picture (picture_window_rows); nobody else does. */
WindowRow *window_row(unsigned window, int line);
/* The same as they were at the end of the frame before: for echoes, mirrors and for keeping one. */
const WindowRow *window_row_before(unsigned window, int line);
void window_rows_note(void);            /* that copy, made before the frame's scripts */
/* The same straight edges on the rows from first up to end, as far as those are seen. */
void window_rows_fill(unsigned window, int first, int end, WindowEdge edge);

/* ---- the scripts of the screen ---- */

enum { SCREEN_SCRIPTS = 2, SCRIPT_KEPT_NUMBERS = 8 };
typedef struct ScreenScript {           /* $7ECA32, 16 bytes apart in four blocks */
    bool running;
    u32 place;                          /* the next byte, in screen_script_code (data/btlgfx_effects_tables.h) */
    u8 step_frames, countdown;          /* frames a step lasts, and until the next */
    u16 frame_offset;                   /* added to the number of a map that is shown */

    /* Layer 3: the point it is pinned to and how far it has moved since, both as scroll: the picture goes the other
       way. The layer shows the first script's; the second one's is for shapes. */
    s16 layer_x, layer_y;
    s16 moved_x, moved_y;

    /* bobbing (BattleGfxScreenStartSwing): in 65536ths of a dot */
    bool swing_grows;
    s16 swing_middle;
    u16 swing_speed, swing_change;
    s32 swing_way;

    u8 path_angles[3];                  /* the winding path round a point, BattleGfxCirclePathStep: kept + 5 to 7 */
    u8 scattered[6];                    /* BattleGfxScreenScatter */

    u32 loop_start;
    u8 loop_count;
    u32 return_place;
    u8 line_ends[2];                    /* of the turning line, along the picture's border: $7ECA77 */
    u8 kept_ends[4][2];
    u8 curve_step;                      /* of the fall from a table: $7ECA79 */
} ScreenScript;
extern ScreenScript screen_scripts[SCREEN_SCRIPTS];

/* An opcode's routine. `operands` are its bytes behind the opcode; script->place is past them already (their number is
   screen_opcode_operands[opcode]), so only what jumps writes to it. An opcode without a routine only has its operands:
   41 and 62, which waited for a line of the picture or did not, have nothing left to do, and 0C, 0D, 1E, 1F, 36, 47,
   4C, 4F, 5B, 77 and 79 are in no script. */
typedef void ScreenOpcode(ScreenScript *script, const u8 *operands);
/* A jump back: the distance counts from the first operand, wherever it stands itself. */
void screen_go_back(ScreenScript *script, const u8 *operands, unsigned distance);
/* Which of the two it is. */
static inline unsigned screen_script_number(const ScreenScript *script) { return (unsigned)(script - screen_scripts); }

typedef struct ScreenEffect {
    bool running;                       /* its scripts are not at their end: $7E5D9B */
    u16 number;                         /* $7ECCA2 */
    bool layers_to_restore;             /* it is over, and the place is to come back: $7ECCEA */
    bool layers_taken;                  /* its tiles are shown on layer 3: $7ECD0C */
    bool keeps_picture;                 /* the place does not come back: $7ECD07 */
    u8 map;                             /* the map that is shown, and in which of the four quarters: $7ECA18, $7ECA16 */
    u8 map_quarter;                     /* for the next one, then 0 again */
    bool map_waits;                     /* $7ECA17 */
    u8 shown_map[4];                    /* what each quarter has, MAP_NONE for nothing */
    u8 colour_sets[2];                  /* 0xFF for none: $7ECA95 */
    u8 colour_count;                    /* $7ECD3C */
    bool signal;                        /* one script to the other, and the way the last battle's colours run: $7ECE10
                                           */
    bool sound_waits;                   /* $7ECD23 */
    u8 sound, sound_place;              /* SOUND_MIDDLE in the middle */
    u8 dissolving;                      /* the fighter that vanishes: $7ECD00 */
} ScreenEffect;
enum { EFFECT_VANISHES = 0x38, EFFECT_SPECIAL_END = 0x40 };     /* ScreenEffect.number: how a boss goes (enemy_dissolve.c) */
enum { MAP_NONE = 0xFF };       /* EFFECT_NONE: data/btlgfx_effects_tables.h */
extern ScreenEffect screen_effect;

/* The counts that shapes and waves grow by: $7ECD38, $7ECD3A. Each is two numbers that are used apart. */
extern u8 band_half_height, band_side;  /* BattleGfxScreenMiddleBand, BattleGfxScreenNarrowBand */
extern u8 wave_count, wave_clock;       /* BattleGfxSmearLines and shrinking waves; BattleGfxWaveOwnClock and LoosenLine
                                           */
extern u8 bar_across, bar_upright;      /* the same two for BattleGfxScreenCrossBar: half widths */
extern u8 spiral_count;                 /* $7ECD28 */
extern u8 line_split_distance;          /* $7ECD37 */

/* ---- shapes ---- */

typedef struct ScreenCircle { s16 x, y; u8 radius; u8 style; } ScreenCircle;
extern ScreenCircle screen_circles[2];  /* $7ECAA4, $7ECAD1 */

/* A triangle: three corners round a middle, each at a distance and an angle, squeezed, turned in space, and made
   smaller. */
typedef struct ScreenTriangle {         /* $7ECAD4 */
    s16 x, y;
    u8 depth;
    u8 distances[3], angles[3];
    u8 squeeze_x, squeeze_y;            /* angles whose sines make it narrower and lower */
    FinePoint corners[3];               /* on the screen */
    u8 turns[3];                        /* about the three axes */
    u8 scale;                           /* 255 the whole */
} ScreenTriangle;
enum { SAVED_TRIANGLES = 8 };
extern ScreenTriangle screen_triangles[2];
extern ScreenTriangle saved_triangles[SAVED_TRIANGLES][2];  /* $7ECB0E */

extern FinePoint beam_corners[2][4];    /* the beam of each window: upper left, upper right, lower left, lower right:
                                           $7ECD0D */

/* The line that cuts the picture in two (window_line.c; screen_script_beams.c turns it): through the middle of the
   screen towards this point of its border, and beyond both. $7ECA9B. */
typedef struct SlantingLine { Point border; } SlantingLine;
extern SlantingLine slanting_line;

typedef struct SpacePoint { float x, y, depth; } SpacePoint;

/* The scripts take line 212 for the foot of the screen: what reaches it ends there, and in a picture that goes on below
   the screen it goes on to the picture's foot. The row behind the last one: */
enum { SHAPES_FOOT = 212 };
static inline int shapes_end(void) { return battle_last_line() >= SCREEN_LINES ? battle_last_line() + 1 : SHAPES_FOOT; }

/* ---- colours ---- */

/* Changes that are ordered for the place's moving colours (field/field_colours.h): BattleGfxShakeScreen hands a flash's
   two to the slots 0 and 1 and a fade to slot 2, as FieldColourMoveStart wants them. $7ECCC1, $7ECCD8. */
/* The last four of moving_colours are the battle's own: a flash has the first two of them, a fade the third. */
enum { BATTLE_MOVES = EVENT_COLOUR_MOVES, FLASH_MOVE = BATTLE_MOVES, FADE_MOVE = BATTLE_MOVES + 2 };
extern MovingColours ordered_flash[2], ordered_fade;
extern bool flash_ordered, fade_ordered;
enum { PLACE_COLOUR_RECORDS = EVENT_COLOUR_MOVES, EFFECT_COLOUR_RECORDS = 5 };
extern u8 kept_colour_kinds[PLACE_COLOUR_RECORDS];  /* MovingColours.kind of each, to go back to */

/* The eight colours, 24 to 31, that an effect borrows. */
enum { EFFECT_COLOURS_FIRST = 24, EFFECT_COLOURS = 8 };
extern u16 kept_effect_colours[EFFECT_COLOURS];     /* $7ECCEE */

/* The last battle's living background. */
enum { SCENE_SET_COLOURS = 14 };
typedef struct LivingScene {
    bool darkened;                      /* this battle has it: scene_marks bit 0 */
    bool own_colour_changes;            /* scene_marks bit 1: the place's colour changes with their top bit stay */
    u16 set[SCENE_SET_COLOURS];         /* the colours that run now: $7ECDCA */
    u8 count;                           /* 13 to 0, a step a frame: $7ECDC9 */
    bool moving;                        /* to another set: $7ECE0A */
    u8 step, shown, frames;             /* $7ECE0B, $7ECE0C, $7ECE0D */
    u8 order;                           /* bit 7: a script gives the set: $7ECE0E */
    u8 pace;                            /* of battle_screen.frames: when it moves on: $7ECE13 */
    u8 wave_step;                       /* $7ECDC7 */
    bool waves_off;                     /* $7ECDC8 */
    LineScroll waves[WAVE_LINES];       /* of layer 2: $7ECD47 */
    u8 picture;                         /* what is loaded: $7ECE09 */
    u8 picture_wanted;                  /* $7ECD45 */
    bool loads, asked;                  /* $7ECD43, $7ECD44 */
} LivingScene;
extern LivingScene living_scene;

/* ---- opcodes, by the file they are in ---- */

/* screen_specials.c */
ScreenOpcode BattleGfxScreenSpecial;
/* screen_script.c */
ScreenOpcode BattleGfxScreenSetSpeed, BattleGfxScreenMapPlace, BattleGfxScreenCountLast, BattleGfxScreenAddToVariable;
ScreenOpcode BattleGfxScreenCountUp;
/* screen_script_scroll.c */
ScreenOpcode BattleGfxScreenMoveLayer, BattleGfxScreenWave, BattleGfxScreenPinToTarget, BattleGfxScreenRipple;
ScreenOpcode BattleGfxScreenPinToTriangle, BattleGfxScreenShake, BattleGfxScreenSpiral, BattleGfxScreenCircleTarget;
ScreenOpcode BattleGfxScreenToEnemyHeight, BattleGfxScreenStartSwing, BattleGfxScreenScatter, BattleGfxScreenSplitLines;
/* screen_script_jumps.c */
ScreenOpcode BattleGfxScreenLoopStart, BattleGfxScreenLoopEnd, BattleGfxScreenFrameLoopStart;
ScreenOpcode BattleGfxScreenFrameLoopEnd, BattleGfxScreenCall, BattleGfxScreenReturn, BattleGfxScreenBackUntilVariable;
ScreenOpcode BattleGfxScreenBackWhileColors, BattleGfxScreenJump, BattleGfxScreenJumpIfSpecialEnemy;
ScreenOpcode BattleGfxScreenJumpByLowNibble, BattleGfxScreenJumpByHighNibble, BattleGfxScreenBackUntilGone;
ScreenOpcode BattleGfxScreenBackUntilWide, BattleGfxScreenBackWhileLoading, BattleGfxScreenBackUntilSignal;
/* screen_script_services.c */
ScreenOpcode BattleGfxScreenLayout, BattleGfxScreenClearWindow, BattleGfxScreenColorChange, BattleGfxScreenKeepWindow;
ScreenOpcode BattleGfxScreenColors, BattleGfxScreenFightersOtherPalettes;
ScreenOpcode BattleGfxScreenSwingStep, BattleGfxScreenColorsFromVariable, BattleGfxScreenSound;
ScreenOpcode BattleGfxScreenTriangleOnTargetsFar, BattleGfxScreenHoldFighters, BattleGfxScreenPinAtRandom;
ScreenOpcode BattleGfxScreenKeepSprites, BattleGfxScreenSwapSpritePalettes;
ScreenOpcode BattleGfxScreenSoundAtPoint, BattleGfxScreenHoldColorCycles, BattleGfxScreenBandHeight;
ScreenOpcode BattleGfxScreenBandWidth, BattleGfxScreenSwirl, BattleGfxScreenStretch, BattleGfxScreenDriftWave;
ScreenOpcode BattleGfxScreenCurtain, BattleGfxScreenColorsCount, BattleGfxScreenLoadGraphics;
ScreenOpcode BattleGfxScreenSwirlRunning, BattleGfxScreenSwayingBeam;
/* screen_script_circle.c */
ScreenOpcode BattleGfxScreenCircleMove, BattleGfxScreenCircleSet, BattleGfxScreenDrawCircle;
ScreenOpcode BattleGfxScreenCircleOnTarget, BattleGfxScreenDrawSquare;
ScreenOpcode BattleGfxScreenCircleStyle, BattleGfxScreenCircleGrow;
ScreenOpcode BattleGfxScreenCircleShrink, BattleGfxScreenRadiusFromVariable;
/* screen_script_layers.c */
ScreenOpcode BattleGfxScreenMosaicStep, BattleGfxScreenLayersAndMath, BattleGfxScreenWindowsBg12;
ScreenOpcode BattleGfxScreenWindowsBg34, BattleGfxScreenWindowsSprites, BattleGfxScreenWindowLogic;
ScreenOpcode BattleGfxScreenWindowLogicSprites, BattleGfxScreenMathControl, BattleGfxScreenMathLayers;
ScreenOpcode BattleGfxScreenFixedColor, BattleGfxScreenMainLayers, BattleGfxScreenSubWindowLayers, BattleGfxScreenMode;
ScreenOpcode BattleGfxScreenBackdropColor, BattleGfxScreenLayerMask, BattleGfxScreenCopyColor;
/* screen_script_beams.c */
ScreenOpcode BattleGfxScreenTurningLine, BattleGfxScreenBeamAlongSecondPair, BattleGfxScreenBeamBetweenPoints;
ScreenOpcode BattleGfxScreenConeToTarget;
/* screen_script_triangle.c */
ScreenOpcode BattleGfxScreenDrawTriangle, BattleGfxScreenTriangleSet, BattleGfxScreenTriangleMove;
ScreenOpcode BattleGfxScreenTriangleCorners, BattleGfxScreenSaveTriangles, BattleGfxScreenLoadTriangles;
ScreenOpcode BattleGfxScreenSolidSet, BattleGfxScreenTriangleMoveSolid, BattleGfxScreenTriangleMiddle;
ScreenOpcode BattleGfxScreenDrawScaledTriangle, BattleGfxScreenTriangleOnParty, BattleGfxScreenTriangleScale;
ScreenOpcode BattleGfxScreenDrawBeamTriangle, BattleGfxScreenSolidSpin, BattleGfxScreenSolidModel;
ScreenOpcode BattleGfxScreenSolidTurn, BattleGfxScreenSolidThirdModel, BattleGfxScreenTriangleGrow;
ScreenOpcode BattleGfxScreenTriangleRock, BattleGfxScreenTriangleOnTargets;

/* ---- called from more than one file ---- */

/* window_effects.c, window_shapes.c, window_line.c, window_triangles.c, window_table_copies.c */
void BattleGfxScreenSwingBeam(unsigned window);
void BattleGfxScreenCrossBar(bool across);
void BattleGfxScreenKeepPoints(unsigned triangle);
void BattleGfxScreenNarrowBand(s8 by);
void BattleGfxScreenMiddleBand(s8 by);
void BattleGfxFillWindows(unsigned way);            /* 0 closes both, 1 the first, 2 the second, 3 opens the first */
void BattleGfxRepeatWindow(unsigned window);
void BattleGfxDrawShape(unsigned window);           /* with beam_corners */
void BattleGfxDrawLineWindow(unsigned window);      /* beside slanting_line */
/* Cuts a window to all that lies between some corners, in whatever order they come, on the rows from the highest to the
   lowest of them; the other rows stay. A corner is a dot, and the dot on the right is inside, as the original's edges
   are. */
void window_hull(unsigned window, const FinePoint *corners, unsigned count);
void BattleGfxDrawTriangle(unsigned window, const FinePoint corners[3]);
void BattleGfxDrawFallingBeam(unsigned window, const FinePoint corners[3]);     /* from the picture's upper edge */
float BattleGfxSlope(float across, float down);     /* columns a row; 0 where there is no height */

/* battle_sprite_list.c: sprites of an effect, at places of the battle's, right behind the menus' and before everybody.
   They are put into the list that this frame has already, in place of those that were put there since it was made. */
void battle_sprites_in_front(const Sprite *sprites, unsigned count);

/* screen_line_waves.c: `shrink` is taken off wave_count's strength */
void BattleGfxSmearLines(void);
void BattleGfxWaveOverLines(u8 shrink);
void BattleGfxWaveOwnClock(u8 shrink);
void BattleGfxWaveByFrame(u8 shrink);
void BattleGfxBendWindows(void);
void BattleGfxScreenJitter(ScreenScript *script, Point place, u8 mask);
void BattleGfxScreenSwayDown(ScreenScript *script);

/* effect_arithmetic.c */
s8 BattleGfxEffectSineTimes(u8 angle, u8 size);
s8 BattleGfxEffectCosineTimes(u8 angle, u8 size);
SpacePoint BattleGfxTurnPoint(SpacePoint point, const u8 turns[3]);
float shape_sine(u8 angle);             /* 1 the highest */
float BattleGfxHalfSine(u8 angle, float distance);
float BattleGfxSqueezedSine(u8 angle, float distance, u8 squeeze);

/* screen_script_beams.c, screen_script_triangle.c */
void BattleGfxKeepFirstPairOnScreen(void);
void BattleGfxTriangleMiddle(unsigned triangle);

/* screen_script.c */
void BattleGfxStartScreenScript(unsigned script, ScreenScript *record);
void BattleGfxRunScreenScripts(void);
/* screen_effect_start.c. The numbers of effects are ACTION's and EFFECT_ (data/btlgfx_effects_tables.h). */
Flow BattleGfxStartScreenEffect(u8 number);         /* loads it; the action's script lets it run, by counting up
                                                       `running`: BattleGfxScreenEffectEntry */
Flow BattleGfxPlayScreenEffect(u8 number);          /* to its end */
Flow BattleGfxLoadScreenEffect(u8 number);
void BattleGfxStartEffectScripts(void);
bool BattleGfxEffectUsesLayers(void);
Flow BattleGfxRestoreLayers(void);
Flow BattleGfxScreenWork(void);                     /* what is done between frames: BattleGfxScreenWorkEntry */
void BattleGfxFadeSceneOut(void);
void BattleGfxFadeSceneBack(void);
/* effect_tiles.c, effect_tile_maps.c */
void BattleGfxLoadEffectTiles(unsigned number);     /* the four sets of its record (BattleGfxLoadEffectRecord,
                                                       BuildTileSet) */
void BattleGfxLoadFourSpriteSets(u8 set);
void BattleGfxLoadTwoSpriteSets(u8 set);
void BattleGfxLoadEffectColours(void);
void BattleGfxClearEffectMaps(void);
void BattleGfxShowEffectMap(void);                  /* screen_effect.map into its quarter of the effect's picture */
/* The picture's cells over layer 3's map, as far as a window reaches. Takes the layer's scroll without its waves. With
   `comes_round` they are laid from EFFECT_ROUND_ROWS on as well, where every quarter comes again after 512 dots. */
void BattleGfxSpreadEffectPicture(int across, int down, bool comes_round);
/* effect_waits.c. A frame alone is flow_wait(): BattleGfxWaitFrame, BattleGfxEffectWaitFrame, BattleGfxCloseWaitFrame
   and BattleGfxWaitLeavingFrame were that. Start does not hold the battle any more: the pause screen does
   (pause/pause.h). */
Flow BattleGfxWaitFrameWithMenus(void);
Flow BattleGfxWaitFrames(unsigned frames);          /* the same so many times; 0 is 256 */
void BattleGfxPlaySound(u8 sound, u8 place);
void BattleGfxPlayAskedSound(void);
/* battle_palettes.c, last_battle_scene.c, screen_tables.c */
void BattleGfxSwapSpritePalettes(void);
void BattleGfxWhiteScene(void);
void BattleGfxWhiteUpperSprites(void);
void BattleGfxMoveScenePalettes(void);
void BattleGfxLoadScenePalettes(void);
void BattleGfxNotePaletteStates(void);
void BattleGfxHoldPaletteAnimations(void);
void BattleGfxFindSceneStep(void);
void BattleGfxRunSceneColours(void);
Flow BattleGfxLoadScene(u8 picture);
void BattleGfxSceneWaves(void);
/* screen_shake_start.c */
void BattleGfxScreenOrder(const u8 order[5]);       /* the bytes of the scripts' command: BattleGfxScreenShakeEntry */
/* scroll_tables.c */
void BattleGfxShakeScreen(void);
void BattleGfxSetLayerDefaults(void);
/* The scrolls of all three layers for every line of the picture, into picture_lines_tall(NSHVC_LINE_SCROLL_X + layer)
   and SCROLL_Y: the place's from field_screen with field_slide (FieldLayerSlideX, FieldRowScroll), what drifts, shakes
   and waves (scroll_way), the effect's own layer 3 while layers_taken (EFFECT_PICTURE_ROWS), and effect_line_scroll in
   LAYOUT_LINES. BattleGfxShowScreen calls it, once a frame and behind FieldScreenShow. */
bool BattleGfxSceneWavesNow(void);      /* layer 2 is the living background of the last battle on its own waves */
void BattleGfxBuildScrollTables(void);
/* A byte that looks random and changes every frame: the one of random_numbers at `at` and battle_screen.frames. */
u8 BattleGfxScatteredByte(u8 at);
/* battle_screen_start.c, battle_screen_end.c */
void BattleGfxStartScreen(void);                    /* BattleGfxScreenStartEntry */
void BattleGfxScreenLive(void);                     /* the whole work from the next frame on */
void BattleGfxOpenWindows(void);                    /* BattleGfxScreenOpenEntry */
void BattleGfxCloseWindows(void);
bool BattleGfxWindowsStandStill(void);              /* BattleGfxScreenMovingEntry */
void BattleGfxMoveWindows(void);                    /* one step; the frame's work calls it twice */
Flow BattleGfxEndBattle(void);                      /* BattleGfxScreenEndEntry */
/* screen_frame.c, battle_frame_work.c */
void BattleGfxFrameSprites(void);                   /* everything that moves, glows or is counted: CF:E58A */
void BattleGfxFrameByKind(void);                    /* the frame's work, by battle_screen.stage */
void BattleGfxShowScreen(void);

#endif
