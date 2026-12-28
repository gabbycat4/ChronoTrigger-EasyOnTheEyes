/*
 * Full-screen effects of battle: the special effects. One script opcode does something else for each
 * value of its operand, work that only one effect of the game or two of them need.
 */
#include "ct.h"

enum {
    ENEMIES = 8,
    BLACK = 0xE0,                   /* a fixed colour byte: all three planes, intensity 0 */
    BLUE = 0x80, GREEN = 0x40, RED = 0x20,
    BAND_LINES = 0x80,              /* bytes of one of the three colour tables, 4 an entry */
    WHOLE_BAND = 0x180,
    HIDDEN = 0xF0                   /* a sprite's height below the screen */
};

/* The operand of the opcode. */
static u8 operand(void)
{
    return rd8(rd24(screen_script_pointer));
}

/*
 * @routine CD:2A4A BattleGfxScreenSpecial
 * WHAT IT DOES: Screen script opcode: does one of 29 special effects.
 * HOW: The operand is its number.
 * WAITS: no.
 * Entry: only the high byte of the accumulator. Exit: the accumulator, of which only the high byte
 * counts.
 */
u16 BattleGfxScreenSpecial(u16 kept)
{
    u8 number = operand();
    u16 index = W(HI(kept), number << 1);

    return BattleGfxScreenSpecialKind(index, index, (number & 0x80) != 0);
}

/*
 * @routine CD:2A8B BattleGfxSpecialCountEnemies
 * WHAT IT DOES: Special effect 27: counts up the byte of each of the 8 enemies whose top bit says it
 * cannot be aimed at.
 * HOW: Adds 1; it does not look at what is there.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialCountEnemies(void)
{
    for (u16 enemy = 0; enemy < ENEMIES; enemy++) {
        inc8(enemy_hidden + enemy);
    }
    return 0;
}

/*
 * @routine CD:2A97 BattleGfxSpecialSpritesWhite
 * WHAT IT DOES: Special effect 28: turns the colours of three sprite palettes white.
 * HOW: Calls the routine that fills them.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialSpritesWhite(void)
{
    return BattleGfxWhiteUpperSprites();
}

/*
 * @routine CD:2A9C BattleGfxSpecialAllWhite
 * WHAT IT DOES: Special effect 26: turns the background's colours and three sprite palettes white.
 * HOW: Calls the routine that fills them.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialAllWhite(void)
{
    return BattleGfxWhiteScene();
}

/*
 * @routine CD:2AA1 BattleGfxSpecialSignal
 * WHAT IT DOES: Special effect 25: gives the signal another screen script waits for.
 * HOW: Counts it up.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialSignal(void)
{
    inc8(script_signal);
}

/*
 * @routine CD:2AA5 BattleGfxSpecialColorsAway
 * WHAT IT DOES: Special effect 24: moves the background's colours away and puts black in their place,
 * and moves the colour changes that run on them as well.
 * HOW: Calls the routine that does it.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialColorsAway(void)
{
    return BattleGfxMoveScenePalettes();
}

/*
 * @routine CD:2AAA BattleGfxSpecialOtherColors
 * WHAT IT DOES: Special effect 23: gives the background a set of colours from the ROM, and moves the
 * colour changes that run on it as well.
 * HOW: Calls the routine that does it.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialOtherColors(void)
{
    return BattleGfxLoadScenePalettes();
}

/*
 * @routine CD:2AAF BattleGfxLoosenLine
 * WHAT IT DOES: Marks one line of the picture, taken at random, as one that has begun to move.
 * HOW: A counter goes through the table of random bytes. The mark counts up; there is one a line, four
 * bytes apart.
 * WAITS: no.
 * Entry: only the high byte of the accumulator. Exit: 0.
 */
u16 BattleGfxLoosenLine(u16 kept)
{
    u8 next = rd8(window_wave_count + 1);
    u16 line;

    inc8(window_wave_count + 1);
    line = W(HI(kept), rd8(random_numbers + W(HI(kept), next)));
    inc16(line_drift_marks + (u16)(line << 2));
    return 0;
}

