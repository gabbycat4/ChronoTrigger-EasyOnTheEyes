/*
 * menu_core.h: what all screens of the menus are made with: the pages they draw on, the windows and texts, what changes
 * from line to line, the hand and its places, the tasks that take turns, the working copy of a character, and the help.
 *
 * How a screen comes about. A screen draws into its pages, menu_cells, by a list of window commands (MenuCommandsRun)
 * and by the texts' and numbers' own routines, and says with MenuShow which part of a page is to be seen. The parts are
 * shown when every task has had its turn in the frame, so that nothing half drawn is seen. Everything else is changed
 * where it is and is seen from the same frame on: tiles in the three sets below, colours, sprites and the scrolls of
 * whole layers in `picture` itself (video/picture.h), the hand's places, the lines and the mixing of the layers in the
 * variables below.
 *
 * Nothing here is short of room, and nobody waits for a copy: every kind of picture has tiles of its own (TILES_,
 * FRONT_, SPRITE_TILES_ below), every figure its own tiles, sprites and colours, and there is room for more of each. A
 * list or a screen is drawn whole in the frame that opens it. A routine is a Flow only where something is seen to move,
 * where the player is waited for, or where the help is written letter by letter, which is the menus' own pace.
 */
#ifndef CT_MENU_CORE_H
#define CT_MENU_CORE_H

#include "data/items_tables.h"
#include "data/menu_lists_tables.h"
#include "data/menu_pictures_tables.h"
#include "data/menu_screens_tables.h"
#include "data/text_tables.h"
#include "menu/menu.h"
#include "system/flow.h"
#include "system/game.h"
#include "video/picture.h"
#include "world/text.h"

/* ---- the pages (tile_blocks.c) ----
 *
 * Three pages of 32 by 64 cells, one behind the other: layer 1 has the letters, layer 2 the windows, layer 3 lies in
 * front of both. A place is the number of a cell from the first page's first on. A rectangle may begin on one page and
 * end on the next. */
typedef u16 MenuPlace;
enum { MENU_ROW = 32, PAGE_ROWS = 64, PAGE_CELLS = MENU_ROW * PAGE_ROWS, MENU_PAGES = 3 };
extern Cell menu_cells[MENU_PAGES * PAGE_CELLS];
static inline MenuPlace menu_at(int layer, int column, int row)
{
    return (MenuPlace)(layer * PAGE_CELLS + row * MENU_ROW + column);
}
/* What the columns and rows of window commands and of a text's own codes are counted from. Only COMMAND_PLACE and the
   screens themselves change it. */
extern MenuPlace menu_base;

/* How a cell looks: all of it but its tile, whose lowest eight bits a text writes beside it. */
enum {
    LOOK_PAGE = 0x03,                   /* the tile's upper bits */
    LOOK_PALETTE = 0x1C, LOOK_FIRST_PALETTE = 0x04,     /* palette n is n * LOOK_FIRST_PALETTE */
    LOOK_IN_FRONT = 0x20, LOOK_HFLIP = 0x40, LOOK_VFLIP = 0x80
};
static inline Cell menu_cell(u16 tile, u8 look)
{
    return (Cell){ .tile = tile, .palette = (u8)((look & LOOK_PALETTE) >> 2), .priority = (look & LOOK_IN_FRONT) != 0,
                   .hflip = (look & LOOK_HFLIP) != 0, .vflip = (look & LOOK_VFLIP) != 0 };
}
/* The same with the tile's upper bits out of the look, as texts and windows have them. */
static inline Cell menu_letter_cell(u8 letter, u8 look)
{
    return menu_cell((u16)(letter | (look & LOOK_PAGE) << 8), look);
}

typedef struct MenuBox { u8 x, y, width, height; } MenuBox;    /* columns and rows */

void MenuFill(MenuPlace at, u16 cells, Cell cell);
void MenuFillBox(MenuPlace at, u8 width, u8 height, Cell cell);
void MenuCopy(MenuPlace to, MenuPlace from, u8 width, u8 height);
void MenuSwap(MenuPlace one, MenuPlace other, u8 width, u8 height);
/* Palette, priority and flips of a rectangle, whose tiles stay (MenuTextRowsColour); and of a line of text, two rows
   high, with the tiles' page as well (MenuTextLineAttributes). */
