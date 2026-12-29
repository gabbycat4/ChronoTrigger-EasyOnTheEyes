/*
 * field_frame.h: what goes on in a place's frame beside its map and its objects: what the player and the scripts have
 * asked the main loop for, the fades, the dialogue window, the screen effects, the credits, the moving tiles, the trip
 * to a menu, and the lines of the picture.
 *
 * The frame's order is FieldRunPlace's (main_loop.c). A routine of it that can take more than a frame is a Flow. One
 * that lets a frame pass within itself ends its step with `return FieldFrameEnds();`, and with FieldStandStillFrame
 * where the map goes on scrolling meanwhile.
 *
 * Nothing here writes the picture but the routines named ...Show: the frame work calls those once a frame, from the state
 * the frame before has left (field_interrupts.c).
 */
#ifndef CT_FIELD_FRAME_H
#define CT_FIELD_FRAME_H

#include "data/field_moving_tables.h"
#include "field/field_map.h"
#include "input/pads.h"
#include "world/text.h"

/* ---- main_loop.c, field_interrupts.c ---- */

Flow FieldRunPlace(void);               /* game.arrival's place, until the party leaves it */
Flow FieldFrameEnds(void);              /* waits for the next frame: FieldWaitForBlank */
void FieldRunObjects(void);             /* a frame of the scripts, unless the place is being left, and of the objects */
Flow FieldStandStillFrame(void);        /* the map scrolls, the colours go on, and that was the frame */
void FieldTakeScreen(void);             /* the picture and the frame work are the field's (again): as a place is
                                           entered, and after a menu or a battle. It shows field_screen at once */

/* ---- what the main loop is asked for ($7E0117) and what it has done ($7E0118) ---- */

typedef struct FieldRequests {
    bool battle;                        /* bit 0: battle_request is filled; battle_done answers */
    bool chest;                         /* bit 1: field_doors.chest */
    bool door;                          /* bit 4: field_doors.asked */
    bool map_copy;                      /* bit 5: map_copy, of which layers_to_redraw are to be drawn anew */
    bool menu;                          /* bit 6: menu_asked; menu_done answers */
    bool leave;                         /* bit 7: exit_taken */
    bool battle_done, menu_done;        /* the script that asked takes it back */
    u8 menu_asked;                      /* $7E0175, the operand of command $C8: 0 the exchange of members; with bit 7,
                                           bit 6 says shop (2) or naming (3) and the low six bits which one; else odd
                                           the choice of a file, even saving */
    u8 layers_to_redraw;                /* $7E0143: SHOW_1 to SHOW_3 */
} FieldRequests;
extern FieldRequests field_requests;
extern bool menu_forbidden, pause_forbidden;    /* $7E0110, $7E0111: the first shuts out the exchange too; the second
                                                   was the original's own pause and has nothing to do here */
extern bool no_fade_in;                 /* $7E011E: the next place, or this one after a menu, stays dark: its script
                                           brings the brightness up */
extern u8 battle_song;                  /* $7E01FA */

/* Pressed in this frame as the pad is ($7E00F0); by the settings it is buttons.pressed. */
extern Buttons pad_pressed;
/* The buttons pressed since a script last asked for them ($7E0150, $7E0151): by the settings and as the pad is. */
extern Buttons script_action_pressed, script_pad_pressed;

/* ---- place_requests.c ---- */

Flow FieldDoRequests(void);             /* fades, and whatever is asked for. When the party has left, field_leaves
                                           (field_events.h) says so */
void FieldForgetDoors(void);
void FieldReopenDoors(void);            /* those that were open: after a menu */

/* ---- menu_trip.c ---- */

Flow FieldCheckMenuButtons(void);       /* the menu, the exchange of members; and a choice's hand */
Flow FieldOpenExchange(void);           /* for a script too */
void FieldLeaveForMenu(void);
void FieldComeBackFromMenu(void);
void FieldTakeNewParty(void);

/* ---- battle_handover.c, battle_return.c ---- */

bool FieldPrepareBattle(void);          /* battle_request; false: nobody is near enough to fight, and it is skipped */
Flow FieldReturnFromBattle(void);       /* field_leaves says so when the place was left */
void FieldGatherParty(void);            /* and then a FieldStandStillFrame */
extern u8 battle_objects[BATTLE_ENEMIES];       /* whose the places of battle_request.enemies are, or NO_OBJECT */

/* ---- screen_fades.c ---- */

