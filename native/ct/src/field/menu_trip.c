/* menu_trip.c: the player's way out of the map for a while: the menu and the exchange of party members, and what the
   field loads anew after it. */
#include <string.h>

#include "field/field_events.h"
#include "field/field_frame.h"
#include "input/pads.h"
#include "menu/menu.h"

/*
 * @routine C0:011B FieldLeaveForMenu
 * WHAT IT DOES: Gets the field ready for a menu: the leader's tile and facing are kept, for a saved game and for the
 *   view afterwards.
 */
void FieldLeaveForMenu(void)
{
    const FieldObject *leader = party_object(0);

    if (leader != NULL) {
        game.arrival.x = object_column(leader);
        game.arrival.y = object_row(leader);
        game.arrival.facing = leader->facing;
    }
}

/* The place's script anew. What scripts have written into the game's own ones behind it, where somebody is to walk,
   stays. */
static void load_script(void)
{
    u8 own_scripts[SCRIPT_BYTES - OWN_SCRIPT_GATHER];

    memcpy(own_scripts, &script_data[OWN_SCRIPT_GATHER], sizeof own_scripts);
    EventLoadScript();
    memcpy(&script_data[OWN_SCRIPT_GATHER], own_scripts, sizeof own_scripts);
}

/* Followers who were still on their way to the leader are there now. */
static void end_gathering(void)
{
    const FieldObject *leader = party_object(0);

    if (field_party.gathering != PARTY_TWO_GO && field_party.gathering != PARTY_ONE_GOES) {
        return;
    }
    for (unsigned member = 1; member < PARTY; member++) {
        FieldObject *follower = party_object(member);

        if (leader != NULL && follower != NULL) {
            follower->x = leader->x;
            follower->y = leader->y;
        }
    }
    field_party.player_control = true;
    field_party.gathering = PARTY_IS_THERE;
}

/*
 * @routine C0:01A5 FieldComeBackFromMenu
 * WHAT IT DOES: Loads the place again after a menu.
 * HOW: The place's tiles, colours, map and script are loaded as at the start, but not its music, and the place's own
 *   script runs over them. The waves on layer 3 go on. The objects are as they were; the picture of the large one is
 *   made again. A window that was open opens again from the beginning of its text.
 */
void FieldComeBackFromMenu(void)
{
    bool waves = field_screen.waves[LAYER_3];

    FieldFindRecord();
    FieldLoadTileGraphics();
    MapLoadLayer3Tiles();
    MapLoadColours();
    MapClearLayerState();
    MapLayersLoad();
    load_script();
    field_screen.waves[LAYER_3] = waves;
    EventRunPlaceScript();
    if (field_party.large_object != NO_OBJECT) {
        ObjectPoseMake(&field_objects[field_party.large_object]);
    }
    if (dialogue.step != DIALOGUE_NONE) {
        FieldDialogueAgain();
    }
    end_gathering();
}

/* Where a member stands, for whoever has that place in the party now. */
typedef struct MemberPlace {
    bool there;
    u16 x, y;
    u8 upper_priority, lower_priority;
} MemberPlace;

static MemberPlace place_of(unsigned member)
{
    const FieldObject *object = party_object(member);

    if (object == NULL) {
        return (MemberPlace){ .there = false };
    }
    return (MemberPlace){ true, object->x, object->y, object->upper_priority, object->lower_priority };
}

/*
 * @routine C0:1A03 FieldTakeNewParty
 * WHAT IT DOES: If the menu has changed who is in the party, starts the characters' objects anew and puts the new
 *   members where the old ones stood.
 * HOW: The start-up script of every character's object in the place runs again and decides who is in the party. Then
 *   each member gets the place that was its own place's in the march, and the three their places on the leader's trail.
 *   Where nobody was before, the new one begins at the leader's place.
 */
