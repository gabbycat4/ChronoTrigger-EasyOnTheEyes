/* battle_open_close.c: where a battle begins and where it ends: the display's state from nothing, and everybody's place
   back to the field. */
#include <string.h>

#include "battle/battle.h"
#include "btlgfx/btlgfx.h"
#include "btlgfx/btlgfx_figures.h"
#include "btlgfx/btlgfx_menus.h"
#include "btlgfx/btlgfx_screen.h"
#include "btlgfx/btlgfx_scripts.h"
#include "system/state.h"
#include "system/system.h"

static const FrameWork *frame_work_before;      /* the field's */
STATE_LINK(frame_work_before);

/* ---- from nothing ---- */

#define CLEAR(variable) memset(&(variable), 0, sizeof(variable))

static void clear_figures(void)
{
    CLEAR(movers);
    CLEAR(leap_peak);
    leap_wait = dash_wait = 0;
    CLEAR(figures);
    CLEAR(enemy_figures);
    CLEAR(member_figures);
    CLEAR(effect_sprites);
    CLEAR(figure_show);
    CLEAR(colour_round);
    CLEAR(special_enemy);
    CLEAR(ground_map);
    CLEAR(taken_squares);
    CLEAR(box_places);
    CLEAR(boxes);
    ground_free = false;
}

static void clear_menus(void)
{
    CLEAR(member_name_rows);
    CLEAR(kind_name_rows);
    CLEAR(listed_kinds);
    CLEAR(listed_kind_counts);
    CLEAR(battle_menu);
    CLEAR(battle_buttons);
    escape_held_frames = 0;
    escape_tried = no_escape = false;
    CLEAR(technique_list);
    CLEAR(technique_list_length);
    CLEAR(has_pair_techniques);
    CLEAR(has_triple_technique);
    magus_present = false;
    magus_place = 0;
    CLEAR(battle_targets);
    CLEAR(menu_sprites);
    menu_sprite_count = 0;
    CLEAR(message_band);
}

static void clear_scripts(void)
{
    CLEAR(script);
    CLEAR(action_show);
    CLEAR(action_look);
    CLEAR(colour_loops);
}

static void clear_screen(void)
{
    CLEAR(battle_look);
    look_layers_allowed = 0;
    scroll_way = SCROLL_PLACE;
    CLEAR(layer_waves);
    CLEAR(line_waves);
    wave_angle = 0;
    CLEAR(edge_waves);
    place_drift_x = place_drift_y = 0;
    CLEAR(line_drifts);
    CLEAR(line_drifts_on);
    CLEAR(colour_band);
    colour_band_layers = colour_band_dimming = 0;
    CLEAR(screen_shake);
    CLEAR(battle_screen);
    CLEAR(screen_scripts);
    CLEAR(screen_effect);
    band_half_height = band_side = wave_count = wave_clock = bar_across = bar_upright = 0;
    spiral_count = line_split_distance = 0;
    CLEAR(screen_circles);
    CLEAR(screen_triangles);
    CLEAR(saved_triangles);
    CLEAR(beam_corners);
    CLEAR(slanting_line);
    CLEAR(ordered_flash);
    CLEAR(ordered_fade);
    flash_ordered = fade_ordered = false;
    CLEAR(kept_colour_kinds);
    CLEAR(kept_effect_colours);
    CLEAR(living_scene);
}

/* What the field can say of single characters: some of them take no part, and nobody can run then unless it says so. */
static void ask_field_who_fights(void)
{
    enum { FIGHTERS_ARE_MARKED = 0x01, ESCAPE_IS_ALLOWED = 0x02 };
    u8 flags = game.story[STORY_FIGHTER_FLAGS];

    for (unsigned member = 0; member < MEMBERS; member++) {
        member_sits_out[member] = (flags & FIGHTERS_ARE_MARKED) != 0 && member_there(member)
                               && game.story[STORY_FIGHTER_MARKS + (game.march[member] & 7)] != 0;
    }
    if (flags & FIGHTERS_ARE_MARKED) {
        no_escape = (flags & ESCAPE_IS_ALLOWED) == 0;
    }
}

/* ---- back to the field ---- */

static u8 on_the_screen(int place)
{
    return (u8)(place < 0 ? 0 : place > 255 ? 255 : place);
}

/* A figure's place as the field keeps it: squares of 16 dots and the dots past them, and the picture he is seen in. */
static void hand_back(BattlePlace *place, unsigned figure)
{
    u8 x = on_the_screen(figure_mover(figure)->x), y = on_the_screen(figure_mover(figure)->y);

    *place = (BattlePlace){
        .column = x / 16, .row = y / 16, .dot_x = x % 16, .dot_y = y % 16,
        .pose = figures[figure].picture == NO_PICTURE ? figures[figure].first_picture : figures[figure].picture
    };
}

