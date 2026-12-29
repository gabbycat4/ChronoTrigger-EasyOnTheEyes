/*
 * battle_sprite_list.c: the sprites of a battle: all figures from front to back, each with what belongs to it.
 *
 * A sprite earlier in the list covers a later one, so the figures are sorted by how low they stand, the lowest first.
 * With each figure come, in this order, the effect sprites before it (or the mark of its state, or the number over it),
 * the figure, the effect sprites behind it, its shadow and its trail.
 */
#include "btlgfx/btlgfx_figures.h"
#include "btlgfx/btlgfx_menus.h"
#include "btlgfx/btlgfx_screen.h"
#include "btlgfx/btlgfx_scripts.h"
#include "data/btlgfx_actions_tables.h"
#include "data/btlgfx_figures_tables.h"
#include "eyes/even_way.h"

#include <stdlib.h>
#include <string.h>

enum { TILE_SHADOW = COMMON_TILES + 2 };

static unsigned sprite_count;           /* in the frame's list so far */
static unsigned front_place, front_count;       /* battle_sprites_in_front: where its sprites are in it, and how many */

/* ---- a picture that glides (eyes/glide.h) ----
 *
 * Whose the next sprites are, and the spot that their maker is at. The parts of a figure go by the spot where it is drawn,
 * its leap with it; its shadow and the mark of its state by where it stands on the ground. */
typedef enum GlideOf {                  /* Sprite.figure: behind those of the field */
    OF_NOBODY = 0, OF_FIGURE = FIELD_OBJECTS + 1, OF_GROUND = OF_FIGURE + FIGHTERS, OF_NUMBER = OF_GROUND + FIGHTERS,
    OF_EFFECT = OF_NUMBER + FIGHTERS, OF_HAND = OF_EFFECT + EFFECT_SPRITES
} GlideOf;
static struct { u16 figure; s16 x, y, fine_x, fine_y; } now_of;

static void sprites_of(unsigned figure, int x, int y, const EvenWay *way)
{
    now_of.figure = (u16)figure;
    now_of.x = (s16)x;
    now_of.y = (s16)y;
    now_of.fine_x = way != NULL ? way->fine_x : 0;
    now_of.fine_y = way != NULL ? way->fine_y : 0;
}

/* Where the figures are drawn, and where they stand. */
static EvenWay drawn_ways[FIGHTERS], ground_ways[FIGHTERS], effect_ways[EFFECT_SPRITES];
/* Where the figures, and behind them the effect sprites, stood when the list was made or their sprites were last moved on
   (BattleGfxFollowFigures). */
static Point listed_at[FIGHTERS + EFFECT_SPRITES];

void BattleGfxForgetWays(void)
{
    memset(drawn_ways, 0, sizeof drawn_ways);
    memset(ground_ways, 0, sizeof ground_ways);
    memset(effect_ways, 0, sizeof effect_ways);
}

/* A mover's place in 16ths of a dot. */
static u16 even(int dots) { return (u16)(dots * EVEN_DOT); }

/* An enemy between actions goes so many dots every so many frames, and those who move as one do as their leader. While an
   action is shown everybody goes at the pace of the script, and is only shown evenly between two steps of it. Whoever is
   one body with others goes as they do. */
static unsigned frames_of(unsigned n)
{
    const BattleFigure *figure = &figures[n];
    const Mover *mover = figure_mover(n);

    if (action_show.playing) {
        return mover->moving && mover->step_delay <= EVEN_FRAMES_KEPT / 2 && mover->step_delay != 0 ? mover->step_delay : 1;
    }
    if (!is_enemy((u8)n) || figure->part_of_special_enemy || figure_show.joined_enemy) {
        return 1;
    }
    if (figure_show.leader_present) {
        figure = enemy_figure(figure_show.leader);
    }
    return even_way_frames(figure->usual_delay,
                           figure->usual_speed * EVEN_DOT / (figure->usual_delay != 0 ? figure->usual_delay : 1));
}

