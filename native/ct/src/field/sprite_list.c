/* sprite_list.c: the sprites of a place, put together from the objects' own every frame in the order that lets who
   stands lower hide who stands higher. First come the objects before all others, then the ordinary ones, and last those
   behind all others. */
#include <stdlib.h>

#include "field/field_map.h"
#include "field/field_objects.h"

/* Somebody whom a script keeps just past the place's edge, until they come in. The original's screen ended there; the
   scenery that a wide picture shows beside the place is empty. */
static bool waits_beside(const FieldObject *object)
{
    return !FieldInPlace(object->screen_x) && object->steps_left == 0 && !object->command_under_way;
}

/* ---- true places, for a picture that glides (eyes/glide.h) ----
 *
 * An object's place is known to a 16th of a dot, and the game shows the whole dots of it. Most people walk 7 parts of 16 in
 * a frame, and so are seen to go a dot, to stand, to go. Gliding, they are shown where they are.
 *
 * But they do not walk evenly either. A script has its turn every few frames, four for most: between two of its steps a
 * walker can stand for some, and on the last tile it goes a dot in one frame and stands for the others. So everybody but the
 * party is shown at the middle of their places in the last frames: as many as make a whole number of turns, which leaves
 * nothing of that to be seen. They set out and stop softly for it, and are behind their place by BEHIND_MOST at the most.
 * Who jumps is shown where they are.
 *
 * Who stands is shown on a whole dot, as sharp and as true to the ground as in the game's own picture. So an object is
 * shown `aside` from its place: by as much as it takes to stand on the game's own dot when it comes into the picture. It
 * walks on with that; and when it has stood for a while where that is no whole dot, it is brought to the nearest one, so
 * slowly that it is not seen. */
enum {
    PLACES_A_DOT = STEP_DOT, PARTS_A_PLACE = 256 / PLACES_A_DOT, BEHIND_MOST = 7 * PLACES_A_DOT / 2,
    FRAMES_KEPT = 16, FRAMES_WANTED = 12, STANDS_FRAMES = FRAMES_KEPT + 4, SET_ELSEWHERE = 16 * PLACES_A_DOT
};

typedef struct TruePlace {
    u16 at[FRAMES_KEPT];                /* in the last frames, the newest first */
    s8 aside;                           /* 16ths of a dot: -16 to 16 */
    u8 stood;                           /* frames, up to STANDS_FRAMES */
} TruePlace;
static struct { TruePlace x, y; bool known; u8 frames; } true_places[FIELD_OBJECTS];
static struct { s16 x, y; } object_fine[FIELD_OBJECTS];

/* The way from one place to another; they go round at the map's largest size. */
static int way_to(u16 from, u16 to) { return (s16)(u16)(to - from); }

static void place_begins(TruePlace *of, u16 at)
{
    for (unsigned i = 0; i < FRAMES_KEPT; i++) {
        of->at[i] = at;
    }
    of->aside = (s8)-(at % PLACES_A_DOT);
    of->stood = STANDS_FRAMES;
}

static void place_goes_on(TruePlace *of, u16 at)
{
    int off = (at % PLACES_A_DOT + of->aside + 2 * PLACES_A_DOT) % PLACES_A_DOT;    /* past a whole dot */

    if (of->at[0] != at) {
        of->stood = 0;
    } else if (of->stood < STANDS_FRAMES) {
        of->stood++;
    }
    for (unsigned i = FRAMES_KEPT - 1; i > 0; i--) {
        of->at[i] = of->at[i - 1];
    }
    of->at[0] = at;
    if (of->stood == STANDS_FRAMES && off != 0) {
        /* to the nearer one, unless that is more than a dot from its place */
        bool back = off < PLACES_A_DOT / 2 ? of->aside - off >= -PLACES_A_DOT : of->aside - off > 0;

        of->aside = (s8)(of->aside + (back ? -1 : 1));
    }
}

/* What an object is shown more than the whole dots of its place, in 256ths of a dot. */
static s16 fine_of(const TruePlace *of, unsigned frames)
{
    int sum = 0;

    for (unsigned i = 1; i < frames; i++) {
        sum += way_to(of->at[0], of->at[i]);
    }
    return (s16)((of->at[0] % PLACES_A_DOT + of->aside) * PARTS_A_PLACE + sum * PARTS_A_PLACE / (int)frames);
}

