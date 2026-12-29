/*
 * field.h: what the rest of the game calls and sees of the field, and the game's main program.
 *
 * GameMain is the top of the main chain (system/flow.h). It starts the game (the title and its scenes, then the choice
 * of a file) and then goes round for good: whatever game.arrival says is entered, a map by the field and a number from
 * FIRST_WORLD up by the world's program. Whoever in the original jumped back to the field's front door (FieldEnter)
 * sets game.arrival and comes to its end here, all the way up; GameMain then enters that place.
 */
#ifndef CT_FIELD_H
#define CT_FIELD_H

#include "input/touch_game.h"
#include "system/flow.h"
#include "system/game.h"

Flow GameMain(void);                    /* for system/main.c */

/* ---- for a battle, which goes on with the field's picture ---- */

void FieldBattlePicture(void);          /* once a frame: the map's layers drift on (FieldEnterBattlePicture) */
void FieldBattleLines(void);            /* once a frame: what the place changes by line (FieldEnterLineTables) */
void FieldBattleMusic(void);            /* as a battle starts, and the place's song again after it */
void FieldMusicBack(void);
u8 FieldSongVolume(void);               /* what the song's volume goes back to after the exchange of members */
void FieldMoveColours(void);            /* the place's moving colours, a frame on. The scenes use them too */
void FieldMoveTiles(void);              /* half of the moving tiles, the other half at the next call: every other frame */
void FieldClearMovingColours(void);

/* ---- for the shell ---- */

void FieldFrameWork(void);              /* the field's frame work: whose screen it is, is asked by it */
TouchGame FieldTouchGame(void);
bool FieldMayQuickSave(void);           /* and then FieldQuickNote (system/quick_save.h) says where the party is */

#endif
