/* pause.c: the pause screen: when it opens and closes, moving about on it, and what choosing does (pause.h). */
#include "input/controls.h"
#include "input/touch.h"
#include "movie/movie.h"
#include "pause/pause.h"
#include "pause/pause_panel.h"
#include "scene/scene.h"
#include "sound/sound.h"
#include "sound/sound_state.h"
#include "system/quick_save.h"
#include "system/settings.h"
#include "system/system.h"

static bool open;
static bool drawn;                      /* it is over the picture */
static PauseShows shows;
static u8 held_before;                  /* PAUSE_ bits at the last update */
static bool mouse_before;
static u8 moves_wait;                   /* updates until a held direction moves on again */

/* ---- opening and closing ---- */

static bool mouse_held(const nshvc_input *input)
{
    return (input->pointer.buttons & 1) != 0;
}

/* A movie has the game's sound held for itself, so that it stays held when the pause is over (movie/movie.h). */
static void hold_sound(bool hold)
{
    SoundSendDirect(SOUND_PAUSE, hold || movie_shows(), 0, 0);
}

/* On a phone the controls come and go with a controller. What was chosen or asked for may be gone with them. */
static void follow_controllers(void)
{
    if (shows.page == PAGE_FIRST && !panel_offers(PAGE_FIRST, shows.chosen)) {
        shows.chosen = ITEM_RESUME;
        shows.asks_for_key = false;
    }
}

static void open_screen(const nshvc_input *input)
{
    open = true;
    shows = (PauseShows){ .chosen = ITEM_RESUME, .asks_again = ITEM_NONE };
    held_before = controls_screen_held();
    mouse_before = mouse_held(input);
    hold_sound(true);
}

/* What the player still holds is not for the game. */
static void close_screen(void)
{
    open = false;
    controls_let_go();
    hold_sound(false);
}

/* ---- moving ---- */

/* The directions that move the choice in this update: new ones at once, a held one again and again. */
static u8 moves_of(u8 held, u8 pressed)
{
    enum { FIRST_WAIT = 24, NEXT_WAIT = 6 };

    if ((pressed & PAUSE_DIRECTIONS) != 0) {
        moves_wait = FIRST_WAIT;
        return pressed & PAUSE_DIRECTIONS;
    }
    if ((held & PAUSE_DIRECTIONS) != 0) {
        moves_wait--;
        if (moves_wait == 0) {
            moves_wait = NEXT_WAIT;
            return held & PAUSE_DIRECTIONS;
        }
    }
    return 0;
}

static bool is_comfort(PauseItem item) { return item >= ITEM_COMFORT && item < ITEM_BACK; }

/* A row of the page Easy on the Eyes goes round through what there is to choose from. */
static void next_choice(PauseItem item, bool back)
{
    Comfort row = (Comfort)(item - ITEM_COMFORT);

    comfort_choose(row, comfort_of(row) + (back ? comfort_choices(row) - 1 : 1));
}

static void move(u8 moves)
{
    if (moves == 0) {
        return;
    }
    if (is_comfort(shows.chosen) && !(moves & (PAUSE_UP | PAUSE_DOWN))) {
        next_choice(shows.chosen, (moves & PAUSE_LEFT) != 0);
        return;
    }
    shows.asks_again = ITEM_NONE;
    shows.says = SAYS_NOTHING;
    shows.chosen = panel_next(shows.page, shows.chosen, moves);
}

/* ---- choosing ---- */

/* What cannot be undone asks to be chosen twice. */
static bool chosen_twice(PauseItem item)
{
    bool twice = shows.asks_again == item;

    shows.asks_again = item;
    return twice;
}

/* The controls have changed: what is held now may mean something else, and is not pressed anew by that. */
static void controls_changed(void)
{
    held_before = controls_screen_held();
    settings_save();
}

static void go_to(PausePage page, PauseItem chosen)
{
    shows.page = page;
    shows.chosen = chosen;
}

static PauseItem slot_item(unsigned slot) { return (PauseItem)(ITEM_SLOT + slot); }

