/*
 * event_movies.c: the movies that belong into a place (docs/ct/native/MOVIES.md). The scripts have no command for them,
 * so each is known by the command it comes in front of: the place and the position in its script.
 */
#include "field/field_events.h"
#include "field/field_frame.h"
#include "movie/movie.h"

typedef struct PlaceMovie {
    u16 place;
    u16 at;                             /* in script_data */
    u8 movie;                           /* Movie */
    bool in_the_dark;                   /* the fade that has begun ends first */
} PlaceMovie;

static const PlaceMovie place_movies[] = {
    { 0x1B1, 0x005F, MOVIE_OPENING, false },
    { 0x0E2, 0x0C67, MOVIE_ROBO, false },
    { 0x111, 0x0527, MOVIE_REPTITES, false },
    { 0x0A3, 0x0437, MOVIE_MASAMUNE, false },
    { 0x0AC, 0x04E8, MOVIE_MAGUS, false },
    { 0x127, 0x02D7, MOVIE_DACTYLS, true },
    { 0x0F3, 0x078C, MOVIE_EPOCH, false },
    { 0x1A3, 0x1115, MOVIE_OCEAN_PALACE, false },
    { 0x1A4, 0x1115, MOVIE_OCEAN_PALACE, false },
    { 0x1A5, 0x1115, MOVIE_OCEAN_PALACE, false },
    { 0x1A7, 0x1115, MOVIE_OCEAN_PALACE, false }
};

/* The place's movie has been shown, and the command it came before is run now. */
static bool movie_was_there;

bool EventMovieBefore(u16 at)
{
    for (size_t n = 0; n < COUNT(place_movies); n++) {
        const PlaceMovie *of = &place_movies[n];

        if (of->at != at || of->place != game.arrival.place || movie_was_there) {
            continue;
        }
        if (of->in_the_dark && brightness_fade.goes_on) {
            return true;
        }
        movie_was_there = true;
        event_leave(WAY_MOVIE, of->movie);
        return true;
    }
    return false;
}

void EventMoviesForget(void)
{
    movie_was_there = false;
}
