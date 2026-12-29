/*
 * pause_panel.c: the pause screen's windows over the picture (pause_panel.h). They are laid out as the settings of
 * the game's menu are, on the game's own screen of 256 by 224 dots, and drawn there anew each time (pause_art.h).
 * When that has changed, or the window has, it is made as large as the picture is shown, a dot as large as the
 * picture's, and laid over it. The picture itself stays as it is.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pause/pause_art.h"
#include "pause/pause_panel.h"
#include "pause/pause_saved.h"
#include "scene/scene.h"
#include "system/language.h"
#include "system/quick_save.h"
#include "system/settings.h"

/* ---- the texts ---- */

typedef struct Words { const char *english, *japanese; } Words;

static const char *in_words(const Words *of)
{
    return VER(of->english, of->japanese);
}

/* What stands in a list, in one line or two, and what the line at the foot says about it. */
enum { LABEL_LINES = 2 };
typedef struct ItemWords { Words label[LABEL_LINES], says; } ItemWords;

/* What an action does as the game is delivered. The settings of the game can give its work to another button. */
static const ItemWords item_words[ITEMS] = {
    [ACTION_UP] = { { { "Up", "うえ" } }, { "Move up", "うえへ" } },
    [ACTION_DOWN] = { { { "Down", "した" } }, { "Move down", "したへ" } },
    [ACTION_LEFT] = { { { "Left", "ひだり" } }, { "Move left", "ひだりへ" } },
    [ACTION_RIGHT] = { { { "Right", "みぎ" } }, { "Move right", "みぎへ" } },
    [ACTION_CONFIRM] = { { { "Confirm", "けってい" } }, { "Choose, talk, open", "きめる、はなす" } },
    [ACTION_CANCEL] = { { { "Cancel", "キャンセル" } }, { "Go back, hold to dash", "もどる、ダッシュ" } },
    [ACTION_MENU] = { { { "Menu", "メニュー" } }, { "Open the menu", "メニューをひらく" } },
    [ACTION_EXCHANGE] = { { { "Party", "いれかえ" } }, { "Who goes along, warp", "なかま、ワープ" } },
    [ACTION_PREVIOUS] = { { { "Back", "まえ" } }, { "Page back, flee", "まえのページ、にげる" } },
    [ACTION_NEXT] = { { { "Next", "つぎ" } }, { "Next page, flee", "つぎのページ、にげる" } },
    [ACTION_MAP] = { { { "Map", "マップ" } }, { "Map of the world", "ワールドマップ" } },
    [ACTION_PAUSE] = { { { "Pause", "ポーズ" } }, { "This screen", "このがめん" } },
    [ITEM_RESUME] = { { { "Resume", "つづける" } }, { "Back to the game", "ゲームにもどります" } },
    [ITEM_DEFAULTS] = {
        { { "Default", "そうさを" }, { "Controls", "もとにもどす" } },
        { "All controls as they were", "そうさをはじめのものにします" }
    },
    [ITEM_SAVE] = { { { "Save State", "クイックセーブ" } }, { "Save right here", "このばでセーブします" } },
    [ITEM_LOAD] = {
        { { "Load State", "クイックロード" } }, { "Go on from a save state", "クイックセーブからつづけます" }
    },
    [ITEM_WINDOW] = { { { "Fullscreen", "ぜんがめん" }, { "Windowed", "ウィンドウ" } }, { "Screen", "がめん" } },
    [ITEM_LANGUAGE] = { { { "English", "English" }, { "にほんご", "にほんご" } }, { "Language", "ことば" } },
    [ITEM_EYES] = { { { "Comfort", "Comfort" } }, { "Easy on the Eyes", "Easy on the Eyes" } },
    [ITEM_BACK] = { { { "Back", "もどる" } }, { "Back to the first page", "もどる" } },
    [ITEM_LIST_BACK] = { { { "Back", "もどる" } }, { "Back to the first page", "もどる" } },
    [ITEM_TITLE] = {
        { { "Quit to", "タイトルに" }, { "Title", "もどる" } },
        { "Unsaved progress is lost", "セーブしていないぶんはきえます" }
    },
    [ITEM_QUIT] = {
        { { "Quit Game", "ゲームをやめる" } }, { "Unsaved progress is lost", "セーブしていないぶんはきえます" }
    }
};
static const Words words[PAUSE_WORDS] = {
    [SAYS_NO_QUICK_SAVE] = { "No save state yet", "クイックセーブがありません" },
    [SAYS_EMPTY] = { "Nothing is saved here", "クイックセーブがありません" },
    [SAYS_OTHER_VERSION] = { "Older version: cannot be loaded", "べつのバージョンのセーブです" },
    [SAYS_NOT_WRITTEN] = { "Could not be saved", "セーブできませんでした" },
    [SAYS_NOT_LOADED] = { "Could not be loaded", "ロードできませんでした" }
};
static const Words text_press = { "Press a key or button", "キーかボタンをおしてください" };
static const Words text_press_button = { "Press a button", "ボタンをおしてください" };
static const Words text_really = { "Really?", "ほんとうに?" };
static const Words text_once_more = { "Choose it again to quit", "もういちどえらぶとやめます" };