/* What an effect sprite goes along with in the end: a figure, or FIGHTERS + an effect sprite, which may be itself. */
static unsigned carrier_of(unsigned sprite)
{
    for (unsigned n = 0; n < EFFECT_SPRITES && effect_sprites[sprite].leader != LEADER_NONE; n++) {
        if (effect_sprites[sprite].leader < FIGHTERS) {
            return effect_sprites[sprite].leader;
        }
        sprite = (unsigned)(effect_sprites[sprite].leader - LEADER_SPRITE) % EFFECT_SPRITES;
    }
    return FIGHTERS + sprite;
}

static unsigned effect_frames(unsigned sprite)
{
    unsigned carrier = carrier_of(sprite);
    const Mover *mover;

    if (carrier < FIGHTERS) {
        return frames_of(carrier);
    }
    mover = sprite_mover(carrier - FIGHTERS);
    return mover->moving && mover->step_delay != 0 && mover->step_delay <= EVEN_FRAMES_KEPT / 2 ? mover->step_delay : 1;
}

static void find_ways(void)
{
    for (unsigned n = 0; n < FIGHTERS; n++) {
        const Mover *mover = figure_mover(n);
        const BattleFigure *figure = &figures[n];
        unsigned frames = frames_of(n);

        listed_at[n] = (Point){ mover->x, mover->y };
        even_way_goes_on(&drawn_ways[n], figure->present, even(mover->x + figure->shift_x), even(mover->y + figure->shift_y),
                         frames);
        even_way_goes_on(&ground_ways[n], figure->present, even(mover->x), even(mover->y), frames);
    }
    for (unsigned n = 0; n < EFFECT_SPRITES; n++) {
        const Mover *mover = sprite_mover(n);
        const EffectSprite *effect = &effect_sprites[n];

        listed_at[FIGHTERS + n] = (Point){ mover->x, mover->y };
        even_way_goes_on(&effect_ways[n], action_show.playing && effect->shown && effect->play.frames_left != 0,
                         even(mover->x + effect->shift_x), even(mover->y + effect->shift_y), effect_frames(n));
    }
}

static void move_sprites(unsigned figure, Point more)
{
    enum { PARTS = 256 };

    for (unsigned n = 0; n < SPRITES; n++) {
        if (picture.sprites[n].shown && picture.sprites[n].figure == figure) {
            picture.sprites[n].fine_x = (s16)(picture.sprites[n].fine_x + more.x * PARTS);
            picture.sprites[n].fine_y = (s16)(picture.sprites[n].fine_y + more.y * PARTS);
        }
    }
}

/* Moves on what is drawn at a mover: a figure's sprites, or an effect sprite's, and all that goes along with it. Who is shown
   behind his place comes there by himself, and who is put elsewhere is there with the next frame. */
static void follow(unsigned number, const Mover *mover, const EvenWay *way)
{
    enum { ELSEWHERE = EVEN_SET_ELSEWHERE / EVEN_DOT };
    Point more = { (s16)(mover->x - listed_at[number].x), (s16)(mover->y - listed_at[number].y) };

    if ((more.x == 0 && more.y == 0) || abs(more.x) > ELSEWHERE || abs(more.y) > ELSEWHERE || !way->known
        || way->frames != 1) {
        return;
    }
    listed_at[number] = (Point){ mover->x, mover->y };
    if (number < FIGHTERS) {
        move_sprites(OF_FIGURE + number, more);
        move_sprites(OF_GROUND + number, more);
    }
    for (unsigned n = 0; n < EFFECT_SPRITES; n++) {
        if (carrier_of(n) == number) {
            move_sprites(OF_EFFECT + n, more);
        }
    }
}

/* The last bit of a run or a leap comes from the script, which has its turn when the list of sprites is made already. By
   the list he would stand still for a step and then make up for it. A pose is as the list has it. */
void BattleGfxFollowFigures(void)
{
    if (!action_show.playing) {
        return;
    }
    for (unsigned n = 0; n < FIGHTERS; n++) {
        follow(n, figure_mover(n), &ground_ways[n]);
    }
    for (unsigned n = 0; n < EFFECT_SPRITES; n++) {
        if (carrier_of(n) == FIGHTERS + n) {
            follow(FIGHTERS + n, sprite_mover(n), &effect_ways[n]);
        }
    }
}