/*
 * @routine CD:2AC6 BattleGfxSpecialLinesDrift
 * WHAT IT DOES: Special effect 22: lets the lines of the picture drift off to one side, more and more
 * of them.
 * HOW: Each time three more lines are marked at random, and every marked line moves 16 dots. A line
 * may be taken twice, and random numbers above 211 mark nothing that shows.
 * WAITS: no.
 * Entry: only the high byte of the accumulator. Exit: 0.
 */
u16 BattleGfxSpecialLinesDrift(u16 kept)
{
    kept = BattleGfxLoosenLine(kept);
    kept = BattleGfxLoosenLine(kept);
    BattleGfxLoosenLine(kept);
    for (u16 line = 0; line < 0x350; line += 4) {
        if (rd16(line_drift_marks + line) != 0) {
            u16 way = rd16(line_drifts + line);

            wr16(line_drifts + line, (u16)(way - 0x10));
        }
    }
    return 0;
}

/*
 * @routine CD:2AEF BattleGfxSpecialLinesReset
 * WHAT IT DOES: Special effect 21: puts all lines back in place and takes their marks away.
 * HOW: Clears the ways and the marks, which lie one behind the other.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialLinesReset(void)
{
    for (u16 i = 0; i < 0x6A0; i += 4) {
        wr16(line_drifts + i, 0);
        wr16(line_drifts + 2 + i, 0);
    }
    return 0;
}

/*
 * @routine CD:2B05 BattleGfxSpecialPresetCounters
 * WHAT IT DOES: Special effect 20: sets the counter of the screen effects to $60 and the frame counter
 * to $40.
 * HOW: Both as words, so the byte behind each becomes 0. A wave that follows the frame counter so
 * starts at its crest.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialPresetCounters(void)
{
    wr16(window_wave_count, 0x0060);
    wr16(battle_frame_count, 0x0040);
}

/*
 * @routine CD:2B12 BattleGfxSpecialKeepPointDown
 * WHAT IT DOES: Special effect 18: keeps the first point of the action between lines 49 and 212.
 * HOW: Only its place down the screen.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialKeepPointDown(void)
{
    u8 down = rd8(action_points + 1);

    if (down < 0x31) {
        down = 0x31;
    } else if (down >= 0xD4) {
        down = 0xD4;
    }
    wr8(action_points + 1, down);
}

/*
 * @routine CD:2B27 BattleGfxSpecialFreeColors
 * WHAT IT DOES: Special effect 17: stops the sparing of a special enemy's colours, which lie among the
 * background's, and points two colour changes at just these colours.
 * HOW: The top bit of the enemy's kind stops it. The changes get the enemy's first colour and the
 * count up to colour 128.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialFreeColors(void)
{
    u8 value;

    set8(special_enemy_kind, 0x80);
    value = rd8(special_enemy_colours);
    wr8(colour_change_entries + 37, value);
    wr8(colour_change_entries + 25, value);
    value = 0x80;
    value -= rd8(special_enemy_colours);
    wr8(colour_change_entries + 38, value);
    wr8(colour_change_entries + 26, value);
}

/*
 * @routine CD:2B45 BattleGfxSpecialBandBlack
 * WHAT IT DOES: Special effect 16: makes the colour band over the screen black.
 * HOW: All three tables of 32 entries get intensity 0 for all three colours.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialBandBlack(void)
{
    for (u16 entry = 0; entry < BAND_LINES; entry += 4) {
        wr8(colour_band_blue + 1 + entry, BLACK);
        wr8(colour_band_green + 1 + entry, BLACK);
        wr8(colour_band_red + 1 + entry, BLACK);
    }
    return 0;
}

/*
 * @routine CD:2B5C BattleGfxSpecialNoDissolve
 * WHAT IT DOES: Special effect 15: keeps the fighter the effect was started for from dissolving when it
 * is taken out of the battle.
 * HOW: Clears its byte; a beaten fighter whose byte is 0 is only taken away.
 * WAITS: no.
 * Entry: only the high byte of the accumulator. Exit: nothing.
 */
void BattleGfxSpecialNoDissolve(u16 kept)
{
    wr8(battler_priorities + W(HI(kept), rd8(dissolving_battler)), 0);
}

/*
 * @routine CD:2B64 BattleGfxSpecialWindowWaves
 * WHAT IT DOES: Special effect 13: lets the edges of the window sway in waves.
 * HOW: Calls the routine that adds the wave table to them.
 * WAITS: no.
 * Entry: the carry, which goes into its first sum. Exit: nothing.
 */
