/* glide.c: the picture between two steps of the game (glide.h). */
#include <stdlib.h>
#include <string.h>

#include "eyes/glide.h"

enum { PARTS = 256, JUMP_DOTS = 16, ROUND_DOTS = 1024, FIGURES = 256 };

/* What of a step's picture moves. */
typedef struct Step {
    bool glides, cut_on;
    u16 scene;
    GlideWay layer[LAYERS];             /* where each stands, in 256ths */
    PictureCut cut;
    bool there[FIGURES];                /* by Sprite.figure */
    GlideWay figure[FIGURES];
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
    if (!to->glides) {
        return;
    }
    for (unsigned i = 0; i < LAYERS; i++) {
        const Layer *layer = &picture.layer[i];

        to->layer[i] = (GlideWay){ layer->scroll_x * PARTS + layer->fine_x, layer->scroll_y * PARTS + layer->fine_y };
    }
    for (unsigned i = 0; i < SPRITES; i++) {
        const Sprite *sprite = &picture.sprites[i];

        if (sprite->shown && sprite->figure != 0 && !to->there[sprite->figure]) {
            to->there[sprite->figure] = true;
            to->figure[sprite->figure] = (GlideWay){
                sprite->stands_x * PARTS + sprite->fine_x, sprite->stands_y * PARTS + sprite->fine_y
            };
        }
    }
}

static bool is_jump(GlideWay way)
{
    return abs(way.x) > JUMP_DOTS * PARTS || abs(way.y) > JUMP_DOTS * PARTS;
}

/* The shorter way round: a layer's scroll goes round at ROUND_DOTS. */
static s32 round_way(s32 way)
{
    enum { ALL = ROUND_DOTS * PARTS };

    way = (way % ALL + ALL) % ALL;
    return way >= ALL / 2 ? way - ALL : way;
}

static GlideWay layer_way(unsigned layer)
{
    return (GlideWay){ round_way(before->layer[layer].x - last->layer[layer].x),
                       round_way(before->layer[layer].y - last->layer[layer].y) };
}

/* So much of a way as is still to go. Rounded the same whichever way it leads: the ground and who stands on it go
   opposite ways on the screen, and have to go alike. */
static s32 part_of(s32 way)
{
    s32 much = (abs(way) * back + PARTS / 2) / PARTS;

    return way < 0 ? -much : much;
}

static bool wanted(void)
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
    on = wanted() && last->glides;
    back = 0;
    if (on && before->glides && before->scene == last->scene && !is_jump(layer_way(LAYER_1))) {
        back = between <= 0 ? PARTS : between >= 1 ? 0 : (s32)((1 - between) * PARTS + 0.5f);
    }
}

bool glide_on(void)
{
    return on;
}

GlideWay glide_layer(unsigned layer)
{
    GlideWay way = layer_way(layer), fine = { picture.layer[layer].fine_x, picture.layer[layer].fine_y };

    if (!on) {
        return (GlideWay){ 0, 0 };
    }
    if (back == 0 || is_jump(way)) {
        return fine;
    }
    return (GlideWay){ fine.x + part_of(way.x), fine.y + part_of(way.y) };
}

GlideWay glide_sprite(const Sprite *sprite)
{
    GlideWay ground = layer_way(LAYER_1), way, fine = { sprite->fine_x, sprite->fine_y };

    if (!on || sprite->figure == 0) {
        return (GlideWay){ 0, 0 };
    }
    if (back == 0) {
        return fine;
    }
    way = (GlideWay){ -ground.x, -ground.y };
    if (before->there[sprite->figure]) {
        GlideWay own = { before->figure[sprite->figure].x - last->figure[sprite->figure].x,
                         before->figure[sprite->figure].y - last->figure[sprite->figure].y };

        if (!is_jump((GlideWay){ own.x - way.x, own.y - way.y })) {
            way = own;
        }
    }
    return (GlideWay){ fine.x + part_of(way.x), fine.y + part_of(way.y) };
}

/* An edge between two dots: the first dot that is wholly inside. */
static s16 first_inside(s16 now, s16 then)
{
    s32 at = now * PARTS + part_of((then - now) * PARTS);

    return (s16)((at + PARTS - 1) >> 8);
}

static s16 last_inside(s16 now, s16 then)
{
    return (s16)((now * PARTS + part_of((then - now) * PARTS)) >> 8);
}

PictureCut glide_cut(void)
{
    const PictureCut *now = &last->cut, *then = &before->cut;

    if (!on || back == 0 || !last->cut_on || !before->cut_on) {
        return picture.cut;
    }
    return (PictureCut){ .left = first_inside(now->left, then->left), .right = last_inside(now->right, then->right),
                         .top = first_inside(now->top, then->top), .foot = last_inside(now->foot, then->foot) };
}