/* Of how many frames an object's places are taken together. */
static unsigned frames_for(const FieldObject *object, int went)
{
    unsigned turn = object->script_delay != 0 ? object->script_delay : 1, frames;
    int speed = went > PLACES_A_DOT ? went : object->speed;

    if (object_is_party(object) || object->jumps) {
        return 1;
    }
    if (turn > FRAMES_KEPT) {
        turn = FRAMES_WANTED;
    }
    frames = (FRAMES_WANTED + turn - 1) / turn * turn;
    if (frames > FRAMES_KEPT) {
        frames = turn;
    }
    while (frames > turn && (int)(frames - 1) * speed > 2 * BEHIND_MOST) {
        frames -= turn;
    }
    if ((int)(frames - 1) * speed > 2 * BEHIND_MOST) {      /* faster than that: as many as may be */
        frames = 1 + 2 * BEHIND_MOST / (unsigned)speed;
    }
    return frames;
}

static void find_true_places(void)
{
    for (unsigned number = 0; number < FIELD_OBJECTS; number++) {
        const FieldObject *object = &field_objects[number];
        TruePlace *x = &true_places[number].x, *y = &true_places[number].y;
        u8 *frames = &true_places[number].frames;
        int went_x = abs(way_to(x->at[0], object->x)), went_y = abs(way_to(y->at[0], object->y));
        int went = went_x > went_y ? went_x : went_y;
        unsigned wanted = frames_for(object, went);

        if (!true_places[number].known || !object->has_sprites || went > SET_ELSEWHERE) {
            place_begins(x, object->x);
            place_begins(y, object->y);
            *frames = (u8)wanted;
        } else {
            place_goes_on(x, object->x);
            place_goes_on(y, object->y);
            *frames = (u8)(*frames < wanted ? *frames + 1 : *frames > wanted ? *frames - 1 : *frames);  /* bit by bit */
        }
        true_places[number].known = object->has_sprites;
        object_fine[number].x = fine_of(x, *frames);
        object_fine[number].y = fine_of(y, *frames);
    }
}

/*
 * @routine C0:B309 SpriteListAddObject, C0:B701 ObjectSpritesUpdate, C0:B788 ObjectMoveSprites4,
 *   C0:B8CA ObjectShowPose4, C0:BA65 ObjectMoveSprites8, C0:BCDC ObjectShowPose8, C0:BFF2 ObjectMoveSprites12,
 *   C0:C2BF ObjectShowPose12, C0:C73A ObjectMoveSprites24, C0:C6E7 ObjectPlaceFourAcross
 * WHAT IT DOES: Puts an object's sprites into the list, at the place where it stands now.
 * HOW: Its upper and its lower part have a priority each. A figure of 24 sprites has the lower of the two for all of
 *   it, whatever the ground says.
 */
static void add_object(u8 number)
{
    enum { HUGE_PRIORITY = 2 };
    const FieldObject *object = &field_objects[number];
    unsigned count = look_sprites(object->look.size);

    if (!object->has_sprites || waits_beside(object) || MapRoomHides(object->screen_x, object->screen_y)) {
        return;
    }
    for (unsigned n = 0; n < count && field_sprite_count < FIELD_SPRITES; n++) {
        const ObjectSprite *part = &object_sprites[number][n];
        u8 priority = part->upper ? object->upper_priority : object->lower_priority;

        field_sprites[field_sprite_count++] = (Sprite){
            .x = (s16)(object->screen_x + part->dx), .y = (s16)(object->screen_y + part->dy),
            .tile = object_tile(number, n), .palette = (u8)(FIELD_FIGURE_PALETTES + number),
            .priority = object->look.size == LOOK_HUGE ? HUGE_PRIORITY : priority, .large = true, .shown = true,
            .figure = (u16)(number + 1), .on_ground = true, .stands_x = object->screen_x, .stands_y = object->screen_y,
            .fine_x = object_fine[number].x, .fine_y = object_fine[number].y
        };
    }
}

/*
 * @routine C0:B271 SpriteListBuild
 * WHAT IT DOES: Builds the frame's list of sprites from all objects that are seen.
 * HOW: An earlier sprite hides a later one. So for each of the three depths it goes through the rows from the lowest
 *   up, and in each through its list. The rooms of tiles that it shows are left alone until the next list is made.
 */
void SpriteListBuild(void)
{
    static const u8 front_to_back[] = { DEPTH_BEFORE, DEPTH_ORDINARY, DEPTH_BEHIND };

    field_sprite_count = 0;
    find_true_places();
    for (unsigned number = 0; number < FIELD_OBJECTS; number++) {
        object_rooms[number].listed = object_rooms[number].made;
    }
    for (unsigned depth = 0; depth < COUNT(front_to_back); depth++) {
        for (int row = OBJECT_ROW_END - 1; row >= OBJECT_ROW_FIRST; row--) {
            u8 number = row_first[row - OBJECT_ROW_FIRST];

            while (number != NO_OBJECT) {
                if (field_objects[number].depth_list == front_to_back[depth]) {
                    add_object(number);
                }
                number = field_objects[number].after;
            }
        }
    }
}
