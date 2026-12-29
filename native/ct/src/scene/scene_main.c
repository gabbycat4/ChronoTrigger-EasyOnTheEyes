/* scene_main.c: a scene from its first frame to its last: the door for the rest of the game, the set-up of each, and
   the work of a frame. */
#include <string.h>

#include "movie/movie.h"
#include "scene/scene.h"
#include "scene/scene_own.h"
#include "scene/scene_routines.h"
#include "scene/scene_state.h"
#include "scene/scene_video.h"
#include "sound/sound.h"
#include "system/language.h"
#include "system/system.h"

enum {
    FULL_LIGHT = 15,
    RESTART_BUTTONS = BUTTON_L | BUTTON_R | BUTTON_START | BUTTON_SELECT
};

bool scene_title_shows;
SceneResult scene_result;
u16 scene_number;
bool scene_over;
u8 scene_light;
u8 scene_fade_frames, scene_fade_left;
u8 scene_wipe_out;
u16 scene_frame;
Buttons scene_buttons;
bool scene_can_pause, scene_paused;
bool scene_no_restart;
u8 scene_music;
static u8 music_started;
static bool pause_button_held;

/* ---- music ---- */

/*
 * @routine 7E:375F SceneStartMusic
 * WHAT IT DOES: Starts a piece of music when a scene is set up.
 * HOW: Notes it both as wanted and as started, so that the frame's work does not start it again.
 */
void SceneStartMusic(u8 music)
{
    scene_music = music;
    music_started = music;
    SoundRequest(SOUND_SONG, music, 0xFF, 0xFF);
}

/*
 * @routine C3:09A4 SceneChangeMusic
 * WHAT IT DOES: Starts another piece of music when the scene has asked for one.
 */
static void change_music(void)
{
    if (!scene_request.without_sound && !(scene_number & SCENE_KEEPS_MUSIC) && scene_music != music_started) {
        SceneStartMusic(scene_music);
    }
}

/*
 * @routine 7E:3177 SceneStopSound
 * WHAT IT DOES: Silences music and sounds, unless the scene is to leave them alone.
 * HOW: The music is as fast and as high as written again, and the volume is full for what comes next.
 */
void SceneStopSound(void)
{
    if (scene_number & SCENE_KEEPS_MUSIC) {
        return;
    }
    SoundSendDirect(SOUND_TEMPO_AND_PITCH, 0, 0, 0);
    SoundSendDirect(SOUND_EFFECT_PITCH, 0, 0, 0);
    SoundSendDirect(SOUND_STOP_EFFECTS, 0, 0, 0);
    SoundSendDirect(SOUND_STOP_EFFECTS, 1, 0, 0);
    SoundSendDirect(SOUND_SONG_VOLUME, 0, SOUND_FULL, 0);
}

void SceneSound(u8 command, u8 value_1, u8 value_2, u8 value_3)
{
    if (!scene_request.without_sound) {
        SoundRequest(command, value_1, value_2, value_3);
    }
}

/* ---- the start ---- */

/*
 * @routine 7E:3063 SceneClearAll
 * WHAT IT DOES: Puts everything in order before a scene is set up.
 * HOW: A scene that keeps the old picture stops there; for the others the music is stopped, unless it is to stay, and
 * nothing is left on the screen.
 */
void SceneClearAll(void)
{
    scene_fade_frames = 4;
    scene_fade_left = 4;
    scene_can_pause = false;
    scene_paused = false;
    pause_button_held = false;
    scene_no_restart = false;
    scene_light = 0;
    scene_wipe_out = 0;
    scene_frame = 0;
    memset(scene_objects, 0, sizeof scene_objects);
    SceneNoTasks();
    SceneSpritesClear();
    if (scene_number & SCENE_KEEPS_PICTURE) {
        return;
    }
    if (!(scene_number & SCENE_KEEPS_MUSIC)) {
        scene_music = 0;
        SceneStopSound();
    }
    picture_reset();
    SceneVideoClear();
    SceneNoColourFades();
    if ((scene_number & SCENE_MASK) != SCENE_WARP) {    /* that one goes on with the colours of the place */
        memset(screen_colours, 0, sizeof screen_colours);
        memset(shown_colours, 0, sizeof shown_colours);
    }
    picture.sprite_small = 8;
    picture.sprite_large = 16;
}