/* What the hands of the menus stood on, for each character, for the battles to come, as the player's settings ask. */
static void keep_hands(void)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        u8 *kept;

        if (!figures[member].present) {
            continue;
        }
        kept = game.kept_cursors.of_character[member_figures[member].character];
        if (battle_menu.keeps_command) {
            kept[0] = battle_menu.command_kept[member];
        }
        if (battle_menu.keeps_lists) {
            kept[1] = battle_menu.technique_place_kept[member].top;
            kept[2] = battle_menu.technique_place_kept[member].row;
            kept[3] = battle_menu.technique_kept[member];
        }
    }
    if (battle_menu.keeps_lists) {
        game.kept_cursors.item_top = battle_menu.item_hand.top;
        game.kept_cursors.item_row = battle_menu.item_hand.row;
    }
}

/*
 * @routine CF:FBE5 BattleGfxClose, CF:FCF6 BattleGfxWholeTiles
 * WHAT IT DOES: The end of a battle: the members have their own colours again, the field is told where everybody stands
 *   and in which picture, the hands' places are kept, and whoever has fallen gets up with one hit point.
 */
void BattleGfxLeave(void)
{
    BattleGfxTakeWeaponColours();
    for (unsigned member = 0; member < MEMBERS; member++) {
        unsigned first = SPRITE_COLOURS + figures[member].palette * 16u + 1;

        figures[member].glows = false;
        memcpy(&shown_colours[first], &screen_colours[first], FIGURE_COLOURS * sizeof *shown_colours);
        if (figures[member].present) {
            hand_back(&battle_request.party[member], member);
        }
    }
    for (unsigned enemy = 0; enemy < ENEMIES; enemy++) {
        if (battle_request.enemies[enemy].there) {
            const BattleFigure *figure = enemy_figure(enemy);

            hand_back(&battle_request.enemies[enemy].place, FIRST_ENEMY + enemy);
            battle_request.enemies[enemy].seen = figure->hiding == FIGURE_SEEN && !figure->is_out;
        }
    }
    keep_hands();
    menu_sprite_count = 0;
    for (unsigned character = 0; character < CHARACTERS; character++) {
        if (game.characters[character].hp == 0) {
            game.characters[character].hp = 1;
        }
    }
}

/* The lists of the two languages are not alike, so where a hand stood in the one says nothing in the other. */
void BattleGfxForgetCursors(void)
{
    CLEAR(game.kept_cursors);
    CLEAR(battle_menu.technique_hand);
    CLEAR(battle_menu.technique_place_kept);
    CLEAR(battle_menu.technique_kept);
    battle_menu.item_hand = (ListPlace){ 0, 0 };
}

/* ---- the whole ---- */

/* All that the display begins with; the field's picture goes on under it. */
static void open_battle(void)
{
    static const FrameWork battle_frame_work = {
        .run = BattleGfxFrameWork, .frames_late = 1, .ends = BattleGfxFollowFigures
    };

    clear_figures();
    clear_menus();
    clear_scripts();
    clear_screen();
    battle_screen.windows_low_wanted = (battle_request.setup & SETUP_WINDOWS_LOW) != 0;
    BattleGfxStartScreen();
    battle_look.brightness = 15;
    figure_show.sprite_priority = battle_request.setup & SETUP_SPRITES_FRONT ? 3 : 2;
    ask_field_who_fights();
    BattleGfxClearSprites();
    BattleGfxForgetWays();
    frame_work_before = system_frame_work(&battle_frame_work);
}

/*
 * @routine CF:FB65 BattleGfxOpen, C1:0000 BattleGfxStartEntry, C1:001B BattleGfxGoToStart
 * WHAT IT DOES: A whole battle, from the field to the field.
 * HOW: The display begins with nothing and has the frame's work from then on. The rules run the battle and call the
 *   display's services. Behind them the picture goes back to the place, and the field has its frame work again.
 */
Flow BattleRun(void)
{
    enum { OPEN, FOUGHT, PICTURE_LEAVES };
    FlowStep *step = FLOW_ENTER_PLAIN();

    switch (step->at) {
    case OPEN:
        open_battle();
        step->at = FOUGHT;
        // fall through
    case FOUGHT:
        if (BattleMain() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        step->at = PICTURE_LEAVES;
        // fall through
    case PICTURE_LEAVES:
        if (BattleGfxEndBattle() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        (void)system_frame_work(frame_work_before);
    }
    return flow_done();
}