void MenuTextRowsColour(MenuPlace at, u8 width, u8 rows, u8 look);
void MenuTextLineAttributes(MenuPlace at, u8 width, u8 look);
/* A character's face, or the Epoch's (CharacterNumber), 6 by 6 cells, and its colours in palette 0 to 7. */
void MenuFaceShow(MenuPlace at, u8 character, u8 palette);

/* ---- windows and lists of commands (window_commands.c) ---- */

/* A window's design: DESIGN_SET and its number; without DESIGN_SET the player's. The menus draw their own with
   DESIGN_OF_MENUS, whose tiles are the player's design too, but change under the window when another one is chosen. */
enum { DESIGN_OF_MENUS = 0x8B, DESIGN_SET = 0x80 };
void MenuCommandsRun(MenuList list);
void MenuWindow(MenuPlace at, u8 width, u8 height, u8 design, u8 look);         /* frame and inside */
void MenuFrame(MenuPlace at, u8 width, u8 height, u8 design, u8 look);
void MenuInside(MenuPlace at, u8 width, u8 height, u8 design, u8 look);         /* as large as the whole window is */
void MenuWindowColours(u8 design, u8 palette);  /* the colours of a design into a palette's upper half */

/* ---- tiles, colours, sprites (screen_loading.c) ---- */

extern TileSet menu_tiles;              /* 16 colours: layers 1 and 2 */
enum {                                  /* where in it what is */
    TILES_LOADED = 0,                   /* letters, windows, small pictures: what texts and commands name */
    TILES_DESIGNS = 0x300,              /* there: DESIGN_TILES for each of the WINDOW_DESIGNS */
    TILES_WINDOW = 0x3DC,               /* and the ones all windows are drawn with (DESIGN_OF_MENUS): the player's
                                           design, which MenuSettingsLoadWindow copies there */
    TILES_FACES = LOADED_TILES,         /* FACE_TILES for each of the FACES */
    TILES_SHOP_NUMBERS = TILES_FACES + FACES * FACE_TILES,
    TILES_MODE = TILES_SHOP_NUMBERS + SHOP_NUMBER_TILES,
    TILES_QUESTION = TILES_MODE + MODE_TILES,           /* a line or two of letters that a screen writes with
                                                           MenuTextDraw */
    MENU_TILES = TILES_QUESTION + 128
};
extern TileSet menu_front_tiles;        /* 4 colours: layer 3 */
enum {
    FRONT_LOADED = 0,
    FRONT_HELP = LOADED_FRONT_TILES,    /* HELP_LINES of letters */
    FRONT_SETTING_CHOICE = FRONT_HELP + 128,            /* behind a setting's name: a line */
    FRONT_CHAPTERS = FRONT_SETTING_CHOICE + 64,         /* a line for each saved game */
    FRONT_SLOT_NUMBERS = FRONT_CHAPTERS + 3 * 64,       /* a line for each */
    FRONT_ERA = FRONT_SLOT_NUMBERS + 3 * 64,            /* a line */
    FRONT_NOTICE = FRONT_ERA + 64,                      /* two lines of the choices of names, modes and files */
    FRONT_EXCHANGE = FRONT_NOTICE + 128,                /* the waving picture */
    MENU_FRONT_TILES = FRONT_EXCHANGE + EXCHANGE_TILES
};
extern TileSet menu_sprite_tiles;       /* 16 colours */
enum {
    SPRITE_TILE_HAND = 0x20, SPRITE_TILE_ARROW = 0x22, SPRITE_TILE_DIGITS = 0x174,
    SPRITE_TILES_FIGURES = LOADED_SPRITE_TILES,         /* a block of FIGURE_TILES for each figure of figure_slots.c */
    MENU_FIGURES = 9, FIGURE_TILES = 256,
    MENU_SPRITE_TILES = SPRITE_TILES_FIGURES + MENU_FIGURES * FIGURE_TILES
};

/* The colours are picture.colours: 0 to 127 the layers' palettes, 128 to 255 the sprites'. A figure has a palette of
   its own beside them, FIGURE_PALETTE + its slot, which figure_palette gives. */
enum { SPRITE_COLOURS = 128, FIGURE_PALETTE = 8 };
static inline u16 *figure_palette(unsigned slot) { return &picture.more_colours[slot * 16]; }
void MenuColours(unsigned first, const u16 *colours, unsigned count);
/* The first 24 colours half as bright, for who is not chosen, from `first` on (MenuHalveColours, equip_drawing.c). */
void MenuHalveColours(unsigned first);
static inline u16 half_as_bright(u16 colour) { return colour >> 1 & 0x3DEF; }

