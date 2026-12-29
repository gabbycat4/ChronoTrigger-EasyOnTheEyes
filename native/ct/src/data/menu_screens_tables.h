/*
 * menu_screens_tables.h: what the menus' screens are laid out by. A list of window commands draws the windows and the
 * texts of a screen and sets up its lines, the places of its hand, the mixing of its layers and its shading.
 * MenuCommandsRun (menu/window_commands.c) runs one.
 */
#ifndef CT_MENU_SCREENS_TABLES_H
#define CT_MENU_SCREENS_TABLES_H

#include "data/data.h"
#include "video/picture.h"

/* The lists, in the order of tools/convert/menu_screens.py. */
typedef enum MenuList {
    LIST_MAIN_CHOICES, LIST_MAIN_CHOSEN,
    LIST_EQUIP_PANEL, LIST_EQUIP_SCREEN, LIST_EQUIP_BACK,
    LIST_MEMBER_WINDOW, LIST_EMPTY_WINDOW,              /* a member's name and points, or blanks, from menu_base on */
    LIST_EQUIP_VALUES, LIST_EQUIP_ONE_MEMBER, LIST_EQUIP_MEMBERS, LIST_EQUIP_PLACES,
    LIST_EQUIP_LIST_GLIDES, LIST_EQUIP_PLACES_AGAIN, LIST_EQUIP_COMPARED, LIST_EQUIP_LIST,
    LIST_ORDER, LIST_ACTIVE_ALONE, LIST_ORDER_CHOOSE,
    LIST_TECH_SCREEN, LIST_TECH_CHOOSE, LIST_TECH_MEMBER_PANEL, LIST_TECH_MARKED, LIST_TECH_EMPTY_PANEL,
    LIST_TECH_CLOSED, LIST_TECH_CHOOSE_LAYERS, LIST_TECH_TARGET,
    LIST_ITEM_PANEL, LIST_ITEM_SCREEN, LIST_ITEM_FACTS, LIST_ITEM_MEMBERS,
    LIST_SLOTS, LIST_SAVE_CHOOSE, LIST_SLOT_NUMBERS, LIST_SLOT_MEMBER, LIST_SAVE_QUESTION, LIST_QUESTION_DONE,
    LIST_FILES, LIST_FILES_FINISHED, LIST_FILE_DELETE,
    LIST_SETTINGS_TEXTS, LIST_SETTINGS_WINDOWS, LIST_SETTINGS_CHOOSE,
    LIST_SHOP, LIST_SHOP_COMMANDS, LIST_SHOP_BUY, LIST_SHOP_SELL, LIST_SHOP_MEMBERS, LIST_SHOP_COUNT,
    LIST_SHOP_EQUIPMENT, LIST_SHOP_COMPARED,
    LIST_SHOP_FACTS,                                    /* five: one for each class of item */
    LIST_NAME = LIST_SHOP_FACTS + 5, LIST_NAME_ENTERED, LIST_MODE,
    MENU_LISTS
} MenuList;

typedef enum MenuCommandKind {
    COMMAND_FILL,                       /* `number` cells from menu_base on with `tile` and `look` */
    COMMAND_COPY,                       /* a rectangle from one place to another */
    COMMAND_WINDOW, COMMAND_FRAME, COMMAND_INSIDE,
    COMMAND_SWAP,                       /* two rectangles change places */
    COMMAND_TEXT,                       /* menu_texts[number]; `how` as MenuTextWrite has it */
    COMMAND_PLACE,                      /* `number` is menu_base for the commands behind it */
    COMMAND_LINES,                      /* menu_lines[column] has the kind `row` (MenuLineKind) by
                                           menu_run_lists[number] */
    COMMAND_KEPT, COMMAND_KEPT_BEFORE, COMMAND_KEPT_EDGES,  /* such a list for the slide tables and the windows'
                                                               edges */
    COMMAND_HANDS,                      /* `width` places of the hand, from menu_hand_places[number] on */
    COMMAND_MIX,                        /* menu_mixes[number] */
    COMMAND_SHADING                     /* menu_shadings[number] */
} MenuCommandKind;