void BattleGfxSpecialWindowWaves(bool carry)
{
    BattleGfxBendWindows(carry);
}

/*
 * @routine CD:2B69 BattleGfxSpecialWaveTable
 * WHAT IT DOES: Special effect 12: fills the wave table with four sines 11 high, for windows that sway.
 * HOW: 256 bytes, four steps of the angle each. The factor is set once and stays in the hardware.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialWaveTable(void)
{
    u8 angle = 0;
    u8 at = 0;

    wr8(WRMPYA, 0x0C);
    do {
        u8 height;

        wr8(WRMPYB, rd8(sine_sizes + angle));
        height = rd8(RDMPYH);
        wr8(wave_offsets + at, (angle & 0x80) ? (u8)-height : height);
        angle += 4;
        at++;
    } while (at != 0);
    return 0;
}

/* The next step of a fall from a table: widened with its sign into a scratch word. */
static u16 fall_step(u16 kept)
{
    u16 record = rd16(screen_script_record);
    u8 step = rd8(script_curve_step + record);

    step = rd8(fall_curve + W(HI(kept), step));
    wr8(screen_scratch, step);
    wr8(screen_scratch + 1, (step & 0x80) ? 0xFF : 0x00);
    return rd16(screen_script_record);
}

/*
 * @routine CD:2BA8 BattleGfxSpecialLayerCurveDown
 * WHAT IT DOES: Special effect 11: moves the script's layer down the screen by the next step of a
 * table, such as a bounce that dies away.
 * HOW: The scroll goes the other way than the picture. Each script has its own place in the table.
 * WAITS: no.
 * Entry: only the high byte of the accumulator. Exit: 0.
 */
u16 BattleGfxSpecialLayerCurveDown(u16 kept)
{
    u16 record = fall_step(kept);
    u16 way = rd16(script_moved_y + record);

    wr16(script_moved_y + record, (u16)(way - rd16(screen_scratch)));
    inc8(script_curve_step + record);
    return 0;
}

/*
 * @routine CD:2BD2 BattleGfxSpecialLayerCurveUp
 * WHAT IT DOES: Special effect 10: moves the script's layer up the screen by the next step of the same
 * table.
 * HOW: As the way down, with the step added to the scroll.
 * WAITS: no.
 * Entry: only the high byte of the accumulator. Exit: 0.
 */
u16 BattleGfxSpecialLayerCurveUp(u16 kept)
{
    u16 record = fall_step(kept);
    u16 way = rd16(script_moved_y + record);

    wr16(script_moved_y + record, (u16)(way + rd16(screen_scratch)));
    inc8(script_curve_step + record);
    return 0;
}