/* Sets up the scene that was asked for: the places of the original's table. */
static void set_up(void)
{
    static void (*const starts[16])(void) = {
        SceneRaceLoad, SceneStaffPageSetUp, SceneTitleSetUp, SceneWarpSetUp,
        SceneTurningPictureSetUp, SceneWhirlStart, SceneCraftStart, SceneFutureSetUp,
        SceneFutureSetUp, SceneRaceLoad, SceneFlightStart, SceneFlightStart,
        SceneRollStartSlow, SceneRollStartFast, SceneFlightStart, SceneFlightStart
    };

    starts[scene_number & (COUNT(starts) - 1)]();
}

/* ---- the frame ---- */

/* The light of the picture; at 0 the original turned the screen off. */
static void show_light(u8 light)
{
    picture.brightness = light;
    picture.off = light == 0;
}

/*
 * @routine C3:0A8E SceneReadPads
 * WHAT IT DOES: Reads the pad, restarts the game on L, R, Start and Select, and pauses the race with Start.
 * HOW: The restart needs exactly those four buttons and can be switched off by the scene. Where the scene allows a
 * pause, each new press of Start turns it on or off, with a sound command for either.
 */
static void read_pads(void)
{
    bool start;

    scene_buttons = pad_held(0);
    if (scene_buttons == RESTART_BUTTONS && !scene_no_restart) {
        system_restart();
        return;
    }
    if (!scene_can_pause) {
        return;
    }
    start = (scene_buttons & BUTTON_START) != 0;
    if (start && !pause_button_held) {
        scene_paused = !scene_paused;
        if (scene_paused) {
            SoundSendDirect(SOUND_STOP_EFFECTS, 0, 0, 0);
        } else {
            SoundSendDirect(SOUND_EFFECT, 0x44, SOUND_MIDDLE, 0);
        }
    }
    pause_button_held = start;
}

/*
 * @routine C3:08B3 SceneFrameNmi
 * @routine C3:08D0 SceneFrameWork
 * WHAT IT DOES: The work of one frame of a scene: first the picture is given what the frame before has worked out, then
 * the moving things go on, and the music is changed if another is wanted.
 * HOW: A scene that is paused is seen at half its light, and nothing goes on in it.
 */
void SceneFrameWork(void)
{
    if (!scene_paused) {
        SceneRunBlankTasks();
    }
    show_light(scene_light);
    scene_frame++;
    read_pads();
    if (scene_paused) {
        show_light(scene_light >> 1);
    } else {
        SceneRunFrameTasks();
    }
    change_music();
}

/* The scene from its beginning. */
static void begin(void)
{
    scene_result = (SceneResult){ 0 };
    flight = (FlightState){ 0 };
    SceneClearAll();
    set_up();
    SceneSendColours();
    SceneFrameWork();
    scene_over = false;
    scene_paused = false;
}

/*
 * @routine C3:0000 SystemSceneStartEntry
 * @routine C3:0014 SystemSceneStart
 * @routine 7E:3000 SceneRun
 * WHAT IT DOES: Runs the scene that scene_request names from its first frame to its last.
 * HOW: Sets the scene up, does a first frame's work and lets the frame work go on until the end mark is set. Then the
 * light goes off and the music is stopped. The original started the field anew itself; here the caller goes on. The
 * title begins again when the player has chosen the other language. Behind the staff roll of the ending flight come the
 * two movies of the end, and then the flight's last picture stands again.
 */
Flow SceneRun(void)
{
    static const FrameWork frame_work = { .run = SceneFrameWork, .frames_late = 1 };
    enum { START, RUNS, MOVIE, MOVIE_AFTER, STANDS };
    FlowStep *step = FLOW_ENTER_PLAIN();

    switch (step->at) {
    case START:
        scene_number = scene_request.number;
        scene_title_shows = (scene_number & SCENE_MASK) == SCENE_TITLE;
        begin();
        (void)system_frame_work(&frame_work);
        step->at = RUNS;
        return flow_wait();
    case MOVIE:
        if (MoviePlay(MOVIE_ENDING) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        step->at = MOVIE_AFTER;
        // fall through
    case MOVIE_AFTER:
        if (MoviePlay(MOVIE_ENDING_LAST) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        step->at = STANDS;
        // fall through
    case STANDS:
    case RUNS:
        if (scene_title_shows && language_may_change()) {
            language_change();
            begin();
        }
        if (!scene_over) {
            if (step->at == RUNS && (flight.scene == SCENE_FLIGHT || flight.scene == SCENE_FLIGHT_SECOND)
                && FlightIsOver()) {
                step->at = MOVIE;
            }
            return flow_wait();
        }
    }
    (void)system_frame_work(NULL);
    scene_title_shows = false;
    show_light(0);
    picture_lines_off_all();
    SceneStopSound();
    scene_request.number = scene_number;
    scene_request.music = scene_music;
    return flow_done();
}