/* Of the two in the label the first is in force, or the second; the others have a name. */
static bool is_choice(PauseItem item)
{
    return item == ITEM_WINDOW || item == ITEM_LANGUAGE;
}

static unsigned in_force(PauseItem item)
{
    return item == ITEM_WINDOW ? !settings_full_screen() : settings_japanese();
}

static unsigned label_lines(PauseItem item)
{
    return item_words[item].label[1].english != NULL ? 2 : 1;
}

/* ---- where everything is ---- */

/* The windows of the settings screen, each with a letter more to its side. */
static const ArtBox list_box = { 8, 16, 13, 20 }, rows_box = { 112, 16, 17, 20 }, foot_box = { 8, 176, 30, 4 };

/* In dots. The hand hangs over the window's edge, as in the game's own menus. */
enum {
    LIST_X = 24, FIRST_Y = 26, LINE_DOWN = 10, NAME_WIDE = 10 * LETTER_DOTS,
    LIST_APART = 3,                     /* between an item's last letters and the next one's */
    ROWS_X = 120, ROW_DOWN = 12, KEY_X = 184, KEY_LETTERS = 7, ROW_WIDE = KEY_X + KEY_LETTERS * LETTER_DOTS - ROWS_X,
    FOOT_X = 24, FOOT_Y = 188
};

/* The page Easy on the Eyes: a name, and what there is to choose from beside it. */
static const ArtBox eyes_box = { 8, 16, 30, 20 };
enum {
    EYES_X = 32, EYES_TITLE_Y = 28, EYES_FIRST_Y = 56, EYES_DOWN = 16, EYES_CHOICE_X = 128,
    EYES_WIDE = SCREEN_WIDTH - 24 - EYES_X
};
static const Words text_eyes_title = { "Easy on the Eyes", "Easy on the Eyes" };
/* The rows by Comfort: the name, what the line at the foot says of it, and the choices. */
enum { CHOICES_MOST = 4 };
static const struct { const char *name, *says, *choices[CHOICES_MOST]; } eyes_rows[COMFORTS] = {
    [COMFORT_FLASHES] = {
        "Flashes", "Critical, boss end:", { [FLASHES_CALM] = "Calm", [FLASHES_ORIGINAL] = "Original" }
    },
    [COMFORT_CAMERA] = {
        "Camera", "Starts and stops:",
        { [CAMERA_GENTLE] = "Gentle", [CAMERA_SOFT] = "Soft", [CAMERA_INSTANT] = "Instant" }
    },
    [COMFORT_SLANTS] = {
        "Diagonals", "Walking speed:", { [SLANTS_ORIGINAL] = "Original", [SLANTS_EVEN] = "Even" }
    },
    [COMFORT_SOFTENING] = {
        "Softening", "While standing still:",
        { [SOFTENING_MEDIUM] = "Medium", [SOFTENING_STRONG] = "Strong", [SOFTENING_OFF] = "Off", [SOFTENING_LIGHT] = "Light" }
    }
};

static bool is_comfort(PauseItem item) { return item >= ITEM_COMFORT && item < ITEM_BACK; }

static const char *eyes_choice(PauseItem item)
{
    Comfort row = (Comfort)(item - ITEM_COMFORT);

    return eyes_rows[row].choices[comfort_of(row)];
}

/* The two lists of the quick saves: what each is called, when it was made, the leader's level and the time played. */
static const ArtBox slots_box = { 8, 16, 30, 20 };
enum {
    SLOTS_X = 24, SLOTS_TITLE_Y = 24, SLOTS_FIRST_Y = 38, SLOTS_DOWN = 11, SLOTS_WIDE = 27 * LETTER_DOTS,
    SLOT_DATE_X = SLOTS_X + 5 * LETTER_DOTS, SLOT_LEVEL_X = SLOT_DATE_X + 13 * LETTER_DOTS,
    SLOT_TIME_X = SLOT_LEVEL_X + 3 * LETTER_DOTS
};

