/* memory_setup.c: what the menus fill in before anything is shown: a new game's memory, the bag tidied, and what the
   story and the place allow. */
#include <string.h>

#include "data/shell_tables.h"
#include "menu/menu_gear.h"
#include "menu/menu_items.h"
#include "menu/menu_tech.h"

bool things_taken_away, bag_hidden, not_on_world_map, no_shelter_here, active_members_only;
u32 money_shown;

const u8 first_layout[8] = { 0x80, 0x08, 0x40, 0x08, 0x02, 0x04, 0x10, 0x20 };

/*
 * @routine C2:95BB MenuClearEventMemory
 * WHAT IT DOES: Clears the event memory, the clock and the settings, and gives the settings their first values.
 */
void MenuClearEventMemory(void)
{
    enum { FIRST_BATTLE_SPEED = 4, FIRST_MESSAGE_SPEED = 4, FIRST_GAUGE = 1 };

    memset(game.story, 0, sizeof game.story);
    game.time = (PlayTime){ 0 };
    game.settings = (Settings){
        .battle_speed = FIRST_BATTLE_SPEED, .message_speed = FIRST_MESSAGE_SPEED, .gauge_form = FIRST_GAUGE,
        .help_window = true, .list_cursors_kept = true
    };
    memcpy(game.settings.buttons, first_layout, sizeof game.settings.buttons);
    memcpy(game.settings.own_layout, first_layout, sizeof game.settings.own_layout);
}

/*
 * @routine C2:956E MenuNewGameMemory
 * WHAT IT DOES: Makes the memory as it is at the beginning of a new game: an empty bag and no money, everybody as they
 * begin, and Crono alone in the party.
 */
void MenuNewGameMemory(void)
{
    enum { ALL_TECHNIQUES = 0xFF, SET_BITS = 8, FIRST_JOINED = 0x80 };

    MenuClearEventMemory();
    memset(game.bag_items, 0, sizeof game.bag_items);
    memset(game.bag_counts, 0, sizeof game.bag_counts);
    memcpy(game.characters, start_characters, sizeof game.characters);
    memset(game.techniques, 0, sizeof game.techniques);
    for (unsigned n = 0; n < CHARACTERS; n++) {
        u8 known = menu_first_techniques[n];

        game.techniques_counted[n] = known;
        game.techniques[n] = (u8)(ALL_TECHNIQUES << (SET_BITS - known));
    }
    memset(game.accessories_worn, 0, sizeof game.accessories_worn);
    memset(game.march, NOBODY, sizeof game.march);
    game.march[0] = CRONO;
    game.joined = FIRST_JOINED;
    game.money = 0;
    game.times_saved = 0;
    game.rounds_finished = 0;
    game.begun = false;
    game.kept_cursors = (KeptCursors){ 0 };
    memcpy(game.names, first_names, sizeof game.names);
}

/*
 * @routine C2:9988 MenuTidyBag
 * WHAT IT DOES: Takes out of the bag what should not be there: places without a thing or a count, the numbers that
 * stand for nothing worn, and numbers that are no item.
 */
static void MenuTidyBag(void)
{
    for (unsigned place = 0; place < BAG_PLACES; place++) {
        u8 item = game.bag_items[place];

        if (game.bag_counts[place] == 0 || item == 0 || item == FIRST_ARMOUR || item == FIRST_HELMET
            || item == FIRST_ACCESSORY || item >= ITEMS) {
            game.bag_items[place] = 0;
            game.bag_counts[place] = 0;
        }
    }
}

/* What the story and the place allow. */
static void look_at_story(void)
{
    enum { THINGS_TAKEN = 0x01, BAG_SHOWN_ANYWAY = 0x02, REST_ALLOWED = 0x8000 };
    u8 marks = game.story[STORY_FIGHTER_FLAGS];

    things_taken_away = (marks & THINGS_TAKEN) != 0;
    bag_hidden = things_taken_away && (marks & BAG_SHOWN_ANYWAY) == 0;
    not_on_world_map = game.arrival.place < FIRST_WORLD;
    no_shelter_here = not_on_world_map && (story_word(STORY_PLACE_MARKS) & REST_ALLOWED) == 0;
    active_members_only = true;
}

/*
 * @routine C2:9875 MenuBuildItemTables
 * WHAT IT DOES: Gets the bag, the techniques and the characters ready for the screens, and the money for the counter on
 * the screen. What is to be known of an item is in item_facts and item_uses; item_usable_here says whether it can be
 * used at this place.
 */
void MenuBuildItemTables(void)
{
    MenuTidyBag();
    look_at_story();
    MenuTechListsMake();
    MenuUpdateAllValues();
    money_shown = game.money;
}

/*
 * @routine C2:99B2 MenuUpdateAllValues
 * WHAT IT DOES: Works out the values of all seven characters again.
 */
void MenuUpdateAllValues(void)
{
    for (u8 character = 0; character < CHARACTERS; character++) {
        MenuCopyMember(character);
        MenuUpdateMemberValues();
    }
}