/* The sprites are picture.sprites, the first in front. Those from SPRITES_CLEARED on are gone at the hand's turn in
   each frame (MenuCursorShow), and whoever has one shows it anew. */
enum {
    SPRITES_CHOICES = 0,                /* the first screen's pictures, and whatever stays from frame to frame */
    SPRITES_CLEARED = 16,
    SPRITE_HAND = 28, SPRITE_SECOND_HAND = 29, SPRITE_ARROWS = 30,      /* the two arrows; or the second and third
                                                                           hand */
    SPRITES_NUMBERS = 32,               /* the numbers that jump */
    SPRITES_FIGURES = 80,               /* FIGURE_SPRITES for each figure */
    FIGURE_SPRITES = 24,
    MENU_SPRITES = SPRITES_FIGURES + MENU_FIGURES * FIGURE_SPRITES
};
void MenuHideSprites(void);

void MenuLoadPictures(void);            /* all that is there when the menus open */

/* ---- what is seen of it (picture_transfers.c) ---- */

typedef enum MenuPart {                 /* the parts of the pages that screens show, by their first and last row */
    SHOW_LAYER_1,                       /* 0 to 47 */
    SHOW_LAYER_1_SCREEN,                /* 0 to 31 */
    SHOW_LAYER_1_PARTY,                 /* 16 to 24 */
    SHOW_LAYER_1_TEXT,                  /* 2 to 26 */
    SHOW_LAYER_1_LOWER,                 /* 32 to 63 */
    SHOW_LAYER_1_MIDDLE,                /* 24 to 47 */
    SHOW_LAYER_1_TARGETS,               /* 2 to 9: the targets of a technique */
    SHOW_LAYER_1_SECOND,                /* 32 to 47 */
    SHOW_LAYER_2,                       /* all of it */
    SHOW_LAYER_2_SCREEN,                /* 2 to 27 */
    SHOW_LAYER_2_LOWER,                 /* 32 to 63 */
    SHOW_LAYER_2_TOP,                   /* 2 to 13 */
    SHOW_LAYER_3,                       /* all of it */
    SHOW_LAYER_3_SCREEN,                /* 0 to 25 */
    SHOW_LAYER_3_MIDDLE,                /* 4 to 21 */
    SHOW_LAYER_3_SLOTS,                 /* 3 to 19 */
    SHOW_LAYER_3_BELOW,                 /* 16 to 31 */
    SHOW_LAYER_3_BOTTOM,                /* 60 to 63 */
    SHOW_LAYER_3_TITLE,                 /* the page's rows 0 and 1, seen in rows 62 and 63 */
    SHOW_LAYER_3_SETTINGS,              /* the page's rows 0 to 15, seen in rows 48 to 63 */
    MENU_PARTS
} MenuPart;
void MenuShow(MenuPart part);
void MenuShowRows(int layer, int first_row, int rows, int seen_row);    /* any others */

/* Layers 1 to 3 as a whole scroll by picture.layer[]; where a MenuLines has scrolls those are not used. SCROLL_TOP has
   the page's first row at the screen's top. */
enum { SCROLL_TOP = -1 };
extern MenuMix menu_mix;

/* What changes from line to line: six of them, which the lists set and the screens switch on and off. Where two say
   something of the same, the later counts. */
typedef struct MenuLines { u8 kind; RunList runs; } MenuLines;  /* MenuLineKind */
enum { LINES_SHADING = 0, MENU_LINES = 7 };     /* 0 is the windows' shading, which has no runs */
extern MenuLines menu_lines[MENU_LINES];
extern u8 menu_lines_on;                /* a bit for each of them, the lowest for the shading */
enum { LINE_VALUES = 32 };
extern s16 menu_line_values[LINE_VALUES];       /* for runs with `each` */
extern RunList slide_table;             /* $969A: a list that slides: the runs that are seen of it */
extern RunList slide_table_before;      /* $9710: the screen's runs as they were before that; also the marks beside
                                           saved games */
extern RunList edge_table;              /* $9750: the edges of a window that opens */
/* So many runs of a table into those of menu_lines[lines], from run `first` on; whatever is behind them stays. */
void MenuLinesPut(u8 lines, u8 first, const RunList *from, u8 runs);

/* The windows' shading, lighter at the top and darker at the bottom, by the plan of what stands on the screen from its
   top down. */
