/* help_text.c: the explaining lines at the foot of the menus' screens, in the game's own letters, written letter by
   letter by a task; and such texts written all at once. */
#include "menu/menu_core.h"
#include "system/state.h"

u8 help_text_shown, help_speed = 1;
bool help_text_anew;
u8 setting_name_text, setting_choice_text;

static TextWriter help_writer;
STATE_LINK(help_writer.texts);
STATE_LINK(help_writer.canvas.tiles);
static MenuPlace help_at;               /* where the line begins */
static u8 help_first_row, help_rows;    /* the rows of layer 3's page that the text has */
static u8 help_seen_row;                /* and where they are seen */

static MenuPlace choice_at;             /* where a setting's choice begins, behind the setting's name */
static u8 choice_shown;
enum { NO_TEXT = 0xFF, TILE_DOTS = 8 };

#define HELP_LOOK   ((u8)(LOOK_IN_FRONT | 4 * LOOK_FIRST_PALETTE))
#define CHOICE_LOOK ((u8)(LOOK_IN_FRONT | 6 * LOOK_FIRST_PALETTE))     /* a setting's choice: yellow */
static u8 help_look;

/* So many tiles hold the letters of a line. */
static u8 tiles_for(u16 dots)
{
    return (u8)((dots + TILE_DOTS - 1) / TILE_DOTS);
}

static void begin(const BlockSet *texts, u8 text, MenuPlace at, u16 first_tile, u8 look)
{
    help_look = look;
    help_writer.canvas = (TextCanvas){
        .tiles = &menu_front_tiles, .first = first_tile, .row_apart = HELP_COLUMNS, .columns = HELP_COLUMNS
    };
    help_writer.margin = TEXT_MARGIN_WINDOW;
    help_writer.letters_a_step = help_speed;
    TextCanvasClear(&help_writer.canvas);
    TextStart(&help_writer, texts, text);
    help_at = at;
}

/*
 * @routine C2:FAA8 MenuHelpWrite
 * @routine C2:FAA5 MenuHelpNextFrame
 * @routine C2:FAE9 MenuHelpSend
 * WHAT IT DOES: Writes the next letters of the text, and says whether it is over. At the end of a line it goes on two
 * rows further down.
 * HOW: The first of a line's tiles is the margin, so its cells are left as they are.
 */
static bool MenuHelpWrite(void)
{
    enum { MARGIN_TILES = 1 };
    u8 tiles;

    TextStep(&help_writer);
    tiles = tiles_for(help_writer.dots);
    if (tiles > MARGIN_TILES) {
        (void)MenuTextTilesPlace(help_at + MARGIN_TILES, help_writer.canvas.first + MARGIN_TILES, tiles - MARGIN_TILES,
                                 help_look);
    }
    MenuShowRows(LAYER_3, help_first_row, help_rows, help_seen_row);
    if (text_new_line(help_writer.stop)) {
        help_at += 2 * MENU_ROW;
        help_writer.canvas.first += HELP_TILES;
        TextCanvasClear(&help_writer.canvas);
    }
    return help_writer.stop == TEXT_OVER;
}

/*
 * @routine C2:FA49 MenuHelpStart
 * WHAT IT DOES: Wipes the lines of the help and starts the task that writes the new one.
 */
void MenuHelpStart(const BlockSet *texts, u8 text, MenuPlace at, u8 rows, u8 seen_row)
{
    begin(texts, text, at, FRONT_HELP, HELP_LOOK);
    help_first_row = (u8)((at - menu_at(LAYER_3, 0, 0)) / MENU_ROW);
    help_rows = rows;
    help_seen_row = seen_row;
    MenuFillBox(menu_at(LAYER_3, 0, help_first_row), MENU_ROW, rows, (Cell){ 0 });
    MenuTaskStart(SLOT_TEXT, TASK_HELP);
}

/*
 * @routine C2:FA9F MenuHelpTask
 * WHAT IT DOES: Task: writes a help text, a letter a frame, and ends.
 */
Flow MenuHelpTask(void)
{
    return MenuHelpWrite() ? FLOW_DONE : FLOW_WAITS;
}

/*
 * @routine C2:F2F3 MenuHelpShow
 * WHAT IT DOES: Shows what an item is at the foot of the screen, unless it is there already.
 */
void MenuHelpShow(u8 item)
{
    enum { COLUMN = 2, ROW = 2, ROWS = 2 };

    if (!help_text_anew && item == help_text_shown) {
        return;
    }
    help_text_shown = item;
    help_text_anew = false;
    MenuHelpStart(&menu_item_help, item, menu_at(LAYER_3, COLUMN, ROW), ROWS, ROW);
}

/* ---- the settings ---- */