static bool is_slot(PauseItem item) { return item >= ITEM_SLOT && item < ITEM_LIST_BACK; }

/* Without the controls: one list in the middle, each item as high as a finger needs. */
enum {
    SHORT_ROWS = 3, SHORT_DOWN = SHORT_ROWS * LETTER_DOTS, SHORT_COLUMNS = 21, SHORT_BOX_X = 44, SHORT_X = 72,
    SHORT_WIDE = 17 * LETTER_DOTS, SHORT_MIDDLE = 96
};

bool panel_offers(PausePage page, PauseItem item)
{
    if (item == ITEM_YES || item == ITEM_NO) {
        return page == PAGE_SAVE || page == PAGE_LOAD;
    }
    if (is_comfort(item) || item == ITEM_BACK) {
        return page == PAGE_EYES;
    }
    if (is_slot(item) || item == ITEM_LIST_BACK) {      /* nobody saves over what a load has kept */
        return page == PAGE_LOAD_LIST || (page == PAGE_SAVE_LIST && item != (PauseItem)(ITEM_SLOT + SLOT_UNDO));
    }
    if (page != PAGE_FIRST || item == ITEM_NONE) {
        return false;
    }
    if ((unsigned)item < ACTIONS || item == ITEM_DEFAULTS) {
        return controls_can_change();
    }
    if (item == ITEM_WINDOW || item == ITEM_QUIT) {
        return settings_has_window();
    }
    /* at the title there is no game to save or to leave */
    return (item != ITEM_SAVE && item != ITEM_TITLE) || !scene_title_shows;
}

/* How many of the first page's list come before an item. */
static int short_line_of(unsigned item)
{
    int line = 0;

    for (unsigned before = ITEM_RESUME; before < item; before++) {
        line += panel_offers(PAGE_FIRST, (PauseItem)before);
    }
    return line;
}

static ArtBox short_box(void)
{
    int rows = short_line_of(ITEM_QUIT + 1) * SHORT_ROWS + 2;

    return (ArtBox){ SHORT_BOX_X, (s16)(SHORT_MIDDLE - rows * LETTER_DOTS / 2), SHORT_COLUMNS, (u8)rows };
}

/* An item's first letter, how many lines of letters it has, and what is touched for it. */
typedef struct Place { int x, y, wide, lines, above, high; } Place;

static Place short_place(PauseItem item)
{
    int first = short_box().y + 2 * LETTER_DOTS;    /* in the middle of its three rows */

    return (Place){ SHORT_X, first + short_line_of(item) * SHORT_DOWN, SHORT_WIDE, 1, LETTER_DOTS, SHORT_DOWN };
}

static Place list_place(PauseItem item)
{
    Place place = { LIST_X, FIRST_Y, NAME_WIDE, (int)label_lines(item), 2, 0 };

    for (unsigned before = ITEM_RESUME; before < item; before++) {
        if (panel_offers(PAGE_FIRST, (PauseItem)before)) {
            place.y += ((int)label_lines((PauseItem)before) - 1) * LINE_DOWN + LETTER_DOTS + LIST_APART;
        }
    }
    place.high = (place.lines - 1) * LINE_DOWN + LETTER_DOTS + LIST_APART;
    return place;
}

static Place item_place(PauseItem item)
{
    if (item == ITEM_YES || item == ITEM_NO) {
        return (Place){
            SAVED_ANSWERS_X, item == ITEM_YES ? SAVED_YES_Y : SAVED_NO_Y, 4 * LETTER_DOTS, 1, LETTER_DOTS / 2,
            SAVED_NO_Y - SAVED_YES_Y
        };
    }
    if (is_comfort(item) || item == ITEM_BACK) {
        return (Place){
            EYES_X, EYES_FIRST_Y + ((int)item - ITEM_COMFORT) * EYES_DOWN, EYES_WIDE, 1, LETTER_DOTS / 2, EYES_DOWN
        };
    }
    if (is_slot(item) || item == ITEM_LIST_BACK) {
        return (Place){ SLOTS_X, SLOTS_FIRST_Y + ((int)item - ITEM_SLOT) * SLOTS_DOWN, SLOTS_WIDE, 1, 2, SLOTS_DOWN };
    }
    if (!controls_can_change()) {
        return short_place(item);
    }
    if ((unsigned)item < ACTIONS) {
        return (Place){ ROWS_X, FIRST_Y + (int)item * ROW_DOWN, ROW_WIDE, 1, 2, ROW_DOWN };
    }
    return list_place(item);
}