extern MenuShading shading_plan;
void MenuBuildWindowShading(void);

/* Parts of the lines that glide while the others stand. A line whose layers are in mode 2 (LINES_MODE) goes by one of
   four rows of columns, and which one says layer 3's scroll down on that line. */
typedef enum ShiftRow { SHIFTS_SETTINGS, SHIFTS_FIRST, SHIFTS_SECOND, SHIFTS_THIRD, SHIFT_ROWS } ShiftRow;
enum {
    SCROLL_SHIFTS_SETTINGS = 0x180, SCROLL_SHIFTS_FIRST = 0x1D0, SCROLL_SHIFTS_SECOND = 0x1E0,
    SCROLL_SHIFTS_THIRD = 0x1F0
};
/* The layers named (SHOW_1, SHOW_2) have that scroll in place of their own on `count` columns of 8 dots of the screen,
   from `first` on, 0 to 31.
   layers 0: they go by their own again. */
void MenuShiftColumns(ShiftRow row, bool across, u8 first, u8 count, u8 layers, s16 scroll);
void MenuShiftsOff(ShiftRow row, bool across);

void MenuCommit(void);                  /* the picture as all this says, at the end of the frame's turns */

/* ---- the tasks (task_loop.c) ----
 *
 * Eight slots take turns in each frame, the first first. A task is a routine that may wait; each slot has a chain of
 * its own. The main task runs the steps of the screens. */
typedef enum MenuSlot {
    SLOT_FADE, SLOT_MAIN, SLOT_TEXT, SLOT_HAND, SLOT_BAR, SLOT_FIGURES, SLOT_SECOND_HAND, SLOT_NUMBERS, MENU_SLOTS
} MenuSlot;
#define SLOT_BIT(slot) (1u << (slot))
typedef enum MenuTask {
    TASK_NONE, TASK_FADE_IN, TASK_MAIN, TASK_SPRITES, TASK_HELP, TASK_SETTING_TEXT, TASK_SETTING_CHOICE,
    TASK_EXCHANGE_SONG, TASK_EXCHANGE_PATTERN, TASK_SCROLL_BAR, TASK_FIGURES,
    TASK_BAG_HAND, TASK_ORDER_HAND, TASK_SHOP_HAND, TASK_ALL_HANDS, TASK_NUMBERS,
    MENU_TASKS
} MenuTask;
void MenuTaskStart(MenuSlot slot, MenuTask task);       /* at the slot's next turn, from its beginning */
void MenuTasksStop(u8 slots);                           /* SLOT_BITs */
bool MenuTaskRuns(MenuSlot slot);                       /* the slot has a task, held or not */
void MenuTaskHold(MenuSlot slot, bool held);            /* it stands where it is, and goes on from there */
Flow MenuTaskPauseFrames(u8 frames);                    /* the running task waits so long: 1 is flow_wait, 0 as well */

/* The screens and their steps. A step is one routine for each frame; while it waits it goes on, whatever menu_step says
   by then. */
typedef enum MenuScreen {
    SCREEN_MAIN, SCREEN_EQUIPMENT, SCREEN_ITEMS, SCREEN_TECHNIQUES, SCREEN_SETTINGS, SCREEN_ORDER, SCREEN_SAVING,
    SCREEN_EXCHANGE, SCREEN_SAVE_ALONE = 0x0B, SCREEN_SHOP, SCREEN_NAMING, SCREEN_FILES, SCREEN_LEAVE,
    MENU_SCREENS
} MenuScreen;
extern u8 menu_screen;                  /* MenuScreen */
extern u8 menu_step;

Flow MenuLeave(void);                   /* the menus close: it does not come back (menu_open.c) */
Flow MenuLeaveToGame(void);             /* the same, and a game begins */

/* ---- the party for all screens (menu_open.c, memory_setup.c) ---- */

extern u8 member_list[MARCHERS + 1];    /* who is with the party, without gaps; LIST_END_OF_MEMBERS behind the last */
enum { LIST_END_OF_MEMBERS = 0xFF };
extern u8 member_places[MARCHERS];      /* and the place of each in game.march */
extern u8 party_count, members_count;   /* the active ones; and with those who wait */
extern u8 members_shown_count;          /* those the screens show */
extern u16 low_hit_points[CHARACTERS];  /* below which each has few */
void MenuListMembers(void);
void MenuCountLowHitPoints(void);
void MenuUpdateParty(void);             /* what the rest of the game reads of it */
void MenuMarkWornAccessories(void);
void MenuNewGameMemory(void);
void MenuClearEventMemory(void);
void MenuBuildItemTables(void);
void MenuUpdateAllValues(void);

