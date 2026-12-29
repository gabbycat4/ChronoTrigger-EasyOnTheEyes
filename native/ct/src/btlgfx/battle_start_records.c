/* battle_start_records.c: who and what is there as a battle begins: the members and the enemies with their places and
   looks, the ground, the names, the lists of techniques, and the places that the hands had in the battle before. */
#include <string.h>

#include "btlgfx/btlgfx_figures.h"
#include "btlgfx/btlgfx_menus.h"
#include "btlgfx/btlgfx_screen.h"
#include "data/btlgfx_actions_tables.h"
#include "data/btlgfx_figures_tables.h"
#include "data/btlgfx_windows_tables.h"
#include "data/text_tables.h"

/* ---- everything that does not begin with 0 ---- */

static void set_up_menu(void)
{
    static const u8 styles[4] = { GAUGES_NONE, GAUGES_AT_THE_END, GAUGES_WITH_NAMES, GAUGES_WITH_NAMES };

    memset(battle_menu.line, FIGHTER_NONE, sizeof battle_menu.line);
    battle_menu.active = FIGHTER_NONE;
    battle_menu.drawn = WINDOW_NONE;
    battle_menu.panel_turn = FIGHTER_NONE;
    battle_menu.item_hand_drawn = (ListPlace){ WINDOW_NONE, WINDOW_NONE };
    battle_menu.technique = TECHNIQUE_NONE;
    battle_menu.waits_in_lists = !game.settings.active_mode;
    battle_menu.gauges = styles[game.settings.gauge_form & 3];
    battle_menu.keeps_command = game.settings.command_cursor_kept;
    battle_menu.keeps_lists = game.settings.list_cursors_kept;
    battle_menu.explains = game.settings.help_window;
    memset(battle_targets.found, FIGHTER_NONE, sizeof battle_targets.found);
    memset(battle_targets.shown, FIGHTER_NONE, sizeof battle_targets.shown);
    battle_targets.named = battle_targets.framed = FIGHTER_NONE;
    message_band.speech_line = message_band.subject = HELP_NONE;
}

/*
 * WHAT IT DOES: Gives everything of the display that does not begin with nothing its first value: queues and hands, the
 *   clocks of the figures, and what the player's settings say.
 */
static void set_first_values(void)
{
    enum { FIRST_BLINK = 8, MEMBER_BODY = -16, MEMBER_HALF_WIDTH = 8, MEMBER_HEIGHT = 8, MEMBER_SPEED = 2 };

    set_up_menu();
    figure_show.blink_countdown = FIRST_BLINK;
    figure_show.state_turn = FIRST_ENEMY;
    for (unsigned n = 0; n < FIGHTERS; n++) {
        BattleFigure *figure = &figures[n];

        figure->picture = NO_PICTURE;
        figure->look_wanted = figure->look_shown = STATE_LOOK_NONE;
        figure->priority = figure->usual_priority = figure_show.sprite_priority;
    }
    for (unsigned member = 0; member < MEMBERS; member++) {
        figures[member].body_y = MEMBER_BODY;
        figures[member].half_width = MEMBER_HALF_WIDTH;
        figures[member].box_height = MEMBER_HEIGHT;
        figures[member].usual_speed = MEMBER_SPEED;
        figures[member].usual_delay = 1;
        figures[member].palette = figures[member].usual_palette = (u8)(PALETTE_MEMBERS + member);
        member_figures[member].nearest_enemy = FIGHTER_NONE;
    }
    for (unsigned enemy = 0; enemy < ENEMIES; enemy++) {
        enemy_figures[enemy].move = enemy_figures[enemy].kept_move = ENEMY_MOVE_NONE;
        enemy_figures[enemy].target = FIGHTER_NONE;
        enemy_figures[enemy].frame_wait = enemy < ENEMIES / 2 ? 1 : 2;
    }
    for (unsigned n = 0; n < EFFECT_SPRITES; n++) {
        effect_sprites[n].leader = LEADER_NONE;
        effect_sprites[n].priority = effect_sprites[n].usual_priority = figure_show.sprite_priority;
    }
}

/* Which squares of the field nobody can stand on: a frame of two at each edge and three at the foot, and what is closed
   in the place itself. */
