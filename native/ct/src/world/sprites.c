/* sprites.c: the pictures of a frame, from front to back, as sprites. */
#include <stdlib.h>

#include "data/world_script_tables.h"
#include "input/touch.h"
#include "video/picture.h"
#include "world/world_map.h"
#include "world/world_objects.h"

/* A picture as an object asked for it. */
typedef enum ShownOrder { ORDER_IN_FRONT, ORDER_BY_HEIGHT, ORDER_BEHIND } ShownOrder;
typedef struct Shown {
    u8 order;                           /* ShownOrder */
    s32 height;                         /* ORDER_BY_HEIGHT: the greater one is in front */
    s16 x, y;                           /* on the screen */
    u8 x_part, y_part;
    bool on_map, large;
    u8 palette, depth;
    u16 tile, picture, parts;
    u16 figure, since;                  /* for a picture that glides: whose it is */
    s32 true_x, true_y;                 /* and its place, 16.16 */
} Shown;

enum { MOVING_SPRITES = 512 };          /* the tiles that a picture's parts can name go round here */

static Shown shown[2 * WORLD_OBJECTS];
static u16 shown_count;

static Sprite more_sprites[4 * SPRITES];        /* those for which picture.sprites has no room */
static u32 sprites_used;

/*
 * @routine C2:034D WorldClearSprites
 * @routine C2:0C4D WorldFreeSprites
 *
 * WHAT IT DOES: Empties the list of pictures and that of sprites, at the start of a frame.
 */
void WorldClearSprites(void)
{
    for (u32 n = 0; n < SPRITES; n++) {
        picture.sprites[n].shown = false;
    }
    picture.side_sprites = more_sprites;
    picture.side_sprite_count = 0;
    sprites_used = 0;
    shown_count = 0;
}

/*
 * @routine C2:0B53 WorldShowPicture
 *
 * WHAT IT DOES: Notes a picture to be shown in this frame, with the object's place and look.
 *
 * HOW: Two on the map are compared by where they are seen, so that the lower one is in front across the map's edge too.
 * Whatever has a place on the screen alone is behind those on the map.
 */
void WorldShowPictureParts(const WorldObject *object, u16 number, unsigned parts)
{
    enum { ALL_SCREENS = WORLD_HEIGHT };
    int x = world_whole(object->x), y = world_whole(object->y);
    int x_part = object->x >> 8 & 0xFF, y_part = object->y >> 8 & 0xFF;
    Shown *new;

    if (shown_count == COUNT(shown)) {
        return;
    }
    if (object->on_map) {
        x = WorldOnScreenX(x);
        y = WorldOnScreenY(y);
        x_part -= picture.layer[LAYER_2].scroll_x_part;     /* the ground may stand between two dots as well */
        y_part -= picture.layer[LAYER_2].scroll_y_part;
        x -= x_part < 0;
        y -= y_part < 0;
    }
    new = &shown[shown_count++];
    *new = (Shown){
        .order = object->in_front ? ORDER_IN_FRONT : object->unsorted ? ORDER_BEHIND : ORDER_BY_HEIGHT,
        .height = object->on_map ? y + ALL_SCREENS : y - ALL_SCREENS,
        .x = (s16)x, .y = (s16)y, .x_part = (u8)x_part, .y_part = (u8)y_part,
        .on_map = object->on_map, .large = object->large,
        .palette = object->palette, .depth = object->depth,
        .tile = object->tile, .picture = number, .parts = (u16)parts,
        .figure = object >= world_objects && object < world_objects + WORLD_OBJECTS ? (u16)(object - world_objects + 1) : 0,
        .since = object->since, .true_x = object->x, .true_y = object->y
    };
}

void WorldShowPicture(const WorldObject *object, u16 number)
{
    WorldShowPictureParts(object, number, world_pictures[number].count);
}

/* Whether the first of two lies before the second. Of two that are alike the one that was shown first does. */
static bool is_before(const Shown *first, const Shown *second)
{
    if (first->order != second->order) {
        return first->order < second->order;
    }
    return first->order == ORDER_BY_HEIGHT && first->height > second->height;
}

static void sort_shown(void)
{
    for (unsigned n = 1; n < shown_count; n++) {
        Shown moved = shown[n];
        unsigned to = n;

        while (to != 0 && is_before(&moved, &shown[to - 1])) {
            shown[to] = shown[to - 1];
            to--;
        }
        shown[to] = moved;
    }
}