typedef struct MenuCommand {
    u8 kind;                            /* MenuCommandKind */
    u8 look;                            /* of the tiles: LOOK_ in menu/menu_core.h */
    u8 design;                          /* of a window: 0x80 and its number, or the one that the player has chosen */
    u8 how;
    u8 column, row, width, height;      /* cells from menu_base on; a row has 32, and rows go on into the next
                                           layer's */
    u8 from_column, from_row;           /* of COMMAND_COPY and COMMAND_SWAP */
    u16 tile;
    u16 number;
} MenuCommand;
extern const MenuCommand *menu_commands;
extern const u16 *menu_list_starts;     /* by MenuList, and where the last one ends */

/* What the lines of a MenuLines are the values of. */
typedef enum MenuLineKind {
    LINES_OFF,
    LINES_SCROLL_X_1, LINES_SCROLL_Y_1, LINES_SCROLL_X_2, LINES_SCROLL_Y_2, LINES_SCROLL_X_3, LINES_SCROLL_Y_3,
    LINES_SCROLLS_1,                    /* layer 1's two: across, down */
    LINES_MODE,
    LINES_LAYERS,                       /* SHOW_ bits of the main screen */
    LINES_EDGES,                        /* first and last column of the first window, then of the second */
    LINES_SECOND_RIGHT,                 /* the second window's last column */
    LINES_MATHS,                        /* the layers that take part, SHOW_ bits; MATHS_HALF, MATHS_DARKER */
    LINES_MATHS_LIGHT                   /* the same, and the light: 0 to 31 */
} MenuLineKind;
enum { MATHS_HALF = 0x40, MATHS_DARKER = 0x80 };
typedef struct LineRun {
    u8 lines;                           /* so many lines alike */
    bool each;                          /* or each with a value of its own, the next of menu_line_values */
    s16 value[4];
} LineRun;
enum { LINE_RUNS = 24 };
typedef struct RunList { u8 count; LineRun run[LINE_RUNS]; } RunList;
extern const RunList *menu_run_lists;

/* A place of the hand, and where each direction leads from there: with HAND_EDGE to the same or another place, and the
   list has to go on. */
enum { HAND_EDGE = 0x80 };
typedef struct HandPlace { u8 x, y, up, down, left, right; } HandPlace;
extern const HandPlace *menu_hand_places;

/* Which layers are seen, what the windows do to them, and the colour mathematics. */
typedef struct MenuMix {
    u8 window_use[6];                   /* as picture.window_use */
    u8 window[2][2];                    /* first and last column */
    u8 main, sub, window_main, window_sub;
    u8 math_off;                        /* ColourRegion */
    bool math_with_sub;
    u8 maths;                           /* as a value of LINES_MATHS */
    u8 light;                           /* the fixed colour, a grey of 0 to 31 */
} MenuMix;
extern const MenuMix *menu_mixes;

/* What stands on the screen from its top down: windows, which are shaded each from top to bottom, and the gaps
   between. */
enum { SHADED_PARTS = 12 };
typedef struct ShadedPart { bool window; u8 lines; } ShadedPart;
typedef struct MenuShading { u8 count; ShadedPart part[SHADED_PARTS]; } MenuShading;
extern const MenuShading *menu_shadings;

/* ---- the menus' own texts ---- */

/* A text is letters, which are tiles, and codes: numbers and names come out of the game (enum MenuValue in
   menu/menu_core.h, in the same order as the converter's), looks out of text_looks. */
typedef enum MenuTextCodes {
    TEXT_END,
    TEXT_NEW_LINE,
    TEXT_GO_TO,                         /* column, row */
    TEXT_NUMBER,                        /* value, how */
    TEXT_INSERT,                        /* work_text */
    TEXT_NAME,                          /* value */
    TEXT_PALETTE,                       /* number of a look */
    TEXT_SIGN,                          /* text_sign */
    TEXT_BLANKS,                        /* how many */
    TEXT_MODE,                          /* TEXT_ONE_ROW or 0 */
    TEXT_LOOK,                          /* a look */
    TEXT_NUMBER_BELOW = 12,             /* number of a limit, value */
    TEXT_FIRST_LETTER = 16
} MenuTextCodes;
enum { MENU_TEXTS = 64 };
extern BlockSet menu_texts;

#endif
