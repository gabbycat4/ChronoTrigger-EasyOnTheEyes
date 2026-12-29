/* rate.h: Easy on the Eyes: how many pictures a second the screen shows, counted while they are drawn. */
#ifndef CT_RATE_H
#define CT_RATE_H

void rate_picture(void);                /* before each picture */
unsigned rate_of_screen(void);          /* 0 until it is known */

#endif
