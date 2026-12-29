/* save_slots.c: what is shown of the saved games: the three places with their numbers, chapters and windows, and what
   the chosen one holds: its party, its era and its numbers. */
#include <string.h>

#include "menu/menu_saves.h"

u8 save_place, save_cursor;
bool save_places_used[SAVED_PLACES];

/* All texts of these screens in the layer in front look so. */
static const u8 front_look = LOOK_IN_FRONT | 4 * LOOK_FIRST_PALETTE;
enum { NUMBER_TILES = 2, SLOT_ROWS = 4 };       /* the number is two tiles wide */

static u16 number_tiles(void)
{
    return (u16)(FRONT_SLOT_NUMBERS + save_place * HELP_TILES);
}

static u16 chapter_tiles(void)
{
    return (u16)(FRONT_CHAPTERS + save_place * HELP_TILES);
}

/* ---- the letters of a place ---- */

/*
 * @routine_us C2:D2C4 MenuSlotNumber
 * @routine_jp C2:D385 MenuSlotNumberDraw
 * @routine C2:D306 MenuSlotNumberMove
 * WHAT IT DOES: Draws the number of a place, in the middle of its two tiles.
 */
static void MenuSlotNumber(void)
{
    static const u8 dots_before[SAVED_PLACES] = { 6, 4, 4 };
    TextWriter writer = {
        .canvas = { .tiles = &menu_front_tiles, .first = number_tiles(), .row_apart = HELP_COLUMNS,
                    .columns = NUMBER_TILES },
        .margin = TEXT_MARGIN_NONE, .letters_a_step = 1
    };

    TextCanvasClear(&writer.canvas);
    TextStart(&writer, &menu_setting_help, HELP_FIRST_SLOT + save_place);
    writer.dots = dots_before[save_place];
    TextStep(&writer);
}

/*
 * @routine_us C2:D28D MenuSlotNoData
 * @routine_jp C2:D2C4 MenuSlotNumber
 * WHAT IT DOES: Puts the words for a place without a game where its chapter would stand.
 */
static void MenuSlotNoData(void)
{
    (void)MenuTextDraw(&menu_front_tiles, chapter_tiles(), 1, &menu_chapter_names, CHAPTER_NO_DATA);
}

/*
 * @routine C2:D266 MenuSlotChapter
 * @routine_us C2:D296 MenuSlotChapterDraw
 * WHAT IT DOES: Finds how far a saved game has come, and draws the name of that chapter.
 */
void MenuSlotChapter(void)
{
    const Game *saved = MenuSavedGame(save_place);
    u8 chapter = CHAPTER_NAMES - 1;

    if (saved == NULL) {
        MenuSlotNoData();
        return;
    }
    while (chapter > 0 && saved->story[STORY_PROGRESS] < menu_chapter_starts[chapter]) {
        chapter--;
    }
    (void)MenuTextDraw(&menu_front_tiles, chapter_tiles(), 1, &menu_chapter_names, chapter);
}

/*
 * @routine C2:D156 MenuSlotsRead
 * WHAT IT DOES: Looks through the three saved games, and draws the letters for each place.
 */
void MenuSlotsRead(void)
{
    new_game_allowed = true;
    finished_game_asked = false;
    for (save_place = 0; save_place < SAVED_PLACES; save_place++) {
        save_places_used[save_place] = MenuSaveCheck(save_place) == SAVED_GOOD;
        MenuSlotChapter();
        MenuSlotNumber();
    }
    save_place = 0;
}

/* ---- the places on the screen ---- */

/*
 * @routine C2:D32C MenuSlotWindow
 * WHAT IT DOES: Draws the windows of a place, for the number and for the chapter, in the design and the colours that
 * were chosen in that game.
 */
void MenuSlotWindow(void)
{
    enum { ROW = 2, NUMBER_COLUMN = 2, NUMBER_COLUMNS = 4, CHAPTER_COLUMN = 6, CHAPTER_COLUMNS = 24 };
    const Game *saved = MenuSavedGame(save_place);
    u8 design = saved != NULL ? saved->settings.window_design : 0;
    u8 palette = save_place + 1, look = LOOK_PAGE | (u8)(palette * LOOK_FIRST_PALETTE);
    int row = ROW + save_place * SLOT_ROWS;

    MenuWindow(menu_at(LAYER_2, CHAPTER_COLUMN, row), CHAPTER_COLUMNS, SLOT_ROWS, DESIGN_SET | design, look);
    MenuWindow(menu_at(LAYER_2, NUMBER_COLUMN, row), NUMBER_COLUMNS, SLOT_ROWS, DESIGN_SET | design, look);
    MenuWindowColours(design, palette);
}

