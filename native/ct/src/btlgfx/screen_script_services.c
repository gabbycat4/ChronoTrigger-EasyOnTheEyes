/*
 * screen_script_services.c: opcodes of the screen's scripts that ask other parts of the display for something: sounds,
 * colours, loading, the layout of the screen, switches of the frame's work; and those whose work is done by a routine
 * elsewhere.
 */
#include "btlgfx/btlgfx_figures.h"
#include "btlgfx/btlgfx_screen.h"
#include "btlgfx/btlgfx_scripts.h"
#include "eyes/comfort.h"
#include "sound/sound.h"

/* ---- the frame's work ---- */

/*
 * @routine CD:2687 BattleGfxScreenLayout
 * WHAT IT DOES: Asks for another layout of the screen: what lies on which lines (ScreenLayout).
 */
void BattleGfxScreenLayout(ScreenScript *own, const u8 *operands)
{
    (void)own;
    battle_screen.layout = operands[0];
}

/*
 * @routine CD:1918 BattleGfxScreenHoldFighters
 * WHAT IT DOES: Lets the fighters stand still as they are drawn, or go on again. Any operand but 0 holds them.
 */
void BattleGfxScreenHoldFighters(ScreenScript *own, const u8 *operands)
{
    (void)own;
    battle_screen.effect_holds_figures = operands[0] != 0;
}

/*
 * @routine CD:190D BattleGfxScreenKeepSprites
 * WHAT IT DOES: Lets the sprites of a frame stay behind those of the next one, or be taken away again. Any operand
 *   but 0 keeps them.
 */
void BattleGfxScreenKeepSprites(ScreenScript *own, const u8 *operands)
{
    (void)own;
    battle_screen.effect_keeps_sprites = operands[0] != 0;
}

/*
 * @routine CD:180A BattleGfxScreenLoadGraphics
 * WHAT IT DOES: Asks for one of the pictures behind the last battle. It is loaded between the frames; another opcode
 *   waits for the end of it.
 */
void BattleGfxScreenLoadGraphics(ScreenScript *own, const u8 *operands)
{
    (void)own;
    living_scene.picture_wanted = operands[0];
    living_scene.asked = true;
}

/* ---- sounds ---- */

static void ask_sound(u8 sound, u8 place)
{
    screen_effect.sound = sound;
    screen_effect.sound_place = place;
    screen_effect.sound_waits = true;
}

/*
 * @routine CD:1923 BattleGfxScreenSound
 * WHAT IT DOES: Asks for a sound from the middle. It is played outside of the frame's work.
 */
void BattleGfxScreenSound(ScreenScript *own, const u8 *operands)
{
    (void)own;
    ask_sound(operands[0], SOUND_MIDDLE);
}

/*
 * @routine CD:18CF BattleGfxScreenSoundAtPoint
 * WHAT IT DOES: Asks for a sound that comes from where the action's first point is: its place across the screen is its
 *   place between the speakers.
 */
void BattleGfxScreenSoundAtPoint(ScreenScript *own, const u8 *operands)
{
    int across = action_show.points[0].x;

    (void)own;
    ask_sound(operands[0], (u8)(across < 0 ? 0 : across > 255 ? 255 : across));
}

/* ---- colours ---- */

static void load_colours(u8 set)
{
    screen_effect.colour_sets[0] = screen_effect.colour_sets[1] = set;
    BattleGfxLoadEffectColours();
}

/*
 * @routine CD:1F3C BattleGfxScreenColors
 * WHAT IT DOES: Loads a set of colours for both of the effect's palettes.
 */
void BattleGfxScreenColors(ScreenScript *own, const u8 *operands)
{
    (void)own;
    load_colours(operands[0]);
}

/*
 * @routine CD:1AB2 BattleGfxScreenColorsFromVariable
 * WHAT IT DOES: The same with the set that one of the shared variables gives.
 */
void BattleGfxScreenColorsFromVariable(ScreenScript *own, const u8 *operands)
{
    enum { COLOURS = 10 };

    (void)own;
    (void)operands;
    load_colours((u8)script.variables[COLOURS]);
}

