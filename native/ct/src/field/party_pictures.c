/* party_pictures.c: the party members' facing and pictures on the map, chosen by the speeds, and the pictures of
   walking, running, standing, climbing and idling. A new picture starts from its beginning. */
#include "field/field_frame.h"
#include "field/field_objects.h"

/* Gives a member another moving picture, from its first step; the same one goes on. */
static void set_picture(FieldObject *member, u8 picture)
{
    if (member->animation != picture) {
        member->animation = picture;
        member->animation_step = 0;
        member->pose_ticks = 0;
    }
}

static void restart_idle_time(void)
{
    field_party.still_frames = 0;
    field_party.long_still = false;
}

/*
 * @routine C0:A171 PartyPictureWalk
 * WHAT IT DOES: Gives a member the walking picture.
 */
static void picture_walk(FieldObject *member)
{
    restart_idle_time();
    set_picture(member, ANIMATION_WALK);
}

/*
 * @routine C0:A18C PartyPictureRun
 * WHAT IT DOES: Gives a member the running picture, or the leader another one when he runs without getting on, unless
 *   the ground pushes him. Who rests for a frame on an even slanting way (map_scroll_frame.c) does get on.
 */
static void picture_run(FieldObject *member, bool pushed)
{
    bool gets_on = walk_step.leader_x != 0 || walk_step.leader_y != 0 || walk_step.rests;

    restart_idle_time();
    set_picture(member, member == party_object(0) && !gets_on && !pushed ? ANIMATION_RUN_HELD : ANIMATION_RUN);
}

/*
 * @routine C0:A1E9 PartyPictureStand, C0:A1D2 PartyPictureChoosing, C0:9FF2 PartyMoveNone
 * WHAT IT DOES: Gives a member who does not move the standing picture, and now and then, after a long time without
 *   moving, a small idle one. While a choice is open the leader has a picture of its own.
 * HOW: When the player has control and 767 frames have gone by, and then at each 128th frame, a random number is
 *   drawn: less than 8 of 256 gives the idle picture, others the standing one. Between two draws nothing changes, so
 *   the idle picture plays on.
 */
static void picture_stand(FieldObject *member)
{
    enum { IDLE_FROM = 767, DRAW_EVERY = 128, IDLES_BELOW = 8 };

    if (dialogue.choice == CHOICE_OPEN && member == party_object(0)) {
        set_picture(member, ANIMATION_CHOOSES);
        return;
    }
    if (field_party.player_control && (field_party.long_still || field_party.still_frames >= IDLE_FROM)) {
        if (field_party.still_frames % DRAW_EVERY != DRAW_EVERY - 1) {
            return;
        }
        field_party.long_still = true;
        if (FieldRandom() < IDLES_BELOW) {
            set_picture(member, ANIMATION_IDLE);
            return;
        }
    }
    set_picture(member, ANIMATION_STAND);
}

/*
 * @routine C0:A254 PartyPictureClimb
 * WHAT IT DOES: Gives a member the climbing picture of a ladder.
 */
void PartyPictureClimb(FieldObject *member)
{
    set_picture(member, ANIMATION_CLIMB);
}

/* 0 a member does not go this way, 1 it walks, 2 it runs. */
static unsigned pace(s8 speed)
{
    unsigned size = (unsigned)(speed < 0 ? -speed : speed) / STEP_DOT;

    return size > 2 ? 2 : size;
}

/*
 * @routine C0:9FF7 PartyMoveBySpeeds, C0:A079 PartyWalkLeft, C0:A083 PartyWalkRight, C0:A08D PartyWalkUp,
 *   C0:A097 PartyWalkDown, C0:A0A1 PartyRunLeft, C0:A0AB PartyRunRight, C0:A0B5 PartyRunUp, C0:A0BF PartyRunDown,
 *   C0:A0C9 PartyWalkDownLeft, C0:A0DE PartyWalkDownRight, C0:A0F3 PartyWalkUpLeft, C0:A108 PartyWalkUpRight,
 *   C0:A11D PartyRunDownLeft, C0:A132 PartyRunDownRight, C0:A147 PartyRunUpLeft, C0:A15C PartyRunUpRight
 * WHAT IT DOES: Turns a member the way it moves and gives it the picture of walking or running; without a movement it
 *   stands and its facing stays.
 * HOW: On a slanting way it turns to the side, unless it already faces one of the way's two directions. It runs if
 *   either speed is that of running.
 */
void PartyMoveBySpeeds(FieldObject *member, s8 across, s8 down, bool pushed)
{
    unsigned pace_across = pace(across), pace_down = pace(down);
    u8 aside = across < 0 ? FACE_LEFT : FACE_RIGHT, ahead = down < 0 ? FACE_UP : FACE_DOWN;

    if (pace_across == 0 && pace_down == 0) {
        picture_stand(member);
        return;
    }
    if (pace_across == 0) {
        member->facing = ahead;
    } else if (pace_down == 0 || member->facing != ahead) {
        member->facing = aside;
    }
    if (pace_across == 2 || pace_down == 2) {
        picture_run(member, pushed);
    } else {
        picture_walk(member);
    }
}
