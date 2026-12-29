/* menu_open.c: opening the menus and leaving them, the first set-up, who is with the party, and the menus in another
   language. */
#include <string.h>

#include "data/btlgfx_actions_tables.h"
#include "menu/menu_gear.h"
#include "menu/menu_party.h"
#include "menu/menu_saves.h"
#include "menu/menu_tech.h"
#include "menu/menu_touch.h"
#include "sound/sound.h"
#include "system/language.h"
#include "system/state.h"
#include "system/system.h"

u8 member_list[MARCHERS + 1], member_places[MARCHERS];
u8 party_count, members_count, members_shown_count;
u16 low_hit_points[CHARACTERS];
bool menu_question_open;

static const FrameWork menu_frame_work = { .run = MenuFrameWork, .frames_late = 0 };
static const FrameWork *callers_work;   /* whose the screen was */
STATE_LINK(callers_work);
static u8 opened_for;                   /* the shop, or who is to be named */
static bool menu_closed;                /* the picture is dark, and the caller goes on */
static MenuAnswer closed_with;

/* ---- who is with the party ---- */

/*
 * @routine C2:816A MenuListMembers
 * WHAT IT DOES: Lists who is with the party, without gaps: the active ones, then those who wait.
 */
void MenuListMembers(void)
{
    memset(member_list, LIST_END_OF_MEMBERS, sizeof member_list);
    party_count = 0;
    members_count = 0;
    for (u8 place = 0; place < MARCHERS; place++) {
        if (member_there(place)) {
            member_list[members_count] = game.march[place];
            member_places[members_count] = place;
            members_count++;
            party_count += place < PARTY;
        }
    }
}

/*
 * @routine C2:813C MenuCountLowHitPoints
 * WHAT IT DOES: Works out for every character below how many hit points the menus show them as few: a tenth of the
 * most.
 */
void MenuCountLowHitPoints(void)
{
    enum { TENTH = 10 };

    for (unsigned n = 0; n < CHARACTERS; n++) {
        low_hit_points[n] = game.characters[n].hp_most_with_gear / TENTH;
    }
}

/*
 * @routine C2:82E1 MenuMarkWornAccessories
 * WHAT IT DOES: Notes for the battles which of the five accessories somebody wears that bring a technique of three with
 * them, where those who have to do it together are there.
 */
void MenuMarkWornAccessories(void)
{
    enum { FIRST_OF_THEM = 0xAE, WORN = 0x80 };

    memset(game.accessories_worn, 0, sizeof game.accessories_worn);
    for (unsigned n = 0; n < CHARACTERS; n++) {
        unsigned which = (unsigned)game.characters[n].accessory - FIRST_OF_THEM;

        if (which < TRIPLES_WITH_STONES && triples_usable[which]) {
            game.accessories_worn[which] = WORN;
        }
    }
}

/*
 * @routine C2:834D MenuUpdateParty
 * WHAT IT DOES: Brings up to date what the rest of the game reads about the party after it was changed: the colours of
 * the active ones' weapons, the techniques they know, and the accessories they wear.
 */
void MenuUpdateParty(void)
{
    enum { WEAPON_COLOURS = 3, FIRST_COLOUR = 128 + 5 * 16 + 13, PALETTE = 16 };
    unsigned first = FIRST_COLOUR;

    for (unsigned place = 0; place < PARTY; place++) {
        if (member_there(place)) {
            memcpy(&screen_colours[first], weapon_colours[member_of(place)->weapon], WEAPON_COLOURS * sizeof(u16));
            first += PALETTE;
        }
    }
    MenuTriplesKnown();
    MenuMarkWornAccessories();
}

/* ---- opening ---- */

/*
 * @routine C2:8096 MenuSetUp
 * WHAT IT DOES: Gets everything ready that all menu screens share: the sound of the place falls silent but for its
 * song; then the picture, the saved games, the figures, and who is in the party with what.
 */