/* The hand points at the middle of an item's lines. */
static int hand_line(PauseItem item)
{
    Place place = item_place(item);

    return place.y + (place.lines - 1) * LINE_DOWN / 2;
}

/* ---- going from one to the next ---- */

typedef struct Range { unsigned first, end; } Range;
static const Range rows_range = { 0, ACTIONS }, list_range = { ITEM_RESUME, ITEM_QUIT + 1 };
static const Range answers_range = { ITEM_YES, ITEM_NO + 1 }, eyes_range = { ITEM_COMFORT, ITEM_BACK + 1 };
static const Range slots_range = { ITEM_SLOT, ITEM_LIST_BACK + 1 };

static Range range_of(PauseItem item)
{
    return (unsigned)item < ACTIONS ? rows_range : item <= ITEM_QUIT ? list_range
           : item <= ITEM_NO ? answers_range : item <= ITEM_BACK ? eyes_range : slots_range;
}

static PauseItem next_in_list(PausePage page, PauseItem from, bool up)
{
    Range range = range_of(from);
    unsigned count = range.end - range.first, item = from;

    do {
        item = range.first + (item - range.first + (up ? count - 1 : 1)) % count;
    } while (item != from && !panel_offers(page, (PauseItem)item));
    return (PauseItem)item;
}

static PauseItem nearest_beside(PausePage page, PauseItem from)
{
    Range range = (unsigned)from < ACTIONS ? list_range : rows_range;
    PauseItem nearest = from;
    int line = hand_line(from), least = SCREEN_LINES;

    for (unsigned item = range.first; item < range.end && page == PAGE_FIRST; item++) {
        int away = panel_offers(page, (PauseItem)item) ? abs(hand_line((PauseItem)item) - line) : SCREEN_LINES;

        if (away < least) {
            least = away;
            nearest = (PauseItem)item;
        }
    }
    return nearest;
}

PauseItem panel_next(PausePage page, PauseItem from, u8 way)
{
    if (!panel_offers(page, from)) {
        return from;
    }
    return way & (PAUSE_UP | PAUSE_DOWN) ? next_in_list(page, from, way & PAUSE_UP) : nearest_beside(page, from);
}

/* Where the game's screen is in the window, and how large its dots are there, as in the picture (view.h): the 256 by
   224 of them fill a screen of 4 to 3. */
typedef struct Screen { float left, top, dot_wide, dot_high; } Screen;

static Screen find_screen(void)
{
    const float middle = 4.0f / 3.0f, dot_shape = middle * SCREEN_LINES / SCREEN_WIDTH;
    nshvc_display window = nshvc_display_info();
    float wide = (float)window.width, high = (float)window.height;
    Screen screen;

    if (wide >= high * middle) {
        screen.dot_high = high / SCREEN_LINES;
        screen.dot_wide = screen.dot_high * dot_shape;
    } else {
        screen.dot_wide = wide / SCREEN_WIDTH;
        screen.dot_high = screen.dot_wide / dot_shape;
    }
    screen.left = roundf((wide - screen.dot_wide * SCREEN_WIDTH) / 2);
    screen.top = roundf((high - screen.dot_high * SCREEN_LINES) / 2);
    return screen;
}

PauseItem panel_item_at(PausePage page, float x, float y)
{
    Screen screen = find_screen();
    int across, down;

    if (screen.dot_wide <= 0 || screen.dot_high <= 0) {
        return ITEM_NONE;
    }
    across = (int)floorf((x - screen.left) / screen.dot_wide);
    down = (int)floorf((y - screen.top) / screen.dot_high);
    for (unsigned item = 0; item < ITEMS; item++) {
        Place place;

        if (!panel_offers(page, (PauseItem)item)) {
            continue;
        }
        place = item_place((PauseItem)item);
        if (across >= place.x - ART_HAND && across < place.x + place.wide && down >= place.y - place.above
            && down < place.y - place.above + place.high) {
            return (PauseItem)item;
        }
    }
    return ITEM_NONE;
}

/* ---- drawing ---- */

enum { KEY_TEXT = 32 };

static bool is_plain(const char *text)
{
    while (*text > 0 && *text < 0x7F) {
        text++;
    }
    return *text == '\0';
}

