/* party_follow.c: the party on the map: the leader's steps are recorded, and the second and third member walk them
   after the leader. The record is a ring of TRAIL_STEPS. */
#include "field/field_objects.h"

static u8 trail_after(u8 place) { return (u8)((place + 1) % TRAIL_STEPS); }

static void set_priorities(unsigned member, u8 upper, u8 lower)
{
    FieldObject *object = party_object(member);

    if (object != NULL) {
        object->upper_priority = upper;
        object->lower_priority = lower;
    }
}

/*
 * @routine C0:9DC3 PartyTrailStart
 * WHAT IT DOES: Sets the party up on a new map: an empty record of steps, and the height, the sprites' priorities and
 *   the ladder of the place where it comes in.
 * HOW: The ground is looked at in the middle of the tile across and at its lowest line; a height of 0 there counts as
 *   1. The followers get the lower part's priority for both of their parts.
 */
void PartyTrailStart(void)
{
    enum { MIDDLE = 0x80, LOWEST = 0xFF };
    TileSpot tile = MapInside(game.arrival.x, game.arrival.y);
    Place spot = { (u16)(tile.column << 8 | MIDDLE), (u16)(tile.row << 8 | LOWEST) };
    SpotGround ground = MapGroundAtSpot(tile, spot);

    for (unsigned member = 0; member < PARTY; member++) {
        field_party.trail_places[member] = 0;
        set_priorities(member, member == 0 ? ground.upper_depth : ground.lower_depth, ground.lower_depth);
    }
    field_party.trail[0] = (TrailStep){ 0 };
    walk_step.leader_height = ground.level.height == HEIGHT_CLOSED ? 1 : ground.level.height;
    walk_step.on_ladder = ground.ladder;
    walk_step.is_pushed = false;
}

/* The followers' trail begins anew at the leader. */
void PartyTrailRestart(void)
{
    u8 newest = field_party.trail_places[0];

    field_party.trail_places[1] = field_party.trail_places[2] = newest;
    field_party.trail[newest] = (TrailStep){ 0 };
}

/* The same picture from its beginning. */
static void hold_picture(FieldObject *member)
{
    member->animation_step = 0;
    member->pose_ticks = 0;
}

/* On a ladder: the climbing picture moves with a step up or down and stands without one. */
static void picture_on_ladder(FieldObject *member, s8 down)
{
    if (down == 0) {
        hold_picture(member);
    } else {
        PartyPictureClimb(member);
    }
}

/*
 * @routine C0:9E84 PartyLeaderPicture
 * WHAT IT DOES: Chooses the leader's facing and picture by the speeds the pad asks for and the ground.
 */
static void leader_picture(FieldObject *leader)
{
    if (walk_step.on_ladder) {
        picture_on_ladder(leader, walk_step.pad_y);
    } else {
        PartyMoveBySpeeds(leader, walk_step.pad_x, walk_step.pad_y, walk_step.is_pushed);
    }
}

/*
 * @routine C0:9E29 PartyLeaderStep
 * WHAT IT DOES: The leader's frame: chooses its picture, gives it its step, and records that for the others. Without a
 *   step nothing is recorded, so the others wait.
 */
void PartyLeaderStep(void)
{
    FieldObject *leader = party_object(0);

    if (leader == NULL) {
        return;
    }
    leader_picture(leader);
    leader->step_x = walk_step.leader_x;
    leader->step_y = walk_step.leader_y;
    if (walk_step.leader_x == 0 && walk_step.leader_y == 0) {
        return;
    }
    field_party.trail_places[0] = trail_after(field_party.trail_places[0]);
    field_party.trail[field_party.trail_places[0]] = (TrailStep){
        .step_x = walk_step.leader_x, .step_y = walk_step.leader_y, .pad_x = walk_step.pad_x, .pad_y = walk_step.pad_y,
        .upper_priority = leader->upper_priority, .lower_priority = leader->lower_priority,
        .on_ladder = walk_step.on_ladder, .is_pushed = walk_step.is_pushed
    };
}

/* A recorded movement in whole dots: the half dot that moving ground can add is rounded away from 0. */
static int whole_dots(s8 movement)
{
    if ((movement & (STEP_DOT / 2)) == 0) {
        return movement;
    }
    return movement < 0 ? movement - STEP_DOT / 2 : movement + STEP_DOT / 2;
}

/*
 * @routine C0:9F6F PartyFollowerWaitPicture
 * WHAT IT DOES: Chooses the picture of a follower who does not move this frame, being near enough to the one ahead.
 * HOW: Usually it stands. On ground that pushes, the difference between what the pad asked for and the movement
 *   recorded chooses, so that a member who walked against the push goes on walking. On a ladder the climbing picture
 *   is held, unless what the pad asked for down and the movement differ.
 */
static void wait_picture(FieldObject *member, const TrailStep *step)
{
    if (step->on_ladder) {
        if (step->pad_y == 0 || step->step_y == 0 || step->step_y == step->pad_y) {
            hold_picture(member);
        }
    } else if (step->is_pushed) {
        PartyMoveBySpeeds(member, (s8)(step->pad_x - whole_dots(step->step_x)),
                          (s8)(step->pad_y - whole_dots(step->step_y)), false);
    } else {
        PartyMoveBySpeeds(member, 0, 0, false);
    }
}

/* A follower walks one step of the record: its movement, its sprites' priorities, and the picture that goes with it. */
static void walk_recorded(FieldObject *member, const TrailStep *step)
{
    member->step_x = step->step_x;
    member->step_y = step->step_y;
    member->upper_priority = step->upper_priority;
    member->lower_priority = step->lower_priority;
    if (step->on_ladder) {
        picture_on_ladder(member, step->pad_y);
    } else {
        PartyMoveBySpeeds(member, step->pad_x, step->pad_y, false);
    }
}

/*
 * @routine C0:A26B PartySecondStep, C0:A2CE PartyThirdStep, C0:9ED1 PartySecondPicture, C0:9F20 PartyThirdPicture
 * WHAT IT DOES: A follower's frame: walks the leader's steps after the one before it, at a distance.
 * HOW: It waits while it is fewer than 24 recorded steps behind, or 16 once the leader stands, so that it closes up
 *   then.
 */
void PartyFollowerStep(unsigned member)
{
    enum { GAP_WALKING = 24, GAP_STANDING = 16 };
    FieldObject *object = party_object(member);
    u8 *place = &field_party.trail_places[member];
    bool leader_moves = walk_step.leader_x != 0 || walk_step.leader_y != 0;
    unsigned behind;

    if (object == NULL) {
        return;
    }
    object->step_x = object->step_y = 0;
    if (walk_step.rests) {
        return;
    }
    behind = (unsigned)(field_party.trail_places[member - 1] - *place + TRAIL_STEPS) % TRAIL_STEPS;
    if (behind < (leader_moves ? GAP_WALKING : GAP_STANDING)) {
        wait_picture(object, &field_party.trail[*place]);
        return;
    }
    *place = trail_after(*place);
    walk_recorded(object, &field_party.trail[*place]);
}
