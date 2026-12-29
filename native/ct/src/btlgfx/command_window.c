/* command_window.c: the small windows of the commands over the panel, one for each member who may choose: attack,
   technique and item, their frames, the hand, and the mark on the active member's name. And what all windows of the
   battle are written with. */
#include <string.h>

#include "btlgfx/btlgfx_menus.h"
#include "data/btlgfx_windows_tables.h"

enum { WINDOW_CELLS = 7, WINDOWS_APART = 6 };

/* ---- writing ---- */

void window_page_clear(WindowPage page)
{
    for (unsigned row = 0; row < WINDOW_ROWS; row++) {
        for (unsigned column = 0; column < WINDOW_COLUMNS; column++) {
            put_letter(page, row, column, LETTER_BLANK, TEXT_WHITE);
        }
    }
}

void window_letters(WindowPage page, unsigned row, unsigned column, const u8 *letters, unsigned count, u8 colour)
{
    for (unsigned n = 0; n < count; n++) {
        put_letter(page, row, column + n, letters[n], colour);
    }
}

void window_name(WindowPage page, unsigned line, unsigned column, const NameRow *name, unsigned count, u8 colour)
{
    for (unsigned n = 0; n < count; n++) {
        put_letter(page, 2 * line, column + n, LETTER_BLANK, colour);
    }
    window_letters(page, 2 * line + 1, column, name->letters, count, colour);
}

void window_colour(WindowPage page, unsigned row, unsigned column, unsigned count, u8 colour)
{
    for (unsigned n = 0; n < count; n++) {
        window_text[page][row][column + n].palette = colour;
    }
}

/* The hand is two letters wide and as high as a line. */
void window_hand(WindowPage page, unsigned line, unsigned column)
{
    for (unsigned part = 0; part < 4; part++) {
        put_letter(page, 2 * line + part / 2, column + part % 2, (u8)(LETTER_HAND + part), TEXT_WHITE);
    }
}

void window_hand_away(WindowPage page, unsigned line, unsigned column)
{
    for (unsigned part = 0; part < 4; part++) {
        put_letter(page, 2 * line + part / 2, column + part % 2, LETTER_BLANK, TEXT_WHITE);
    }
}

void window_frame_put(unsigned frame)
{
    memcpy(window_frame, window_frames[frame], sizeof window_frame);
    BattleGfxShowWindowFrame();
}

/*
 * @routine C1:1C3A BattleGfxClearWindowLayer
 * WHAT IT DOES: Puts the panel's frame back to how it is without any window. The menu's next turn shows it.
 */
void BattleGfxClearWindowLayer(void)
{
    memcpy(window_frame, window_frames[FRAME_PANEL], sizeof window_frame);
}

/* ---- the windows ---- */

u8 first_open_window(void)
{
    for (u8 member = 0; member < MEMBERS; member++) {
        if (battle_menu.window_open[member]) {
            return member;
        }
    }
    return FIGHTER_NONE;
}

/* The second command is a technique, or a combination while others may choose as well who could take part. Magus has
   none with one other alone, so with two windows open his may not be one of them. */
static CommandWords words_for(u8 member)
{
    if (battle_menu.windows_open < 2 || (!has_pair_techniques[member] && !has_triple_technique[member])) {
        return WORDS_TECHNIQUE;
    }
    if (!magus_present || battle_menu.windows_open == MEMBERS) {
        return WORDS_COMBO;
    }
    return member != magus_place && !battle_menu.window_open[magus_place] ? WORDS_COMBO : WORDS_TECHNIQUE;
}

/*
 * @routine C1:0785 BattleGfxWriteCommands
 * WHAT IT DOES: Writes the text of a member's command window: attack, technique and item, or attack, combination and
 *   item.
 */
void BattleGfxWriteCommands(u8 member)
{
    CommandWords words = words_for(member);

    for (unsigned row = 0; row < WINDOW_ROWS; row++) {
        window_letters(PAGE_PANEL, row, member * WINDOWS_APART, command_words[words][row], WINDOW_CELLS, TEXT_WHITE);
    }
}

/*
 * @routine C1:0929 BattleGfxDrawWindowFrame
 * WHAT IT DOES: Draws the frame of one command window. Beside an open window on its left it leaves out its own left
 *   edge, so that the two share one.
 */
static void BattleGfxDrawWindowFrame(u8 member)
{
    unsigned first = member > 0 && battle_menu.window_open[member - 1] ? 1 : 0;

    for (unsigned row = 0; row < WINDOW_ROWS; row++) {
        for (unsigned column = first; column < WINDOW_CELLS; column++) {
            window_frame[row][member * WINDOWS_APART + column] = command_window_frame[row][column];
        }
    }
}

/*
 * @routine C1:081E BattleGfxDrawCommandWindows
 * WHAT IT DOES: Draws the frames of all open command windows, marks the active member's name and puts the hand at the
 *   command.
 */
void BattleGfxDrawCommandWindows(void)
{
    for (u8 member = 0; member < MEMBERS; member++) {
        if (battle_menu.window_open[member]) {
            BattleGfxDrawWindowFrame(member);
        }
    }
    BattleGfxWhitenName(battle_menu.active);
    battle_menu.command_hand_redraw = true;
    BattleGfxPlaceCommandHand();
}

/*
 * @routine C1:0872 BattleGfxPlaceCommandHand
 * WHAT IT DOES: Puts the hand beside the command chosen in the active window, or takes it away while a target is
 *   picked.
 */
void BattleGfxPlaceCommandHand(void)
{
    u8 member = battle_menu.active;
    unsigned column = member * WINDOWS_APART;

    if (is_member(member)) {
        for (unsigned command = 0; command < MENU_COMMANDS; command++) {
            window_hand_away(PAGE_PANEL, command, column);
        }
        if (battle_menu.command_hand_redraw && !battle_targets.picking) {
            window_hand(PAGE_PANEL, battle_menu.command_hand[member], column);
        }
    }
    battle_menu.command_hand_redraw = false;
}

/*
 * @routine C1:08E8 BattleGfxWhitenName
 * WHAT IT DOES: Turns a member's name in the panel white: he is the active one, or the target that is pointed at. The
 *   other names are yellow.
 */
void BattleGfxWhitenName(u8 fighter)
{
    enum { NAME = 13, NAME_BEHIND_GAUGE = 20 };
    unsigned column = battle_menu.gauges == GAUGES_WITH_NAMES ? NAME_BEHIND_GAUGE : NAME;

    if (!is_member(fighter)) {
        return;
    }
    window_colour(PAGE_PANEL, 2 * fighter, column, MEMBER_NAME_LETTERS, TEXT_WHITE);
    window_colour(PAGE_PANEL, 2 * fighter + 1, column, MEMBER_NAME_LETTERS, TEXT_WHITE);
}