/* The whole name of the key or the button. One that the game has no letters for goes by its number. */
static void key_name(Action action, char text[KEY_TEXT])
{
    controls_name(action, text, KEY_TEXT);
    if (is_plain(text) && art_has_letters(text)) {
        return;
    }
    if (controls_controller() == NO_CONTROLLER) {
        snprintf(text, KEY_TEXT, "Key %u", (unsigned)bindings.keys[action]);
    } else {
        unsigned number = 1;

        while (bindings.controls[action] >> number != 0) {
            number++;
        }
        snprintf(text, KEY_TEXT, "No. %u", number);
    }
}

/* A name for the row. In one that is too long the words that every button has are left out, "A" for "A Button" and "Up"
   for "D-pad Up", and "Left" and "Right" before another word are a letter. What is still too long ends with a dot. The
   line at the foot has the whole name. */
static void shorten(char text[KEY_TEXT])
{
    static const struct { const char *begins, *as; } shorter[] = {
        { "Button ", "No. " }, { "D-pad ", "" }, { "D-Pad ", "" }, { "DPad ", "" }, { "Direction Pad ", "" },
        { "Directional Pad ", "" }, { "Left ", "L " }, { "Right ", "R " }
    };
    static const char last_word[] = " Button";
    char whole[KEY_TEXT];
    size_t letters = strlen(text), last = sizeof last_word - 1;

    if (letters > KEY_LETTERS && strcmp(text + letters - last, last_word) == 0) {
        letters -= last;
        text[letters] = '\0';
    }
    for (unsigned n = 0; n < COUNT(shorter) && strlen(text) > KEY_LETTERS; n++) {
        size_t begins = strlen(shorter[n].begins);

        if (strncmp(text, shorter[n].begins, begins) == 0) {
            memcpy(whole, text, sizeof whole);
            snprintf(text, KEY_TEXT, "%s%s", shorter[n].as, whole + begins);
        }
    }
    if (strlen(text) > KEY_LETTERS) {
        text[KEY_LETTERS - 1] = '.';
        text[KEY_LETTERS] = '\0';
    }
}

static void draw_row(ArtScreen *screen, Action action, const PauseShows *shows)
{
    Place place = item_place((PauseItem)action);
    char key[KEY_TEXT];

    key_name(action, key);
    shorten(key);
    if (shows->asks_for_key && shows->chosen == (PauseItem)action) {
        snprintf(key, sizeof key, "...");
    }
    art_text(screen, place.x, place.y, in_words(&item_words[action].label[0]), COLOUR_WHITE);
    art_text(screen, KEY_X, place.y, key, COLOUR_WHITE);
}

static bool any_to_load(void) { return quick_save_newest() != SLOTS || quick_save_can_load(SLOT_UNDO); }

/* Of two things to choose from the one in force is white and the other dim, as in the game's settings. */
static PauseColour label_colour(PauseItem item, unsigned line)
{
    if (is_choice(item)) {
        return line == in_force(item) ? COLOUR_WHITE : COLOUR_DIM;
    }
    return item == ITEM_LOAD && !any_to_load() ? COLOUR_DIM : COLOUR_WHITE;
}

/* The second line of a label is below the first, or behind it where there is room. */
static void draw_item(ArtScreen *screen, PauseItem item, const PauseShows *shows)
{
    Place place = item_place(item);
    int x = place.x, y = place.y;

    if (shows->asks_again == item) {
        art_text(screen, x, y, in_words(&text_really), COLOUR_WHITE);
        return;
    }
    for (unsigned line = 0; line < label_lines(item); line++) {
        const char *text = in_words(&item_words[item].label[line]);

        art_text(screen, x, y, text, label_colour(item, line));
        if (place.lines > 1) {
            y += LINE_DOWN;
        } else {
            x += (int)(art_letters(text) + 1) * LETTER_DOTS;
        }
    }
}

/* What the line at the foot says of a quick save. */
static const char *slot_says(PausePage page, unsigned slot)
{
    static const char *const loads[] = {
        [SLOT_EMPTY] = "Nothing is saved here", [SLOT_EXACT] = "Goes on from this very moment",
        [SLOT_PLACE] = "Goes on from this place", [SLOT_LOST] = "Older version: cannot be loaded"
    };

    if (page == PAGE_SAVE_LIST) {
        return quick_save_kind(slot) == SLOT_EMPTY ? "Save here" : "Save over this one";
    }
    return loads[quick_save_kind(slot)];
}

/* What the item is that the hand is on, and how it stands, as the settings say it: the name in white, the rest in
   yellow. In Japanese they have both in white. */
