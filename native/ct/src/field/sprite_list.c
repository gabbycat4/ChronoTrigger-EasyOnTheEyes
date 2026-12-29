/* sprite_list.c: the sprites of a place, put together from the objects' own every frame in the order that lets who
   stands lower hide who stands higher. First come the objects before all others, then the ordinary ones, and last those
   behind all others. */
#include "eyes/comfort.h"
#include "eyes/even_way.h"
#include "field/field_map.h"
#include "field/field_objects.h"

/* Somebody whom a script keeps just past the place's edge, until they come in. The original's screen ended there; the
   scenery that a wide picture shows beside the place is empty. */
static bool waits_beside(const FieldObject *object)
{
    return !FieldInPlace(object->screen_x) && object->steps_left == 0 && !object->command_under_way;
}

/* ---- where everybody is shown in a picture that glides (eyes/even_way.h) ----
 *
 * An object's place is known to a 16th of a dot, and the game shows the whole dots of it. Most people walk 7 parts of 16 in
 * a frame, and so are seen to go a dot, to stand, to go. Gliding, they are shown where they are, and evenly: a script has its
 * turn every few frames, four for most, and on the last tile a walker goes a dot in one frame and stands for the others.
 * The party goes as the pad has it, but for the rests of an even slanting way (map_scroll_frame.c), and who jumps is shown
 * where they are. */
static EvenWay object_ways[FIELD_OBJECTS];

static void find_ways(void)
{
    for (unsigned number = 0; number < FIELD_OBJECTS; number++) {
        const FieldObject *object = &field_objects[number];
        EvenWay *way = &object_ways[number];
        int went = even_way_went(way, object->x, object->y);
        unsigned frames = object->jumps ? 1 : object_is_party(object) ? walk_step.evened != 0 ? SLANT_TURN : 1
                        : even_way_frames(object->script_delay, went > STEP_DOT ? went : object->speed);

        even_way_goes_on(way, object->has_sprites, object->x, object->y, frames);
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
            .fine_x = object_ways[number].fine_x, .fine_y = object_ways[number].fine_y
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
    find_ways();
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