static void make_ground(void)
{
    enum { SIDE = 2, HEAD = 2, FOOT = 3, SQUARES = 16 };

    for (unsigned row = 0; row < SQUARES; row++) {
        for (unsigned column = 0; column < SQUARES; column++) {
            bool frame = row < HEAD || row >= SQUARES - FOOT || column < SIDE || column >= SQUARES - SIDE;
            u8 square = frame ? SQUARE_HOLE | SQUARE_WALL : 0;

            if (battle_request.walls[0][row][column] & 0x80) {
                square |= SQUARE_HOLE;
            }
            if (battle_request.walls[1][row][column] & 0x80) {
                square |= SQUARE_WALL;
            }
            ground_map[row * SQUARES + column] = square;
        }
    }
}

/* ---- names and colours ---- */

void BattleGfxMakeNames(void)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        if (figures[member].present) {
            member_name_rows[member] = BattleGfxNameRow(game.names[member_figures[member].character],
                                                           MEMBER_NAME_LETTERS);
        }
    }
    for (unsigned n = 0; n < LISTED_KINDS; n++) {
        if (listed_kinds[n] != WHO_NONE) {
            kind_name_rows[n] = BattleGfxNameRow(enemy_names[listed_kinds[n]], KIND_NAME_LETTERS);
        }
    }
}

/* The members who are there, and which of them is Magus. */
static void take_members(void)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        if (!member_there(member)) {
            member_figures[member].character = WHO_NONE;
            continue;
        }
        figures[member].present = true;
        member_figures[member].character = game.march[member] & 7;
        if (member_figures[member].character == MAGUS) {
            magus_present = true;
            magus_place = (u8)member;
        }
    }
}

enum { WEAPON_COLOUR = 13, WEAPON_COLOURS = 3 };
static u16 colours_before[MEMBERS][WEAPON_COLOURS];     /* the place's */

static unsigned weapon_colour(unsigned member)
{
    return SPRITE_COLOURS + (PALETTE_MEMBERS + member) * 16 + WEAPON_COLOUR;
}

void BattleGfxGiveWeaponColours(void)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        unsigned first = weapon_colour(member);

        memcpy(colours_before[member], &screen_colours[first], sizeof colours_before[member]);
        if (figures[member].present && fighters[member].weapon < WEAPON_LOOKS) {
            memcpy(&screen_colours[first], weapon_colours[fighters[member].weapon], sizeof weapon_colours[0]);
        }
        memcpy(&shown_colours[first], &screen_colours[first], sizeof colours_before[member]);
    }
}

void BattleGfxTakeWeaponColours(void)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        memcpy(&screen_colours[weapon_colour(member)], colours_before[member], sizeof colours_before[member]);
    }
}

/* The windows' two lines of colours, and all colours shown as they are meant. */
static void make_colours(void)
{
    memcpy(&screen_colours[TEXT_WHITE * 4], battle_text_colours, 2 * sizeof battle_text_colours[0]);
    memcpy(shown_colours, screen_colours, sizeof shown_colours);
    BattleGfxGiveWeaponColours();
}

/* ---- the techniques ---- */

/* Where a member's list is filled. */
typedef struct ListEnd { TechniqueListEntry *entries; unsigned count; } ListEnd;

static void put_line(ListEnd *list, TechniqueLine line, unsigned entry)
{
    list->entries[list->count++] = (TechniqueListEntry){ (u8)line, (u8)entry };
}

/* The techniques of one sort that he has. With two on a line the last one gets something beside it. */
static void list_sort(ListEnd *list, unsigned member, unsigned first, unsigned count)
{
    unsigned listed = 0;

    for (unsigned entry = first; entry < first + count; entry++) {
        if (technique_menu[member][entry].number != TECHNIQUE_NONE) {
            put_line(list, LINE_TECHNIQUE, entry);
            listed++;
        }
    }
    if (listed % list_columns() != 0) {
        put_line(list, LINE_NOT_LEARNED, 0);
    }
}

static void list_heading(ListEnd *list, TechniqueLine heading)
{
    put_line(list, heading, 0);
    for (unsigned column = 1; column < list_columns(); column++) {
        put_line(list, LINE_EMPTY, 0);
    }
}

/*
 * WHAT IT DOES: Makes each member's list as the window of the techniques shows it: his own ones, a heading, those with
 *   another member, a heading, the one with both.
 */
