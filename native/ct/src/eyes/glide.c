/* glide.c: the picture between two steps of the game (glide.h). */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "eyes/glide.h"

/* A layer that drifts by itself can be faster than the ground ever is. */
enum { PARTS = 256, JUMP_DOTS = 16, DRIFT_DOTS = 40, PLACE_DOTS = 1024 };

/* What of a step's picture moves. */
typedef struct Step {
    u8 glides;                          /* Glides */
    bool cut_on;
    u16 scene;
    GlideWay layer[LAYERS];             /* where each stands, in 256ths */
    PictureCut cut;
    GlideWay round[LAYERS];             /* and after how much it comes round */
    bool there[FIGURES_KNOWN];                /* by Sprite.figure */
    u16 since[FIGURES_KNOWN];
    GlideWay figure[FIGURES_KNOWN];
} Step;

static Step steps[2];
static Step *last = &steps[0], *before = &steps[1];
static u64 step_number;
static bool any, on;
static s32 back;                        /* how far from the last step back to the one before, in 256ths of the way */

static void look(Step *to)
{
    memset(to, 0, sizeof *to);
    to->glides = picture.glides;
    to->scene = picture.scene;
    to->cut_on = picture.cut_on;
    to->cut = picture.cut;
    for (unsigned i = 0; i < LAYERS; i++) {
        to->round[i] = (GlideWay){ PLACE_DOTS * PARTS, PLACE_DOTS * PARTS };
    }
    if (to->glides == GLIDES_NOT) {
        return;
    }
    for (unsigned i = 0; i < LAYERS; i++) {
        const Layer *layer = &picture.layer[i];

        to->layer[i] = (GlideWay){ layer->scroll_x * PARTS + layer->scroll_x_part + layer->fine_x,
                                   layer->scroll_y * PARTS + layer->scroll_y_part + layer->fine_y };
        if (to->glides == GLIDES_WORLD && layer->map != NULL) {
            to->round[i] = (GlideWay){ layer->map->width * 8 * PARTS, layer->map->height * 8 * PARTS };
        }
    }
    for (unsigned i = 0; i < SPRITES; i++) {
        const Sprite *sprite = &picture.sprites[i];

        if (sprite->shown && sprite->figure != 0 && !to->there[sprite->figure]) {
            to->there[sprite->figure] = true;
            to->since[sprite->figure] = sprite->figure_since;
            to->figure[sprite->figure] = (GlideWay){
                sprite->stands_x * PARTS + sprite->x_part + sprite->fine_x,
                sprite->stands_y * PARTS + sprite->y_part + sprite->fine_y
            };
        }
    }
}

static bool is_jump(GlideWay way, int dots)
{
    return abs(way.x) > dots * PARTS || abs(way.y) > dots * PARTS;
}

/* The shorter way round. */
static s32 round_way(s32 way, s32 all)
{
    way = (way % all + all) % all;
    return way >= all / 2 ? way - all : way;
}

/* The layer that people stand on. */
static unsigned ground(void)
{
    return last->glides == GLIDES_WORLD ? LAYER_2 : LAYER_1;
}

static GlideWay layer_way(unsigned layer)
{
    return (GlideWay){ round_way(before->layer[layer].x - last->layer[layer].x, last->round[layer].x),
                       round_way(before->layer[layer].y - last->layer[layer].y, last->round[layer].y) };
}

/* So much of a way as is still to go. Rounded the same whichever way it leads: the ground and who stands on it go
   opposite ways on the screen, and have to go alike. */
static s32 part_of(s32 way)
{
    s32 much = (abs(way) * back + PARTS / 2) / PARTS;

    return way < 0 ? -much : much;
}

bool glide_wanted(void)
{
    static int asked = -1;

    if (asked < 0) {
        const char *word = getenv("CT_GLIDE");

        asked = word == NULL || strcmp(word, "0") != 0;
    }
    return asked != 0;
}

