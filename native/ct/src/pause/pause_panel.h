/*
 * pause_panel.h: the pause screen's items, where each of them is, and showing them over the picture. What is chosen and
 * what choosing does is pause.c's.
 */
#ifndef CT_PAUSE_PANEL_H
#define CT_PAUSE_PANEL_H

#include "eyes/comfort.h"
#include "input/controls.h"
#include "system/quick_save.h"
#include "system/types.h"

/* The first ACTIONS items are the rows of what the player can do, by Action. */
typedef enum PauseItem {
    ITEM_RESUME = ACTIONS, ITEM_DEFAULTS,
    ITEM_SAVE, ITEM_LOAD,               /* to the lists of the quick saves (system/quick_save.h) */
    ITEM_WINDOW,                        /* full screen, or a window */
    ITEM_LANGUAGE,                      /* English or Japanese */
    ITEM_EYES,                          /* to the page Easy on the Eyes */
    ITEM_TITLE, ITEM_QUIT,
    ITEM_YES, ITEM_NO,                  /* the answers on the quick save's page */
    ITEM_COMFORT,                       /* the rows of the page Easy on the Eyes, by Comfort (eyes/comfort.h) */
    ITEM_BACK = ITEM_COMFORT + COMFORTS,
    ITEM_SLOT,                          /* the rows of the two lists, by the slots' numbers */
    ITEM_LIST_BACK = ITEM_SLOT + SLOTS,
    ITEMS, ITEM_NONE = ITEMS
} PauseItem;

/* The pages. The first has the controls where there are any to change (controls_can_change), and is one short list
   without them. The others show the quick save as the game's menu shows a saved game. */
typedef enum PausePage {
    PAGE_FIRST,
    PAGE_SAVE,                          /* asks whether it may be written over */
    PAGE_LOAD,                          /* asks whether it is to be loaded */
    PAGE_SAVED,                         /* it was just made */
    PAGE_EYES,                          /* Easy on the Eyes: a row for each choice */
    PAGE_SAVE_LIST, PAGE_LOAD_LIST      /* a row for each quick save */
} PausePage;

/* What the line at the foot says in place of what the chosen item is, until something else is done. */
typedef enum PauseWord {
    SAYS_NOTHING, SAYS_NO_QUICK_SAVE, SAYS_EMPTY,
    SAYS_OTHER_VERSION,                 /* another build made the quick save, where only that one can go on */
    SAYS_NOT_WRITTEN, SAYS_NOT_LOADED,
    PAUSE_WORDS
} PauseWord;

/* What the screen shows. */
typedef struct PauseShows {
    PausePage page;
    PauseWord says;
    PauseItem chosen;
    u8 slot;                            /* the quick save that a page asks about or shows */
    bool asks_for_key;                  /* the chosen row waits for its new key or button */
    PauseItem asks_again;               /* ITEM_TITLE or ITEM_QUIT was chosen once, and does it when chosen again */
} PauseShows;

bool panel_offers(PausePage page, PauseItem item);
/* Where the hand goes from an item in one of the PAUSE_ directions: up and down go round their list, left and
   right go over to the other list, to what is nearest there. */
PauseItem panel_next(PausePage page, PauseItem from, u8 way);
PauseItem panel_item_at(PausePage page, float x, float y);      /* at a place in the window; ITEM_NONE */

void panel_show(const PauseShows *shows);
void panel_hide(void);

/* A few words in a small window at the picture's upper left, which come softly and go by themselves, over the game as it goes
   on. panel_note_draw is for every picture; `hidden`: not over the pause screen. */
void panel_note(const char *text);
void panel_note_draw(bool hidden);

#endif