/*
 * @routine CD:2BFC BattleGfxSpecialSpritesInFront
 * WHAT IT DOES: Special effect 9: draws a picture of 16 large sprites that scrolls with the script's
 * layer, in front of the fighters.
 * HOW: The list of sprites from the fifth on moves 16 places back, with its table of sizes. The gap is
 * filled from a ready list, moved by the layer's scroll. Sprites that leave the screen above or below
 * are hidden.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialSpritesInFront(void)
{
    enum { MOVED = 432, SIZES_MOVED = 27 };
    u16 record, way;

    move_down(sprite_table + 16 + 64 + MOVED - 1, sprite_table + 16 + MOVED - 1, MOVED);
    move_down(sprite_high_table + 1 + 4 + SIZES_MOVED - 1, sprite_high_table + 1 + SIZES_MOVED - 1,
        SIZES_MOVED);
    record = rd16(screen_script_record);
    way = rd16(script_layer_x + record);
    wr16(screen_scratch, (u16)(way + rd16(script_moved_x + record)));
    way = rd16(script_layer_y + record);
    wr16(screen_scratch + 2, (u16)(way + rd16(script_moved_y + record)));
    for (u16 sprite = 0; sprite < 16 * 4; sprite += 4) {
        bool carry = false;
        u8 across = rd8(screen_scratch);
        u8 down;

        wr8(sprite_table + 16 + sprite, (u8)(across + rd8(effect_layouts + sprite)));
        down = rd8(screen_scratch + 2);
        wr8(sprite_table + 17 + sprite, add8(down, rd8(effect_layouts + 1 + sprite), &carry));
        if ((rd8(screen_scratch + 3) + carry) & 0x01) {
            if (rd8(sprite_table + 17 + sprite) < 0xF0) {
                wr8(sprite_table + 17 + sprite, HIDDEN);
            }
        } else if (rd8(sprite_table + 17 + sprite) >= 0xD5) {
            wr8(sprite_table + 17 + sprite, HIDDEN);
        }
        wr8(sprite_table + 18 + sprite, rd8(effect_layouts + 2 + sprite));
        wr8(sprite_table + 19 + sprite, rd8(effect_layouts + 3 + sprite) | 0x30);
    }
    wr16(sprite_high_table + 1, 0xAAAA);
    wr16(sprite_high_table + 3, 0xAAAA);
    return 0;
}

/*
 * @routine CD:2C7F BattleGfxSpecialClearAngles
 * WHAT IT DOES: Special effect 8: sets the three corner angles of both triangles to 0.
 * HOW: Three words, as the two triangles lie side by side.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialClearAngles(void)
{
    wr16(triangle_corner_angles, 0);
    wr16(triangle_corner_angles + 2, 0);
    wr16(triangle_corner_angles + 4, 0);
    return 0;
}

/*
 * @routine CD:2C8B BattleGfxSpecialCloseInTwo
 * WHAT IT DOES: Special effect 7: moves the first corner of the first triangle down and the second up,
 * by 2 lines each.
 * HOW: Two counts each.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialCloseInTwo(void)
{
    inc8(triangle_corners + 2);
    inc8(triangle_corners + 2);
    dec8(triangle_corners + 6);
    dec8(triangle_corners + 6);
}

/*
 * @routine CD:2C98 BattleGfxSpecialTriangleFromLeft
 * WHAT IT DOES: Special effect 6: sets the first triangle to one with a side along the left edge of
 * the screen that points to the right.
 * HOW: Corners at lines 1 and 159 of the edge, and 192 across at line 80.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialTriangleFromLeft(void)
{
    wr8(triangle_corners, 0);
    wr8(triangle_corners + 4, 0);
    wr8(triangle_corners + 2, 0x01);
    wr8(triangle_corners + 6, 0x9F);
    wr8(triangle_corners + 10, 0x50);
    wr8(triangle_corners + 8, 0xC0);
}

/*
 * @routine CD:2CB3 BattleGfxSpecialRotateCorners
 * WHAT IT DOES: Special effect 5: passes the first triangle's corners on: the first becomes the second,
 * the second the third, the third the first.
 * HOW: The third is held back while the others move.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialRotateCorners(void)
{
    u8 across = rd8(triangle_corners + 8);
    u8 down = rd8(triangle_corners + 10);

    wr8(triangle_corners + 8, rd8(triangle_corners + 4));
    wr8(triangle_corners + 10, rd8(triangle_corners + 6));
    wr8(triangle_corners + 4, rd8(triangle_corners));
    wr8(triangle_corners + 6, rd8(triangle_corners + 2));
    wr8(triangle_corners + 2, down);
    wr8(triangle_corners, across);
}

/*
 * @routine CD:2CDC BattleGfxSpecialClearRipple
 * WHAT IT DOES: Special effect 4: clears the scroll table of a ripple and the angle of the waves.
 * HOW: 224 entries of 4 bytes.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialClearRipple(void)
{
    for (u16 i = 0; i < 0x380; i += 4) {
        wr16(line_table_one_lead + i, 0);
        wr16(line_table_one_lead + 2 + i, 0);
    }
    wr8(wave_angle, 0);
    return 0;
}

/*
 * @routine CD:2CF5 BattleGfxSpecialClosedCone
 * WHAT IT DOES: Special effect 2: sets the first triangle to a line down the middle of the screen, a
 * cone of light that is still shut.
 * HOW: The tip at the top, the other two corners together at line 212.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialClosedCone(void)
{
    wr8(triangle_corners, 0x80);
    wr8(triangle_corners + 4, 0x80);
    wr8(triangle_corners + 8, 0x80);
    wr8(triangle_corners + 2, 0);
    wr8(triangle_corners + 6, 0xD4);
    wr8(triangle_corners + 10, 0xD4);
}

/*
 * @routine CD:2D0C BattleGfxSpecialOpenCone
 * WHAT IT DOES: Special effect 3: opens the cone a little: its two lower corners move 2 dots apart from
 * the middle each.
 * HOW: The second to the right, the third to the left.
 * WAITS: no.
 * Entry: nothing. Exit: nothing.
 */