enum { SETTING_ROWS = 2, SETTING_SEEN_ROW = 8 };
static MenuPlace setting_name_at(void) { return menu_at(LAYER_3, 5, 0); }

/*
 * @routine C2:F943 MenuSettingTextShow
 * WHAT IT DOES: On the settings screen: shows the name of the setting under the hand and, behind it, what its present
 * choice means.
 * HOW: When the setting is another one both are written, else only the choice, and that only when the task that writes
 * is done.
 */
void MenuSettingTextShow(void)
{
    help_first_row = 0;
    help_rows = SETTING_ROWS;
    help_seen_row = SETTING_SEEN_ROW;
    if (setting_name_text != help_text_shown) {
        help_text_shown = setting_name_text;
        MenuFillBox(menu_at(LAYER_3, 0, 0), MENU_ROW, SETTING_ROWS, (Cell){ 0 });
        MenuTaskStart(SLOT_TEXT, TASK_SETTING_TEXT);
    } else if (!MenuTaskRuns(SLOT_TEXT) && setting_choice_text != choice_shown) {
        MenuFillBox(choice_at, MENU_ROW - choice_at % MENU_ROW, SETTING_ROWS, (Cell){ 0 });
        MenuTaskStart(SLOT_TEXT, TASK_SETTING_CHOICE);
    }
}

/*
 * @routine C2:FA06 MenuSettingChoiceTask
 * WHAT IT DOES: Task: writes what a setting's present choice means, behind the setting's name.
 */
Flow MenuSettingChoiceTask(void)
{
    enum { BEGIN, WRITING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == BEGIN) {
        choice_shown = setting_choice_text;
        begin(&menu_setting_help, setting_choice_text, choice_at, FRONT_SETTING_CHOICE, CHOICE_LOOK);
        step->at = WRITING;
    }
    return MenuHelpWrite() ? flow_done() : flow_wait();
}

/*
 * @routine C2:F9B2 MenuSettingTextTask
 * WHAT IT DOES: Task: writes the name of a setting, then what its choice means behind it.
 */
Flow MenuSettingTextTask(void)
{
    enum { BEGIN, NAME, CHOICE };
    FlowStep *step = FLOW_ENTER_PLAIN();

    switch (step->at) {
    case BEGIN:
        begin(&menu_setting_help, setting_name_text, setting_name_at(), FRONT_HELP, HELP_LOOK);
        choice_shown = NO_TEXT;
        step->at = NAME;
        /* fall through */
    case NAME:
        if (!MenuHelpWrite()) {
            return flow_wait();
        }
        choice_at = (MenuPlace)(setting_name_at()
                                + (help_writer.dots / TILE_DOTS + 1));
        step->at = CHOICE;
        /* fall through */
    case CHOICE:
        if (MenuSettingChoiceTask() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
    }
    return flow_done();
}

/* ---- at once ---- */

/*
 * @routine C2:F911 MenuTextDrawAll
 * @routine_us C2:F90C MenuTextDraw
 * @routine C2:F905 MenuTextDrawPlain
 * WHAT IT DOES: Draws a text into tiles without a break, a line behind the other.
 */
u8 MenuTextDraw(TileSet *tiles, u16 first, u8 lines, const BlockSet *texts, u8 text)
{
    enum { ALL_LETTERS = 255 };
    TextWriter writer = {
        .canvas = { .tiles = tiles, .first = first, .row_apart = HELP_COLUMNS, .columns = HELP_COLUMNS },
        .margin = TEXT_MARGIN_FROM_SECOND_LINE, .letters_a_step = ALL_LETTERS
    };
    u8 first_line = 0;

    tiles_clear(tiles, first, (u32)lines * HELP_TILES);
    TextStart(&writer, texts, text);
    for (unsigned line = 0; line < lines; line++) {
        TextStep(&writer);
        if (line == 0) {
            first_line = tiles_for(writer.dots);
        }
        if (writer.stop == TEXT_OVER) {
            break;
        }
        writer.canvas.first += HELP_TILES;
    }
    return first_line;
}

/*
 * @routine C2:FB97 MenuTextTilesPlace
 * @routine_us C2:FBB4 MenuTextTilesPlaceIn
 * WHAT IT DOES: Enters the tiles of a drawn text on a page: pairs, one above the other. Hands back the place behind
 * them.
 */
MenuPlace MenuTextTilesPlace(MenuPlace at, u16 first, u8 count, u8 look)
{
    for (unsigned n = 0; n < count; n++) {
        menu_cells[at + n] = menu_cell((u16)(first + n), look);
        menu_cells[at + n + MENU_ROW] = menu_cell((u16)(first + HELP_COLUMNS + n), look);
    }
    return (MenuPlace)(at + count);
}
