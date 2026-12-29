/* pause_saved.c: the quick save as the menu shows a saved game (pause_saved.h). */
#include "pause/pause_saved.h"

/* ---- letters ---- */

/* The first letter of a row, by the menus' own columns and rows. */
static int at(int letters)
{
    return letters * LETTER_DOTS;
}

/* A word of the menus', in letter codes. */
typedef struct MenuWord { u8 count; u8 letters[7]; } MenuWord;
static const MenuWord word_time = { 4, { 0xB3, 0xA8, 0xAC, 0xA4 } };
static const MenuWord word_money = { 1, { 0xA6 } };
static const MenuWord word_saves = {
    7, { 0xB2, 0xBA, 0xCF, 0xBE, 0xFF, 0xEE, 0xFF }
};
static const MenuWord word_level = { 2, { 0xAB, 0xB5 } };
static const MenuWord word_hp = { 2, { 0xA7, 0xAF } };
static const MenuWord word_mp = { 2, { 0xAC, 0xAF } };

static void put_word(ArtScreen *screen, int column, int row, const MenuWord *word)
{
    art_codes(screen, at(column), at(row), word->letters, word->count, COLOUR_WHITE);
}

enum { BLANK = 0xFF, MOST_DIGITS = 7 };

/* A number with blanks before it, but always a last digit. */
static void put_number(ArtScreen *screen, int column, int row, u32 number, unsigned digits)
{
    const u8 zero = 0xD4;
    u8 codes[MOST_DIGITS];

    for (unsigned i = digits; i > 0; i--) {
        codes[i - 1] = number == 0 && i < digits ? BLANK : (u8)(zero + number % 10);
        number /= 10;
    }
    art_codes(screen, at(column), at(row), codes, digits, COLOUR_WHITE);
}

/* ---- the party ---- */

/* Before a game has begun the marching order means nothing yet, and nobody has any points. */
static bool is_there(const Game *saved, u8 member)
{
    return (member & NOBODY) == 0 && member < CHARACTERS && saved->characters[member].hp_most != 0;
}

/* A level of 99 is two stars, as the menus have it. */
static void put_level(ArtScreen *screen, int column, int row, u8 level)
{
    enum { MOST_LEVEL = 99, STAR = 0x2F };
    static const u8 stars[] = { STAR, STAR };

    if (level < MOST_LEVEL) {
        put_number(screen, column, row, level, 2);
    } else {
        art_codes(screen, at(column), at(row), stars, COUNT(stars), COLOUR_WHITE);
    }
}

static void put_member(ArtScreen *screen, const Game *saved, unsigned number, int row)
{
    enum { FACE = 15, NAME = 18, LEVEL_WORD = 24, HP_NUMBER = 20, SECOND_NUMBER = 27 };
    const Character *who = &saved->characters[number];
    const u8 *name = saved->names[number];
    unsigned letters = 0;

    while (letters < NAME_LETTERS - 1 && name[letters] != 0) {
        letters++;
    }
    art_face(screen, at(FACE), at(row), number);
    art_codes(screen, at(NAME), at(row), name, letters, COLOUR_WHITE);
    put_word(screen, LEVEL_WORD, row, &word_level);
    put_level(screen, SECOND_NUMBER, row, who->level);
    put_word(screen, NAME, row + 1, &word_hp);
    put_number(screen, HP_NUMBER, row + 1, who->hp, 3);
    put_word(screen, LEVEL_WORD, row + 1, &word_mp);
    put_number(screen, SECOND_NUMBER, row + 1, who->mp, 2);
}

static void put_party(ArtScreen *screen, const Game *saved)
{
    enum { FIRST_ROW = 17, ROWS_EACH = 3 };
    int row = FIRST_ROW;

    for (unsigned place = 0; place < PARTY; place++) {
        u8 member = saved->march[place];

        if (is_there(saved, member)) {
            put_member(screen, saved, member, row);
            row += ROWS_EACH;
        }
    }
}

/* ---- the game ---- */

/* The last one that has begun (MenuSlotChapter). */
static unsigned chapter_of(const Game *saved)
{
    unsigned chapter = PAUSE_CHAPTERS - 1;

    while (chapter > 0 && saved->story[STORY_PROGRESS] < pause_chapter_starts[chapter]) {
        chapter--;
    }
    return chapter;
}