/*
 * @routine C2:D131 MenuSlotDraw
 * WHAT IT DOES: Draws one place: its number, the chapter behind it, and its windows.
 */
static void MenuSlotDraw(void)
{
    enum { ROW = 3, COLUMN = 3 };
    int row = ROW + save_place * SLOT_ROWS;

    (void)MenuTextTilesPlace(menu_at(LAYER_3, COLUMN, row), number_tiles(), NUMBER_TILES, front_look);
    (void)MenuTextTilesPlace(menu_at(LAYER_3, 10, row), chapter_tiles(), 16, front_look);
    MenuSlotWindow();
}

/*
 * @routine C2:D10D MenuSlotsDraw
 * WHAT IT DOES: Draws the three places.
 */
void MenuSlotsDraw(void)
{
    for (save_place = 0; save_place < SAVED_PLACES; save_place++) {
        MenuSlotDraw();
    }
    save_place = 0;
}

/* ---- what a place holds ---- */

/* The era in which the game was saved, the time that was played, the money, and how often it was saved. With one mark
   of the story there is no money to be seen. */
static void draw_numbers(const Game *saved)
{
    enum { MOST_SAVES = 999, MONEY_MARK_AT = 0x190, NO_MONEY = 0x80 };
    enum { TIME_COLUMN = 8, TIME_ROW = 20, ERA_ROW = 17 };
    MenuPlace at = menu_at(LAYER_3, 4, ERA_ROW);
    u8 era = menu_place_eras[saved->arrival.place % PLACES_WITH_ERA], width;

    text_slot_money = (saved->story[MONEY_MARK_AT] & NO_MONEY) != 0 ? 0 : saved->money;
    text_slot_saves = saved->times_saved < MOST_SAVES ? saved->times_saved : MOST_SAVES;
    MenuCommandsRun(LIST_SLOT_NUMBERS);
    (void)MenuTimeWrite(menu_at(LAYER_1, TIME_COLUMN, TIME_ROW), &saved->time);

    width = MenuTextDraw(&menu_front_tiles, FRONT_ERA, 1, &menu_era_names, era);
    (void)MenuTextTilesPlace(at, FRONT_ERA, width, front_look);
}

/*
 * @routine C2:D466 MenuSlotMemberFace
 * WHAT IT DOES: Puts a member's small picture beside the name. Each of the three has a palette for it.
 */
static void MenuSlotMemberFace(MenuPlace at, unsigned member, u8 character)
{
    enum { FIRST_TILE = 0x1E0, TILES = 4, SIDE = 2, FIRST_PALETTE = 4, COLOURS = 16 };
    u8 palette = (u8)(FIRST_PALETTE + member);

    for (unsigned n = 0; n < TILES; n++) {
        menu_cells[at + n / SIDE * MENU_ROW + n % SIDE] =
            menu_cell((u16)(FIRST_TILE + character * TILES + n), palette * LOOK_FIRST_PALETTE);
    }
    MenuColours(palette * COLOURS, menu_small_picture_colours[character], COLOURS);
}

/*
 * @routine C2:D36C MenuSlotParty
 * WHAT IT DOES: Shows what a place holds: the game's numbers and era, and the three members with name, level and
 * points. While it is asked with which finished game a new one is to begin the numbers are left out, for the question
 * stands there. Nothing for a place without a game.
 */
void MenuSlotParty(void)
{
    enum { MEMBER_ROW = 16, MEMBER_ROWS = 3, PICTURE_COLUMN = 15 };
    const Game *saved = save_place < SAVED_PLACES ? MenuSavedGame(save_place) : NULL;
    int row = MEMBER_ROW;

    hit_points_look = 0;
    if (saved == NULL) {
        return;
    }
    if (!finished_game_asked) {
        draw_numbers(saved);
    }
    for (unsigned member = 0; member < PARTY; member++) {
        u8 character = saved->march[member];

        if (character >= CHARACTERS) {
            continue;
        }
        member_copy = saved->characters[character];
        memcpy(member_name, saved->names[character], sizeof member_name);
        menu_base = menu_at(LAYER_1, 0, row);
        MenuCommandsRun(LIST_SLOT_MEMBER);
        MenuSlotMemberFace(menu_at(LAYER_1, PICTURE_COLUMN, row + 1), member, character);
        row += MEMBER_ROWS;
    }
}
