/*
 * still.h: Easy on the Eyes: a picture that stands still looks as one that moves.
 *
 * On a screen that holds each picture until the next, the eye sees what moves a little softer than what stands, and at every
 * start and stop the picture seems to change its sharpness at once. So one that stands is softened a little
 * (nshvc_screen.soften), less the faster the shown camera goes, and not at all from a dot a step on. It never changes at once.
 *
 * It is for drawing alone, as the glide is (glide.h), and only where that may be: CT_GLIDE=0 is the picture as the game has it.
 */
#ifndef CT_STILL_H
#define CT_STILL_H

void still_start(float between);        /* before a picture is drawn, behind glide_start */
float still_softening(void);            /* for this picture, 0 to 1 */

#endif