/* From a hundred hours on the clock stands. */
static void put_time(ArtScreen *screen, int row, const PlayTime *time)
{
    enum { HOURS = 8, COLON = 10, MINUTES = 11, MOST_HOURS = 99, MOST_MINUTES = 59 };
    static const u8 colon = 0x2D;
    bool over = time->past_hundred_hours;

    put_number(screen, HOURS, row, over ? MOST_HOURS : time->hour_tens * 10u + time->hour_ones, 2);
    art_codes(screen, at(COLON), at(row), &colon, 1, COLOUR_WHITE);
    put_number(screen, MINUTES, row, over ? MOST_MINUTES : time->minute_tens * 10u + time->minute_ones, 2);
}

/* Which era the place is of, the time played, the money, and how often the game was saved. With one mark of the
   story the menu says that there is no money (MenuSlotKeep). */
static void put_figures(ArtScreen *screen, const Game *saved)
{
    enum { WORDS = 3, TIME_ROW = 20, MONEY_ROW = 22, SAVES_ROW = 24, MONEY = 5, MONEY_WORD = 12, SAVES = 10 };
    enum { ERA_X = 32, ERA_Y = 140, MOST_SAVES = 999 };
    enum { MONEY_MARK_AT = 0x190, NO_MONEY = 0x80 };
    u32 money = saved->story[MONEY_MARK_AT] & NO_MONEY ? 0 : saved->money;
    u8 era = pause_place_eras[saved->arrival.place % PAUSE_PLACES];

    art_story_name(screen, ERA_X, ERA_Y, pause_eras[era % PAUSE_ERAS]);
    put_word(screen, WORDS, TIME_ROW, &word_time);
    put_time(screen, TIME_ROW, &saved->time);
    put_number(screen, MONEY, MONEY_ROW, money, MOST_DIGITS);
    put_word(screen, MONEY_WORD, MONEY_ROW, &word_money);
    put_word(screen, WORDS, SAVES_ROW, &word_saves);
    put_number(screen, SAVES, SAVES_ROW, saved->times_saved > MOST_SAVES ? MOST_SAVES : saved->times_saved, 3);
}

/* ---- the question ---- */

/* The menu's own question with its answers, the like of it for loading, or that the game is saved. Its three lines are
   closer together than the answers. */
static void put_question(ArtScreen *screen, PausePage page)
{
    enum { LINES = 3, X = 188, Y = 60, DOWN = 12 };
    static const char *const lines[][LINES] = {
        [PAGE_SAVE] = { "Erase", "old", "save?" }, [PAGE_LOAD] = { "Load", "this", "save?" },
        [PAGE_SAVED] = { "Game", "saved.", "" }
    };

    for (int line = 0; line < LINES; line++) {
        art_text(screen, X, Y + line * DOWN, lines[page][line], COLOUR_WHITE);
    }
    if (page != PAGE_SAVED) {
        art_text(screen, SAVED_ANSWERS_X, SAVED_YES_Y, "Yes", COLOUR_WHITE);
        art_text(screen, SAVED_ANSWERS_X, SAVED_NO_Y, "No", COLOUR_WHITE);
    }
}

void saved_draw(ArtScreen *screen, const Game *saved, PausePage page)
{
    /* The chapter's, the question's, the figures' and the party's. The two at the foot are where the menu has them. */
    static const ArtBox boxes[] = { { 16, 16, 28, 4 }, { 176, 48, 8, 10 }, { 16, 128, 12, 10 }, { 112, 128, 16, 10 } };
    enum { CHAPTER_X = 64, CHAPTER_Y = 28 };
    static Game shown;

    if (saved == NULL) {
        return;
    }
    shown = *saved;
    for (unsigned i = 0; i < COUNT(boxes); i++) {
        art_window(screen, &boxes[i], shown.settings.window_design);
    }
    art_story_name(screen, CHAPTER_X, CHAPTER_Y, pause_chapters[chapter_of(&shown)]);
    put_figures(screen, &shown);
    put_party(screen, &shown);
    put_question(screen, page);
}
