/* map_scroll_frame.c: a frame of walking and scrolling: from the step that the pad, the ground or a script asks for to
   the dots that each of the map's three layers goes, and the bringing of the view to a whole tile. */
#include "eyes/comfort.h"
#include "field/field_events.h"
#include "field/field_frame.h"

/*
 * @routine C0:9175 MapLeaderStepAtEdges
 * WHAT IT DOES: Decides how far the leader itself goes: the step, but nothing where the map ends.
 */
static void leader_step_at_edges(void)
{
    const FieldObject *leader = party_object(0);
    s16 x = walk_step.x, y = walk_step.y;

    walk_step.leader_x = walk_step.leader_y = 0;
    if (leader == NULL) {
        return;
    }
    if (x != 0 && !(x < 0 ? ObjectReachedLeftEdge(leader) : ObjectReachedRightEdge(leader))) {
        walk_step.leader_x = (s8)x;
    }
    if (y != 0 && !(y < 0 ? ObjectReachedUpperEdge(leader) : ObjectReachedLowerEdge(leader))) {
        walk_step.leader_y = (s8)y;
    }
}

/*
 * Easy on the Eyes: even slanting ways (eyes/comfort.h). As in the original, a slanting step is a full one both ways, and so
 * 1.41 times as long as a straight one. For the same speed in all directions the whole party rests in 2 frames of 7 then: each
 * step that is made is the original's own, on whole dots, for the walls and all else that looks where the leader is. The
 * picture takes the places of 7 frames together, which leaves nothing to be seen of the rests.
 *
 * Whether the way is slanting is seen by the step before: along a wall the leader goes on at full speed.
 */
static bool rests_on_slant(void)
{
    enum { FIRST_REST = 3 };
    bool slanting = walk_step.leader_x != 0 && walk_step.leader_y != 0 && field_party.player_control
                    && walk_step.push_x == 0 && walk_step.push_y == 0;

    if (walk_step.rests) {              /* the step before was none: the one before that was slanting */
        slanting = true;
    }
    walk_step.rests = false;
    if (!slanting || !comfort_even_slants()) {
        walk_step.slant_frame = 0;
        walk_step.evened = walk_step.evened > 0 ? (u8)(walk_step.evened - 1) : 0;
        return false;
    }
    walk_step.evened = SLANT_TURN;
    walk_step.slant_frame = (u8)(walk_step.slant_frame % SLANT_TURN + 1);
    return walk_step.slant_frame == FIRST_REST || walk_step.slant_frame == SLANT_TURN;
}

/*
 * @routine C0:881E MapWalkAndScroll, C0:88E5 MapStepFromGround
 * WHAT IT DOES: One frame of the player's walking and the map's scrolling.
 * HOW: The step begins as the push of the ground stood on. The pad adds to it when the player has control, the walls
 *   and objects around the leader change or stop it, the map's limits decide what the leader and what the view gets of
 *   it, and the layers go.
 */
void MapWalkAndScroll(void)
{
    bool rests = rests_on_slant();

    field_party.talk = NO_OBJECT;
    walk_step.x = walk_step.push_x;
    walk_step.y = walk_step.push_y;
    walk_step.pad_x = walk_step.pad_y = 0;
    if (dialogue.choice == CHOICE_NONE && field_party.player_control) {
        MapWalkByPad();
    }
    if (rests && walk_step.pad_x != 0 && walk_step.pad_y != 0) {
        walk_step.rests = true;
        walk_step.x = walk_step.y = 0;
    }
    if (field_map.scrolls) {
        MapStepAgainstWalls();
    }
    leader_step_at_edges();
    MapViewStepAtLimits();
    MapLayerTravel();
}

/*
 * @routine C0:885A MapAlignViewToTile
 * WHAT IT DOES: Scrolls the view, a dot a frame, until its corner stands on a whole tile.
 * HOW: At first it chooses the way for each direction that is off a tile, by the half of the screen the leader stands
 *   in. Then it goes on, and each direction stops when it is on a tile.
 */
