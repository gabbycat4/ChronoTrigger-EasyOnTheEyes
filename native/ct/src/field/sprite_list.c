/* sprite_list.c: the sprites of a place, put together from the objects' own every frame in the order that lets who
   stands lower hide who stands higher. First come the objects before all others, then the ordinary ones, and last those
   behind all others. */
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
 * But who stands is shown on a whole dot, as sharp and as true to the ground as in the game's own picture. So an object is
 * shown `aside` from its true place: by as much as it takes to stand on the game's own dot when it comes into the picture. It
 * walks on with that, evenly, whatever its speed; and when it has stood for a while where that is no whole dot, it is brought
 * to the nearest one, so slowly that it is not seen. */
enum { PLACES_A_DOT = STEP_DOT, PARTS_A_PLACE = 256 / PLACES_A_DOT, STANDS_FRAMES = 8 };

typedef struct TruePlace {
    u16 at;                             /* where it was the frame before */
    s8 aside;                           /* 16ths of a dot: -16 to 16 */
    u8 stood;                           /* frames, up to STANDS_FRAMES */
} TruePlace;
static struct { TruePlace x, y; bool known; } true_places[FIELD_OBJECTS];
static struct { s16 x, y; } object_fine[FIELD_OBJECTS];

/* What an object is shown more than the whole dots of its place, in 256ths of a dot. */
static s16 fine_of(TruePlace *of, u16 at, bool known)
{
    int part = at % PLACES_A_DOT, off;

    if (!known) {
        of->aside = (s8)-part;
        of->stood = STANDS_FRAMES;
    } else if (of->at != at) {
        of->stood = 0;
    } else if (of->stood < STANDS_FRAMES) {
        of->stood++;
    }
    of->at = at;
    off = (part + of->aside + 2 * PLACES_A_DOT) % PLACES_A_DOT;     /* past a whole dot */
    if (of->stood == STANDS_FRAMES && off != 0) {
        bool back = off < PLACES_A_DOT / 2 ? of->aside > -PLACES_A_DOT : of->aside >= PLACES_A_DOT;

        of->aside = (s8)(of->aside + (back ? -1 : 1));
    }
    return (s16)((part + of->aside) * PARTS_A_PLACE);
}

static void find_true_places(void)
{
    for (unsigned number = 0; number < FIELD_OBJECTS; number++) {
        const FieldObject *object = &field_objects[number];
        bool known = true_places[number].known && object->has_sprites;

        object_fine[number].x = fine_of(&true_places[number].x, object->x, known);
        object_fine[number].y = fine_of(&true_places[number].y, object->y, known);
        true_places[number].known = object->has_sprites;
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
            .figure = (u8)(number + 1), .stands_x = object->screen_x, .stands_y = object->screen_y,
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
