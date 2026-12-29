/* touch_texts.h: the texts that name buttons of the pad, as they are while the touch controls are there. */
#ifndef CT_TOUCH_TEXTS_H
#define CT_TOUCH_TEXTS_H

#include "data/data.h"

void touch_texts_make(void);            /* data.c: from the texts */
/* The list that a text is in now, and its number there: another list where the text has to be another. */
const BlockSet *touch_text(const BlockSet *texts, u16 *number);

#endif