/* What the story and the place allow. */
extern bool things_taken_away;          /* the party's things: nothing can be put on, used or exchanged */
extern bool bag_hidden;                 /* and the bag is shown empty */
extern bool not_on_world_map;
extern bool no_shelter_here;            /* neither the world nor a place to rest */
extern bool active_members_only;        /* the exchange shows only the active ones (order_drawing.c) */
extern u32 money_shown;

/* ---- the pad and the hand (frame_interrupt.c, pad_cursor.c) ---- */

extern Buttons pad_now, pad_new, pad_again;     /* held, newly pressed, newly pressed or repeating: as the pad is */
extern u8 menu_frame_count;
extern bool repeat_afresh;              /* the waits of a held button begin anew: set each frame while a list jumps */
extern u8 button_repeat_wait;           /* frames until a held button counts again */

enum { MENU_CONFIRM = 0x80, MENU_CANCEL = 0x40, MENU_PAGE_UP = 0x02, MENU_PAGE_DOWN = 0x01 };
extern u8 menu_buttons;                 /* pressed in this frame; none in the first frame of a step */
enum { PRESSED_EDGE = 0x80, PRESSED_UP = 0x08, PRESSED_DOWN = 0x04, PRESSED_LEFT = 0x02, PRESSED_RIGHT = 0x01 };
extern u8 pressed_directions;           /* and PRESSED_EDGE: the hand was pushed against an edge of its places */
typedef enum MenuDirection { GOES_RIGHT, GOES_LEFT, GOES_DOWN, GOES_UP, GOES_NOWHERE = 0x80 } MenuDirection;
extern bool leave_button_held;          /* Start with the button that leads back: every screen closes, one after the
                                           other */
extern u8 direction_number;             /* MenuDirection: the one that counts */

/* The one table of the hand's places on the present screen, and so also of what can be touched: every screen has all
   places of its hand here, and changes them here, or its places cannot be touched. A place that is not in use leads
   nowhere and nobody leads to it. */
enum { MENU_HANDS = 32 };
extern HandPlace hand_places[MENU_HANDS];
extern u8 hand_place_count;             /* as the list of commands had them; screens that add places raise it */
extern u8 menu_cursor, cursor_before;   /* the hand's place, now and in the last frame */
extern bool cursor_stays;               /* directions do not move it in this frame */
extern bool cursor_hidden;              /* it is not drawn in this frame */
extern bool cursor_mirrored;
void MenuReadButtons(void);             /* moves the hand and fills menu_buttons: once a frame, by the step that waits
                                           for the player */
void MenuCursorShow(void);              /* no sprites but the hand */
void MenuSpriteShow(unsigned sprite, int x, int y, u16 tile, u8 look);  /* 16 dots square; its look as a cell's, but
                                           LOOK_IN_FRONT is priority 3, and without it 2 */

/* A list that is longer than its window. */
extern u8 list_top;                     /* the first row shown */
extern u8 list_rows_shown;
extern u8 list_last_top;
extern u8 list_first_cursor, list_last_cursor;  /* the hand's places of its first and last row */
extern bool list_can_scroll;
bool MenuListEdge(void);                /* it has to go on, up or down as pressed_directions says */
void MenuListSize(u8 rows_shown, u16 length, u16 bar_lines);     /* bar_lines: lines that the arrows go over, in
                                                                    256ths */

void MenuCursorSound(void);             /* sound_effects.c */
void MenuSoundOne(void);                /* a choice that is not to be had, a way back */
void MenuSoundPlay(u8 effect);
void MenuSoundLowerVoices(u8 effect);   /* beside another */
extern u8 effect_pause;                 /* frames until the same effect may sound again */

/* ---- lists that slide (list_slide.c) ---- */