static void make_quick_save(void)
{
    if (quick_save_make(shows.slot)) {
        go_to(PAGE_SAVED, ITEM_NONE);
    } else {
        go_to(PAGE_SAVE_LIST, slot_item(shows.slot));
        shows.says = SAYS_NOT_WRITTEN;
    }
}

/* The first empty one that has a number, or the one made last. */
static void list_to_save(void)
{
    unsigned slot = SLOT_FIRST;

    while (slot <= SLOT_LAST && quick_save_game(slot) != NULL) {
        slot++;
    }
    if (slot > SLOT_LAST) {
        slot = quick_save_newest() != SLOTS ? quick_save_newest() : SLOT_FIRST;
    }
    go_to(PAGE_SAVE_LIST, slot_item(slot));
}

static void list_to_load(void)
{
    unsigned newest = quick_save_newest();

    go_to(PAGE_LOAD_LIST, slot_item(newest != SLOTS ? newest : quick_save_can_load(SLOT_UNDO) ? (unsigned)SLOT_UNDO
                                                                                              : (unsigned)SLOT_QUICK));
}

/* Over an older one only when that has been shown and asked about. */
static void choose_slot(unsigned slot)
{
    shows.slot = (u8)slot;
    if (shows.page == PAGE_SAVE_LIST) {
        if (quick_save_game(slot) != NULL) {
            go_to(PAGE_SAVE, ITEM_YES);
        } else {
            make_quick_save();
        }
    } else if (quick_save_can_load(slot)) {
        go_to(PAGE_LOAD, ITEM_YES);
    } else {
        shows.says = quick_save_game(slot) == NULL ? SAYS_EMPTY : SAYS_OTHER_VERSION;
    }
}

/* From another page back to where the screen was. */
static void leave_page(void)
{
    switch (shows.page) {
    case PAGE_SAVE:
    case PAGE_SAVED:
        go_to(PAGE_SAVE_LIST, slot_item(shows.slot));
        break;
    case PAGE_LOAD:
        go_to(PAGE_LOAD_LIST, slot_item(shows.slot));
        break;
    default:
        go_to(PAGE_FIRST, shows.page == PAGE_SAVE_LIST ? ITEM_SAVE : shows.page == PAGE_LOAD_LIST ? ITEM_LOAD
                          : shows.page == PAGE_EYES ? ITEM_EYES : ITEM_RESUME);
        break;
    }
    shows.says = SAYS_NOTHING;
}

/* It is loaded while the sound still stands, which then goes on with the one that was loaded. A quick save made in
   a movie comes back into it. What is played now is kept, but at the title nothing is. */
static void answer_yes(void)
{
    if (shows.page == PAGE_SAVE) {
        make_quick_save();
    } else if (quick_save_load(shows.slot, !scene_title_shows)) {
        close_screen();
    } else {
        go_to(PAGE_LOAD_LIST, slot_item(shows.slot));
        shows.says = SAYS_NOT_LOADED;
    }
}

static void choose(PauseItem item)
{
    shows.chosen = item;
    shows.says = SAYS_NOTHING;
    if (item != ITEM_TITLE && item != ITEM_QUIT) {
        shows.asks_again = ITEM_NONE;
    }
    if (is_comfort(item)) {
        next_choice(item, false);
        return;
    }
    if (item >= ITEM_SLOT && item < ITEM_LIST_BACK) {
        choose_slot((unsigned)item - ITEM_SLOT);
        return;
    }
    switch (item) {
    case ITEM_RESUME:
        close_screen();
        break;
    case ITEM_DEFAULTS:
        controls_defaults();
        controls_changed();
        break;
    case ITEM_SAVE:
        list_to_save();
        break;
    case ITEM_LOAD:
        list_to_load();
        break;
    case ITEM_YES:
        answer_yes();
        break;
    case ITEM_NO:
    case ITEM_BACK:
    case ITEM_LIST_BACK:
        leave_page();
        break;
    case ITEM_WINDOW:
        settings_switch_full_screen();
        break;
    case ITEM_LANGUAGE:
        settings_switch_language();
        break;
    case ITEM_EYES:
        go_to(PAGE_EYES, ITEM_COMFORT);
        break;
    case ITEM_TITLE:
        if (chosen_twice(item)) {
            close_screen();
            system_restart();
        }
        break;
    case ITEM_QUIT:
        if (chosen_twice(item)) {
            nshvc_quit();
        }
        break;
    default:
        shows.asks_for_key = true;
        break;
    }
}