typedef struct ScreenFade {
    bool goes_on;                       /* $7E0118 bits 1 and 3 */
    u8 goal;                            /* $7E011A, $7E0123: the brightness, or the tint's strength */
    u8 frames, left;                    /* from step to step */
} ScreenFade;
extern ScreenFade brightness_fade, tint_fade;
void FieldFadeBrightness(void);         /* a frame of each, while it goes on */
void FieldFadeColour(void);

/* ---- the dialogue window ---- */

/* The original let three frames pass at two points while the letters' tiles were sent. Nothing waits for that here, so
   the steps between are gone. */
typedef enum DialogueStep {
    DIALOGUE_NONE,
    DIALOGUE_OPENS,                     /* 1: the letters are cleared */
    DIALOGUE_UNROLLS,                   /* 5 */
    DIALOGUE_WRITES,                    /* 6 */
    DIALOGUE_WAITS,                     /* 7 */
    DIALOGUE_NEXT_PAGE,                 /* 8: cleared again, and then written on */
    DIALOGUE_ROLLS_UP                   /* 13 */
} DialogueStep;
typedef enum DialoguePlace { DIALOGUE_BY_GAME, DIALOGUE_TOP, DIALOGUE_BOTTOM } DialoguePlace;
typedef enum ChoiceState { CHOICE_NONE, CHOICE_WANTED, CHOICE_OPEN, CHOICE_MADE } ChoiceState;
enum { DIALOGUE_OPEN_LINES = 0x28, DIALOGUE_LINES = 4, NO_DIALOGUE_LIST = 0xFF, FOR_THE_BUTTON = 0xFFFF };
typedef enum ChestText { CHEST_TEXT_ITEM, CHEST_TEXT_MONEY, CHEST_TEXT_EMPTY } ChestText;

typedef struct Dialogue {
    u8 step;                            /* DialogueStep: $7E0129 */
    u8 list;                            /* of dialogue_texts, set by command $B8; NO_DIALOGUE_LIST: $7E0130 */
    u8 text;                            /* the number in it: $7E012E */
    bool own_text;                      /* $7E0154 bit 5: a chest's, of chest_texts; the window goes when the chest
                                           does */
    u8 place_wanted;                    /* DialoguePlace: $7E0135 */
    u8 place;                           /* where it is now, DIALOGUE_TOP or DIALOGUE_BOTTOM; 0 as long as there is none:
                                           $7E0128 */
    u8 open_lines;                      /* half of its lines that are unrolled, to DIALOGUE_OPEN_LINES: $7E0126 */
    u8 line;                            /* the line that is written, 0 to 3: $7E0134 */
    u8 speaker;                         /* the object: $7E012A */
    u16 wait;                           /* frames, or FOR_THE_BUTTON: $7E0136 */
    u8 choice;                          /* ChoiceState: $7E0149 */
    u8 first_line, last_line;           /* the answers' */
    u8 hand_line;                       /* the one the hand is at; NO_HAND: $7E014A */
    u8 answer;                          /* $7E014D */
    TextWriter writer;                  /* its inserts are filled by scripts (MEMORY_TEXT_NUMBERS) and stay as they are;
                                           its item is the low byte of event_variables[0], unless a chest has set it */
} Dialogue;
enum { NO_HAND = 0x80 };
extern Dialogue dialogue;
static inline bool dialogue_is_open(void) { return dialogue.place != 0; }

/* dialogue_window.c */
void FieldRunTextWindow(void);
void FieldMoveChoice(void);             /* the hand of a choice; or the button that lets a text go on */
void FieldDialogueStart(u8 text, bool own_text, DialoguePlace place);   /* for current_object */
void FieldDialogueClose(void);          /* at once: a battle begins */
void FieldDialogueAgain(void);          /* it is still wanted, from its beginning: after a menu */
/* window_tile_map.c */
void FieldMakeWindowFrame(void);        /* into the rows FIELD_DIALOGUE_ROWS on of layers 1 and 3 */
void FieldMakeLetterMap(void);
/* choice_pointer.c */
void FieldChoiceShow(void);             /* the hand into layer 3's map, when it has moved */
/* dialogue_shades.c: what is mixed into each of the window's lines, from its middle outward, as far as it is open */
typedef struct DialogueShade { u8 strength; bool subtract; } DialogueShade;
DialogueShade FieldDialogueShade(int line);     /* 0 to 2 * dialogue.open_lines - 1 */

/* ---- screen_lines.c ---- */