static void draw_foot(ArtScreen *screen, const PauseShows *shows)
{
    enum { APART = 8 };
    const char *says = is_comfort(shows->chosen) ? eyes_rows[shows->chosen - ITEM_COMFORT].says
                     : is_slot(shows->chosen) ? slot_says(shows->page, (unsigned)shows->chosen - ITEM_SLOT)
                                              : in_words(&item_words[shows->chosen].says);
    char key[KEY_TEXT] = "";
    const char *stands = key;
    int x;

    if (shows->asks_for_key) {
        says = in_words(settings_has_window() ? &text_press : &text_press_button);
    } else if (shows->says != SAYS_NOTHING) {
        says = in_words(&words[shows->says]);
    } else if (shows->asks_again != ITEM_NONE) {
        says = in_words(&text_once_more);
    } else if ((unsigned)shows->chosen < ACTIONS) {
        key_name((Action)shows->chosen, key);
    } else if (is_comfort(shows->chosen)) {
        stands = eyes_choice(shows->chosen);
    } else if (is_choice(shows->chosen)) {
        stands = in_words(&item_words[shows->chosen].label[in_force(shows->chosen)]);
    }
    art_window(screen, &foot_box, game.settings.window_design);
    x = art_text_large(screen, FOOT_X, FOOT_Y, says, COLOUR_LARGE);
    art_text_large(screen, x + APART, FOOT_Y, stands, VER(COLOUR_YELLOW, COLOUR_LARGE));
}

static void draw_first_page(ArtScreen *screen, const PauseShows *shows)
{
    if (controls_can_change()) {
        art_window(screen, &list_box, game.settings.window_design);
        art_window(screen, &rows_box, game.settings.window_design);
        for (unsigned action = 0; action < ACTIONS; action++) {
            draw_row(screen, (Action)action, shows);
        }
    } else {
        ArtBox box = short_box();

        art_window(screen, &box, game.settings.window_design);
    }
    for (unsigned item = ITEM_RESUME; item <= ITEM_QUIT; item++) {
        if (panel_offers(PAGE_FIRST, (PauseItem)item)) {
            draw_item(screen, (PauseItem)item, shows);
        }
    }
    draw_foot(screen, shows);
}

static void draw_eyes(ArtScreen *screen, const PauseShows *shows)
{
    art_window(screen, &eyes_box, game.settings.window_design);
    art_text_large(screen, EYES_X, EYES_TITLE_Y, in_words(&text_eyes_title), COLOUR_LARGE);
    for (unsigned item = ITEM_COMFORT; item < ITEM_BACK; item++) {
        int y = item_place((PauseItem)item).y;

        art_text(screen, EYES_X, y, eyes_rows[item - ITEM_COMFORT].name, COLOUR_WHITE);
        art_text(screen, EYES_CHOICE_X, y, eyes_choice((PauseItem)item), COLOUR_WHITE);
    }
    draw_item(screen, ITEM_BACK, shows);
    draw_foot(screen, shows);
}

/* A green one goes on from its very moment, a yellow one from its place, and a dim one cannot be loaded. */
static void draw_slot(ArtScreen *screen, unsigned slot, int y)
{
    static const PauseColour colours[] = {
        [SLOT_EMPTY] = COLOUR_DIM, [SLOT_EXACT] = COLOUR_GREEN, [SLOT_PLACE] = COLOUR_YELLOW, [SLOT_LOST] = COLOUR_DIM
    };
    enum { TEXT = 24, MOST_HOURS = 99, MOST_MINUTES = 59 };
    const Game *saved = quick_save_game(slot);
    PauseColour colour = colours[quick_save_kind(slot)];
    char text[TEXT];

    snprintf(text, sizeof text, slot == SLOT_QUICK ? "F5" : slot == SLOT_UNDO ? "Undo" : "%u", slot);
    art_text(screen, SLOTS_X, y, text, COLOUR_WHITE);
    if (saved == NULL) {
        art_text(screen, SLOT_DATE_X, y, "Empty", COLOUR_DIM);
        return;
    }
    art_text(screen, SLOT_DATE_X, y, quick_save_date(slot, text) ? text : "No date", colour);
    if ((saved->march[0] & NOBODY) == 0 && saved->march[0] < CHARACTERS) {
        snprintf(text, sizeof text, "%2u", (unsigned)saved->characters[saved->march[0]].level % 100);
        art_text(screen, SLOT_LEVEL_X, y, text, colour);
    }
    if (saved->time.past_hundred_hours) {
        snprintf(text, sizeof text, "%d:%d", MOST_HOURS, MOST_MINUTES);
    } else {
        snprintf(text, sizeof text, "%u%u:%u%u", saved->time.hour_tens % 10u, saved->time.hour_ones % 10u,
                 saved->time.minute_tens % 10u, saved->time.minute_ones % 10u);
    }
    art_text(screen, SLOT_TIME_X, y, text, colour);
}

