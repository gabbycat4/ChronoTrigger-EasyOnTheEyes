/*
 * btlgfx_menus.h: the windows of a battle: the panel with the party's lines, the small windows of the commands over it,
 * the lists of techniques and of items, the hands, the targets that can be chosen, and the band of the messages.
 *
 * The panel and the lists are never seen together: each has a page of its own, WINDOW_ROWS rows of cells of layer 3
 * (`window_text`), and one page is shown. Behind them are the frames, cells of layer 1 (`window_frame`), the same for
 * all pages. Whoever has written to a page or to the frame calls BattleGfxShowWindowText or BattleGfxShowWindowFrame,
 * which put the cells into the maps' rows of a battle. A line of text takes two rows, the letters
 * in the lower one.
 */
#ifndef CT_BTLGFX_MENUS_H
#define CT_BTLGFX_MENUS_H

#include "battle/fighters.h"
#include "btlgfx/btlgfx_art.h"
#include "field/field_video.h"
#include "system/flow.h"

/* ---- the cells ---- */

enum { WINDOW_ROWS = 6, WINDOW_COLUMNS = 32, WINDOW_LIST_LINES = WINDOW_ROWS / 2 };

/* The rows of the field's maps that have the battle's windows (FIELD_BATTLE_ROWS and on), as the original's own map. */
enum {
    MAP_ROW_TEXT = FIELD_BATTLE_ROWS + 1,       /* layer 3: the page that is shown */
    MAP_ROW_FRAME = FIELD_BATTLE_ROWS + 16,     /* layer 1 */
    MAP_ROW_MESSAGE = FIELD_BATTLE_ROWS + 24,   /* layer 3: the band's letters; layer 1 has its frame from row 28 on */
    MAP_ROW_MESSAGE_FRAME = FIELD_BATTLE_ROWS + 28,
    MAP_ROW_EMPTY = FIELD_BATTLE_ROWS + 12      /* nothing in any layer */
};

typedef enum WindowPage { PAGE_PANEL, PAGE_TECHNIQUES, PAGE_ITEMS, WINDOW_PAGES } WindowPage;
extern Cell window_text[WINDOW_PAGES][WINDOW_ROWS][WINDOW_COLUMNS];     /* $7E0CC0, $7EA6E1, $7E0E80 */
extern Cell window_frame[WINDOW_ROWS][WINDOW_COLUMNS];                  /* $7E0B40 */

/* A letter of the battle's font: white, or the second colour, which is yellow in the panel and grey in the lists. */
enum { TEXT_WHITE = 2, TEXT_YELLOW = 3, TEXT_GREY = 3 };
enum {
    LETTER_BLANK = 0xFF,
    LETTER_HAND = 0x60,                 /* four: two and two below them */
    LETTER_ZERO = 0x73, LETTER_ARROW = 0x7F     /* upwards; turned over it points down */
};
static inline Cell text_cell(u8 letter, u8 colour)
{
    return (Cell){ .tile = (u16)(FIELD_OVER_LETTERS + letter), .palette = colour, .priority = 1 };
}
static inline void put_letter(WindowPage page, unsigned row, unsigned column, u8 letter, u8 colour)
{
    window_text[page][row][column] = text_cell(letter, colour);
}

void BattleGfxShowWindowText(WindowPage page);      /* battle_blank_transfers.c: AskPanelMap, AskSpareMap, AskCommandMap
                                                       */
void BattleGfxShowWindowFrame(void);                /* and the transfer of the panel's map */
void BattleGfxClearWindowLayer(void);               /* command_window.c: the panel's frame without any window over it */

enum { NAME_LETTERS_MOST = 16, MEMBER_NAME_LETTERS = 5, KIND_NAME_LETTERS = 11, LISTED_KINDS = 3 };
typedef struct NameRow { u8 letters[NAME_LETTERS_MOST]; } NameRow;
/* `name` ends at a 0 or after `count` letters; the rest is blank (battle_numbers.c). */
NameRow BattleGfxNameRow(const u8 *name, unsigned count);
extern NameRow member_name_rows[MEMBERS];          /* $7E9412 */
extern NameRow kind_name_rows[LISTED_KINDS];       /* $7EACBC */
extern u8 listed_kinds[LISTED_KINDS];               /* the enemies the panel names, WHO_NONE: $7E98FF */
extern u8 listed_kind_counts[LISTED_KINDS];         /* $7E98CC */