void BattleGfxListTechniques(void)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        ListEnd list = { technique_list[member], 0 };

        for (unsigned line = 0; line < TECHNIQUE_ENTRIES; line++) {
            technique_list[member][line] = (TechniqueListEntry){ LINE_EMPTY, 0 };
        }
        has_pair_techniques[member] = has_triple_technique[member] = false;
        technique_list_length[member] = 0;
        if (!figures[member].present) {
            continue;
        }
        has_pair_techniques[member] = technique_menu[member][FIRST_PAIR_ENTRY].number != TECHNIQUE_NONE;
        has_triple_technique[member] = technique_menu[member][TRIPLE_ENTRY].number != TECHNIQUE_NONE;
        list_sort(&list, member, 0, SINGLE_ENTRIES);
        if (has_pair_techniques[member]) {
            list_heading(&list, LINE_PAIR_HEADING);
        }
        list_sort(&list, member, FIRST_PAIR_ENTRY, PAIR_ENTRIES);
        if (has_triple_technique[member]) {
            list_heading(&list, LINE_TRIPLE_HEADING);
            list_sort(&list, member, TRIPLE_ENTRY, 1);
        }
        technique_list_length[member] = (u8)list.count;
    }
}

/* Whether the technique that a member had at the hand is still at that place of his list. */
static bool still_there(unsigned member)
{
    ListPlace place = battle_menu.technique_place_kept[member];
    unsigned line = place.top * list_columns() + place.row;
    const TechniqueListEntry *entry;

    if (line >= TECHNIQUE_ENTRIES) {
        return false;
    }
    entry = &technique_list[member][line];
    return entry->line == LINE_TECHNIQUE
        && technique_menu[member][entry->entry].number == battle_menu.technique_kept[member];
}

/* Where the hands were left in the battle before, by character, as far as the player's settings keep that. */
static void recall_hands(void)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        const u8 *kept;

        if (!figures[member].present) {
            continue;
        }
        kept = game.kept_cursors.of_character[member_figures[member].character];
        if (battle_menu.keeps_command) {
            battle_menu.command_kept[member] = kept[0];
        }
        if (battle_menu.keeps_lists) {
            battle_menu.technique_place_kept[member] = (ListPlace){ .row = kept[2], .top = kept[1] };
            battle_menu.technique_kept[member] = kept[3];
            if (!still_there(member)) {
                battle_menu.technique_place_kept[member] = (ListPlace){ 0, 0 };
            }
        }
    }
    if (battle_menu.keeps_lists) {
        battle_menu.item_hand = (ListPlace){ .row = game.kept_cursors.item_row, .top = game.kept_cursors.item_top };
    }
}

/* ---- places and looks ---- */

static void put_in_place(unsigned figure, const BattlePlace *place)
{
    figure_mover(figure)->x = (s16)(place->column * 16 + place->dot_x);
    figure_mover(figure)->y = (s16)(place->row * 16 + place->dot_y);
    figure_mover(figure)->facing = FACE_UP;
    figures[figure].first_picture = place->pose;
}

static void place_party(void)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        if (figures[member].present) {
            put_in_place(member, &battle_request.party[member]);
            figures[member].look = character_looks[member_figures[member].character];
        }
    }
}

/* What an enemy's kind says of it: its body, its way of walking, and its marks. */
static void take_kind(unsigned enemy)
{
    BattleFigure *figure = enemy_figure(enemy);
    EnemyFigure *own = &enemy_figures[enemy];
    const EnemyBody *body = &enemy_bodies[own->kind];

    if (figure->look.marks & ENEMY_FLOATS) {
        figure->front = FRONT_FREE;
    }
    if (figure->look.marks & ENEMY_LEADS) {
        figure_show.leader_present = true;
        figure_show.leader = (u8)enemy;
    }
    figure->number_on_body = (figure->look.marks & ENEMY_TALL) != 0;
    figure->part_of_special_enemy = (figure->look.marks & ENEMY_IS_PART) != 0;
    figure->body_x = body->x;
    figure->body_y = body->y;
    figure->half_width = body->half_width;
    figure->box_height = body->box_height;
    figure->usual_speed = body->speed;
    figure->usual_delay = body->delay;
    own->step_countdown = body->delay;
    own->walk_pause = walk_pauses[body->delay >> 1][body->speed >> 1];
    own->walk_countdown = (u8)(own->walk_pause + enemy);
}

