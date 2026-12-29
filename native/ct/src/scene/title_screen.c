/*
 * title_screen.c: the title. A pendulum swings and comes to rest, a large letter comes round on an arc and the others
 * slide out from behind it, and the word below them comes in over a wave.
 *
 * In a wide window the letter and the word come from beyond its edge, by a longer way in the same time. The pendulum
 * hangs from a thread that the picture ends 64 dots short of its hook: here it goes up to the hook, for a window that
 * shows more of it.
 */
#include <string.h>

#include "data/scene_title_tables.h"
#include "scene/scene_own.h"
#include "scene/scene_routines.h"
#include "scene/scene_state.h"
#include "scene/scene_video.h"
#include "sound/sound.h"

enum {
    TITLE_MUSIC = 0x30,
    THREAD_ROWS = 8,                    /* of the map: from the picture's top up to the hook */
    PLANE_ROW = 64,                     /* where the picture's top is on the plane's map */
    ARC_START = 0xF8, ARC_END = 0x70,
    WAVE_BASE = -0x4A
};

TitleState title;

/* A thread of the pendulum's own cells above its picture, in a map that has the picture's top at a row. */
static void hang_up(TileMap *map, u32 row, u32 rows)
{
    for (u32 above = 1; above <= rows; above++) {
        SceneMapPut(map, 0, row + map->height - above, TITLE_PENDULUM_CELLS, 1, title_pendulum);
    }
}

static void load_picture(void)
{
    Tile *plane = tile_at(&scene_plane_tiles, 0);

    tiles_write(&scene_sprite_tiles, 0, title_sprite_tiles, title_sprite_tile_count);
    tiles_write(&scene_tiles, 0, title_picture_tiles, TITLE_PICTURE_TILES);
    memcpy(plane, title_picture_tiles, TITLE_PLANE_TILES * sizeof(Tile));
    tiles_changed(&scene_plane_tiles, 0, TITLE_PLANE_TILES);
    SceneMapPut(&scene_plane_map, 0, PLANE_ROW, TITLE_PENDULUM_CELLS, TITLE_PENDULUM_CELLS, title_pendulum);
    hang_up(&scene_plane_map, PLANE_ROW, THREAD_ROWS);
    SceneMapPut(&scene_maps[LAYER_1], 0, 0, TITLE_WORD_COLUMNS, TITLE_WORD_ROWS, title_word);
    SceneMapPut(&scene_maps[LAYER_2], 0, 0, TITLE_PENDULUM_CELLS, TITLE_PENDULUM_CELLS, title_pendulum);
    hang_up(&scene_maps[LAYER_2], 0, SCENE_MAP_HEIGHT - TITLE_PENDULUM_CELLS);
}

/*
 * @routine 7E:5978 SceneTitleSetUp
 * @routine 7E:5AB2 SceneSendTilesAndMap
 * @routine 7E:5E3C SceneSendDotTiles
 * WHAT IT DOES: Sets up the title: pictures, maps, colours, the places from which everything moves, and the music.
 */
void SceneTitleSetUp(void)
{
    enum { WHITE = 0x7FFF, LETTERS_COLOUR = 241, GROUPS_START = 0x05A0 };
    static const s16 goals[TITLE_GROUPS] = { 0x0670, 0x0770, 0x0860, 0x09A0, 0x0A90 };

    load_picture();
    memcpy(screen_colours, title_colours, TITLE_COLOURS * sizeof *title_colours);
    screen_colours[LETTERS_COLOUR] = WHITE;
    SceneCopyColours();
    title = (TitleState){ .arc = ARC_START, .emblem_x = 0xD8, .emblem_y = 0x82,
                         .swing = 0x14C8, .swing_width = 0x0200 };
    for (unsigned i = 0; i < TITLE_GROUPS; i++) {
        title.group_x[i] = GROUPS_START;
        title.group_goal[i] = goals[i];
    }
    SceneScriptStart(VIEW_OBJECT, SCRIPT_TITLE);
    SceneScriptRun(VIEW_OBJECT);

    ScenePlaneShows(GROUND_ENDS);
    SceneLayerShows(LAYER_2, &scene_tiles);
    picture.layer[LAYER_2].scroll_x = -0xC0;
    picture.main = SHOW_1;
    picture.sub = SHOW_SPRITES;
    picture.math_with_sub = true;
    picture.math_layers = SHOW_1 | SHOW_BACKDROP;
    picture.wide = true;
    picture.tall = true;
    scene_light = 15;
    scene_fade_frames = scene_fade_left = 1;
    SceneNoColourFades();
    SceneStartMusic(TITLE_MUSIC);
}

/*
 * @routine 7E:5B99 SceneTitleLeaveByButton
 * WHAT IT DOES: A frame task: any button ends the title.
 * HOW: Not while one of two locks is set. The music fades out in a task of its own, and unless L or R is held down with
 * the button a mark is left for the part of the game that comes next.
 */