/* The chosen row waits: the next key or button is its own from now on. */
static void wait_for_key(bool clicked)
{
    u8 key;
    u16 control;

    if (clicked || controls_escape_pressed()) {
        shows.asks_for_key = false;
    } else if (controls_caught(&key, &control)) {
        if (key != 0) {
            controls_bind_key((Action)shows.chosen, key);
        } else {
            controls_bind_control((Action)shows.chosen, control);
        }
        shows.asks_for_key = false;
        controls_changed();
    }
}

/* ---- each update ---- */

static void run_screen(const nshvc_input *input)
{
    u8 held = controls_screen_held(), pressed = held & (u8)~held_before;
    bool clicked = mouse_held(input) && !mouse_before;
    float x = input->pointer.x, y = input->pointer.y;

    held_before = held;
    mouse_before = mouse_held(input);
    follow_controllers();
    if (!clicked) {
        clicked = touch_tapped(&x, &y);
    }
    if (shows.asks_for_key) {
        wait_for_key(clicked);
        return;
    }
    if (shows.page == PAGE_SAVED) {
        if (clicked || (pressed & (PAUSE_CHOOSE | PAUSE_BACK))) {
            leave_page();
        }
        return;
    }
    if (clicked) {
        PauseItem item = panel_item_at(shows.page, x, y);

        if (item != ITEM_NONE) {
            choose(item);
        }
        return;
    }
    if (pressed & PAUSE_BACK) {
        if (shows.page != PAGE_FIRST) {
            leave_page();
        } else if (shows.asks_again != ITEM_NONE) {
            shows.asks_again = ITEM_NONE;
        } else {
            close_screen();
        }
        return;
    }
    move(moves_of(held, pressed));
    if (pressed & PAUSE_CHOOSE) {
        choose(shows.chosen);
    }
}

/* ---- F5 and F6: the quick save and its load while the game is played ---- */

typedef enum AtOnce { DOES_NOTHING, SAVES, LOADS } AtOnce;
static AtOnce at_once;
/* The game stands still for the few updates that the sound program needs to put its copy aside: the load keeps what is
   played too. */
static u8 waited;                       /* updates */

static void go_on_at_once(void)
{
    enum { WAITS_MOST = 30 };

    if (!sound_state_ready() && waited < WAITS_MOST) {
        waited++;
        return;
    }
    if (at_once == SAVES) {
        panel_note(quick_save_make(SLOT_QUICK) ? "Saved" : "Not saved");
    } else {
        panel_note(quick_save_load(SLOT_QUICK, !scene_title_shows) ? "Loaded" : "Not loaded");
    }
    at_once = DOES_NOTHING;
    hold_sound(false);
}

static void begin_at_once(AtOnce what)
{
    if (what == LOADS && !quick_save_can_load(SLOT_QUICK)) {
        panel_note(quick_save_game(SLOT_QUICK) == NULL ? "Nothing saved" : "Older version");
        return;
    }
    at_once = what;
    waited = 0;
    hold_sound(true);
}

bool pause_update(const nshvc_input *input)
{
    if (at_once != DOES_NOTHING) {
        go_on_at_once();
        return true;
    }
    if (!open && controls_save_pressed() && !scene_title_shows) {
        begin_at_once(SAVES);
    } else if (!open && controls_load_pressed()) {
        begin_at_once(LOADS);
    }
    if (at_once != DOES_NOTHING) {
        return true;
    }
    if (open) {
        run_screen(input);
    } else if (controls_pause_pressed()) {
        open_screen(input);
    }
    return open;
}

bool pause_is_up(void)
{
    return open || at_once != DOES_NOTHING;
}

void pause_draw(void)
{
    panel_note_draw(open);
    if (open) {
        panel_show(&shows);
    } else if (drawn) {
        panel_hide();
    }
    drawn = open;
}