void FieldTakeNewParty(void)
{
    static const u8 order[CHARACTERS] = { CRONO, MARLE, LUCCA, FROG, ROBO, AYLA, MAGUS };
    MemberPlace places[PARTY];
    u8 trail_places[PARTY];

    if (memcmp(game.march, field_party.known, sizeof field_party.known) == 0) {
        return;
    }
    for (unsigned member = 0; member < PARTY; member++) {
        places[member] = place_of(member);
    }
    memcpy(trail_places, field_party.trail_places, sizeof trail_places);
    for (unsigned n = 0; n < CHARACTERS; n++) {
        u8 object = field_party.characters[order[n]];

        if (object != NO_OBJECT) {
            EventRestartObject(object);
        }
    }
    memcpy(field_party.known, game.march, sizeof field_party.known);
    for (unsigned member = 0; member < PARTY; member++) {
        const MemberPlace *place = places[member].there ? &places[member] : &places[0];
        FieldObject *object;

        if (!member_there(member)) {
            field_party.members[member] = NO_OBJECT;
        }
        object = party_object(member);
        if (object != NULL && place->there) {
            object->x = place->x;
            object->y = place->y;
            object->upper_priority = place->upper_priority;
            object->lower_priority = place->lower_priority;
        }
    }
    memcpy(field_party.trail_places, trail_places, sizeof field_party.trail_places);
}

/* A menu that the player or a script opened, the picture being dark, and the place as it comes back. The party can be
   another one after it. */
static Flow visit(MenuCode menu)
{
    enum { IN_MENU, SHOW };
    struct { MenuAnswer answer; } *k;
    FlowStep *step = FLOW_ENTER(k);

    switch (step->at) {
    case IN_MENU:
        if (MenuOpen(menu, 0, &k->answer) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        if (k->answer == MENU_GAME_BEGINS) {
            event_leave(WAY_PLACE, 0);
            return flow_done();
        }
        FieldComeBackFromMenu();
        FieldTakeNewParty();
        ObjectSpritesClear();
        step->at = SHOW;
        // fall through
    default:
        if (FieldShowAgain() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        return flow_done();
    }
}

/*
 * @routine C0:19C7 FieldOpenExchange
 * WHAT IT DOES: Opens the screen where party members are exchanged, then loads the place again and shows it with the
 *   party as it is now.
 */
Flow FieldOpenExchange(void)
{
    return visit(MENU_EXCHANGE);
}

/* Darkens the picture a step a frame with the clock stopped; false when it is black. */
static bool darkens(void)
{
    play_time_stopped = true;
    if (field_screen.brightness == 0) {
        return false;
    }
    field_screen.brightness--;
    return true;
}

/* Whether the player may go to a menu at all. */
static bool menus_open(void)
{
    return field_party.player_control && dialogue.choice == CHOICE_NONE && !menu_forbidden;
}

/*
 * @routine C0:18D9 FieldCheckMenuButtons, C0:1985 FieldAskExchange
 * WHAT IT DOES: Looks at the buttons that lead away from the map: one goes to the exchange of party members, one to the
 *   menu. While a window is open the first moves it from the top of the screen to the bottom or back instead. While a
 *   window asks for a choice the pad moves its hand.
 * HOW: Both need the player to have control, no choice, and menus not forbidden; the exchange also that the story has
 *   come far enough. The picture fades out, the menu runs, and then the place is loaded and shown again.
 */
Flow FieldCheckMenuButtons(void)
{
    enum { LOOK, DARKEN_FOR_EXCHANGE, EXCHANGE, DARKEN_FOR_MENU, MENU };
    enum { EXCHANGE_FROM = 0x49 };              /* how far the story has to be */
    FlowStep *step = FLOW_ENTER_PLAIN();

    for (;;) {
        switch (step->at) {
        case LOOK:
            if (buttons.pressed & WORK_EXCHANGE) {
                if (dialogue_is_open()) {
                    dialogue.place = dialogue.place == DIALOGUE_TOP ? DIALOGUE_BOTTOM : DIALOGUE_TOP;
                } else if (game.story[STORY_PROGRESS] >= EXCHANGE_FROM && menus_open()) {
                    step->at = DARKEN_FOR_EXCHANGE;
                    break;
                }
            }
            if ((buttons.pressed & WORK_MENU) == 0) {
                if (dialogue.choice != CHOICE_NONE) {
                    FieldMoveChoice();
                }
                return flow_done();
            }
            if (!menus_open()) {
                return flow_done();
            }
            step->at = DARKEN_FOR_MENU;
            break;
        case DARKEN_FOR_EXCHANGE:
        case DARKEN_FOR_MENU:
            if (darkens()) {
                return FieldFrameEnds();
            }
            FieldLeaveForMenu();
            step->at = step->at == DARKEN_FOR_EXCHANGE ? EXCHANGE : MENU;
            break;
        case EXCHANGE:
            if (FieldOpenExchange() == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            return flow_done();
        default:
            if (visit(MENU_MAIN) == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            return flow_done();
        }
    }
}
