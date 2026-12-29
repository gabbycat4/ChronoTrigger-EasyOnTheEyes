/*
 * glide.h: Easy on the Eyes: the picture between two steps of the game.
 *
 * The game goes a step 60 times a second; a screen can show more pictures than that. Each picture is drawn on the way from
 * the last step but one to the last: never past it, so nothing is guessed. The picture is a step late for it.
 *
 *  - The layers and whoever stands on them go by true places, in 256ths of a dot.
 *  - All sprites of one figure go by the same way, that of the spot it stands on: a pose changes at once and never tears.
 *  - Who was not there a step ago comes with the ground. A new place, or a jump of more than JUMP_DOTS, is a cut.
 *  - What stands on the screen, as the lines of the dialogue window, stays.
 *
 * It is for drawing alone: nothing of it is the game's state, and the game never asks for it. Whoever shows a picture that
 * may glide says so in it (picture.glides). CT_GLIDE=0 draws the picture as the game has it.
 */
#ifndef CT_GLIDE_H
#define CT_GLIDE_H

#include "video/picture.h"

void glide_start(float between);        /* before a picture is drawn: 0 the last step but one, 1 the last */
bool glide_on(void);                    /* this picture glides */
bool glide_wanted(void);                /* any may */
float glide_speed(void);                /* how far the ground has gone in the last step, in dots; 0 behind a cut */

typedef struct GlideWay { s32 x, y; } GlideWay;         /* 256ths of a dot, to the right and down */
GlideWay glide_layer(unsigned layer);           /* to be added to the layer's scroll */
GlideWay glide_sprite(const Sprite *sprite);    /* to the sprite's place */
PictureCut glide_cut(void);                     /* in place of picture.cut */

#endif