typedef struct ListSlide {
    u8 lines, first_run;                /* which of menu_lines, and its run that has the list's first row in sight */
    u8 rows;                            /* rows in sight, a run of 12 lines each. The row that comes in is drawn behind
                                           the last of them, whichever way the list goes */
    u8 first_entry;                     /* which of the rows at rest is the first */
    s16 distance;                       /* lines it has gone */
    s16 step;                           /* lines a frame, less than 0 upwards */
    u8 frames;                          /* that are left */
} ListSlide;
extern ListSlide list_slide;
void MenuListSlideStart(void);          /* lines, first_run and rows are set; which way says pressed_directions */
void MenuListSlideShow(void);           /* the list at `distance`: then the frame is over */
void MenuListSlideEnd(void);            /* the runs are again as they were before MenuListSlideStart */
/* All of it, from the start to the end: 3 lines a frame, and the fourth time it is at rest and done. Whoever has more
   to move at the same time does the frames itself with the three above. */
Flow MenuListSlide(void);

/* ---- the other hands and the arrows of a long list (second_hand.c) ---- */

extern u8 second_hand_row;              /* the place it stays at */
extern u8 second_hand_scroll;           /* the bag's scroll when it was left there */
extern s16 second_hand_shift;           /* lines it moves with a list that slides */
extern u8 second_hand_list_scroll;      /* scroll of those who wait when it was left there */
extern u8 second_hand_speed;            /* frames of each blink, less one: 3 */
void MenuStartBagHand(void);
void MenuStartOrderHand(void);
void MenuStartShopHand(void);
void MenuStartAllHands(void);
void MenuStartScrollBar(void);
extern u8 scroll_bar_column, scroll_bar_line, scroll_bar_end, scroll_bar_position;
extern u16 scroll_bar_step;             /* lines for each position, in 256ths */
extern bool scroll_bar_off;

/* ---- the character that is worked on (bag_items.c, member_values.c) ---- */

extern Character member_copy;           /* a copy of a record: a screen may try things on in it */
extern u8 member_shown;                 /* whose: 0 to 6 */
extern u8 member_name[NAME_LETTERS];    /* the name that texts write; a saved game's when its slot is shown */
extern u8 member_row;                   /* of the one worked on, in member_list; the shop's number when it opens */
extern bool member_is_waiting;
extern Abilities new_abilities;         /* with what the copy wears */
extern u8 new_attack, new_defence;
extern u16 new_most_hit_points;

/* ---- the menus' own texts (text_codes.c, text_numbers.c) ---- */

enum { TEXT_ONE_ROW = 0x80, LETTER_BLANK = 0xFF, NO_LIMIT = 0 };
/* Writes a text: `how` is the most letters it may have, or NO_LIMIT, and TEXT_ONE_ROW where the row above the letters
   stays as it is. Hands back the place behind the last letter. letter_look is how the letters look; at the end it is
   plain again. */
MenuPlace MenuTextWrite(MenuPlace at, const u8 *text, u8 how);
void MenuTextShow(u8 number, u8 column, u8 row, u8 how);        /* one of menu_texts, from menu_base on */
extern u8 letter_look;
MenuPlace MenuLetterWrite(MenuPlace at, u8 letter, u8 how);     /* one letter or blank, with its mark
                                                                   (MenuTextLetter) */

/* How a number is written: so many digits, and what stands before its first. */
enum {
    NUMBER_BYTES = 0x03,                /* only so many of its bytes count; for the texts of the cartridge */
    NUMBER_ZERO_BLANK = 0x08,           /* 0 is not seen at all */
    NUMBER_ZEROS = 0x80                 /* zeros before it, else blanks */
};
#define NUMBER_DIGITS(digits) (((digits) - 1) << 4 | 3)
MenuPlace MenuNumberWrite(MenuPlace at, u32 number, u8 how);
MenuPlace MenuTimeWrite(MenuPlace at, const PlayTime *time);
MenuPlace MenuItemNameWrite(MenuPlace at, u8 item);             /* an item's whole name, with its picture */
MenuPlace MenuTechNameWrite(MenuPlace at, u8 technique, bool picture);  /* `picture`: with the sign some have before
                                                                           it */

