/*
 * even_way.h: Easy on the Eyes: where somebody who walks is shown in a picture that glides (glide.h).
 *
 * People do not walk evenly. A script or a rule has its turn every few frames: between two of its steps a walker can stand
 * for some, or he goes all of a step in one frame and stands for the others. So he is shown at the middle of his places in
 * the last frames: as many as make a whole number of turns, which leaves nothing of that to be seen. He sets out and stops
 * softly for it, and is behind his place by EVEN_BEHIND_MOST at the most.
 *
 * Who stands is shown on a whole dot, as sharp and as true to the ground as in the game's own picture. So he is shown
 * `aside` from his place: by as much as it takes to stand on the game's own dot when he comes into the picture. He walks on
 * with that; and when he has stood for a while where that is no whole dot, he is brought to the nearest one, so slowly that
 * it is not seen.
 *
 * Whoever asks keeps the EvenWay in the game's state: nothing is kept here.
 */
#ifndef CT_EVEN_WAY_H
#define CT_EVEN_WAY_H

#include "system/types.h"

/* Places are in 16ths of a dot, and go round at 16 bits. */
enum {
    EVEN_DOT = 16, EVEN_BEHIND_MOST = 7 * EVEN_DOT / 2, EVEN_FRAMES_KEPT = 16, EVEN_FRAMES_WANTED = 12,
    EVEN_STANDS_FRAMES = EVEN_FRAMES_KEPT + 4, EVEN_SET_ELSEWHERE = 16 * EVEN_DOT
};

typedef struct EvenPlace {
    u16 at[EVEN_FRAMES_KEPT];           /* in the last frames, the newest first */
    s8 aside;                           /* -EVEN_DOT to EVEN_DOT */
    u8 stood;                           /* frames, up to EVEN_STANDS_FRAMES */
} EvenPlace;

typedef struct EvenWay {
    EvenPlace x, y;
    bool known;                         /* he was in the picture the frame before */
    u8 frames;                          /* so many are taken together now */
    s16 fine_x, fine_y;                 /* what he is shown more than the whole dots of his place, in 256ths of a dot */
} EvenWay;

/* Of how many frames the places are taken together: `turn`, the frames from one step to the next; `speed`, 16ths of a dot in
   a frame. */
unsigned even_way_frames(unsigned turn, int speed);
/* How far he has gone since the frame before, the longer of both ways. */
int even_way_went(const EvenWay *way, u16 x, u16 y);
/* A frame on: he is at that place now. `there`: he is in the picture. */
void even_way_goes_on(EvenWay *way, bool there, u16 x, u16 y, unsigned frames);

#endif