void FieldLinesShow(bool battle);       /* after FieldScreenShow: the dialogue window's lines, the waves. `battle`: no
                                           window */
void FieldWavesStep(void);              /* the waves a frame on: with the frame's last work */

/* ---- screen_shapes.c: the effects that a script starts and that go on by themselves ---- */

typedef enum ScreenEffectNumber {
    EFFECT_NONE = 0,
    EFFECT_LIGHT_GROWS = 1,             /* a round hole in layers 1 and 2 */
    EFFECT_LIGHT_SHRINKS = 2,
    EFFECT_GATE = 3,                    /* the wipe of system/window_shapes.h, over all of the picture */
    EFFECT_TINT_GROWS = 4,              /* a spot in which the colours are mixed with the tint, flat below */
    EFFECT_TINT_SHRINKS = 5,
    EFFECT_POLYGON = 6,                 /* the same in a shape of four corners that move */
    EFFECT_LAYER_3_IN_CIRCLE = 7, EFFECT_LAYER_3_CUT = 9,       /* 8 and 10 were their second frame: here one is enough */
    EFFECT_TO_SCENE = 11,
    EFFECT_CIRCLE_SHOWS_LAYER = 12,     /* everything stops while it lasts */
    EFFECT_RESTS = 13,                  /* 12 has ended: the script that waits for it sees it by this */
    EFFECT_TINT_ENDS = 14
} ScreenEffectNumber;
typedef struct ScreenCorner {
    s32 x, y;                           /* 256ths of a dot */
    s32 step_x, step_y;                 /* a frame */
} ScreenCorner;
typedef struct FieldEffect {
    u8 number;                          /* ScreenEffectNumber: $7E0151 */
    u8 circle_x, circle_y, last_radius; /* on the original's screen */
    u8 radius;                          /* $7E01.. window_shape_step: now */
    u8 gate_way, gate_form;             /* the wipe, 1 or 2 and 0 to 3 (event_special_scenes.c); way 0: it is over */
    u16 frames_left;                    /* the polygon's */
    ScreenCorner corners[4];
} FieldEffect;
extern FieldEffect field_effect;
Flow FieldStepEffect(void);             /* a step of it. It lasts longer than a frame only with number 12 */
void FieldEffectShow(void);             /* after FieldLinesShow: its windows and the layers it cuts */
/* screen_lines.c: a field's value on all lines of the dialogue window, while it is open. Beside it, and on all other lines,
   the field stays as it is. */
void FieldDialogueLinesAre(nshvc_line_field field, s32 value);

/* ---- credits_lines.c: large letters on layer 3 ---- */

typedef struct Credits {
    u8 text;                            /* of credits_texts, and how far it is written */
    u16 text_at;
    u8 column, row;                     /* the cell where the next line begins */
    bool wipe_upper, wipe_lower;        /* asked for: the layer's rows 0 to 31, and those below; $7E0154 bits 2, 3 */
    bool write_line;                    /* bit 4: a line a frame, to the text's end */
} Credits;
extern Credits credits;
void FieldRunLetterLines(void);         /* and a chest's text that is no longer in sight */

/* ---- tile_animation.c ---- */

typedef struct MovingTileState {
    u16 clock;                          /* 512 to a step of the tile's eight */
    u16 speeds[MOVING_TILE_STEPS];      /* what the clock goes on by in each step; scripts change them */
} MovingTileState;
extern MovingTileState moving_tiles[MOVING_TILES];
void FieldLoadTileAnimations(void);

/* ---- talk_and_chests.c ---- */

void FieldCheckTalkButton(void);
/* What the button would find, for the touch controls too: neither changes anything. */
u8 FieldTalkPartner(void);              /* the object the leader faces and is close to, or NO_OBJECT */
const PlaceChest *FieldChestAhead(void);        /* the chest before the leader, open or not, or NULL */

/* ---- field_sound.c ---- */

void FieldStartMusic(void);             /* the place's */
void FieldPlayDoorSound(void);
void FieldPlayChestSound(void);

/* ---- tunnel_scene.c ---- */

typedef enum TunnelKind { TUNNEL_LONG, TUNNEL_MIDDLE, TUNNEL_SHORT, TUNNEL_FLICKERING } TunnelKind;
Flow FieldTunnel(TunnelKind kind);      /* with a frame work of its own; game.arrival is entered after it */
void TunnelPictureMake(void);            /* tunnel_picture.c: its picture is set up, */
void TunnelPictureShow(unsigned frame);  /* and is that of a frame of the flight */

#endif