void glide_start(float between)
{
    u64 number = nshvc_updates();

    if (!any || number != step_number || picture.scene != last->scene || picture.glides != last->glides) {
        Step *now = before;

        before = last;
        last = now;
        look(last);
        step_number = number;
        if (!any) {
            *before = *last;
            any = true;
        }
    }
    on = glide_wanted() && last->glides != GLIDES_NOT;
    back = 0;
    if (on && before->glides == last->glides && before->scene == last->scene && !is_jump(layer_way(ground()), JUMP_DOTS)) {
        back = between <= 0 ? PARTS : between >= 1 ? 0 : (s32)((1 - between) * PARTS + 0.5f);
    }
}

bool glide_on(void)
{
    return on;
}

float glide_speed(void)
{
    GlideWay way = layer_way(ground());

    if (!on || before->glides != last->glides || before->scene != last->scene || is_jump(way, JUMP_DOTS)) {
        return 0;
    }
    return sqrtf((float)way.x * (float)way.x + (float)way.y * (float)way.y) / PARTS;
}

GlideWay glide_layer(unsigned layer)
{
    GlideWay way, fine = { picture.layer[layer].fine_x, picture.layer[layer].fine_y };

    if (!on) {
        return (GlideWay){ 0, 0 };
    }
    way = layer_way(layer);
    if (picture.layer[layer].stays) {
        return (GlideWay){ 0, 0 };
    }
    if (back == 0 || is_jump(way, layer == ground() ? JUMP_DOTS : DRIFT_DOTS)) {
        return fine;
    }
    return (GlideWay){ fine.x + part_of(way.x), fine.y + part_of(way.y) };
}

GlideWay glide_sprite(const Sprite *sprite)
{
    GlideWay under, way, fine = { sprite->fine_x, sprite->fine_y };

    if (!on || sprite->figure == 0) {
        return (GlideWay){ 0, 0 };
    }
    if (back == 0) {
        return fine;
    }
    under = layer_way(ground());
    way = sprite->on_ground ? (GlideWay){ -under.x, -under.y } : (GlideWay){ 0, 0 };
    if (before->there[sprite->figure] && before->since[sprite->figure] == last->since[sprite->figure]) {
        GlideWay own = { before->figure[sprite->figure].x - last->figure[sprite->figure].x,
                         before->figure[sprite->figure].y - last->figure[sprite->figure].y };

        if (last->glides == GLIDES_WORLD && sprite->on_ground) {        /* whoever is seen round the world's edge */
            own = (GlideWay){ round_way(own.x, last->round[LAYER_2].x), round_way(own.y, last->round[LAYER_2].y) };
        }
        if (!is_jump((GlideWay){ own.x - way.x, own.y - way.y }, JUMP_DOTS)) {
            way = own;
        }
    }
    return (GlideWay){ fine.x + part_of(way.x), fine.y + part_of(way.y) };
}

/* An edge between two dots: the first dot that is wholly inside. */
static s16 first_inside(s32 now, s32 then)
{
    s32 at = now + part_of(then - now);

    return (s16)((at + PARTS - 1) >> 8);
}

static s16 last_inside(s32 now, s32 then)
{
    return (s16)((now + part_of(then - now)) >> 8);
}

/* An edge with its fraction. */
static s32 fine_edge(s16 whole, s16 fine) { return whole * PARTS + fine; }

PictureCut glide_cut(void)
{
    const PictureCut *now = &last->cut, *then = &before->cut;

    if (!on || !last->cut_on) {
        return picture.cut;
    }
    if (!before->cut_on) {
        then = now;
    }
    return (PictureCut){
        .left = first_inside(fine_edge(now->left, now->fine_left), fine_edge(then->left, then->fine_left)),
        .right = last_inside(fine_edge(now->right, now->fine_right), fine_edge(then->right, then->fine_right)),
        .top = first_inside(fine_edge(now->top, now->fine_top), fine_edge(then->top, then->fine_top)),
        .foot = last_inside(fine_edge(now->foot, now->fine_foot), fine_edge(then->foot, then->fine_foot))
    };
}