/* A sprite whose place is one of the battle's, as the picture has it: moved along with the ground. */
static Sprite on_ground(const Sprite *sprite)
{
    Sprite moved = *sprite;

    moved.x = (s16)(moved.x + field_slide_x);
    moved.y = (s16)(moved.y + field_slide_y);
    moved.shown = true;
    moved.figure = now_of.figure;
    moved.figure_since = 0;
    moved.on_ground = true;
    moved.stands_x = (s16)(now_of.x + field_slide_x);
    moved.stands_y = (s16)(now_of.y + field_slide_y);
    moved.fine_x = (s16)(now_of.fine_x - picture.layer[LAYER_1].fine_x);
    moved.fine_y = (s16)(now_of.fine_y - picture.layer[LAYER_1].fine_y);
    return moved;
}

static void add_sprite(const Sprite *sprite)
{
    if (sprite_count < SPRITES) {
        picture.sprites[sprite_count++] = on_ground(sprite);
    }
}

/* A large sprite of the battle's, at a place on the field. */
static void add(int x, int y, unsigned tile, unsigned palette, unsigned priority, bool hflip, bool vflip)
{
    add_sprite(&(Sprite){
        .x = (s16)x, .y = (s16)y, .tile = (u16)tile, .palette = (u8)palette, .priority = (u8)priority,
        .hflip = hflip, .vflip = vflip, .large = true
    });
}

/* ---- the order ---- */

/* A figure's turn. One that is to be before everybody has two: it is drawn at the first, and has its shadow and its
   trail at the second, where it stands. */
typedef struct Turn {
    s16 y;
    u8 figure;
    bool in_place;                      /* the turn that goes by where it stands */
} Turn;
enum { TURNS_MOST = 2 * FIGHTERS, BEFORE_ALL = 0x7FFF };

static unsigned list_turns(Turn turns[TURNS_MOST])
{
    unsigned count = 0;

    for (unsigned n = 0; n < FIGHTERS; n++) {
        if (!figures[n].present) {
            continue;
        }
        turns[count++] = (Turn){ figure_mover(n)->y, (u8)n, true };
        if (figures[n].front != FRONT_USUAL) {
            turns[count++] = (Turn){ BEFORE_ALL, (u8)n, false };
        }
    }
    /* By exchanges, as the original did it: whoever stands on the same line has always been drawn in this order. */
    for (unsigned place = 0; place + 1 < count; place++) {
        for (unsigned other = place + 1; other < count; other++) {
            if (turns[place].y < turns[other].y) {
                Turn lower = turns[other];

                turns[other] = turns[place];
                turns[place] = lower;
            }
        }
    }
    return count;
}

/* ---- what belongs to a figure ---- */

/*
 * @routine CF:E99C BattleGfxDrawTrailCopy, CF:EAC5 BattleGfxDrawFigure, CF:EB94 BattleGfxCopyTileWords
 * WHAT IT DOES: Draws a figure's picture at a place: where it stands, or where it has been.
 */
static void draw_picture(unsigned n, int x, int y)
{
    const BattleFigure *figure = &figures[n];
    unsigned palette = figure_palette(n);

    if (figure->hiding != FIGURE_SEEN) {
        return;
    }
    for (unsigned sprite = 0; sprite < figure->sprite_count; sprite++) {
        const Sprite *part = &figure->sprites[sprite];

        add(x + part->x, y + part->y, part->tile, palette, figure->priority, part->hflip, part->vflip);
    }
}

/*
 * @routine CF:E92C BattleGfxDrawTrail
 * WHAT IT DOES: Draws the four copies that a fast figure leaves behind it, at the four places where it was last.
 * HOW: Only every so many frames, so that the copies flicker; the places are kept by the same countdown
 *   (battle_frame_work.c).
 */
static void BattleGfxDrawTrail(unsigned n)
{
    BattleFigure *figure = &figures[n];

    if (--figure->trail.countdown != 0) {
        return;
    }
    figure->trail.countdown = figure->trail.delay;
    sprites_of(OF_NOBODY, 0, 0, NULL);
    for (unsigned copy = 0; copy < TRAIL_COPIES; copy++) {
        draw_picture(n, figure->trail.places[copy].x, figure->trail.places[copy].y);
    }
}