/* Three kinds of enemies stand a dot lower than the field has them. */
static bool stands_lower(u16 kind)
{
    return kind == 0xD8 || kind == 0x94 || kind == 0xAD;
}

static void place_enemies(void)
{
    for (unsigned enemy = 0; enemy < ENEMIES; enemy++) {
        const BattleEnemyPlace *place = &battle_request.enemies[enemy];
        BattleFigure *figure = enemy_figure(enemy);

        if (!place->there) {
            continue;
        }
        put_in_place(FIRST_ENEMY + enemy, &place->place);
        figure->present = true;
        figure->hiding = place->kept_back ? FIGURE_KEPT_BACK : FIGURE_SEEN;
        figure->palette = figure->usual_palette = place->palette;
        figure->look = enemy_looks[place->kind];
        figure->look.figure = place->picture_set;
        figure->look.size = place->size;
        enemy_figures[enemy].kind = place->kind;
        take_kind(enemy);
        if (stands_lower(place->kind)) {
            figure_mover(FIRST_ENEMY + enemy)->y++;
        }
    }
    for (unsigned enemy = 0; enemy < ENEMIES && figure_show.leader_present; enemy++) {
        const Mover *leader = figure_mover(FIRST_ENEMY + figure_show.leader);

        if (enemy_figure(enemy)->present) {
            enemy_figures[enemy].leader_x = (s16)(figure_mover(FIRST_ENEMY + enemy)->x - leader->x);
            enemy_figures[enemy].leader_y = (s16)(figure_mover(FIRST_ENEMY + enemy)->y - leader->y);
        }
    }
}

/* The enemies that ask something of the picture of their own. */
static void find_special_enemies(void)
{
    enum { ENDS_IN_ITS_WAY = 0x80 };

    for (unsigned enemy = 0; enemy < ENEMIES; enemy++) {
        for (unsigned n = 0; n < SPECIAL_ENEMIES && enemy_figure(enemy)->present; n++) {
            const SpecialEnemyWish *wish = &special_enemies[n];

            if (wish->kind != enemy_figures[enemy].kind) {
                continue;
            }
            if (wish->wish == WISH_NO_ESCAPE) {
                no_escape = true;
            } else if (wish->wish == WISH_JOINED) {
                figure_show.joined_enemy = true;
            } else {
                special_enemy = (SpecialEnemy){ .kind = wish->wish & (ENDS_IN_ITS_WAY - 1),
                                                .ends = (wish->wish & ENDS_IN_ITS_WAY) != 0,
                                                .first_colour = wish->first_colour };
            }
        }
    }
}

/* The kinds of enemies that the panel names, and how many there are of each. One that is kept back is not told. */
static void count_kinds(void)
{
    memset(listed_kinds, WHO_NONE, sizeof listed_kinds);
    for (unsigned enemy = 0; enemy < ENEMIES; enemy++) {
        u8 kind = (u8)enemy_figures[enemy].kind;

        if (!enemy_figure(enemy)->present || enemy_figure(enemy)->hiding == FIGURE_KEPT_BACK) {
            continue;
        }
        for (unsigned n = 0; n < LISTED_KINDS; n++) {
            if (listed_kinds[n] == kind || listed_kinds[n] == WHO_NONE) {
                listed_kinds[n] = kind;
                listed_kind_counts[n]++;
                break;
            }
        }
    }
}

/*
 * @routine CC:E2E4 BattleGfxStartRecords
 * WHAT IT DOES: Prepares everything that the battle's figures and menus work with, from what the field has told of the
 *   place and of those who are there (battle_request) and from the party's records.
 * HOW: All of it was cleared as the battle opened (battle_open_close.c). The rules have made the menus' lists before.
 */
void BattleGfxStartRecords(void)
{
    set_first_values();
    make_ground();
    take_members();
    make_colours();
    BattleGfxClearWindows();
    BattleGfxListTechniques();
    recall_hands();
    place_party();
    place_enemies();
    find_special_enemies();
    count_kinds();
    BattleGfxMakeNames();
}