static void draw_slots(ArtScreen *screen, const PauseShows *shows)
{
    art_window(screen, &slots_box, game.settings.window_design);
    art_text(screen, SLOTS_X, SLOTS_TITLE_Y, shows->page == PAGE_SAVE_LIST ? "Save State" : "Load State", COLOUR_WHITE);
    art_text(screen, SLOT_LEVEL_X, SLOTS_TITLE_Y, "Lv", COLOUR_WHITE);
    art_text(screen, SLOT_TIME_X, SLOTS_TITLE_Y, "Time", COLOUR_WHITE);
    for (unsigned slot = 0; slot < SLOTS; slot++) {
        PauseItem item = (PauseItem)(ITEM_SLOT + slot);

        if (panel_offers(shows->page, item)) {
            draw_slot(screen, slot, item_place(item).y);
        }
    }
    draw_item(screen, ITEM_LIST_BACK, shows);
    draw_foot(screen, shows);
}

static void draw_screen(ArtScreen *screen, const PauseShows *shows)
{
    art_clear(screen);
    if (shows->page == PAGE_FIRST) {
        draw_first_page(screen, shows);
    } else if (shows->page == PAGE_EYES) {
        draw_eyes(screen, shows);
    } else if (shows->page == PAGE_SAVE_LIST || shows->page == PAGE_LOAD_LIST) {
        draw_slots(screen, shows);
    } else {
        saved_draw(screen, quick_save_game(shows->slot), shows->page);
    }
    if (panel_offers(shows->page, shows->chosen)) {
        art_hand(screen, item_place(shows->chosen).x, hand_line(shows->chosen));
    }
}

/* ---- over the picture ---- */

enum { OVERLAY = 1 };                   /* the one before is the picture's (video/picture_lines.h) */
static nshvc_image image;               /* a pixel to each of the window's; what is not used is see-through */
static u32 image_wide, image_high;
static u32 *pixels;
static ArtScreen shown;                 /* what the image holds, */
static Screen shown_at;                 /* and how large */

/* An image at least so large. A larger one is made in steps, so that a window drawn larger does not need many. */
static bool image_fits(u32 wide, u32 high)
{
    enum { STEP = 512 };

    if (wide > image_wide || high > image_high) {
        u32 new_wide = (wide > image_wide ? wide : image_wide) + STEP - 1;
        u32 new_high = (high > image_high ? high : image_high) + STEP - 1;
        nshvc_image larger;

        new_wide -= new_wide % STEP;
        new_high -= new_high % STEP;
        larger = nshvc_image_create(new_wide, new_high, NSHVC_IMAGE_RGBA);
        if (larger.id == 0) {
            return false;
        }
        free(pixels);
        pixels = calloc((size_t)new_wide * new_high, sizeof *pixels);
        image = larger;
        image_wide = pixels != NULL ? new_wide : 0;
        image_high = pixels != NULL ? new_high : 0;
        shown_at = (Screen){ 0 };       /* it holds nothing yet */
    }
    return pixels != NULL;
}

/* Every pixel is the dot it lies in, with nothing mixed in between. */
static void enlarge(const ArtScreen *screen, const Screen *at, u32 wide, u32 high)
{
    memset(pixels, 0, (size_t)image_wide * image_high * sizeof *pixels);
    for (u32 y = 0; y < high; y++) {
        u32 *line = &pixels[(size_t)y * image_wide];
        unsigned row = (unsigned)(((float)y + 0.5f) / at->dot_high);

        for (u32 x = 0; x < wide; x++) {
            unsigned column = (unsigned)(((float)x + 0.5f) / at->dot_wide);

            if (row < SCREEN_LINES && column < SCREEN_WIDTH) {
                line[x] = screen->dots[row][column];
            }
        }
    }
    nshvc_image_write(image, pixels);
}

