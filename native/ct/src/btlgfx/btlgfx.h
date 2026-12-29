/* btlgfx.h: what the rest of the game calls and sees of the battle's display. */
#ifndef CT_BTLGFX_H
#define CT_BTLGFX_H

#include "input/touch_game.h"
#include "system/flow.h"
#include "system/game.h"

/* ---- for the field ---- */

/* The battle that battle_request asks for, to its end, on the field's picture (BattleGfxStartEntry). */
Flow BattleRun(void);

/* ---- for the battle's rules: the numbered services by their own names (battle_services.c) ----
 *
 * What they tell each other is in battle/fighters.h. */

Flow BattleGfxStart(void);              /* 0: the whole display is set up and brought up */
void BattleGfxMayChoose(u8 member);     /* 1: he takes his place among those who may choose (BattleGfxQueueMember) */
void BattleGfxMayNotChoose(u8 member);  /* 2 (BattleGfxRemoveMember) */
Flow BattleGfxFrame(void);              /* 3: one round of the battle: two frames */
Flow BattleGfxAct(void);                /* 4: plays the action that is in battle_action (BattleGfxShowAction) */
void BattleGfxAskPlaces(void);          /* 5: the question in place_asked (BattleGfxQuestion) */
Flow BattleGfxClearFallen(void);        /* 6: the enemies of enemy_falls vanish (BattleGfxRemoveFallen) */
void BattleGfxFindGroup(void);          /* 7: who stands in search_area, into area_found (BattleGfxFindInArea) */
Flow BattleGfxWon(void);                /* 8: the party's poses after it is won (BattleGfxPartyVictoryPose) */
Flow BattleGfxLost(void);               /* 9: and when it ends otherwise (BattleGfxPartyEscapePose) */
Flow BattleGfxMessage(u8 number);       /* a BattleMessage in the band, to its end (BattleGfxMessageEntry) */
Flow BattleGfxEnemySpeech(u8 number);   /* a line of an enemy's, which stays for a while (BattleGfxEnemySpeechEntry) */
/* The rules are done: everybody's place and the hands' are handed back. The picture goes when BattleMain has returned
   (BattleGfxLeaveEntry). */
void BattleGfxLeave(void);

/* ---- for the shell ---- */

void BattleGfxFrameWork(void);
TouchGame BattleTouchGame(void);

#endif
