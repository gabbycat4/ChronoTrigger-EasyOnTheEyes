/*
 * menu_party.h: the first screen, the order of the party, the exchange of members, the little figures, and names.
 */
#ifndef CT_MENU_PARTY_H
#define CT_MENU_PARTY_H

#include "menu/menu_core.h"

/* ---- the first screen (main_screen.c) ---- */

typedef enum MainChoice {
    CHOICE_EQUIPMENT, CHOICE_ITEMS, CHOICE_TECHNIQUES, CHOICE_SETTINGS, CHOICE_ORDER, CHOICE_SAVING, MAIN_CHOICES
} MainChoice;                           /* the screen of each is one more */
extern u8 main_choice;
Flow MenuMainBegin(void);
Flow MenuMainChoose(void);
void MenuBackToMain(void);              /* a step calls it as its last */
void MenuDrawBackground(void);

/* ---- the order of the party (order_screen.c, order_moves.c, order_drawing.c) ---- */

/* The places of the screen: the three active ones, then those who wait, without gaps. With active_members_only
   (menu_core.h) there are no others. */
enum { ORDER_EMPTY = 0x80, ORDER_FIXED = 0x40 };        /* nobody; or somebody whom the story does not let go */
extern u8 order_places[MARCHERS];       /* place in game.march, and ORDER_FIXED; or ORDER_EMPTY */
extern u8 movable_active, movable_reserve;
extern u8 order_place;                  /* order_places of the one under the hand */
extern u8 order_first;                  /* the place in game.march that was taken, or NO_PLACE */
extern u8 order_second;
enum { NO_PLACE = 0xFF };
extern u8 order_list_scroll;            /* first of those who wait that is seen */
extern u8 order_cursor;                 /* the hand's place, kept while panels change ($7E007F) */

Flow MenuOrderStart(void);
Flow MenuOrderTakeStep(void);
Flow MenuOrderPutStep(void);
void MenuOrderFindPlace(u8 place);      /* the first from there on who can be moved: the hand goes there, and the next
                                           step */
void MenuOrderTake(void);
void MenuOrderExchange(void);
Flow MenuOrderMove(void);               /* those who wait may glide by a row */
void MenuOrderSettle(void);             /* its end: the hand is at a member who can be moved */
Flow MenuOrderMoveHand(void);           /* the same, with the sound of the hand when it has moved */
void MenuOrderDraw(void);               /* the first screen's panel */
void MenuOrderClose(void);
void MenuOrderOpen(void);
void MenuOrderList(void);
void MenuOrderDrawPanel(u8 panel);      /* of the one in member_row: 0 to 2 the active, 3 to 6 who wait, 7 and 8 who
                                           comes in above and below them, 9 to 11 the active alone */
void MenuOrderPlaceFigures(void);

/* ---- the exchange of members, outside the menus (exchange_screen.c, pictures_made.c) ---- */

Flow MenuExchangeOpen(void);
Flow MenuExchangeStep(void);
Flow MenuExchangeSongTask(void);
Flow MenuExchangePatternTask(void);
void MenuExchangeBackground(void);
void MenuExchangeWaves(void);
/* The last word on the picture's lines, at the end of MenuCommit: the pattern behind the exchange, up to the window's
   edges, and the shading of the notice over the letters of a name. On any other screen it does nothing. */
void MenuPartyLines(void);

/* ---- figures (figure_slots.c) ----
 *
 * Nine of them: one for each character by the character's number, then the sign beside the order or the shop's keeper,
 * and the one who uses a technique. Each has tiles and colours of its own, so all of them move in the same frame, and
 * each may be drawn bright or dark by itself. */
typedef enum FigureList { FIGURES_CHARACTERS, FIGURES_PERSONS } FigureList;
enum { FIGURE_SHOP = 7, FIGURE_ALONE = 8 };     /* slots behind the characters' */
typedef struct MenuFigure {
    bool there;
    u8 list, number;                    /* FigureList: character_looks or person_looks (data/field_figures_tables.h) */
    s16 x, y;                           /* where it stands on the screen: its poses count from there */
    u8 movement;                        /* what it does: a movement of figure_animations */
    bool once;                          /* it is done once, then it goes on from step_after */
    u8 step_after;
    u8 facing;                          /* 1: towards the player */
    bool still;                         /* it does not move */
    bool hidden;
    u8 palette;                         /* of the sprites: FIGURE_PALETTE + its slot, unless a screen gives another */
    /* its own */
    u8 movement_shown, step, frames_left;
    u8 pose_shown;
} MenuFigure;
extern MenuFigure menu_figures[MENU_FIGURES];
void MenuFiguresStart(void);
void MenuFigureLoad(unsigned slot);     /* `list` and `number` are another's: its tiles and colours */
void MenuCharactersHide(void);
void MenuFiguresClear(void);
void MenuFigureColours(void);           /* the seven characters', with their weapons' */
void MenuFigureLight(unsigned slot, bool dark);         /* ShopFigureColours: one's colours, as they are or half as
                                                           bright */
void MenuFiguresTaskStart(void);
Flow MenuFiguresTask(void);

/* ---- names and the battle mode of a new game (name_entry.c, mode_choice.c) ---- */

Flow MenuNameStart(void);
Flow MenuNameStep(void);
Flow MenuNameShow(void);
Flow MenuNameNoticeStep(void);
Flow MenuModeStep(void);
void MenuModeDraw(void);
/* The letters on the screen: the one under the hand, and how many the name has. They are more than hand_places holds, so
   the hand's only place there goes from letter to letter: whoever sets the three below before the step moves the hand
   (MenuReadButtons does, for a finger) has it there. */
extern u8 name_letter_column, name_letter_row;
extern u8 name_length;
enum { NAME_LETTER_DOTS = 16 };         /* from one to the next, across and down */
static inline u8 name_letter_columns(void) { return NAME_COLUMNS; }
static inline int name_letter_x(int column) { return 0x24 + column * NAME_LETTER_DOTS; }     /* the hand's */
static inline int name_letter_y(int row) { return 0x53 + row * NAME_LETTER_DOTS; }
/* Whether a name can be typed here: input/typing.h. */
static inline bool name_being_entered(void) { return menu_screen == SCREEN_NAMING && menu_step == 1; }
/* The notice that says how to enter a name lies over the letters. */
static inline bool name_notice_open(void) { return menu_screen == SCREEN_NAMING && menu_step == 4; }

#endif