void panel_show(const PauseShows *shows)
{
    static ArtScreen drawn;
    Screen at = find_screen();
    bool before;
    u32 wide = (u32)ceilf(at.dot_wide * SCREEN_WIDTH), high = (u32)ceilf(at.dot_high * SCREEN_LINES);

    if (wide == 0 || high == 0 || !image_fits(wide, high)) {
        return;
    }
    /* The language chosen here is seen here at once; the game behind may take a moment. */
    before = language_show(settings_japanese());
    draw_screen(&drawn, shows);
    (void)language_show(before);
    if (memcmp(&drawn, &shown, sizeof drawn) != 0 || memcmp(&at, &shown_at, sizeof at) != 0) {
        enlarge(&drawn, &at, wide, high);
        shown = drawn;
        shown_at = at;
    }
    nshvc_overlay_set(OVERLAY, image,
                      (const float[]){ at.left, at.top, at.left + (float)image_wide, at.top, at.left,
                                       at.top + (float)image_high }, 1);
}

void panel_hide(void)
{
    nshvc_overlay_set(OVERLAY, (nshvc_image){ 0 }, NULL, 0);
}

/* ---- a note over the game ---- */

enum { NOTE_OVERLAY = NSHVC_OVERLAYS - 1, NOTE_LETTERS = 24 };
/* In updates, of which there are 60 a second. */
enum { NOTE_COMES = 12, NOTE_GOES = 36, NOTE_STAYS = 120 };

static struct {
    char text[NOTE_LETTERS + 1];
    u64 since;
    bool on, made;                      /* its picture is made with the first one that shows it */
    nshvc_image image;
    u32 wide, high;                     /* the image's pixels */
} note;

void panel_note(const char *text)
{
    snprintf(note.text, sizeof note.text, "%s", text);
    note.since = nshvc_updates();
    note.on = true;
    note.made = false;
}

static bool make_note(const Screen *at)
{
    static ArtScreen drawn;
    ArtBox box = { 0, 0, (u8)(art_letters(note.text) + 4), 4 };
    u32 wide = (u32)ceilf(at->dot_wide * (float)(box.columns * LETTER_DOTS));
    u32 high = (u32)ceilf(at->dot_high * (float)(box.rows * LETTER_DOTS));
    u32 *dots;

    if (wide == 0 || high == 0) {
        return false;
    }
    if (note.image.id == 0 || wide != note.wide || high != note.high) {
        nshvc_image image = nshvc_image_create(wide, high, NSHVC_IMAGE_RGBA);

        if (image.id == 0) {
            return false;
        }
        note.image = image;
        note.wide = wide;
        note.high = high;
    }
    dots = malloc((size_t)wide * high * sizeof *dots);
    if (dots == NULL) {
        return false;
    }
    art_clear(&drawn);
    art_window(&drawn, &box, game.settings.window_design);
    art_text(&drawn, 2 * LETTER_DOTS, 3 * LETTER_DOTS / 2, note.text, COLOUR_WHITE);
    for (u32 y = 0; y < high; y++) {
        for (u32 x = 0; x < wide; x++) {
            unsigned row = (unsigned)(((float)y + 0.5f) / at->dot_high), column = (unsigned)(((float)x + 0.5f) / at->dot_wide);

            dots[(size_t)y * wide + x] = row < SCREEN_LINES && column < SCREEN_WIDTH ? drawn.dots[row][column] : 0;
        }
    }
    nshvc_image_write(note.image, dots);
    free(dots);
    return true;
}

void panel_note_draw(bool hidden)
{
    enum { ASIDE = 8, DOWN = 72 };      /* from the window's own edge, and below a battle's windows */
    Screen at = find_screen();
    float left = roundf(at.dot_wide * ASIDE), top = at.top + roundf(at.dot_high * DOWN), alpha;
    u64 age = nshvc_updates() - note.since;

    if (!note.on) {
        return;
    }
    if (hidden || age >= NOTE_COMES + NOTE_STAYS + NOTE_GOES || (!note.made && !make_note(&at))) {
        note.on = false;
        nshvc_overlay_set(NOTE_OVERLAY, (nshvc_image){ 0 }, NULL, 0);
        return;
    }
    note.made = true;
    alpha = age < NOTE_COMES ? (float)(age + 1) / NOTE_COMES
          : age < NOTE_COMES + NOTE_STAYS ? 1 : (float)(NOTE_COMES + NOTE_STAYS + NOTE_GOES - age) / NOTE_GOES;
    nshvc_overlay_set(NOTE_OVERLAY, note.image, (const float[]){ left, top, left + (float)note.wide, top, left,
                                                                 top + (float)note.high }, alpha > 1 ? 1 : alpha);
}
