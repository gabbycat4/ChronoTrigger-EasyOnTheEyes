/* even_way.c: where somebody who walks is shown (even_way.h). */
#include <stdlib.h>

#include "eyes/even_way.h"

enum { PARTS_A_PLACE = 256 / EVEN_DOT };

/* The way from one place to another, the short way round. */
static int way_to(u16 from, u16 to) { return (s16)(u16)(to - from); }

static void place_begins(EvenPlace *of, u16 at)
{
    for (unsigned i = 0; i < EVEN_FRAMES_KEPT; i++) {
        of->at[i] = at;
    }
    of->aside = (s8)-(at % EVEN_DOT);
    of->stood = EVEN_STANDS_FRAMES;
}

static void place_goes_on(EvenPlace *of, u16 at)
{
    int off = (at % EVEN_DOT + of->aside + 2 * EVEN_DOT) % EVEN_DOT;    /* past a whole dot */

    if (of->at[0] != at) {
        of->stood = 0;
    } else if (of->stood < EVEN_STANDS_FRAMES) {
        of->stood++;
    }
    for (unsigned i = EVEN_FRAMES_KEPT - 1; i > 0; i--) {
        of->at[i] = of->at[i - 1];
    }
    of->at[0] = at;
    if (of->stood == EVEN_STANDS_FRAMES && off != 0) {
        /* to the nearer one, unless that is more than a dot from its place */
        bool back = off < EVEN_DOT / 2 ? of->aside - off >= -EVEN_DOT : of->aside - off > 0;

        of->aside = (s8)(of->aside + (back ? -1 : 1));
    }
}

static s16 fine_of(const EvenPlace *of, unsigned frames)
{
    int sum = 0;

    for (unsigned i = 1; i < frames; i++) {
        sum += way_to(of->at[0], of->at[i]);
    }
    return (s16)((of->at[0] % EVEN_DOT + of->aside) * PARTS_A_PLACE + sum * PARTS_A_PLACE / (int)frames);
}

unsigned even_way_frames(unsigned turn, int speed)
{
    unsigned frames;

    turn = turn == 0 ? 1 : turn > EVEN_FRAMES_KEPT ? EVEN_FRAMES_WANTED : turn;
    frames = (EVEN_FRAMES_WANTED + turn - 1) / turn * turn;
    if (frames > EVEN_FRAMES_KEPT) {
        frames = turn;
    }
    while (frames > turn && (int)(frames - 1) * speed > 2 * EVEN_BEHIND_MOST) {
        frames -= turn;
    }
    if ((int)(frames - 1) * speed > 2 * EVEN_BEHIND_MOST) {     /* faster than that: as many as may be */
        frames = 1 + 2 * EVEN_BEHIND_MOST / (unsigned)speed;
    }
    return frames;
}

int even_way_went(const EvenWay *way, u16 x, u16 y)
{
    int across = abs(way_to(way->x.at[0], x)), down = abs(way_to(way->y.at[0], y));

    return across > down ? across : down;
}

void even_way_goes_on(EvenWay *way, bool there, u16 x, u16 y, unsigned frames)
{
    if (!way->known || !there || even_way_went(way, x, y) > EVEN_SET_ELSEWHERE) {
        place_begins(&way->x, x);
        place_begins(&way->y, y);
        way->frames = (u8)frames;
    } else {
        place_goes_on(&way->x, x);
        place_goes_on(&way->y, y);
        way->frames = (u8)(way->frames < frames ? way->frames + 1 : way->frames > frames ? way->frames - 1 : way->frames);
    }
    way->known = there;
    way->fine_x = fine_of(&way->x, way->frames);
    way->fine_y = fine_of(&way->y, way->frames);
}
