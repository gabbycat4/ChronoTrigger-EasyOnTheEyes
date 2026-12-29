/* movie.c: which movie shows, how far it is, and what ends it. */
#include "input/pads.h"
#include "movie/movie.h"
#include "sound/sound.h"
#include "system/game.h"
#include "system/state.h"
#include "system/system.h"
#include "video/picture.h"

/* How many frames each has. */
static const u16 frames_of[MOVIES] = {
    [MOVIE_OPENING] = 2345,
    [MOVIE_ROBO] = 335,
    [MOVIE_REPTITES] = 545,
    [MOVIE_MASAMUNE] = 965,
    [MOVIE_MAGUS] = 695,
    [MOVIE_DACTYLS] = 530,
    [MOVIE_EPOCH] = 350,
    [MOVIE_OCEAN_PALACE] = 785,
    [MOVIE_ENDING] = 2390,
    [MOVIE_ENDING_LAST] = 470
};

MovieShown movie_shown;

/* The byte of the story that counts the scenes which the title runs by itself, while it is left alone; 0 in a game. */
enum { STORY_TITLE_SCENES = 0x062 };

/* Whose work of each frame rests while a movie shows. */
static const FrameWork *callers_work;
STATE_LINK(callers_work);

bool movie_shows(void)
{
    return movie_shown.movie != MOVIE_NONE;
}

void movie_off(void)
{
    if (movie_shows()) {
        movie_shown = (MovieShown){ .movie = MOVIE_NONE };
        SoundSendDirect(SOUND_PAUSE, 0, 0, 0);
    }
}

u32 movie_frame_due(void)
{
    u32 due = movie_shown.at / UPDATES_A_FRAME, last = frames_of[movie_shown.movie];

    return due < last ? due : last;
}

TouchGame MovieTouchGame(void)
{
    return (TouchGame){ .layout = TOUCH_TALK, .spots = SPOT_BIT(SPOT_NEXT) };
}

/* The title's own round of scenes goes through some of the places where a movie belongs in the story. */
static bool belongs_here(Movie movie)
{
    return movie == MOVIE_OPENING || game.story[STORY_TITLE_SCENES] == 0;
}

static bool ends_the_game(Movie movie)
{
    return movie == MOVIE_ENDING || movie == MOVIE_ENDING_LAST;
}

/*
 * WHAT IT DOES: A movie from its first frame to the end of its last. When it is skipped it goes on while the picture
 * and the sound fade out. A button that is held from before does not skip it.
 * HOW: The caller's frame work rests from the beginning to the end, so its picture stands. Only the light on it
 * changes, a step a frame, and is given back as it was. The music is held where it is, and goes on from there.
 */
Flow MoviePlay(Movie movie)
{
    enum { START, DARKENS, SHOWING, LIGHTENS };
    struct {
        Buttons held;                   /* the buttons of the frame before */
        u8 brightness;                  /* the caller's */
        u8 shown;                       /* a Movie */
    } *k;
    FlowStep *step = FLOW_ENTER(k);
    Buttons held = pad_held(0), pressed = held & (Buttons)~k->held;

    k->held = held;
    switch (step->at) {
    case START:
        k->shown = (u8)movie;
        if (!belongs_here(movie) || !movie_is_there(k->shown)) {
            return flow_done();
        }
        callers_work = system_frame_work(NULL);
        k->brightness = picture.brightness;
        step->at = DARKENS;
        // fall through
    case DARKENS:
        if (!picture.off && picture.brightness != 0) {
            picture.brightness--;
            return flow_wait();
        }
        if (ends_the_game(movie)) {
            SoundRequest(SOUND_STOP_ALL, 0, 0, 0);
        }
        SoundSendDirect(SOUND_PAUSE, 1, 0, 0);
        movie_shown = (MovieShown){ .movie = k->shown };
        step->at = SHOWING;
        return flow_wait();
    case SHOWING:
        movie_shown.at++;
        if (movie_shown.faded != 0 || (pressed & BUTTON_A) != 0) {
            movie_shown.faded++;
        }
        if (movie_shown.at < (frames_of[k->shown] + 1u) * UPDATES_A_FRAME && movie_shown.faded <= FADE_UPDATES) {
            return flow_wait();
        }
        movie_off();
        step->at = LIGHTENS;
        // fall through
    case LIGHTENS:
        if (!picture.off && picture.brightness < k->brightness) {
            picture.brightness++;
            return flow_wait();
        }
        picture.brightness = k->brightness;
        system_frame_work(callers_work);
    }
    return flow_done();
}