void MapAlignViewToTile(void)
{
    enum { ALIGN_NOT = 0, ALIGN_BEGINS = 1, ALIGN_GOES_ON = 2 };
    enum { MIDDLE_X = 0x80, MIDDLE_Y = 0x88 };
    const FieldObject *leader = party_object(0);
    bool off_x = field_map.layers[LAYER_1].x % TILE_DOTS != 0, off_y = field_map.layers[LAYER_1].y % TILE_DOTS != 0;

    if (field_view_align == ALIGN_NOT) {
        return;
    }
    walk_step.leader_x = walk_step.leader_y = 0;
    if (field_view_align == ALIGN_BEGINS) {
        walk_step.x = leader != NULL && (u8)leader->screen_x >= MIDDLE_X ? STEP_DOT : -STEP_DOT;
        walk_step.y = leader != NULL && (u8)leader->screen_y >= MIDDLE_Y ? STEP_DOT : -STEP_DOT;
    }
    if (!off_x) {
        walk_step.x = 0;
    }
    if (!off_y) {
        walk_step.y = 0;
    }
    if (!off_x && !off_y) {
        field_view_align = ALIGN_NOT;
        return;
    }
    field_view_align = ALIGN_GOES_ON;
    MapLayerTravel();
}

/* One direction of the way to a script's goal. True when the view is there; else `step` is a dot towards it. */
static bool step_to_goal(s32 now, u8 goal, s16 *step)
{
    enum { BEFORE_THE_MAP = 0xE0 };             /* from here on a goal lies left of the map or above it */
    s32 wanted = (goal >= BEFORE_THE_MAP ? goal - 0x100 : goal) * 8;

    if (now == wanted) {
        return true;
    }
    *step = wanted > now ? STEP_DOT : -STEP_DOT;
    return false;
}

/* A script moves the view to a tile, a dot a frame. */
static void step_to_goals(void)
{
    const MapLayer *view = &field_map.layers[LAYER_1];

    if (step_to_goal(view->x, field_map.goal_left, &walk_step.x)) {
        field_map.goal_column_reached = true;
    }
    if (step_to_goal(view->y, field_map.goal_top, &walk_step.y)) {
        field_map.goal_row_reached = true;
        if (field_map.goal_column_reached) {
            field_map.goal_state = SCROLL_ARRIVED;
            field_map.goal_column_reached = field_map.goal_row_reached = false;
        }
    }
}

/* The shaking: every other frame the picture stands a dot aside, across and down each in a rhythm of its own. */
static void shake(void)
{
    u8 frame = game.time.frames;
    bool aside = field_map.shakes && (frame & 1) == 0;

    field_screen.shake_x = aside && (frame & 4) != 0 ? 1 : 0;
    field_screen.shake_y = aside && (frame & 2) != 0 ? 1 : 0;
}

/* The whole dots in what a layer has to go, towards zero. The rest stays for the next frame, with its sign. */
static int take_dots(s8 *rest, int step)
{
    int sum = (s8)(*rest + step);
    int dots = sum / STEP_DOT;

    *rest = (s8)(sum - dots * STEP_DOT);
    return dots;
}

/* The steps that a script has given the layers last for so many frames; 0 from the start is for good. */
static void count_event_scroll(void)
{
    if (field_map.event_scroll_frames == 0 || --field_map.event_scroll_frames != 0) {
        return;
    }
    for (unsigned layer = 0; layer < FIELD_LAYERS; layer++) {
        field_map.layers[layer].event_x = field_map.layers[layer].event_y = 0;
    }
}

/*
 * @routine C0:91AC MapLayerTravel
 * WHAT IT DOES: Works out how many dots each of the three layers scrolls in this frame, and lets them go.
 * HOW: While a script sends the view to a tile, the step is replaced by one towards it. Layer 1 goes by the step;
 *   layers 2 and 3 go with it or on their own, each with its own drift, and a script can scroll any of them on top of
 *   that for a counted number of frames. Whole dots are taken out of the sums, and what is left stays for the next
 *   frame. The shaking is only shown: no layer goes by it.
 */
void MapLayerTravel(void)
{
    int dots_x[FIELD_LAYERS], dots_y[FIELD_LAYERS];

    if (field_map.goal_state != SCROLL_NO_GOAL) {
        step_to_goals();
    }
    shake();
    FieldCameraWent(walk_step.x, walk_step.y);
    for (unsigned layer = 0; layer < FIELD_LAYERS; layer++) {
        MapLayer *of = &field_map.layers[layer];
        int step_x = of->on_its_own ? 0 : walk_step.x, step_y = of->on_its_own ? 0 : walk_step.y;

        dots_x[layer] = take_dots(&of->rest_x, step_x + of->drift_x + of->event_x);
        dots_y[layer] = take_dots(&of->rest_y, step_y + of->drift_y + of->event_y);
    }
    count_event_scroll();
    MapScrollLayers(dots_x, dots_y);
}
