/*
 * screen_shake_start.c: the short orders of an animation script that shake the screen or let its colours flash, taken
 * apart into what the frame's work goes by (BattleGfxShakeScreen).
 */
#include "btlgfx/btlgfx_screen.h"
#include "data/btlgfx_figures_tables.h"
#include "eyes/comfort.h"

/* ---- the shake ---- */

/*
 * @routine D1:F692 BattleGfxStopShake
 * WHAT IT DOES: Stops the screen's shake, both ways and for all layers.
 */
static void BattleGfxStopShake(void)
{
    screen_shake.across.on = screen_shake.down.on = false;
    screen_shake.layers = 0;
}

/* One direction of a shake, from its two bytes: which layers, which is also whether it is on, how often it takes a new
   distance and how often its strength changes; and the strengths that it goes to and begins with. */
static void start_direction(Shake *shake, u8 rates, u8 strengths)
{
    shake->on = (rates & 3) != 0;
    shake->count = shake->fade_count = 0;
    shake->period = shake_frames[0][rates >> 2 & 7];
    shake->fade_period = shake_frames[1][rates >> 5];
    shake->strength = strengths >> 4;
    shake->goal = strengths & 0x0F;
}

/*
 * @routine D1:F6B4 BattleGfxStartShake
 * WHAT IT DOES: Begins a shake of the screen, across and down, each with its own pace and strength.
 */
static void BattleGfxStartShake(const u8 order[5])
{
    u8 across = order[1], down = order[3];

    BattleGfxStopShake();
    start_direction(&screen_shake.across, across, order[2]);
    start_direction(&screen_shake.down, down, order[4]);
    screen_shake.layers = shake_layers[0][across & 3] | shake_layers[1][down & 3];
}

/* ---- the flash ---- */

/* The bits of an order's second byte that say how strong a flash is and which way it goes. */
enum { FLASH_BACKWARDS = 0x40, FLASH_HALF = 0x80, HALF_LEVEL = 0x80 };

static void to_half(u8 *level) { *level = *level != 0 ? HALF_LEVEL : 0; }

static void none_to_half(u8 *level) { *level = *level != 0 ? *level : HALF_LEVEL; }

static void set_levels(MovingColours *flash, u8 marks)
{
    u8 level = flash->level;

    if (!(marks & FLASH_BACKWARDS)) {
        if (marks & FLASH_HALF) {
            to_half(&flash->level);
            to_half(&flash->end_level);
        }
        return;
    }
    if (marks & FLASH_HALF) {
        none_to_half(&level);
        none_to_half(&flash->end_level);
    }
    flash->level = flash->end_level;
    flash->end_level = level;
}

/*
 * @routine D1:F74D BattleGfxStartFlash
 * WHAT IT DOES: Begins a flash of the battle's colours: gets two changes of colours ready, for the place's colours and
 *   for those of the sprites.
 * HOW: The first byte is the kind. The second gives the parts of the colours, the frames and the steps, and in its
 *   upper two bits whether it goes only as far as the middle, and whether it is toward black and the other way round,
 *   instead of toward white.
 */
static void BattleGfxStartFlash(const u8 order[5])
{
    unsigned kind = order[0] >> 4, pace = order[1] >> 3 & 7;
    u8 parts = order[1] & 7;

    for (unsigned n = 0; n < 2; n++) {
        const ColourChange *change = &flash_kinds[kind][n];
        const FlashTime *time = &flash_times[pace][n];

        ordered_flash[n] = (MovingColours){
            .kind = order[1] & FLASH_BACKWARDS ? COLOURS_DARKEN : COLOURS_LIGHTEN,
            .first = change->first, .count = change->count, .step = flash_steps[pace][n], .clock = time->clock,
            .frames = time->frames, .parts = parts, .level = change->level, .end_level = change->end_level,
            .object = NO_OBJECT, .unseen = battle_action.critical && comfort_calm_flashes()
        };
        set_levels(&ordered_flash[n], order[1]);
    }
    flash_ordered = true;
}

/*
 * @routine D1:F67A BattleGfxScreenOrder
 * WHAT IT DOES: Begins a flash of colours, begins a shake of the screen, or stops the shake. The upper half of the
 *   order's first byte says which: 0 to 3 are the kinds of flashes.
 */
void BattleGfxScreenOrder(const u8 order[5])
{
    enum { SHAKE = 4, STOP = 5 };
    unsigned kind = order[0] >> 4;

    if (kind < SHAKE) {
        BattleGfxStartFlash(order);
    } else if (kind == SHAKE) {
        BattleGfxStartShake(order);
    } else if (kind == STOP) {
        BattleGfxStopShake();
    }
}
