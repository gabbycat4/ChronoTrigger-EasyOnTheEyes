/* menu.h: what the rest of the game calls and sees of the menus. */
#ifndef CT_MENU_H
#define CT_MENU_H

#include "input/pads.h"
#include "input/touch_game.h"
#include "system/flow.h"
#include "system/game.h"

typedef enum MenuCode {
    MENU_START, MENU_MAIN, MENU_SHOP, MENU_NAMING, MENU_NEW_GAME_PLUS, MENU_EXCHANGE, MENU_SAVE
} MenuCode;

typedef enum MenuAnswer {
    MENU_CLOSED,                        /* back to where it was opened */
    MENU_GAME_BEGINS                    /* a game was loaded or begun: game.arrival is where */
} MenuAnswer;

/* A menu, until it is closed; `argument` is the shop, or the character to be named. The caller sets the screen up
   again. */
Flow MenuOpen(MenuCode code, u8 argument, MenuAnswer *answer);

/* The small jobs on the party and the bag for the field (MenuFieldJob's thirteen, by their own names): */
bool MenuIsInParty(u8 character);
bool MenuIsWithUs(u8 character);        /* active or waiting */
void MenuPutInParty(u8 character);
void MenuTakeFromParty(u8 character);
void MenuPutWithWaiting(u8 character);
void MenuJoin(u8 character);
void MenuGoAway(u8 character);
void MenuFillHitPoints(void);
void MenuFillMagicPoints(void);
void MenuSetSavedMark(void);
void MenuLookForSavedGames(void);
void MenuEquipForField(u8 item, u8 character);  /* item 0: everything off him */
u8 MenuCountItem(u8 item);

/* The pads as the field, the world map, the battle and the menus have them: once a frame, by whoever wants them. It
   fills `buttons` (input/pads.h): the works below that the player's buttons do, and the directions as they are. */
typedef enum PadWork {
    WORK_CONFIRM = BUTTON_A, WORK_MENU = BUTTON_X, WORK_CANCEL = BUTTON_B, WORK_DASH = BUTTON_START,
    WORK_EXCHANGE = BUTTON_Y, WORK_MAP = BUTTON_SELECT, WORK_PAGE_UP = BUTTON_R, WORK_PAGE_DOWN = BUTTON_L
} PadWork;
void MenuReadPad(void);

/* ---- for the shell ---- */

void MenuFrameWork(void);
TouchGame MenuTouchGame(void);
void saved_games_read_again(void);      /* after a quick save: they are not of its state */
/* A saved game as the pause screen shows it (pause/pause_saved.c). */
bool MenuSavedGameThere(unsigned place);
const Game *MenuSavedGame(unsigned place);

#endif