/*
 * @routine CF:EA8A BattleGfxDrawShadow
 * WHAT IT DOES: Draws the shadow under a figure that has one. A figure that is hidden has none.
 */
static void BattleGfxDrawShadow(unsigned n)
{
    if (figures[n].has_shadow && figures[n].hiding == FIGURE_SEEN) {
        sprites_of(OF_GROUND + n, figure_mover(n)->x, figure_mover(n)->y, &ground_ways[n]);
        add(figure_mover(n)->x - 8, figure_mover(n)->y - 4, TILE_SHADOW, PALETTE_HANDS, figure_show.sprite_priority,
            false, false);
    }
}

/*
 * @routine CF:EE2C BattleGfxDrawStateMark
 * WHAT IT DOES: Draws the small moving mark beside a figure whose state has one: four pictures by turns, each for so
 *   many frames.
 */
static void BattleGfxDrawStateMark(unsigned n)
{
    BattleFigure *figure = &figures[n];
    const MarkSprite *mark;

    if (!figure->mark.on) {
        return;
    }
    if (--figure->mark.countdown == 0) {
        figure->mark.countdown = figure->mark.delay;
        figure->mark.picture++;                         /* it begins with the one before the first */
        if (figure->mark.picture >= STATE_MARK_PICTURES) {
            figure->mark.picture = 0;
        }
    }
    sprites_of(OF_GROUND + n, figure_mover(n)->x, figure_mover(n)->y, &ground_ways[n]);
    mark = &state_marks[figure->mark.kind][figure->mark.picture];
    add(figure_mover(n)->x + mark->x, figure_mover(n)->y + mark->y, COMMON_TILES + mark->tile,
        mark->second_palette ? PALETTE_MARKS_2 : PALETTE_MARKS, figure_show.sprite_priority, false, false);
}

/*
 * @routine CF:EE9F BattleGfxDrawDamageNumber
 * WHAT IT DOES: Draws the number over a figure that has one: four finished digits, which are small sprites.
 */
static void BattleGfxDrawDamageNumber(unsigned of)
{
    const BattleFigure *figure = &figures[of];

    for (unsigned n = 0; n < 4 && figure->number.on; n++) {
        const Sprite *digit = &figure->number.digits[n];

        if (digit->shown) {
            sprites_of(OF_NUMBER + of, figure->number.digits[3].x, figure->number.digits[3].y, NULL);  /* they go alike */
            add_sprite(digit);
        }
    }
}

/*
 * @routine CF:EEEB BattleGfxDrawEffect
 * WHAT IT DOES: Draws one effect sprite of the action: a weapon, a flash, a flying thing, made of the pieces of its
 *   present picture. Its own priority takes the place of the pieces'.
 */
static void BattleGfxDrawEffect(unsigned n)
{
    const EffectSprite *effect = &effect_sprites[n];
    const EffectLayout *layout = effect_layout(action_look.layouts, effect->picture);
    int x = sprite_mover(n)->x + effect->shift_x, y = sprite_mover(n)->y + effect->shift_y;

    if (effect->play.frames_left == 0) {
        return;
    }
    sprites_of(OF_EFFECT + n, x, y, &effect_ways[n]);
    for (unsigned at = layout->first; at < (unsigned)(layout->first + layout->count); at++) {
        const EffectPiece *piece = &effect_pieces[at];

        add(x + piece->x, y + piece->y, EFFECT_TILES + piece->tile, piece->palette, effect->priority, piece->hflip,
            piece->vflip);
    }
}

/* The effect sprites of the action that lie before a figure, or those behind it. */
static void draw_effects(unsigned figure, u8 order)
{
    for (unsigned n = 0; n < EFFECT_SPRITES; n++) {
        if (effect_sprites[n].order[figure] == order && effect_sprites[n].shown) {
            BattleGfxDrawEffect(n);
        }
    }
}

