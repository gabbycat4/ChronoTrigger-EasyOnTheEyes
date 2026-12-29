/* exchange_screen.c: the screen for changing the party that the game opens outside the menu: its steps, the song it
   plays, and the moving pattern behind it. */
#include "field/field.h"
#include "menu/menu_core.h"
#include "menu/menu_party.h"
#include "sound/sound.h"

enum { EXCHANGE_SONG = 0x3E };
enum { SONG_TURNED_DOWN = 1 };          /* a volume: at 0 the song would end */

/* What has become of the song that played as the screen was opened. It stays so until the song is given back. */
typedef enum SongState { SONG_PLAYS_ON, SONG_FADES, SONG_CHANGED } SongState;
static u8 song_state;                   /* SongState */
static u8 song_before;

/* ---- the song ---- */

/*
 * @routine C2:CBF7 MenuSongVolume
 * WHAT IT DOES: Has the song go to another volume, in so many of the sound program's steps.
 */
static void MenuSongVolume(u8 steps, u8 volume)
{
    SoundRequest(SOUND_SONG_VOLUME, steps, volume, 0);
}

/*
 * @routine C2:CB8B MenuExchangeSongStart
 * WHAT IT DOES: Turns the song that is playing down and has the screen's own song played after it, unless the story
 * forbids it or that song is on already.
 */
static void MenuExchangeSongStart(void)
{
    enum { SONG_STAYS = 0x40, STEPS = 8 };

    if (song_state == SONG_PLAYS_ON) {
        song_before = not_on_world_map ? game.song : game.travel.song;
        if ((game.story[STORY_SONG_FLAGS] & SONG_STAYS) != 0 || song_before == EXCHANGE_SONG) {
            return;
        }
        MenuSongVolume(STEPS, SONG_TURNED_DOWN);
        song_state = SONG_FADES;
    }
    if (song_state == SONG_FADES) {
        MenuTaskStart(SLOT_NUMBERS, TASK_EXCHANGE_SONG);
    }
}

/*
 * @routine C2:CBBF MenuExchangeSongTask
 * WHAT IT DOES: Task: plays the screen's own song as soon as the old one has faded, which is kept as it stands.
 */
Flow MenuExchangeSongTask(void)
{
    enum { STEPS = 1 };

    if (SoundFadeLeft() != 0) {
        return FLOW_WAITS;
    }
    SoundRequest(SOUND_SONG_KEEP, EXCHANGE_SONG, 0, 0);
    MenuSongVolume(STEPS, SOUND_FULL);
    song_state = SONG_CHANGED;
    return FLOW_DONE;
}

/*
 * @routine C2:CC0E MenuExchangeSongBack
 * WHAT IT DOES: Lets the screen go dark and gives the game its song back, if it was changed: the screen's own is turned
 * down meanwhile, then the old one goes on where it was, up to the volume it had.
 */
static Flow MenuExchangeSongBack(void)
{
    enum { BEGIN, DARKER, SILENT };
    enum { STEPS_DOWN = 8, STEPS_UP = 16 };
    FlowStep *step = FLOW_ENTER_PLAIN();

    switch (step->at) {
    case BEGIN:
        MenuTasksStop(SLOT_BIT(SLOT_FADE) | SLOT_BIT(SLOT_NUMBERS));
        if (song_state != SONG_PLAYS_ON) {
            MenuSongVolume(STEPS_DOWN, SONG_TURNED_DOWN);
        }
        step->at = DARKER;
        /* fall through */
    case DARKER:
        if (MenuFadeOut() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        step->at = SILENT;
        /* fall through */
    case SILENT:
        if (song_state == SONG_PLAYS_ON) {
            break;
        }
        if (SoundFadeLeft() != 0) {
            return flow_wait();
        }
        SoundRequest(SOUND_SONG_SECOND_PART, song_before, 0, 0);
        MenuSongVolume(STEPS_UP, FieldSongVolume());
        song_state = SONG_PLAYS_ON;
    }
    return flow_done();
}

/* ---- the steps ---- */

/*
 * @routine C2:C7AC MenuExchangeOpen
 * @routine C2:CE86 MenuExchangePatternLoad
 * @routine C2:CE9D MenuExchangePatternStart
 * WHAT IT DOES: Step 0 of the screen for changing the party: draws it, with the hand at the first member who can be
 * moved, sets the pattern behind it going, changes the song, and has the picture come up out of the dark. Whoever
 * opened it says whether only the active members are shown.
 */
Flow MenuExchangeOpen(void)
{
    active_members_only = member_row != 0;
    order_list_scroll = 0;
    MenuExchangeSongStart();
    MenuOrderDraw();
    MenuOrderFindPlace(0);
    MenuOrderOpen();
    MenuExchangeBackground();
    MenuTaskStart(SLOT_TEXT, TASK_EXCHANGE_PATTERN);
    MenuStartFadeIn();
    return FLOW_DONE;
}

/*
 * @routine C2:CECE MenuExchangePatternTask
 * WHAT IT DOES: Task: moves the pattern behind the screen for as long as the screen is open.
 */
Flow MenuExchangePatternTask(void)
{
    MenuExchangeWaves();
    return FLOW_WAITS;
}

/*
 * @routine C2:C7E0 MenuExchangeStep
 * WHAT IT DOES: Step 1 of the screen for changing the party: choosing the member to move, unless the member has to
 * stay, or giving the song back and leaving.
 */
Flow MenuExchangeStep(void)
{
    enum { ASK, MOVE, LEAVE };
    FlowStep *step = FLOW_ENTER_PLAIN();

    switch (step->at) {
    case ASK:
        MenuReadButtons();
        if ((menu_buttons & MENU_CONFIRM) != 0) {
            if ((order_place & ORDER_FIXED) == 0) {
                MenuOrderTake();
            }
            break;
        }
        step->at = (menu_buttons & MENU_CANCEL) != 0 ? LEAVE : MOVE;
        /* fall through */
    case MOVE:
    case LEAVE:
        if (step->at == MOVE) {
            if (MenuOrderMoveHand() == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            break;
        }
        if (MenuExchangeSongBack() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        menu_screen = SCREEN_LEAVE;
        menu_step = 0;
    }
    return flow_done();
}
