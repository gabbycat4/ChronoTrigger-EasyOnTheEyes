/* place_name_banner.c: the name of the place that the party stands on, or flies over. */
#include "data/world_figures_tables.h"
#include "system/state.h"
#include "world/world_craft.h"
#include "world/world_map.h"
#include "world/world_people.h"

TextWriter world_name_writer;
STATE_LINK(world_name_writer.texts);
STATE_LINK(world_name_writer.canvas.tiles);

enum { NAME_ROW_APART = 16 };

/*
 * @routine C2:5798 WorldPlaceNameClear
 *
 * WHAT IT DOES: Takes away what is written.
 */
void WorldPlaceNameClear(void)
{
    TextCanvasClear(&(TextCanvas){
        .tiles = &world_sprite_tiles, .first = NAME_TILES, .row_apart = NAME_ROW_APART, .columns = NAME_COLUMNS
    });
}

/*
 * @routine C2:5663 WorldPlaceNameWait
 */
static void begin_name(void)
{
    TextWriter *writer = &world_name_writer;

    WorldPlaceNameClear();
    writer->canvas = (TextCanvas){
        .tiles = &world_sprite_tiles, .first = NAME_TILES, .row_apart = NAME_ROW_APART, .columns = NAME_COLUMNS
    };
    writer->margin = TEXT_MARGIN_NONE;
    writer->letters_a_step = 1;
    TextStart(writer, &world_place_names, world_map.place_name);
}

/* Over or under whoever leads, with its middle there: how many of its sprites the name takes and where it begins. */
static unsigned place_name(WorldObject *banner)
{
    enum { PARTS_MOST = NAME_COLUMNS / 2, BELOW_EPOCH = 64 };

    if (game.travel.by == BY_EPOCH) {
        world_put_object(banner, game.travel.epoch.x, game.travel.epoch.y + BELOW_EPOCH);
    } else {
        world_put_object(banner, game.travel.walkers[0].x, game.travel.walkers[0].y);
    }
    banner->x -= world_name_writer.dots * (WORLD_DOT / 2);
    return PARTS_MOST;
}

/*
 * @routine C2:56F9 WorldPlaceNameShow
 * @routine C2:5775 WorldPlaceNameBuildPicture
 */
static void show_name(WorldObject *banner)
{
    u16 number = world_picture_steps[world_picture_scripts[PICTURE_PLACE_NAME]].to;
    unsigned parts;

    if ((game.travel.epoch_status & EPOCH_IN_TIME) != 0) {
        return;
    }
    parts = place_name(banner);
    WorldShowPictureParts(banner, number, parts < world_pictures[number].count ? parts : world_pictures[number].count);
}

/*
 * @routine C2:5628 WorldPlaceNameRun
 * @routine C2:563F WorldPlaceNameStart
 * @routine C2:5699 WorldPlaceNameDraw
 *
 * WHAT IT DOES: Shows the name of a place as long as there is one to be shown: it is written a letter a frame, unseen,
 * and then it is there.
 */
bool WorldPlaceNameRun(WorldObject *banner)
{
    enum { BEGINS, WAITS, IS_WRITTEN, IS_SHOWN };

    switch (banner->state) {
    case BEGINS:
        world_craft_look(banner, true, DEPTH_IN_AIR);
        banner->state = WAITS;
        /* fall through */
    case WAITS:
        if (world_map.place_name == 0) {
            return false;
        }
        begin_name();
        banner->state = IS_WRITTEN;
        /* fall through */
    case IS_WRITTEN:
        TextStep(&world_name_writer);
        if (world_name_writer.stop == TEXT_STEP_DONE) {
            return false;
        }
        banner->state = IS_SHOWN;
        /* fall through */
    default:
        if (world_map.place_name == 0 || world_map.place_name_again) {
            world_map.place_name_again = false;
            banner->state = WAITS;
            return false;
        }
        show_name(banner);
        return false;
    }
}