/*
 * @routine CF:EDB8 BattleGfxDrawBefore, CF:EDF7 BattleGfxDrawBehind
 * WHAT IT DOES: Draws a figure with what lies before it and behind it. Before it: its number while those are shown,
 *   else the action's effect sprites, else the mark of its state. Behind it: the action's, as long as no numbers are
 *   shown.
 */
static void draw_figure(unsigned n)
{
    const BattleFigure *figure = &figures[n];
    bool effects = action_show.playing && !action_show.numbers_shown;

    if (action_show.numbers_shown) {
        BattleGfxDrawDamageNumber(n);
    } else if (!action_show.playing && !figure_show.battle_over) {
        BattleGfxDrawStateMark(n);
    } else {
        draw_effects(n, ORDER_BEFORE);
    }
    sprites_of(OF_FIGURE + n, figure_mover(n)->x + figure->shift_x, figure_mover(n)->y + figure->shift_y, &drawn_ways[n]);
    draw_picture(n, figure_mover(n)->x + figure->shift_x, figure_mover(n)->y + figure->shift_y);
    if (effects) {
        draw_effects(n, ORDER_BEHIND);
    }
}

/* ---- the whole ---- */

/*
 * @routine CE:F066 BattleGfxClearSprites
 * WHAT IT DOES: Takes all sprites off the picture but the menus'.
 */
void BattleGfxClearSprites(void)
{
    for (unsigned n = menu_sprite_count; n < SPRITES; n++) {
        picture.sprites[n].shown = false;
    }
}

/* A list that is kept for several frames has only one such picture, the last one asked for. */
void battle_sprites_in_front(const Sprite *sprites, unsigned count)
{
    Sprite *place = &picture.sprites[front_place];
    unsigned room = SPRITES - front_place, most;

    sprites_of(OF_NOBODY, 0, 0, NULL);
    count = count < room ? count : room;
    most = count > front_count ? count : front_count;
    memmove(&place[count], &place[front_count], (room - most) * sizeof *place);
    for (unsigned n = 0; n < count; n++) {
        place[n] = on_ground(&sprites[n]);
    }
    sprite_count = sprite_count - front_count + count < SPRITES ? sprite_count - front_count + count : SPRITES;
    front_count = count;
}

/*
 * @routine CF:E83A BattleGfxBuildSpriteList
 * WHAT IT DOES: Makes the whole list of a frame's sprites anew.
 * HOW: The hands and the marker come first. Then the figures have their turns from front to back; one that is to be
 *   before everybody is drawn at the first of its two and has only its shadow at the second. While an effect keeps the
 *   sprites of the frame before, those that lie behind the new ones in the list stay.
 */
void BattleGfxBuildSpriteList(void)
{
    Turn turns[TURNS_MOST];
    unsigned count = list_turns(turns);

    find_ways();
    picture.sprite_tiles = &battle_sprite_tiles;
    picture.side_sprite_count = 0;
    sprite_count = 0;
    for (unsigned n = 0; n < menu_sprite_count; n++) {
        const Sprite *hand = &menu_sprites[n];

        sprites_of(OF_HAND + n, hand->x, hand->y, NULL);
        add(hand->x, hand->y, hand->tile, hand->palette, figure_show.sprite_priority, hand->hflip, hand->vflip);
    }
    front_place = sprite_count;
    front_count = 0;
    for (unsigned n = 0; n < FIGHTERS; n++) {
        figures[n].room_listed = figures[n].room;
    }
    for (unsigned n = 0; n < count; n++) {
        const Turn *turn = &turns[n];
        BattleFigure *figure = &figures[turn->figure];
        bool drawn_here = turn->in_place == (figure->front == FRONT_USUAL);

        if (drawn_here && figure->sprite_count != 0) {
            draw_figure(turn->figure);
        }
        if (turn->in_place) {
            BattleGfxDrawShadow(turn->figure);
            if (action_show.playing && figure->trail.on) {
                BattleGfxDrawTrail(turn->figure);
            }
        }
    }
    for (unsigned n = sprite_count; n < SPRITES && !battle_screen.effect_keeps_sprites; n++) {
        picture.sprites[n].shown = false;
    }
}