void BattleGfxSpecialOpenCone(void)
{
    wr8(triangle_corners + 4, (u8)(rd8(triangle_corners + 4) + 2));
    wr8(triangle_corners + 8, (u8)(rd8(triangle_corners + 8) - 2));
}

/*
 * @routine CD:2D1F BattleGfxSpecialBandScroll
 * WHAT IT DOES: Special effect 1: moves the colour band up the screen by one entry.
 * HOW: The three tables lie one behind the other and are passed on as one, so that what leaves one
 * colour's table comes into the next. The first entry comes in at the end.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialBandScroll(void)
{
    u8 first = rd8(colour_band_blue + 1);
    u16 at;

    for (at = 0; at < WHOLE_BAND - 4; at += 4) {
        wr8(colour_band_blue + 1 + at, rd8(colour_band_blue + 5 + at));
    }
    wr8(colour_band_blue + 1 + at, first);
    return 0;
}

/*
 * @routine CD:2D39 BattleGfxSpecialBandOnSprites
 * WHAT IT DOES: Special effect 19: lets the colour band grow brighter over the effect's layer and the
 * sprites.
 * HOW: Sets variable 26 of the animation scripts, which wait for it, then the layers, and goes on in the
 * common routine.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialBandOnSprites(void)
{
    wr8(band_on_sprites_mark, 1);
    wr8(screen_scratch, 0x14);
    return BattleGfxDrawColorBand();
}

/*
 * @routine CD:2D44 BattleGfxSpecialBandGrow
 * WHAT IT DOES: Special effect 14: lets the colour band grow brighter over the effect's layer.
 * HOW: Sets the layer and goes on in the common routine.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialBandGrow(void)
{
    wr8(screen_scratch, 0x04);
    return BattleGfxDrawColorBand();
}

/*
 * @routine CD:2D4A BattleGfxSpecialBandFull
 * WHAT IT DOES: Special effect 0: puts the colour band over the effect's layer at its full brightness.
 * HOW: Nothing is left to be taken off; runs on into the common routine.
 * WAITS: no.
 * Entry: nothing. Exit: 0.
 */
u16 BattleGfxSpecialBandFull(void)
{
    wr8(colour_band_dimming, 0);
    wr8(screen_scratch, 0x04);
    return BattleGfxDrawColorBand();
}

/* One entry of the colour band in all three tables. */
static void band_entry(u8 at, u8 height)
{
    u8 layers = rd8(screen_scratch);
    u8 dimmed = rd8(screen_scratch + 2);
    u8 intensity;

    wr8(colour_band_blue + at, layers);
    wr8(colour_band_green + at, layers);
    wr8(colour_band_red + at, layers);
    intensity = height < dimmed ? 0 : (u8)(height - dimmed);
    wr8(screen_scratch + 4, intensity);
    wr8(colour_band_blue + 1 + at, intensity | BLUE);
    wr8(colour_band_green + 1 + at, rd8(screen_scratch + 4) | GREEN);
    wr8(colour_band_red + 1 + at, rd8(screen_scratch + 4) | RED);
}

/*
 * @routine CD:2D51 BattleGfxDrawColorBand
 * WHAT IT DOES: Draws three bands of the fixed colour over the screen, blue, green and red, each
 * brightest in its middle.
 * HOW: 32 entries a band. The intensity goes from 0 to 30 in steps of 2 and back again, less a number
 * that goes down by 1 at every call, so that the bands fade in.
 * WAITS: no.
 * Entry: the layers they are mixed with in a scratch byte. Exit: 0.
 */
u16 BattleGfxDrawColorBand(void)
{
    u8 at = 0;
    u8 height;

    if (rd8(colour_band_dimming) != 0) {
        dec8(colour_band_dimming);
    }
    wr8(screen_scratch + 2, rd8(colour_band_dimming));
    for (height = 0; at != 0x40; height += 2) {
        band_entry(at, height);
        at += 4;
    }
    height -= 2;
    for (; at != 0x80; height -= 2) {
        band_entry(at, height);
        at += 4;
    }
    return 0;
}
