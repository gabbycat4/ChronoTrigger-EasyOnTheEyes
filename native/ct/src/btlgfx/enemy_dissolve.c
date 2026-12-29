/* enemy_dissolve.c: the end of a beaten enemy: its picture dissolves, a few dots of each tile at a time, or it goes in
   an effect of the whole screen. */
#include "btlgfx/btlgfx_figures.h"
#include "btlgfx/btlgfx_screen.h"
#include "data/btlgfx_figures_tables.h"

/* The place's colours, or rather those of the line that the enemy is drawn in, fade meanwhile. */
static void order_fade(void)
{
    const ColourChange *change = &dissolve_fade->change;

    ordered_fade = (MovingColours){
        .kind = dissolve_fade->kind >> 4, .first = change->first, .count = change->count, .step = change->step,
        .clock = change->clock, .frames = change->frames, .parts = change->parts, .level = change->level,
        .end_level = change->end_level, .object = NO_OBJECT
    };
    fade_ordered = true;
}

/* One dot of every tile of a figure's picture is cleared. */
static void clear_dot(unsigned figure, u8 point)
{
    static const u8 tiles[] = { 0, 1, 16, 17 };     /* of a large sprite */
    unsigned column = point & 7, row = point >> 3 & 7;

    for (unsigned n = 0; n < figures[figure].sprite_count; n++) {
        for (unsigned part = 0; part < sizeof tiles; part++) {
            tile_at(&battle_sprite_tiles, figure_tile(figure, figures[figure].room, n) + (u32)tiles[part])->dots[row][column] = 0;
        }
    }
}

/*
 * @routine CD:00A0 BattleGfxDissolve, CD:010A BattleGfxDissolveStep, CD:0154 BattleGfxClearPointInTiles
 * WHAT IT DOES: Dissolves a fighter's picture in 32 steps.
 * HOW: Ten frames pass first. Each step clears two more of the 64 dots of every tile; the number of the dot goes on by
 *   23 each time, so that they vanish scattered. A step lasts longer for the large pictures: one frame, two or four.
 *   In a battle without a special enemy the colours fade besides.
 */
static Flow BattleGfxDissolve(unsigned figure)
{
    enum { BEGINS, PAUSE, CLEARS, SHOWN, WORK };
    enum { FIRST_PAUSE = 10, STEPS = 32, DOTS = 2, PATTERN = 7 };
    static const u8 step_frames[LOOK_SIZES] = { 1, 1, 2, 4 };
    struct { u8 steps, point; } *k;
    FlowStep *step = FLOW_ENTER(k);

    for (;;) {
        switch (step->at) {
        case BEGINS:
            if (special_enemy.kind == 0 && !special_enemy.ends) {
                order_fade();
            }
            step->at = PAUSE;
            // fall through
        case PAUSE:
            if (BattleGfxWaitFrames(FIRST_PAUSE) == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            step->at = CLEARS;
            // fall through
        case CLEARS:
            if (k->steps == STEPS) {
                forget_picture(figure);
                return flow_done();
            }
            k->steps++;
            for (unsigned dot = 0; dot < DOTS; dot++) {
                k->point += dissolve_steps[PATTERN];
                clear_dot(figure, k->point);
            }
            tiles_changed(&battle_sprite_tiles, figure_tile(figure, figures[figure].room, 0), FIGURE_ROOM);
            step->at = SHOWN;
            // fall through
        case SHOWN:
            if (BattleGfxWaitFrames(step_frames[figures[figure].look.size]) == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            step->at = WORK;
            // fall through
        case WORK:
            if (BattleGfxScreenWork() == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            step->at = CLEARS;
        }
    }
}

static void dissolve_sound(unsigned figure)
{
    enum { SOUND_DISSOLVE = 0x95 };
    int place = figure_mover(figure)->x;

    BattleGfxPlaySound(SOUND_DISSOLVE, (u8)(place < 0 ? 0 : place > SCREEN_WIDTH - 1 ? SCREEN_WIDTH - 1 : place));
}

/* How a beaten enemy goes. */
typedef enum WayOut {
    GOES_WITH_SOUND,                    /* it dissolves */
    GOES_SPECIAL,                       /* a part of a special enemy: it dissolves, and an effect follows */
    GOES_IN_EFFECT                      /* the effect alone */
} WayOut;

static WayOut way_out(unsigned figure)
{
    enum { DISSOLVES_AS_OTHERS = 2 };
    bool special = special_enemy.ends || (special_enemy.kind != 0 && special_enemy.kind != DISSOLVES_AS_OTHERS);

    if (special && (battle_request.scene_marks & SCENE_SPECIAL_END) != 0) {
        return GOES_WITH_SOUND;
    }
    if (special && figures[figure].part_of_special_enemy) {
        return GOES_SPECIAL;
    }
    return (fighters[figure].enemy_kind & KIND_LOOK_1) != 0 ? GOES_IN_EFFECT : GOES_WITH_SOUND;
}

/*
 * @routine CD:0043 BattleGfxDissolveBattler
 * WHAT IT DOES: Makes a beaten enemy vanish. An ordinary one dissolves with a sound; a part of a special enemy
 *   dissolves, then an effect of the whole screen follows and the place's first layer stays away; some kinds of enemies
 *   go in an effect alone.
 * HOW: An effect that still runs comes to its end first and gives the place's layers back.
 */
Flow BattleGfxDissolveBattler(unsigned figure)
{
    enum { BEGINS, FRAME, WORK, DISSOLVES, EFFECT };
    struct { u8 way; } *k;
    FlowStep *step = FLOW_ENTER(k);

    for (;;) {
        switch (step->at) {
        case BEGINS:
            screen_effect.dissolving = (u8)figure;
            step->at = FRAME;
            // fall through
        case FRAME:
            if (BattleGfxWaitFrameWithMenus() == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            step->at = WORK;
            // fall through
        case WORK:
            if (BattleGfxScreenWork() == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            if (screen_effect.layers_to_restore) {
                step->at = FRAME;
                continue;
            }
            k->way = (u8)way_out(figure);
            if (k->way == GOES_WITH_SOUND) {
                dissolve_sound(figure);
            }
            step->at = k->way == GOES_IN_EFFECT ? EFFECT : DISSOLVES;
            continue;
        case DISSOLVES:
            if (BattleGfxDissolve(figure) == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            if (k->way == GOES_WITH_SOUND) {
                return flow_done();
            }
            step->at = EFFECT;
            // fall through
        case EFFECT:
            if (BattleGfxPlayScreenEffect(k->way == GOES_SPECIAL ? EFFECT_SPECIAL_END : EFFECT_VANISHES)
                == FLOW_WAITS) {
                return FLOW_WAITS;
            }
            if (k->way == GOES_SPECIAL) {
                field_screen.main = battle_look.main & (u8)~SHOW_1;
            }
            return flow_done();
        }
    }
}
