/*
 * quick_save.h: the quick saves, which the pause screen makes and loads (pause/pause.h): one for the key F5, nine to choose
 * from, and one that is made by itself of what a load takes away.
 *
 * One is made anywhere, in a battle, a menu or the middle of a scene too, and loading it goes on from that very frame:
 * it has the whole state of the game (system/state.h) and of the sound program (sound/sound_state.h).
 *
 * That state is of use to the same build of the game alone, with the same data. So each file (quick.sav, state1.sav to
 * state9.sav and undo.sav, beside the saved games) begins with a saved game like the three of the menu. Those are made only where the game allows it, and
 * this one wherever the party stands free on a map or on a world: any build can load it then. The game starts anew, as
 * from power on, and goes to the place at once, without the title, as when a saved game is chosen.
 */
#ifndef CT_QUICK_SAVE_H
#define CT_QUICK_SAVE_H

#include "system/game.h"

enum { SLOT_QUICK, SLOT_FIRST, SLOT_LAST = 9, SLOT_UNDO, SLOTS };
typedef enum SlotKind {
    SLOT_EMPTY,
    SLOT_EXACT,                         /* goes on from its very frame */
    SLOT_PLACE,                         /* another build's: goes on from the place where the party stood */
    SLOT_LOST                           /* another build's, and made where the party did not stand free */
} SlotKind;

void quick_save_start(void);            /* once: reads what each file begins with */
const Game *quick_save_game(unsigned slot);     /* the game in it; NULL for none */
SlotKind quick_save_kind(unsigned slot);
/* When it was made, as "Dec 29 10:54" by the clock on the wall; a file from before the dates has none. False: no date. */
enum { SAVE_DATE = 16 };
bool quick_save_date(unsigned slot, char text[SAVE_DATE]);
unsigned quick_save_newest(void);       /* that can be loaded, but for SLOT_UNDO; SLOTS: none */

/* ---- for the pause screen, while the sound is paused and before anything of the frame ---- */

bool quick_save_make(unsigned slot);    /* over the one there is. False if it could not be written */
bool quick_save_can_load(unsigned slot);        /* false: there is none, or it is another build's and has no place */
/* The game is that one from the next frame on, and the one there was is in SLOT_UNDO, if `keeps` it. False if the file is
   not good, and then nothing has changed. */
bool quick_save_load(unsigned slot, bool keeps);

/* ---- for the start of the game (GameMain) ---- */

/* Whether the game goes on from the quick save's place, not with the title: `game` is then as it was, and what
   follows is what follows MENU_GAME_BEGINS (menu/menu.h). Only once for each load. */
bool quick_save_return(void);

/* ---- what the field and the world write of themselves ---- */

/* Where the party is, as a saved game has it: `of` is a copy of the game, and what is put into its `arrival` (and
   of the world its `travel`) brings the party back to where it stands now. Called only while the area says that it
   may be. */
void FieldQuickNote(Game *of);
void WorldQuickNote(Game *of);

#endif
