/*
 * typing.h: letters from a keyboard, for the screen where a name is given. While it asks for letters, the keys are
 * letters and nothing else: Backspace erases, Return ends the name, the arrows lead the hand among the letters on the
 * screen, and Space takes the one it is on. Escape still pauses.
 *
 * A phone or a tablet without a keyboard has the system's, which comes when it is asked for and goes with the screen.
 * What is typed on it comes as it was typed, small letters, capitals and signs.
 */
#ifndef CT_TYPING_H
#define CT_TYPING_H

#include "nshvc/nshvc.h"
#include "system/types.h"

enum { TYPED_ERASE = '\b', TYPED_DONE = '\r' };

/* What has been typed next, a letter, a figure or a sign that a name can have, or one of the two above; 0 when there is
   no more. The screen that takes letters asks in each of its frames; what is typed while nobody does is lost. */
char typing_next(void);
bool typing_on(void);                                   /* somebody asks: the keys are letters */

bool typing_needs_keyboard(void);                       /* there is only the system's own on the screen */
void typing_switch_keyboard(void);                      /* there and away again */

void typing_read(const nshvc_input *input);             /* once an update, before the controls */

#endif
