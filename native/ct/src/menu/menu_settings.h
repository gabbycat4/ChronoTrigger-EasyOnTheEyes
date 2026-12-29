/*
 * menu_settings.h: the settings screen. The settings are game.settings, one value each; nothing is packed or unpacked.
 * Those of the port itself (screens, sound) are the pause screen's.
 */
#ifndef CT_MENU_SETTINGS_H
#define CT_MENU_SETTINGS_H

#include "menu/menu_core.h"

/* What each button does: game.settings.buttons[action] is the button, by its bit in BUTTON_BITS. */
typedef enum PadAction {
    BUTTON_FOR_CONFIRM, BUTTON_FOR_CANCEL, BUTTON_FOR_MENU, BUTTON_FOR_DASH, BUTTON_FOR_MAP, BUTTON_FOR_WARP,
    BUTTON_FOR_PAGE_UP, BUTTON_FOR_PAGE_DOWN, PAD_ACTIONS
} PadAction;
/* The bits of a button in the settings, as they are saved. */
enum { LAYOUT_A = 0x80, LAYOUT_X = 0x40, LAYOUT_L = 0x20, LAYOUT_R = 0x10, LAYOUT_B = 0x08, LAYOUT_Y = 0x04,
       LAYOUT_SELECT = 0x02, LAYOUT_START = 0x01 };

/* The places of the hand. The first ten are the lines of the screen, five at the left and five at the right. */
typedef enum SettingsPlace {
    PLACE_SOUND, PLACE_BATTLE_MODE, PLACE_MENU_CURSOR, PLACE_COMMAND_CURSOR, PLACE_LIST_CURSORS,
    PLACE_SPEEDS, PLACE_WINDOW_COLOUR, PLACE_GAUGE, PLACE_OWN_BUTTONS, PLACE_HELP_WINDOW,
    PLACE_BATTLE_SPEED, PLACE_MESSAGE_SPEED,            /* while a speed is chosen */
    PLACE_FIRST_GAUGE, PLACE_LAST_GAUGE = PLACE_FIRST_GAUGE + 2,        /* step 3 */
    PLACE_FIRST_BUTTON, PLACE_LAST_BUTTON = PLACE_FIRST_BUTTON + 5,     /* step 2: BUTTON_FOR_CONFIRM to _WARP */
    SETTINGS_PLACES
} SettingsPlace;
enum { SETTINGS_STEP_LINES = 1, SETTINGS_STEP_BUTTONS, SETTINGS_STEP_GAUGE };
/* The hand has the places from the one to the other; all others lead nowhere. */
void MenuSettingsHand(SettingsPlace first, SettingsPlace last);

extern u8 settings_line;                /* the hand's line of the screen, kept as it is left ($7E0417) */
extern bool gauge_chosen, speed_chosen, colour_chosen;  /* the hand is on the choices of that line */
extern u8 new_layout[PAD_ACTIONS];      /* while the buttons are being set */

Flow MenuSettingsStart(void);
Flow MenuSettingsStep(void);
Flow MenuSettingsButtonsStep(void);
Flow MenuSettingsGaugeStep(void);

void MenuSettingsDraw(void);            /* the first screen's panel */
void MenuSettingsClose(void);

void MenuSettingsLine(void);            /* what the line under the hand does with the buttons (settings_choices.c) */
void MenuSettingsMark(void);
void MenuSettingsMarkNumbers(void);
void MenuSettingsMarkGauge(void);
void MenuSettingsExplain(void);
/* The tiles of the player's window design (TILES_DESIGNS) into those that all windows are drawn with (TILES_WINDOW),
   and its colours into palette 0. */
void MenuSettingsLoadWindow(void);

void MenuButtonsStep(void);
void MenuButtonsShow(void);             /* puts the layout in force and shows it */
void MenuButtonsWrite(void);

#endif
