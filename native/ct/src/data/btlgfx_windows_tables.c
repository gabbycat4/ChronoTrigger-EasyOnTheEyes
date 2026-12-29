/* btlgfx_windows_tables.c: what a battle's windows are made of, bound to its sections. */
#include "data/btlgfx_windows_tables.h"

const Tile *battle_font;
const Tile *battle_common_tiles;
const u16 (*battle_text_colours)[4];
const Cell (*window_frames)[6][32];
const Cell (*message_frame)[32];
const Cell (*command_window_frame)[7];
const u8 (*command_words)[6][7];
const u8 (*technique_window_side)[9];
const u8 (*technique_headings)[HEADING_LETTERS];
const u8 *message_times;
const u8 *message_sounds;
BlockSet battle_messages, enemy_speeches, technique_helps;

void data_bind_btlgfx_windows(void)
{
    DATA_BIND(battle_font, "battle_font", BATTLE_LETTERS);
    DATA_BIND(battle_common_tiles, "battle_common_tiles", BATTLE_COMMON_TILES);
    DATA_BIND(battle_text_colours, "battle_text_colours", 2);
    DATA_BIND(window_frames, "window_frames", WINDOW_FRAMES);
    DATA_BIND(message_frame, "message_frame", 3);
    DATA_BIND(command_window_frame, "command_window_frame", 6);
    DATA_BIND(command_words, "command_words", 2);
    DATA_BIND(technique_window_side, "technique_window_side", 6);
    DATA_BIND(technique_headings, "technique_headings", 2);
    DATA_BIND(message_times, "message_times", 8);
    DATA_BIND(message_sounds, "message_sounds", 16);
    battle_messages = data_blocks("battle_messages", 14);
    enemy_speeches = data_blocks("enemy_speeches", 0);
    technique_helps = data_blocks("technique_helps", 0);
}