/* What the texts put in, in the order of the converter's. */
typedef enum MenuValue {
    /* member_copy */
    VALUE_NAME, VALUE_LEVEL, VALUE_HP, VALUE_HP_MOST, VALUE_MP, VALUE_MP_MOST, VALUE_ATTACK, VALUE_DEFENCE,
    VALUE_POWER, VALUE_STAMINA, VALUE_SPEED, VALUE_MAGIC, VALUE_ACCURACY, VALUE_EVASION, VALUE_MAGIC_DEFENCE,
    VALUE_EXPERIENCE, VALUE_NEXT_LEVEL, VALUE_NEXT_TECHNIQUE,
    VALUE_NEW_POWER, VALUE_NEW_STAMINA, VALUE_NEW_SPEED, VALUE_NEW_MAGIC, VALUE_NEW_ACCURACY, VALUE_NEW_EVASION,
    VALUE_NEW_MAGIC_DEFENCE, VALUE_NEW_ATTACK, VALUE_NEW_DEFENCE, VALUE_NEW_HP_MOST,
    VALUE_MONEY_SHOWN, VALUE_MONEY, VALUE_SLOT_MONEY, VALUE_SLOT_SAVES, VALUE_COST, VALUE_COUNT, VALUE_PIECES,
    VALUE_TRADE_SUM, VALUE_ENTERED_NAME,
    VALUE_WEARER = 64                   /* and six more: a name of text_names */
} MenuValue;
extern u32 text_slot_money;             /* of the saved game whose numbers are written */
extern u16 text_slot_saves;
extern u8 text_cost;                    /* of a technique */
extern u8 text_count;                   /* how many there are of the item that a window shows */
extern u8 text_pieces;                  /* that are bought or sold */
extern u32 text_trade_sum;
extern u8 text_entered_name[NAME_LETTERS];
extern u8 text_names[CHARACTERS][NAME_LETTERS];         /* who can use a thing */
extern u8 work_text[32];                /* another text in a text, with its TEXT_END */
extern Cell text_sign;                  /* of the weapon that a character fights with */

/* The looks that texts take up by number: only their palette counts. The screens that compare what is worn with what
   would be have one for each figure: LOOK_SAME and on. */
enum {
    TEXT_LOOKS = 11,
    LOOK_FEW_HP = 11,                   /* hit_points_look */
    LOOK_NEXT_TECHNIQUE = 12,           /* next_technique_look */
    LOOK_PLAIN = 13
};
extern u8 text_looks[TEXT_LOOKS];
extern u8 hit_points_look, next_technique_look;

/* ---- texts in the game's own letters (help_text.c) ---- */

/* A line of such letters is 32 tiles wide and two rows high: HELP_TILES tiles, the lower row's behind the upper
   row's. */
enum { HELP_COLUMNS = 32, HELP_TILES = 2 * HELP_COLUMNS, HELP_LINES = 2 };
/* The explanation at the foot of a screen: of an item, unless it is there already. help_text_anew has it written
   again. */
void MenuHelpShow(u8 item);
extern u8 help_text_shown;
extern bool help_text_anew;
extern u8 help_speed;                   /* letters a frame: 1 */
/* Any other text, a letter a frame: its lines from a cell of layer 3's page on, which is cleared and seen from the
   page's first of `rows` rows in seen_row on. */
void MenuHelpStart(const BlockSet *texts, u8 text, MenuPlace at, u8 rows, u8 seen_row);
void MenuSettingTextShow(void);         /* setting_name_text, and setting_choice_text behind it */
extern u8 setting_name_text, setting_choice_text;

/* A text at once into tiles of its own, `lines` lines of HELP_TILES from `first` on; back comes how many tiles wide the
   first line is. Then its cells: pairs, one above the other. */
u8 MenuTextDraw(TileSet *tiles, u16 first, u8 lines, const BlockSet *texts, u8 text);
MenuPlace MenuTextTilesPlace(MenuPlace at, u16 first, u8 count, u8 look);

/* ---- the picture's light (picture_fade.c) ---- */

void MenuStartFadeIn(void);
Flow MenuFadeOut(void);

/* ---- the core's own files, between each other ---- */

void MenuTasksBegin(void);              /* task_loop.c: the main task and the hand's, and no other */
void MenuTasksTurn(void);               /* every slot's turn in this frame */
Flow MenuMainTask(void);
Flow MenuFadeInTask(void);
Flow MenuSpriteTask(void);              /* pad_cursor.c */
Flow MenuHelpTask(void);                /* help_text.c */
Flow MenuSettingTextTask(void);
Flow MenuSettingChoiceTask(void);
Flow MenuScrollBarTask(void);           /* second_hand.c */
Flow MenuBagHandTask(void);
Flow MenuOrderHandTask(void);
Flow MenuShopHandTask(void);
Flow MenuAllHandsTask(void);
void MenuTransfersReset(void);          /* picture_transfers.c: empty pages, no lines */
extern const u8 first_layout[8];        /* memory_setup.c: the buttons as the game is delivered, as
                                           game.settings.buttons */

#endif