/* The letters of a number, thousands first, with its zeros; and with those at the front blank (battle_numbers.c). */
typedef struct NumberLetters { u8 digits[4]; } NumberLetters;
NumberLetters BattleGfxThreeDigits(u16 number);
NumberLetters BattleGfxTwoDigits(u16 number);
void BattleGfxBlankZeros(NumberLetters *number);

/* ---- the menu ---- */

typedef enum MenuLevel { LEVEL_COMMANDS, LEVEL_TECHNIQUES, LEVEL_ITEMS } MenuLevel;
typedef enum MenuCommand { COMMAND_ATTACK, COMMAND_TECHNIQUE, COMMAND_ITEM, MENU_COMMANDS } MenuCommand;
/* How the gauges look, by the player's setting. */
typedef enum GaugeStyle { GAUGES_NONE, GAUGES_WITH_NAMES, GAUGES_AT_THE_END } GaugeStyle;
enum { WINDOW_NONE = 0xFF, WINDOW_DRAW_AGAIN = 0xFE, HELP_NONE = 0xFF };

typedef struct ListPlace { u8 row, top; } ListPlace;    /* the hand's row in the window, and the line at its top */

typedef struct BattleMenu {
    /* Who may choose: first they wait in line, then a window opens for each. */
    u8 line[MEMBERS + 1];               /* FIGHTER_NONE behind the last: $7E95D6 */
    u8 line_length;                     /* $7E95DA */
    bool window_open[MEMBERS];          /* $7EA6D9 */
    u8 windows_open;                    /* how many: $7EA6DE */
    u8 active;                          /* the member whose window is in front, FIGHTER_NONE: $7E95D5, $7EA6DD */
    u8 drawn;                           /* the one the panel was drawn with, WINDOW_NONE or WINDOW_DRAW_AGAIN: $7EA6DF
                                           */

    u8 level;                           /* MenuLevel: $7E95DB */
    bool put_aside;                     /* a target is picked with the panel in place of the list, and level_kept is
                                           what comes back: $7EA86B */
    u8 level_kept;
    bool panel_held;                    /* the panel stays while a target is picked: $7EA09A */
    bool quick_attack;                  /* ordered by its own button: $7EA114 */

    u8 command_hand[MEMBERS];           /* MenuCommand: $7E95DC */
    bool command_hand_redraw;           /* $7EA43F */
    ListPlace technique_hand[MEMBERS];  /* $7E95DF, $7E95EB */
    ListPlace item_hand;                /* $7E95E5, $7E95E6. */
    ListPlace item_hand_drawn;          /* WINDOW_NONE to have it drawn again: $7E991F */
    bool item_window_redraw;            /* $7EA0D0 */
    bool frame_wanted;                  /* the techniques' frame is to be put up: $7EA86A */
    bool techniques_checked;            /* $7EA099 */

    u8 technique;                       /* the entry of technique_menu at the hand, TECHNIQUE_NONE: $7E9EE3 */
    u8 item;                            /* the place in battle_items that was picked: $7E9F36 */

    /* What a member chose last, kept for his next turn. */
    u8 command_kept[MEMBERS];           /* $7E9916 */
    ListPlace technique_place_kept[MEMBERS];    /* $7EA863 */
    u8 technique_kept[MEMBERS];         /* its number: $7EA0D8 */

    /* the player's settings, taken as the battle starts */
    bool keeps_command, keeps_lists;    /* $7EA0D4, $7EA0D5 */
    bool waits_in_lists;                /* $7E99E1 */
    bool explains;                      /* the choice above the windows: $7EA0DB */
    u8 gauges;                          /* GaugeStyle: $7E9F20 */

    u8 panel_turn;                      /* the member whose line is written next: $7EA6E0 */
    bool low_life_blink;                /* low hit points are lit just now: $7EA110 */
    bool turn_waits;                    /* the menu's turn, every fourth frame: $7E993A */
} BattleMenu;
extern BattleMenu battle_menu;

/* The buttons as the menu has them (screen_frame.c): $7E00EE. BUTTON_ of input/pads.h, by the player's settings
   (`buttons.held`). */
typedef struct BattleButtons {
    u16 held;                           /* $7E00F8 */
    u16 presses;                        /* not dealt with yet: newly held ones, and those that repeat */
    u8 repeat;                          /* frames until all held ones count again: $7ECC9B */
} BattleButtons;
extern BattleButtons battle_buttons;

