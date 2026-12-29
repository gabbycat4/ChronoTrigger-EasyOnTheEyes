/* btlgfx_menus_state.c: the state of the battle's windows (btlgfx_menus.h). */
#include "btlgfx/btlgfx_menus.h"

Cell window_text[WINDOW_PAGES][WINDOW_ROWS][WINDOW_COLUMNS];
Cell window_frame[WINDOW_ROWS][WINDOW_COLUMNS];
NameRow member_name_rows[MEMBERS];
NameRow kind_name_rows[LISTED_KINDS];
u8 listed_kinds[LISTED_KINDS];
u8 listed_kind_counts[LISTED_KINDS];

BattleMenu battle_menu;
BattleButtons battle_buttons;
u16 escape_held_frames;
bool escape_tried;
bool no_escape;

TechniqueListEntry technique_list[MEMBERS][TECHNIQUE_ENTRIES];
u8 technique_list_length[MEMBERS];
bool has_pair_techniques[MEMBERS], has_triple_technique[MEMBERS];
bool magus_present;
u8 magus_place;

BattleTargets battle_targets;
Sprite menu_sprites[MENU_SPRITES];
u8 menu_sprite_count;
BattleMessages message_band;
