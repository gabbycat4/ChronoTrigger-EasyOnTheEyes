/* map_scroll.c: moving a world's layers, and where its places are on the screen. */
#include <stdlib.h>

#include "eyes/ease.h"
#include "world/world_map.h"
#include "world/world_objects.h"

/*
 * @routine C2:0568 WorldScrollAcross
 * @routine C2:059D WorldScrollLeft
 * @routine C2:0607 WorldScrollRight
 *
 * WHAT IT DOES: Moves a layer sideways, round the world.
 */
void WorldScrollAcross(unsigned layer, int dots)
{
    world_map.layers[layer].x = (u16)world_wrap_x(world_map.layers[layer].x + dots);
}

/*
 * @routine C2:066C WorldScrollUpOrDown
 * @routine C2:06A1 WorldScrollUpSteps
 * @routine C2:070B WorldScrollDownSteps
 *
 * WHAT IT DOES: Moves a layer up or down, round the world.
 */
void WorldScrollUpOrDown(unsigned layer, int dots)
{
    world_map.layers[layer].y = (u16)world_wrap_y(world_map.layers[layer].y + dots);
}

int WorldOnScreenX(int x)
{
    enum { MIDDLE = SCREEN_WIDTH / 2 };

    return world_way_across(world_map.layers[1].x + MIDDLE, x) + MIDDLE;
}

int WorldOnScreenY(int y)
{
    enum { MIDDLE = SCREEN_LINES / 2 };

    return world_way_down(world_map.layers[1].y + MIDDLE, y) + MIDDLE;
}

WorldEase world_ease;

/* What the view has gone, however often round the world, in 256ths of a dot. */
static struct { s32 x, y, from_x, from_y; Ease ease_x, ease_y; } camera;

/* A frame of the shown camera (eyes/ease.h). The view goes by layer 2, and the others go along with it. */
static void camera_goes_on(void)
{
    const Layer *ground = &picture.layer[LAYER_2];
    s32 x = world_map.layers[1].x * EASE_DOT + ground->scroll_x_part;
    s32 y = world_map.layers[1].y * EASE_DOT + ground->scroll_y_part;
    s32 way_x = x - camera.from_x, way_y = y - camera.from_y;

    camera.x += abs(way_x) < WORLD_WIDTH * EASE_DOT / 2 ? way_x : way_x < 0 ? way_x + WORLD_WIDTH * EASE_DOT
                                                                            : way_x - WORLD_WIDTH * EASE_DOT;
    camera.y += abs(way_y) < WORLD_HEIGHT * EASE_DOT / 2 ? way_y : way_y < 0 ? way_y + WORLD_HEIGHT * EASE_DOT
                                                                             : way_y - WORLD_HEIGHT * EASE_DOT;
    camera.from_x = x;
    camera.from_y = y;
    if (picture.off || picture.brightness == 0) {       /* what comes out of the dark stands still at once */
        camera.ease_x.known = camera.ease_y.known = false;
    }
    world_ease.x = (s16)ease_goes_on(&camera.ease_x, camera.x);
    world_ease.y = (s16)ease_goes_on(&camera.ease_y, camera.y);
}

/*
 * The picture's scrolls. A window that would show the clouds of layer 3 twice has the long map of them. Under the
 * floating land the clouds are a square of 64 dots, over and over; a wide window has a sheet of them instead that is
 * put together from it and comes again after 768 dots.
 */
void WorldShowLayers(void)
{
    int columns = picture_last_column() - picture_first_column() + 1;
    bool long_one = world_layer_3_is_long && columns > (int)world_layer_3_map.width * 8;

    bool wide_clouds = world_is(WORLD_OVER_CLOUDS) && view.margin > 0;

    picture.layer[LAYER_1].tiles = wide_clouds ? &world_wide_clouds_set : &world_ground_tiles;
    picture.layer[LAYER_1].map = wide_clouds ? &world_wide_clouds_map : &world_layer_maps[0];
    picture.layer[LAYER_3].map = long_one ? &world_long_layer_3_map : &world_layer_3_map;
    camera_goes_on();
    for (unsigned layer = LAYER_1; layer <= LAYER_3; layer++) {
        picture.layer[layer].fine_x = world_ease.x;
        picture.layer[layer].fine_y = world_ease.y;
    }
    for (unsigned layer = 0; layer < 2; layer++) {
        picture.layer[layer].scroll_x = (s16)world_map.layers[layer].x;
        picture.layer[layer].scroll_y = (s16)world_map.layers[layer].y;
    }
}