/* battle_touch.c: puts the menu's cursors where the finger is and adds the button that chooses there to the presses,
   once a frame and behind the pad, for the menu's next turn. */
void BattleTouchStep(void);

/* Running away. */
extern u16 escape_held_frames;          /* L and R held: $7E99CF */
extern bool escape_tried;               /* the battle has said once that nobody can run: $7E99D1 */
extern bool no_escape;                  /* $7EA0A7 */

/* The list of techniques as its window has it. */
typedef enum TechniqueLine {
    LINE_TECHNIQUE, LINE_NOT_LEARNED, LINE_PAIR_HEADING, LINE_TRIPLE_HEADING, LINE_EMPTY
} TechniqueLine;
typedef struct TechniqueListEntry { u8 line; u8 entry; } TechniqueListEntry;    /* TechniqueLine, place in
                                                                                   technique_menu */
extern TechniqueListEntry technique_list[MEMBERS][TECHNIQUE_ENTRIES];   /* $7E94D0, $7E9551 */
extern u8 technique_list_length[MEMBERS];   /* $7EA02A */
extern bool has_pair_techniques[MEMBERS], has_triple_technique[MEMBERS];    /* $7E9F25, $7E9F28 */
extern bool magus_present;              /* who has no techniques with one other alone: $7EA117 */
extern u8 magus_place;
static inline unsigned list_columns(void) { return 1; }        /* entries in a line */

/* ---- targets ---- */

typedef struct BattleTargets {
    bool picking;                       /* the buttons move the hand among targets: $7E9609 */
    bool one_only;                      /* $7E960A */
    bool whole_group;                   /* all in the list; the hand does not move: $7E960C */
    bool nobody;                        /* no one can be a target: $7E9613 */
    u8 kind;                            /* the reach, BattleItem.reach: $7E960D */
    bool shows_panel;                   /* its bit 7 */
    u8 order;                           /* OrderKind: $7E9615 */
    u8 member;                          /* who they are looked for: $7E960F */
    u8 hand;                            /* the place in `found`: $7E9614 */
    u8 found[FIGHTERS + 1];             /* those that can be chosen, FIGHTER_NONE behind the last: $7E95F3 */
    u8 shown[FIGHTERS + 1];             /* those the hands point at: $7EA62D */
    bool changed;                       /* the hand has gone to another: $7EA4EE */
    u8 named;                           /* whom the help line names, an enemy by its EnemyFigure.kind: $7EA64E */
    u8 framed;                          /* whom the panel was drawn for: $7EA0D7 */
} BattleTargets;
extern BattleTargets battle_targets;
/* The hands, one at every target that is shown, and the marker over the member who chooses: in front of everything.
   BattleGfxMenuHands and BattleGfxMarkActiveMember make them, BattleGfxBuildSpriteList draws them. */
enum { MARKER_SPRITES = 4, MENU_SPRITES = FIGHTERS + MARKER_SPRITES };
extern Sprite menu_sprites[MENU_SPRITES];
extern u8 menu_sprite_count;

/* ---- messages ---- */

typedef struct BattleMessages {
    bool speech_shown;                  /* an enemy speaks: explanations stay away. $7ECD1D */
    u8 speech_line;                     /* the line that is shown, HELP_NONE: $7ECE17 */
    u8 subject;                         /* what is explained, HELP_NONE: $7ECD06 */
    bool timed;                         /* the band closes by itself: $7ECCED */
    u8 countdown;                       /* $7ECCEB */
    bool message_shown;                 /* a message of the battle's is read: explanations stay away */
} BattleMessages;
extern BattleMessages message_band;

/* ---- called from more than one file ---- */

/* The band's letters are drawn into tiles of the font's own set, where it has room for them: two rows of 32, from
   MESSAGE_UPPER and from MESSAGE_LOWER on. Both sets that layer 3 can have need them: a canvas for each
   (field_over_tiles, effect_layer_tiles). */
enum { MESSAGE_COLUMNS = 32, MESSAGE_UPPER = FIELD_OVER_LETTERS, MESSAGE_LOWER = FIELD_OVER_LETTERS + 0x30 };

