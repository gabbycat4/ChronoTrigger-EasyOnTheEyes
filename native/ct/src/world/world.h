/*
 * world.h: what the rest of the game calls and sees of the world maps. The text program (world/text.h), which the
 * windows of the field, the menus and the battle use too, has a header of its own; what the area's own files share is
 * in world_map.h, world_objects.h, world_scripts.h, world_people.h, world_craft.h and world_effects.h.
 */
#ifndef CT_WORLD_H
#define CT_WORLD_H

#include "input/touch_game.h"
#include "system/flow.h"
#include "system/game.h"

/* The world map that game.arrival names, until it is left: then game.arrival is where to go, and game.left where from.
   */
Flow WorldRun(void);

void WorldFrameWork(void);                      /* once a frame, while a world, the dial or the era's map is shown */
TouchGame WorldTouchGame(void);
bool WorldMayQuickSave(void);

#endif