void SceneTitleLeaveByButton(void)
{
    if (title.closes || title.left || scene_buttons == 0) {
        return;
    }
    title.left = true;
    SceneAddFrameTask(RUN_FADE_OUT_WITH_SOUND);
    if (!(scene_buttons & (BUTTON_L | BUTTON_R))) {
        game.story[STORY_TITLE_LEFT] = 1;
    }
    SceneEndTask();
}

/*
 * @routine 7E:5BBF SceneTitleCalmWaves
 * WHAT IT DOES: A frame task: lets the title's waves grow lower, and ends itself when they are flat.
 */
void SceneTitleCalmWaves(void)
{
    if ((scene_frame & 0x1F) == 0 && --scene_view.horizon == 0) {
        SceneEndTask();
    }
}

/* A size by another one, 256 being the whole, with the first one's sign. */
static s16 share(s16 of, unsigned size)
{
    s16 part = (s16)((u32)scene_size(of) * size >> 8);

    return of < 0 ? (s16)-part : part;
}

/*
 * @routine 7E:5BCF SceneTitleSwing
 * WHAT IT DOES: A frame task: swings the pendulum, a little less far each time.
 * HOW: The cosine of an angle that grows by 7 a frame, times a width that falls by one a frame and stops at 1, is added
 * to half a turn. The scroll down follows from the size, so that the hook stays above the screen.
 */
void SceneTitleSwing(void)
{
    enum { SPEED = 7 };

    title.swing = (u16)(title.swing + SPEED);
    title.angle = HALF_TURN + SceneCosineFine(title.swing) * title.swing_width / 4.0f;
    scene_view.scroll_y = (s16)(SceneDivide(0x10000, (u16)scene_view.size) - 0x100);
    if (title.swing_width > 1) {
        title.swing_width--;
    }
}

/*
 * @routine 7E:5C57 SceneTitleShowPicture
 * WHAT IT DOES: A blank task: shows the swinging picture, or the word that has its place.
 */
void SceneTitleShowPicture(void)
{
    if (!title.word_shows) {
        float size = (u16)scene_view.size > 0 ? (float)(u16)scene_view.size : 1.0f;
        const SceneEye eye = {
            .centre_x = 0x20, .centre_y = -0x40 + PLANE_ROW * 8, .scroll_x = scene_view.scroll_x,
            .scroll_y = 65536.0f / size - 0x100 + PLANE_ROW * 8
        };

        SceneGroundTurned(&scene_plane_tiles, &scene_plane_map, &eye, title.angle, size);
    } else {
        enum { WORD_FROM = -0x100, WORD_TO = -0x30 };

        /* the word comes from beyond the edge: the more of its way is left, the further out it is */
        picture.layer[LAYER_1].scroll_x = (s16)(scene_view.scroll_x
            - view.margin * (WORD_TO - scene_view.scroll_x) / (WORD_TO - WORD_FROM));
        picture.layer[LAYER_1].scroll_y = scene_view.scroll_y;
    }
}

/*
 * @routine 7E:5C98 SceneTitleWheelIn
 * WHAT IT DOES: A frame task: brings the large letter round an arc to the place where it stays, and then ends itself.
 * HOW: The angle falls by two a frame. At the end the pendulum is no longer a turned plane, and the object's next
 * script starts.
 */
void SceneTitleWheelIn(void)
{
    enum { WIDTH = 0xD8, HEIGHT = 0xC3, MIDDLE_X = 0xE0, MIDDLE_Y = -0x40, EMBLEM_HALF = 40 };
    int angle = title.arc - 2;

    if (angle < ARC_END) {
        picture.main = SHOW_1 | SHOW_2 | SHOW_SPRITES;
        picture.sub = 0;
        SceneScriptStart(VIEW_OBJECT, SCRIPT_TITLE_STANDS);
        title.emblem_x = 0x38;
        title.emblem_y = 0x3A;
        SceneEndTask();
        return;
    }
    title.arc = (s16)angle;
    title.emblem_x = (s16)(MIDDLE_X + share(SceneCosine(angle), WIDTH));
    title.emblem_y = (s16)(MIDDLE_Y + (scene_size(SceneSine(angle)) * HEIGHT >> 8));
    if (view.margin > 0) {
        title.emblem_x = (s16)(title.emblem_x
                               + (view.margin + EMBLEM_HALF) * (angle - ARC_END) / (ARC_START - ARC_END));
    }
}

static void draw_list(TitleParts list, int x, int y)
{
    SceneDrawParts(scene_part_list(title_parts, title_parts_starts, list), x, y);
}

/*
 * @routine 7E:5D01 SceneTitleDrawEmblem
 * WHAT IT DOES: A frame task: draws the large letter, in two halves.
 */