/* setting up (battle_start_records.c, battle_start_vram.c) */
void BattleGfxMakeNames(void);                      /* the members' and the listed kinds' */
void BattleGfxListTechniques(void);                 /* technique_list */
void BattleGfxLoadLetters(void);                    /* the font, into both sets of layer 3 */
void BattleGfxClearWindows(void);                   /* all pages blank, the panel's frame and the band's */
/* battle_messages.c */
void BattleGfxClearMessage(void);
/* The explanations. All their letters are there at once. */
void BattleGfxTechHelp(u8 technique);               /* HELP_NONE forgets what was explained */
void BattleGfxHelpMessage11(u8 subject);            /* the enemy pointed at, with its life */
void BattleGfxHelpMessage12(u8 subject);            /* and without */
void BattleGfxMessageTimeStep(void);                /* once a frame: closes the band when its time is over */
/* menu_turns.c */
void BattleGfxMenuStep(void);                       /* the menu's turn, if it is time for it */
Flow BattleGfxMenuAndEffectStep(void);              /* and the screen's work */
void BattleGfxHandSound(void);
/* menu_input.c, menu_hands.c, menu_draw.c, command_window.c, party_panel.c */
void BattleGfxMenuButtons(void);
void BattleGfxMenuHands(void);
void BattleGfxMarkActiveMember(void);
void BattleGfxDrawMenu(void);
void BattleGfxWriteCommands(u8 member);
void BattleGfxDrawCommandWindows(void);
void BattleGfxPlaceCommandHand(void);
void BattleGfxWhitenName(u8 fighter);               /* no more than a look: an enemy has no name there */
void BattleGfxDrawPanel(void);
void BattleGfxRefreshPanel(void);
/* item_list.c, fighter_records.c */
void BattleGfxDrawItemList(void);
void BattleGfxItemListUp(void);
void BattleGfxItemListDown(void);
void BattleGfxHandItemBack(void);                   /* items_won of all who have one waiting, into battle_items */
/* command_window.c: what all windows are written with. A line is two of the page's rows: marks, and letters below
   them. */
void window_page_clear(WindowPage page);
void window_letters(WindowPage page, unsigned row, unsigned column, const u8 *letters, unsigned count, u8 colour);
void window_name(WindowPage page, unsigned line, unsigned column, const NameRow *name, unsigned count, u8 colour);
void window_colour(WindowPage page, unsigned row, unsigned column, unsigned count, u8 colour);
void window_hand(WindowPage page, unsigned line, unsigned column);
void window_hand_away(WindowPage page, unsigned line, unsigned column);
void window_frame_put(unsigned frame);              /* WindowFrame (data/btlgfx_windows_tables.h), and shows it */
u8 first_open_window(void);                         /* the member's, FIGHTER_NONE */
/* The lists. What is in view, and the places by the hand's row there or by an entry's place in the list: both count
   across where a line has two. */
enum { LAST_ITEM_TOP = 0xFA, HAND_COLUMN = 1, TECHNIQUES_APART = 10, ITEMS_APART = 14 };
static inline unsigned list_rows_in_view(void) { return WINDOW_LIST_LINES * list_columns(); }
const TechniqueEntry *technique_at_hand(void);      /* menu_draw.c: the active member's, NULL for none */
/* tech_list.c */
void BattleGfxBuildTechList(void);                  /* the lines in view into PAGE_TECHNIQUES */
void BattleGfxCheckTechs(void);                     /* TechniqueEntry.unusable of those, and their colours */
void BattleGfxClearTechHand(void);
bool technique_line_stops_hand(u8 member, unsigned line);   /* BattleGfxMarkTechLines */
/* target_groups.c, target_shapes.c */
void BattleGfxFindTargets(u8 member, u8 reach, u8 area);
void BattleGfxPutMiddleFirst(u8 list[FIGHTERS + 1], u8 fighter);
void BattleGfxCloseListGap(u8 list[FIGHTERS + 1]);
void BattleGfxEmptyTargets(void);
/* Those of one side who stand in search_area, into `list` with FIGHTER_NONE behind the last; how many. */
unsigned BattleGfxFindInLine(u8 list[FIGHTERS + 1]);
unsigned BattleGfxFindInCircle(u8 list[FIGHTERS + 1]);
unsigned BattleGfxFindInTriangle(u8 list[FIGHTERS + 1]);
unsigned BattleGfxFindInRow(u8 list[FIGHTERS + 1]);

#endif