static void add_sprite(Sprite sprite)
{
    if (sprites_used < SPRITES) {
        picture.sprites[sprites_used] = sprite;
    } else if (sprites_used < SPRITES + COUNT(more_sprites)) {
        more_sprites[sprites_used - SPRITES] = sprite;
        picture.side_sprite_count = sprites_used - SPRITES + 1;
    } else {
        return;
    }
    sprites_used++;
}

/* What an object on the map that had its turn before the ground moved is off by, in 256ths of a dot: for a picture that
   glides (eyes/glide.h). */
typedef struct GlideMore { s16 x, y; } GlideMore;

static GlideMore glide_more(const Shown *of)
{
    int x = of->true_x >> 8, y = of->true_y >> 8;

    if (!of->on_map) {
        return (GlideMore){ 0, 0 };
    }
    x = WorldOnScreenX(x >> 8) * 256 + (x & 0xFF) - picture.layer[LAYER_2].scroll_x_part - (of->x * 256 + of->x_part);
    y = WorldOnScreenY(y >> 8) * 256 + (y & 0xFF) - picture.layer[LAYER_2].scroll_y_part - (of->y * 256 + of->y_part);
    /* never so far, but where it is just as near the other way round the world */
    return (GlideMore){ (s16)((x > -0x4000 && x < 0x4000 ? x : 0) - world_ease.x),
                        (s16)((y > -0x4000 && y < 0x4000 ? y : 0) - world_ease.y) };
}

/*
 * @routine C2:0D08 WorldLayOutPicture
 *
 * WHAT IT DOES: Makes the sprites of one picture, at a place on the screen: all its parts that can be seen.
 */
static void lay_out(const Shown *of, int x, int y)
{
    GlideMore more = glide_more(of);
    int size = of->large ? picture.sprite_large : picture.sprite_small;
    int aside = of->on_map ? (abs(world_ease.x) + 255) / 256 : 0;       /* seen so far past the edges */
    int below = of->on_map ? (abs(world_ease.y) + 255) / 256 : 0;
    const WorldPart *part = &world_parts[world_pictures[of->picture].first];

    for (unsigned n = 0; n < of->parts; n++, part++) {
        int left = x + part->x, top = y + part->y;

        if (left <= picture_first_column() - size - aside || left > picture_last_column() + aside
            || top < picture_first_line() - size - below || top > picture_last_line() + below) {
            continue;
        }
        add_sprite((Sprite){
            .x = (s16)left, .y = (s16)top, .x_part = of->x_part, .y_part = of->y_part,
            .tile = (part->tile + of->tile) % MOVING_SPRITES, .palette = of->palette, .priority = of->depth,
            .hflip = part->hflip, .vflip = part->vflip, .large = of->large, .shown = true,
            .figure = of->figure, .figure_since = of->since, .on_ground = of->on_map,
            .stands_x = (s16)x, .stands_y = (s16)y, .fine_x = more.x, .fine_y = more.y
        });
    }
}

/* The sign with the world's year stands at the lower left, where the stick of the touch controls would hide it: beside
   that, then. In columns further to the right. */
static int beside_stick(const Shown *of)
{
    enum { LEFT_END = 64, LOWER_END = 160 };
    const WorldPart *part = &world_parts[world_pictures[of->picture].first];
    int left = of->x, from;

    if (!touch_shows() || world_shown != SHOWS_WORLD || of->x >= LEFT_END || of->y < LOWER_END) {
        return 0;
    }
    for (unsigned n = 0; n < of->parts; n++) {
        left = of->x + part[n].x < left ? of->x + part[n].x : left;
    }
    from = touch_column_beside_stick();
    return from > left ? from - left : 0;
}

/*
 * @routine C2:0CEA WorldLayOutSprites
 *
 * WHAT IT DOES: Turns the frame's pictures, sorted, into sprites.
 *
 * HOW: A picture on the map is there as often as the world comes round in the window.
 */
void WorldLayOutSprites(void)
{
    enum { REACH = 160 };               /* no part lies further from its picture's place, its own size with it */

    sort_shown();
    for (unsigned n = 0; n < shown_count; n++) {
        const Shown *of = &shown[n];
        int x = of->x, y = of->y;

        if (!of->on_map) {
            lay_out(of, x + beside_stick(of), y);
            continue;
        }
        while (x - WORLD_WIDTH > picture_first_column() - REACH) {
            x -= WORLD_WIDTH;
        }
        while (y - WORLD_HEIGHT > picture_first_line() - REACH) {
            y -= WORLD_HEIGHT;
        }
        for (int down = y; down < picture_last_line() + REACH; down += WORLD_HEIGHT) {
            for (int across = x; across < picture_last_column() + REACH; across += WORLD_WIDTH) {
                lay_out(of, across, down);
            }
        }
    }
}