/* Whether a change is a white flash of the place in the effect that a boss goes in: it begins at its brightest. The slow glow of
   the boss himself is another one, of the sprites' colours. */
static bool flash_of_an_end(const MovingColours *move)
{
    return (screen_effect.number == EFFECT_VANISHES || screen_effect.number == EFFECT_SPECIAL_END)
           && move->kind == COLOURS_LIGHTEN && move->first < SPRITE_COLOURS && move->level != 0
           && move->level >= move->end_level;
}

/*
 * @routine CD:29E3 BattleGfxScreenColorChange
 * WHAT IT DOES: Starts a change of a run of colours, such as a fade, which goes on by itself. Operands: the kind in the
 *   upper half and the parts of the colour in the lower; the first colour; how many; the level to begin with and the
 *   one to end with; the step in the upper five bits and in the lower three which of the last eight slots, counted
 *   from the end; the frames gone by already in the upper half and those from step to step in the lower.
 */
void BattleGfxScreenColorChange(ScreenScript *own, const u8 *operands)
{
    enum { WHICH_SLOT = 0x07, LOWER_HALF = 0x0F };

    MovingColours *move = &moving_colours[MOVING_COLOURS - 1 - (operands[5] & WHICH_SLOT)];

    (void)own;
    *move = (MovingColours){
        .kind = operands[0] >> 4, .steps = 1, .parts = operands[0] & LOWER_HALF,
        .first = operands[1], .count = operands[2], .level = operands[3], .end_level = operands[4],
        .step = (u8)(operands[5] & ~WHICH_SLOT), .frames = operands[6] & LOWER_HALF, .clock = operands[6] >> 4,
        .object = NO_OBJECT
    };
    move->unseen = flash_of_an_end(move) && comfort_calm_flashes();
}

/*
 * @routine CD:1834 BattleGfxScreenColorsCount
 * WHAT IT DOES: Ends the last four changes of colours when it is run for the 256th time in an effect.
 */
void BattleGfxScreenColorsCount(ScreenScript *own, const u8 *operands)
{
    (void)own;
    (void)operands;
    screen_effect.colour_count++;                       /* goes round */
    if (screen_effect.colour_count == 0) {
        for (unsigned slot = BATTLE_MOVES; slot < MOVING_COLOURS; slot++) {
            moving_colours[slot].kind = COLOURS_REST;
        }
    }
}

/*
 * @routine CD:18C2 BattleGfxScreenHoldColorCycles
 * WHAT IT DOES: Stops the moving colours of the place, or lets them go on. Any operand but 0 stops them.
 */
void BattleGfxScreenHoldColorCycles(ScreenScript *own, const u8 *operands)
{
    (void)own;
    battle_screen.holds_place_colours = operands[0] != 0;
}

/*
 * @routine CD:1B78 BattleGfxScreenFightersOtherPalettes
 * WHAT IT DOES: Gives all fighters the sprite palettes four places on, or gives them back their own.
 * HOW: Only who is drawn in one of the palettes that are exchanged: not who is in an effect's colours just now, nor an
 *   enemy with colours of its own. The hands have a palette that no exchange touches.
 */
void BattleGfxScreenFightersOtherPalettes(ScreenScript *own, const u8 *operands)
{
    enum { PLACES_ON = PALETTE_MEMBERS - PALETTE_ENEMIES };

    (void)own;
    (void)operands;
    figure_show.palettes_swapped = !figure_show.palettes_swapped;
    for (unsigned n = 0; n < FIGHTERS; n++) {
        if (figures[n].palette != PALETTE_ACTION && figures[n].palette != PALETTE_ROUND) {
            figures[n].palette ^= PLACES_ON;
        }
    }
}

/*
 * @routine CD:1B9A BattleGfxScreenSwapSpritePalettes
 * WHAT IT DOES: Lets the colours of the fighters' palettes change places with those four places on.
 */
void BattleGfxScreenSwapSpritePalettes(ScreenScript *own, const u8 *operands)
{
    (void)own;
    (void)operands;
    BattleGfxSwapSpritePalettes();
}