void SceneTitleDrawEmblem(void)
{
    draw_list(TITLE_UPPER_HALF, title.emblem_x, title.emblem_y);
    draw_list(TITLE_LOWER_HALF, title.emblem_x, title.emblem_y + 0x40);
}

/*
 * @routine 7E:5D20 SceneTitleDrawLine
 * WHAT IT DOES: A frame task: draws the stroke that belongs to the large letter.
 */
void SceneTitleDrawLine(void)
{
    draw_list(TITLE_LINE, 0x3A, 0x64);
}

/*
 * @routine 7E:5D32 SceneTitleDrawLateLine
 * WHAT IT DOES: A frame task: draws the line about the licence for a time, and lets the buttons end the title a second
 * before it goes.
 */
void SceneTitleDrawLateLine(void)
{
    enum { LAST_SECOND = 60 };

    draw_list(TITLE_LATE_LINE, 0x90, 0xB0);
    title.late_line_frames--;
    if (title.late_line_frames == 0) {
        SceneEndTask();
    } else if (title.late_line_frames == LAST_SECOND) {
        SceneAddFrameTask(RUN_TITLE_LEAVE_BY_BUTTON);
        scene_no_restart = false;
    }
}

/*
 * @routine 7E:5D71 SceneTitleSlideGroups
 * WHAT IT DOES: A frame task: slides five letters out to their places, each at a speed of its own.
 */
void SceneTitleSlideGroups(void)
{
    for (unsigned i = 0; i < TITLE_GROUPS; i++) {
        int x = title.group_x[i] + title_group_speeds[i];

        title.group_x[i] = (s16)(x < title.group_goal[i] ? x : title.group_goal[i]);
        draw_list((TitleParts)(TITLE_GROUP + i), title.group_x[i] >> 4, 0x52);
    }
}

/* The wave's height in a column beside the screen, as it went on from the last one that is there, or has yet to come
   in. */
static s16 wave_beside(int column)
{
    return title.waves[column < 0 ? 0 : column < TITLE_WAVE_COLUMNS ? column : TITLE_WAVE_COLUMNS - 1];
}

/*
 * @routine 7E:5DA7 SceneTitleShowWaves
 * WHAT IT DOES: Called by the object's script: from now on the pendulum lies flat, and the word is there, whose columns
 * can wave.
 */
void SceneTitleShowWaves(void)
{
    title.word_shows = true;
    picture_ground_off();
    picture.mode = 2;
    SceneLayerShows(LAYER_1, &scene_tiles);
    picture.layer[LAYER_1].by_column = true;
    picture.layer[LAYER_1].side_scroll_y = wave_beside;
    scene_view.scroll_y = -0x47;
}

/*
 * @routine 7E:5DB4 SceneTitleColoursOne
 * WHAT IT DOES: Called by the object's script: the line at the foot comes up out of the dark.
 */
void SceneTitleColoursOne(void)
{
    scene_colour_fades[0] = (ColourFade){
        .kind = FADE_DARK, .first = 192, .count = 16, .step = 4, .frames = 1, .level = 0, .end = 0xFF
    };
}

/*
 * @routine 7E:5DE9 SceneTitleColoursTwo
 * WHAT IT DOES: Called by the object's script: the stroke flashes up in yellow and calms down to its colours.
 */
void SceneTitleColoursTwo(void)
{
    scene_colour_fades[0] = (ColourFade){
        .kind = FADE_LIGHT, .first = 176, .count = 11, .step = 2, .frames = 1, .parts = FADES_RED_GREEN,
        .level = 0x80, .end = 0
    };
}

/*
 * @routine 7E:5E1E SceneTitleDrawFoot
 * WHAT IT DOES: A frame task: draws the line at the title's foot.
 */
void SceneTitleDrawFoot(void)
{
    draw_list(TITLE_FOOT, 0x78, 0xD0);
    draw_list(TITLE_FOOT_REST, 0xB8, 0xD0);
}

/*
 * @routine 7E:5FFE SceneTitleWaves
 * WHAT IT DOES: A frame task: lets waves run through the word from the left to the right.
 * HOW: Each column takes over the height of the one to its left, and the first one gets a new height from the sine of
 * the frame count, times the waves' size.
 */
void SceneTitleWaves(void)
{
    memmove(&title.waves[1], &title.waves[0], sizeof title.waves - sizeof title.waves[0]);
    title.waves[0] = (s16)(share(SceneSine(scene_frame << 4), (u16)scene_view.horizon) + WAVE_BASE);
}

/*
 * @routine 7E:6212 SceneTitleSendWaves
 * WHAT IT DOES: A blank task: gives the word's columns their heights.
 */
void SceneTitleSendWaves(void)
{
    memcpy(picture.layer[LAYER_1].column_scroll_y, title.waves, sizeof picture.layer[LAYER_1].column_scroll_y);
}