static void MenuSetUp(void)
{
    enum { NO_EFFECT = 0xFF, MIDDLE = 0x80, AT_ONCE = 1, FULL = 0xFF };

    SoundRequest(SOUND_EFFECT_SET, SOUND_SET_OF_PLACES, 0, 0);
    SoundRequest(SOUND_EFFECT, NO_EFFECT, MIDDLE, 0);
    SoundRequest(SOUND_EFFECT_LOWER, NO_EFFECT, MIDDLE, 0);
    SoundRequest(SOUND_EFFECT_VOLUME, AT_ONCE, FULL, 0);
    SoundRequest(SOUND_EFFECT_LOWER_VOLUME, AT_ONCE, FULL, 0);

    MenuTransfersReset();
    memset(hand_places, 0, sizeof hand_places);
    hand_place_count = 0;
    menu_cursor = 0;
    cursor_mirrored = cursor_hidden = cursor_stays = false;
    letter_look = 0;
    help_text_shown = 0;
    help_text_anew = true;
    menu_question_open = false;
    leave_button_held = false;
    buttons_asked = false;

    MenuLoadPictures();
    MenuSlotsRead();
    MenuHideSprites();
    MenuListMembers();
    MenuFiguresStart();
    MenuShowBagAgain();
    MenuBuildItemTables();
    MenuCountLowHitPoints();
    member_row = opened_for;
}

/*
 * The player has chosen the other language (system/language.h). The present step waits for the player and nothing is
 * half done, so the texts, the letters and the lists are found anew and the screen opens again; those that the first
 * screen leads to begin at that one.
 */
static void in_other_language(void)
{
    language_change();
    if (menu_screen <= SCREEN_SAVING) {
        menu_screen = SCREEN_MAIN;
    }
    MenuSetUp();
    MenuTasksBegin();
}

static void open_screen(MenuCode code)
{
    static const u8 screens[] = {
        [MENU_START] = SCREEN_FILES, [MENU_MAIN] = SCREEN_MAIN, [MENU_SHOP] = SCREEN_SHOP,
        [MENU_NAMING] = SCREEN_NAMING, [MENU_NEW_GAME_PLUS] = SCREEN_LEAVE,
        [MENU_EXCHANGE] = SCREEN_EXCHANGE, [MENU_SAVE] = SCREEN_SAVE_ALONE
    };

    menu_closed = false;
    callers_work = system_frame_work(&menu_frame_work);
    menu_screen = screens[code];
    MenuSetUp();
    MenuTouchOpen(true);
    play_time_stopped = false;
    MenuTasksBegin();
}

/* The first game of all begins at once, without a choice. */
static void begin_first_game(void)
{
    enum { GAME_BEGUN = 1 };

    MenuNewGameMemory();
    game.story[STORY_GAME] = GAME_BEGUN;
    saved_new_game_plus = false;
    saved_rounds = 0;
    saved_common_write();
    game.number_begun = menu_frame_count;
}

/*
 * @routine C2:800E MenuOpen
 * WHAT IT DOES: Opens the menus on the screen asked for, until they are closed; or begins a new game where nothing has
 * been saved yet.
 */
Flow MenuOpen(MenuCode code, u8 argument, MenuAnswer *answer)
{
    enum { BEGIN, OPEN };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == BEGIN) {
        if (code == MENU_START && game.story[STORY_GAME] == 0) {
            begin_first_game();
            *answer = MENU_GAME_BEGINS;
            return flow_done();
        }
        opened_for = argument;
        open_screen(code);
        step->at = OPEN;
    } else if (buttons_asked && !menu_question_open && language_may_change()) {
        in_other_language();
    }

    buttons_asked = false;
    MenuTasksTurn();
    if (menu_closed) {
        *answer = closed_with;
        MenuTouchOpen(false);
        picture_reset();
        (void)system_frame_work(callers_work);
        return flow_done();
    }
    MenuCommit();
    return flow_wait();
}

/* ---- leaving ---- */

/*
 * @routine C2:82B2 MenuLeave
 * WHAT IT DOES: Leaves the menus and goes back to whoever opened them. It is a step of the main task, and none comes
 * after it.
 */
static Flow leave_with(MenuAnswer answer)
{
    enum { BEGIN, FADING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    switch (step->at) {
    case BEGIN:
        MenuTasksStop(0xFF);
        MenuUpdateParty();
        step->at = FADING;
        /* fall through */
    case FADING:
        if (MenuFadeOut() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        closed_with = answer;
        menu_closed = true;
    }
    return flow_done();
}

Flow MenuLeave(void)
{
    return leave_with(MENU_CLOSED);
}

/*
 * @routine C2:8320 MenuLeaveToGame
 * WHAT IT DOES: Leaves the choice of saved games for the game, once one has been loaded or a new one begun.
 */
Flow MenuLeaveToGame(void)
{
    return leave_with(MENU_GAME_BEGINS);
}