/* ---- windows ---- */

/*
 * @routine CD:29DA BattleGfxScreenClearWindow
 * WHAT IT DOES: Closes or opens the windows on the whole picture, one of four ways (BattleGfxFillWindows).
 */
void BattleGfxScreenClearWindow(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxFillWindows(operands[0]);
}

/*
 * @routine CD:20D3 BattleGfxScreenKeepWindow
 * WHAT IT DOES: Lets a window have the shape of the frame before, so that it stays without being drawn again.
 */
void BattleGfxScreenKeepWindow(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxRepeatWindow(operands[0] & 1);
}

/*
 * @routine CD:1805 BattleGfxScreenSwayingBeam
 * WHAT IT DOES: Draws a beam from above that sways from side to side. The operand is the window.
 */
void BattleGfxScreenSwayingBeam(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxScreenSwingBeam(operands[0] & 1);
}

/*
 * @routine CD:1850 BattleGfxScreenCurtain
 * WHAT IT DOES: Opens one of the two bars of a cross over the action's first point: 0 the upright one, else the one
 *   across.
 */
void BattleGfxScreenCurtain(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxScreenCrossBar(operands[0] != 0);
}

/*
 * @routine CD:1874 BattleGfxScreenBandHeight
 * WHAT IT DOES: Draws the band across the middle of the picture. The operand is added to its half height.
 */
void BattleGfxScreenBandHeight(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxScreenMiddleBand((s8)operands[0]);
}

/*
 * @routine CD:1879 BattleGfxScreenBandWidth
 * WHAT IT DOES: Changes how far that band leaves the sides free.
 */
void BattleGfxScreenBandWidth(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxScreenNarrowBand((s8)operands[0]);
}

/*
 * @routine CD:191E BattleGfxScreenTriangleOnTargetsFar
 * WHAT IT DOES: Puts a triangle's corners on the action's first three points, as another opcode does too.
 */
void BattleGfxScreenTriangleOnTargetsFar(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxScreenKeepPoints(operands[0] & 1);
}

/* ---- how layer 3 moves and waves ---- */

/*
 * @routine CD:1913 BattleGfxScreenPinAtRandom
 * WHAT IT DOES: Pins the layer to a place near a point, another one each time. Operands: the point across and down, and
 *   the bits of a random number that are added.
 */
void BattleGfxScreenPinAtRandom(ScreenScript *own, const u8 *operands)
{
    BattleGfxScreenJitter(own, (Point){ operands[0], operands[1] }, operands[2]);
}

/*
 * @routine CD:1AE6 BattleGfxScreenSwingStep
 * WHAT IT DOES: Takes the layer one step on in its bobbing up and down.
 */
void BattleGfxScreenSwingStep(ScreenScript *own, const u8 *operands)
{
    (void)operands;
    BattleGfxScreenSwayDown(own);
}

/*
 * @routine CD:185F BattleGfxScreenSwirl
 * WHAT IT DOES: Bends the layer's lines in waves that run with the frames.
 */
void BattleGfxScreenSwirl(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxWaveByFrame(operands[0]);
}

/*
 * @routine CD:184B BattleGfxScreenSwirlRunning
 * WHAT IT DOES: The same with waves that run by a count of their own.
 */
void BattleGfxScreenSwirlRunning(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxWaveOwnClock(operands[0]);
}

/*
 * @routine CD:1855 BattleGfxScreenDriftWave
 * WHAT IT DOES: Lets the layer's lines sway while each also drifts by itself. A special effect moves the lines.
 */
void BattleGfxScreenDriftWave(ScreenScript *own, const u8 *operands)
{
    (void)own;
    BattleGfxWaveOverLines(operands[0]);
}

/*
 * @routine CD:185A BattleGfxScreenStretch
 * WHAT IT DOES: Draws the layer out over the upper lines of the screen, further each time.
 */
void BattleGfxScreenStretch(ScreenScript *own, const u8 *operands)
{
    (void)own;
    (void)operands;
    BattleGfxSmearLines();
}
