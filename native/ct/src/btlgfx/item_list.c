/* item_list.c: the window of the items: the lines in view, and moving through them. */
#include "btlgfx/btlgfx_menus.h"
#include "data/btlgfx_windows_tables.h"
#include "data/text_tables.h"

/* The active member may use it: some things are for certain members alone. */
static bool may_use(const BattleItem *item)
{
    enum { FIRST_MEMBER = 0x80 };

    return !item->unusable
        || (is_member(battle_menu.active) && (item->users & FIRST_MEMBER >> battle_menu.active) != 0);
}

/*
 * @routine C1:09B0 BattleGfxDrawItemLine
 * WHAT IT DOES: Draws an item of the list at its place in the window: its name and how many there are, grey when the
 *   active member cannot use it. Nothing for an empty place.
 * HOW: The picture that a name begins with is left out, and the word for an item stands at the line's end.
 */
static void BattleGfxDrawItemLine(const BattleItem *item, unsigned line, unsigned half)
{
    enum { NAME = 3, LETTER_TIMES = 0x5F, WORD_COLUMN = 22, WORD_ROW = 5, WORD_AT = 2, WORD_LETTERS = 4 };
    unsigned letters = 10, first = NAME + half * ITEMS_APART, row = 2 * line + 1;
    unsigned sign = first + 11;
    u8 colour = may_use(item) ? TEXT_WHITE : TEXT_GREY;
    NumberLetters count;
    NameRow name;

    if (item->count == 0 || item->item == 0 || item->item >= ITEM_NAMES) {
        return;
    }
    name = BattleGfxNameRow(item_names[item->item] + 1, letters);
    window_name(PAGE_ITEMS, line, first, &name, letters, colour);
    count = BattleGfxTwoDigits(item->count);
    BattleGfxBlankZeros(&count);
    put_letter(PAGE_ITEMS, row, sign, LETTER_TIMES, colour);
    window_letters(PAGE_ITEMS, row, sign + 1, &count.digits[2], 2, colour);
    window_letters(PAGE_ITEMS, row, WORD_COLUMN, &command_words[WORDS_TECHNIQUE][WORD_ROW][WORD_AT], WORD_LETTERS, colour);
}

/*
 * @routine C1:095D BattleGfxDrawItemList, C1:17B6 BattleGfxItemListForgetUp, C1:17D4 BattleGfxItemListForgetDown
 * WHAT IT DOES: Draws the lines of the item window that are in view. The hand and the arrows are put in when the hands
 *   have their turn, which also shows the page.
 */
void BattleGfxDrawItemList(void)
{
    window_page_clear(PAGE_ITEMS);
    for (unsigned row = 0; row < list_rows_in_view(); row++) {
        unsigned place = battle_menu.item_hand.top + row;

        if (place < BATTLE_ITEMS) {
            BattleGfxDrawItemLine(&battle_items[place], row / list_columns(), row % list_columns());
        }
    }
    battle_menu.item_hand_drawn = (ListPlace){ WINDOW_NONE, WINDOW_NONE };
}

/*
 * @routine C1:17A1 BattleGfxItemListUp, C1:17B3 BattleGfxItemListRedrawUp
 * WHAT IT DOES: Moves the list one line up, unless its first line is at the top.
 */
void BattleGfxItemListUp(void)
{
    u8 step = (u8)list_columns(), top = battle_menu.item_hand.top;

    battle_menu.item_hand.top = top > step ? (u8)(top - step) : 0;
    BattleGfxDrawItemList();
}

/*
 * @routine C1:17BF BattleGfxItemListDown, C1:17D1 BattleGfxItemListRedrawDown
 * WHAT IT DOES: Moves the list one line down, as far as it goes.
 */
void BattleGfxItemListDown(void)
{
    if (battle_menu.item_hand.top < LAST_ITEM_TOP) {
        battle_menu.item_hand.top += (u8)list_columns();
        BattleGfxDrawItemList();
    }
}
