/* ram.h: work RAM and cartridge RAM.
   Written by tools/ct/gen.py; do not edit. */
#ifndef CT_RAM_H
#define CT_RAM_H
#define saved_game                       0x300000u  /* u8: a saved game in the cartridge's RAM; the index holds where it begins */
#define saved_last_slot                  0x307FE0u  /* u8: the slot written last */
#define saved_rounds                     0x307FE1u  /* u8: the count that finished games are compared with; goes up when such a game is saved, cleared with the first new game */
#define saved_new_game_plus              0x307FE2u  /* u8: not 0: a game was played to its end and is still saved, so a new one can start with its things */
#define saved_sums                       0x307FF0u  /* u16[3]: sum of each slot, to see that it is whole */
#define saved_marks                      0x307FF8u  /* u16[3]: E41B hex for each slot that was written */
#define text_row_above                   0x7DFFC0u  /* u8[2]: the row of the tile map above the letter being written, by the letter's own place */
#define battle_work_first                0x7E0000u  /* u8[36]: for the moment: count of bytes or fighters done, or where a record lies; also what the fields of a record are counted from */
#define by_address                       0x7E0000u  /* u8: the beginning of a bank, for an index that holds a whole address */
#define gfx_scratch_00                   0x7E0000u  /* u8[44]: scratch bytes that the interrupt routines put aside; the first is also what places in the bank are counted from, or a factor or way of a line */
#define low_memory                       0x7E0000u  /* u8: the beginning of work RAM, with a whole address for the index */
#define menu_work                        0x7E0000u  /* u8[12]: twelve work bytes of the menus, for whatever a routine needs for a moment */
#define scene_over                       0x7E0000u  /* u16: set when the scene is to end */
#define scene_over_or_bank_start         0x7E0000u  /* u16: set when the scene is to end; also the start of the bank, what a pointer into it is counted from */
#define world_argument_1                 0x7E0000u  /* u16: for the moment: what a routine is given first: tile column, character, layer of the map, or signs being gathered; slot +0: the object's routine, 0 for a free slot; sprite record +0: the one before */
#define written_later                    0x7E0000u  /* u8: stands in an operand that the program fills in when it runs */
#define figure_page_byte                 0x7E0001u  /* u8: second byte of the place a list entry is copied from */
#define sprite_line_by_address           0x7E0001u  /* u8: a sprite's line, with the sprite's address for the index */
#define window_lines_left                0x7E0001u  /* u16: lines of a window still to be drawn */
#define world_argument_2                 0x7E0001u  /* u16: for the moment: what a routine is given second: tile row, pixels to scroll, or number of a picture */
#define battle_work_fighter              0x7E0002u  /* u16: for the moment: the fighter, place in a list or table entry in hand */
#define pad_buttons                      0x7E0002u  /* u16: the buttons as they were read in this frame */
#define wave_sine                        0x7E0002u  /* u16: the sine, with its sign, that is multiplied for a way */
#define world_object_state               0x7E0002u  /* u8: slot +2: the object's state, which picks its handler; sprite record +2: the next one; for the moment also the lower edge of a box or a distance */
#define first_side_slope                 0x7E0003u  /* u16: how far the first side of a triangle goes for each line, in 256ths of a dot */
#define world_object_frames              0x7E0003u  /* u16: slot +3: frames since the state began; for the moment also numbers for the test before landing */
#define battle_work_record               0x7E0004u  /* u16: for the moment: where the record in hand lies, or the place in a list */
#define pad_buttons_put_aside            0x7E0004u  /* u16: the middle one of three words of buttons that a task of the race turns round */
#define wave_product                     0x7E0004u  /* u16: lower part of that product, and the height of a leap when it was worked out */
#define world_sprite_x_or_work_word      0x7E0004u  /* u16: record +4 of the sprite list: the sprite's x; for the moment also a small tile, a place in a stored map, a distance or two ends of a box */
#define saved_most_hit_points            0x7E0005u  /* u16: offset in a saved record: most hit points */
#define second_slope_or_wave_whole       0x7E0005u  /* u16: how far the second side of a triangle goes for each line, in 256ths of a dot; or the whole part of a wave's product */
#define world_try_x                      0x7E0005u  /* u8: for the moment: tile column of the walker whose way is tried; slot +5: where a script goes on after a call (16 bits), or the step of a colour fade */
#define battle_work_item                 0x7E0006u  /* u16: for the moment: the item in hand, or a second record's place */
#define held_buttons                     0x7E0006u  /* u16: the buttons held, as the scene's tasks see them */
#define world_try_y                      0x7E0006u  /* u8: for the moment: tile row of the walker whose way is tried, the answer of the test before landing, a direction; sprite record +6: the sprite's y (16 bits) */
#define known_count_to_bits              0x7E0007u  /* u8: offset from a character's count of techniques to his byte of known ones */
#define third_side_slope                 0x7E0007u  /* u16: the same for the side between the ends of the two others */
#define world_object_script              0x7E0007u  /* u16: slot +7: where the object's script goes on; for the moment also the tile a try has to reach */
#define battle_work_second               0x7E0008u  /* u16: for the moment: a second count or place */
#define frame_count                      0x7E0008u  /* u16: counts the frames; some tasks start it over */
#define world_look_x                     0x7E0008u  /* u16: for the moment: x of the place looked at, in pixels, then in tiles; also a distance, an angle or a colour; sprite record +8: how the sprite looks */
#define saved_most_magic_points          0x7E0009u  /* u16: offset in a saved record: most magic points */
#define world_object_script_bank         0x7E0009u  /* u8: slot +9: bank of the object's script; for the moment also the party's tile column */
#define battle_work_third                0x7E000Au  /* u16: for the moment: a bit, an amount or a third place */
#define part_attributes                  0x7E000Au  /* u8: the attributes of the sprite being drawn, with the mark for a large one */
#define world_look_y_or_script_wait      0x7E000Au  /* u16: for the moment: y of the place looked at, in pixels, then in tiles. Slot +10: frames the script still waits */
#define saved_strength                   0x7E000Bu  /* u8: offset in a saved record: strength, first of the seven figures */
#define slope_end                        0x7E000Bu  /* u8: for a slope: place across of the lower end */
#define world_object_animation           0x7E000Bu  /* u16: slot +11: where the object's animation goes on; for the moment also the party's tile row */
#define battle_work_fourth               0x7E000Cu  /* u16: for the moment: a bit, a count or a fourth place; as an offset, stamina in a saved record */
#define slope_start                      0x7E000Cu  /* u8: for a slope: place across of the upper end */
#define world_other_x                    0x7E000Cu  /* u16: for the moment: x of the second place of a comparison; also steps left to scroll, and x while a picture is laid out */
#define saved_speed                      0x7E000Du  /* u8: offset in a saved record: speed */
#define slope_lines                      0x7E000Du  /* u8: for a slope: lines between the two ends */
#define world_object_animation_bank      0x7E000Du  /* u8: slot +13: bank of the object's animation */
#define battle_work_table                0x7E000Eu  /* u16: for the moment: the fighter, an amount or a table's place; as an offset, magic in a saved record */
#define drift_count                      0x7E000Eu  /* u16: counted up by two a frame by a task nothing starts */
#define world_other_y_or_animation_wait  0x7E000Eu  /* u16: for the moment: y of the second place of a comparison, or which ways are blocked. Slot +14: frames the animation still waits */
#define saved_accuracy                   0x7E000Fu  /* u8: offset in a saved record: accuracy */
#define window_first_line                0x7E000Fu  /* u8: first line of the triangle being drawn */
#define world_object_look                0x7E000Fu  /* u8: slot +15: attributes of the object's sprites: priority and palette */
#define battle_work_fifth                0x7E0010u  /* u16: for the moment: an item, count or place; as an offset, evasion in a saved record */
#define front_sprite                     0x7E0010u  /* u8: the sprite that is to lie in front of the others */
#define menu_work_plane_3                0x7E0010u  /* u16: for the moment; also the offset of a tile's third plane from its first line */
#define stray_battle_flag_mask           0x7E0010u  /* u8: work RAM the battle flags are tested against on coming back; a constant was surely meant */
#define window_last_line                 0x7E0010u  /* u8: line the triangle being drawn ends at */
#define world_object_tiles               0x7E0010u  /* u16: slot +16: what is added to the tile numbers of the object's sprites; for the moment also the address of a map or a box */
#define menu_work_plane_4                0x7E0011u  /* u8: for the moment; also the offset of a tile's fourth plane from its first line */
#define saved_magic_defence              0x7E0011u  /* u8: offset in a saved record: magic defence */
#define sprite_list_next                 0x7E0011u  /* u16: the next free place in the sprite list */
#define window_middle_line               0x7E0011u  /* u8: line where one side of the triangle ends and the next begins */
#define world_object_tiles_high          0x7E0011u  /* u8: slot +17: high byte of what is added to the sprites' tile numbers */
#define battle_work_sixth                0x7E0012u  /* u16: for the moment: the member's record or a number to keep; as an offset, level in a saved record */
#define corner_scratch                   0x7E0012u  /* u8[8]: up to four corners for drawing a window, across and down for each */
#define world_object_x_fraction          0x7E0012u  /* u16: slot +18: fraction of the object's x; for the moment also the bank of a map or a box */
#define saved_experience                 0x7E0013u  /* u16: offset in a saved record: experience, low word */
#define sprite_bits_next                 0x7E0013u  /* u16: the place in the sprites' size and ninth bits that is being filled */
#define world_tile_kinds_pointer         0x7E0013u  /* u16: for the moment: address of the tiles' properties, or of the second box of a comparison */
#define partner_in_hand                  0x7E0014u  /* u8: member whose menu is taken away because a technique needs or used him */
#define world_object_x                   0x7E0014u  /* u16: slot +20: the object's x on the map, in pixels */
#define saved_experience_high            0x7E0015u  /* u8: offset in a saved record: experience, third byte */
#define sprite_offset_x                  0x7E0015u  /* u16: added to the columns of the sprites being drawn */
#define world_tile_kinds_bank            0x7E0015u  /* u8: for the moment: bank of the tiles' properties, or of the second box of a comparison */
#define attack_number_1                  0x7E0016u  /* u16: first number of the attack's record: accuracy, row of states or share, as its kind takes it */
#define menu_work_pointer                0x7E0016u  /* u24: work pointer of the menus: a screen's steps, the needs of techniques, a character's first gear; also where in the amounts of healing the kind shown begins */
#define stray_port_address               0x7E0016u  /* u16: where the leftover copy of the choice routines writes places meant for video RAM */
#define world_object_y_fraction          0x7E0016u  /* u16: slot +22: fraction of the object's y; for the moment also the places on the trail left to try */
#define sprite_offset_y                  0x7E0017u  /* u16: added to the lines of the sprites being drawn */
#define world_step_high                  0x7E0017u  /* u8: for the moment: high byte of the tilt's step from line to line */
#define attack_number_2                  0x7E0018u  /* u16: second number of the attack's record: evasion, bits of states or power */
#define screen_steps_bank                0x7E0018u  /* u8: bank of the list with a screen's steps, or the byte kept behind its address */
#define stray_port_data                  0x7E0018u  /* u16: where the leftover copy of the choice routines writes tiles meant for video RAM */
#define world_object_y                   0x7E0018u  /* u16: slot +24: the object's y on the map, in pixels */
#define heal_figure_offset               0x7E0019u  /* u16: twice the figure whose number is drawn */
#define sprites_left                     0x7E0019u  /* u8: sprites of a list still to be drawn */
#define world_trail_try                  0x7E0019u  /* u16: for the moment: tiles left to build of a strip, or the address of the colour being faded; also a try on the trail */
#define attack_number_3                  0x7E001Au  /* u16: third number of the attack's record: which points, or a chance */
#define bg1_waves_now                    0x7E001Au  /* u16: not 0: background 1 waves */
#define world_object_x_speed_fraction    0x7E001Au  /* u16: slot +26: fraction of the object's speed across */
#define figure_list_pointer              0x7E001Bu  /* u24: the place in a pose's list of tiles */
#define world_work_1b                    0x7E001Bu  /* u8: slot +27: high byte of the speed's fraction across; for the moment also the bank of a colour being faded or an answer kept */
#define added_effect_value_1             0x7E001Cu  /* u16: first value of the added effect */
#define bg2_waves_now                    0x7E001Cu  /* u16: not 0: background 2 waves */
#define world_object_x_speed             0x7E001Cu  /* u16: slot +28: the object's speed across, in pixels a frame; on its own: the copy of the screen's brightness */
#define figure_list_pointer_bank         0x7E001Du  /* u16: its bank */
#define saved_states                     0x7E001Du  /* u8: offset in a saved record: states, bit 7 for the fallen */
#define world_screen_blank               0x7E001Du  /* u8: bit 7 keeps the screen dark; joined with the brightness each frame */
#define added_effect_value_2             0x7E001Eu  /* u16: second value of the added effect */
#define bg3_waves_now                    0x7E001Eu  /* u16: not 0: background 3 waves */
#define world_object_y_speed_fraction    0x7E001Eu  /* u16: slot +30: fraction of the object's speed down; the byte is also the screen mode for the register */
#define scaler_blocks                    0x7E001Fu  /* u16: the scaler: blocks in a row; the whirl: a turning number of its map */
#define scaler_blocks_or_whirl_turn      0x7E001Fu  /* u16: the scaler: blocks in a row, first word of a copied request; the whirl: a turning number of its map */
#define world_mosaic                     0x7E001Fu  /* u8: copy of the register for the blocks of the mosaic */
#define added_effect_kept                0x7E0020u  /* u16: kind of the added effect while another number is in its place */
#define corner_scratch_clear             0x7E0020u  /* u16: cleared when corners are laid ready; its second byte is the size of a triangle being worked out */
#define world_object_y_speed             0x7E0020u  /* u16: slot +32: the object's speed down, in pixels a frame; also where layer 1 is scrolled to across, for the screen */
#define scaler_picture_waits             0x7E0021u  /* u16: set while a scaled picture waits to be sent; the whirl: the sine times the scale */
#define world_layer_1_x_high             0x7E0021u  /* u8: high byte of where layer 1 is scrolled to across */
#define attacker_to_answer               0x7E0022u  /* u8: the enemy an answer to an attack is aimed at */
#define menu_work_22                     0x7E0022u  /* u16[3]: for the moment: a row or member; hit points each of the three gets back; shifts and heights of a glide; hours and minutes shown */
#define world_object_tiles_above         0x7E0022u  /* u8[2]: slot +34: properties of the two tiles above the object's place, left and right; on its own: the copy of layer 2's scroll across; slot: an effect's first own bytes */
#define factor_or_from_point_x           0x7E0023u  /* u16: the byte to multiply, or the word to divide; or the point a direction starts from, across */
#define scaler_picture                   0x7E0023u  /* u16: the scaler: where the picture lies; the whirl: the sine with the other sign */
#define world_layer_2_x_high             0x7E0023u  /* u8: high byte of where layer 2 is scrolled to across */
#define from_point_y                     0x7E0024u  /* u8: the point a direction starts from: down */
#define glide_second_shift               0x7E0024u  /* u16: the second shift, or the second strip's height, while a window glides */
#define party_all_down                   0x7E0024u  /* u8: 1 when nobody of the party stands any more; also a scratch byte */
#define world_object_member_or_tiles     0x7E0024u  /* u8[2]: slot +36: which follower or which Dactyl the object is; for who looks tiles up, properties of the two tiles at its place; on its own: the copy of layer 3's scroll across; slot: an effect's own bytes */
#define draw_lowest                      0x7E0025u  /* u8: lowest number a random draw may give */
#define factor_or_to_point_x             0x7E0025u  /* u16: the word to multiply with, or to divide by; or the point a direction goes to, across */
#define scaler_lines                     0x7E0025u  /* u16: the scaler: lines still to be made; the whirl: the cosine times the scale */
#define world_layer_3_x_high             0x7E0025u  /* u8: high byte of where layer 3 is scrolled to across */
#define draw_place                       0x7E0026u  /* u8: place in the table of random numbers for the common draw */
#define menu_work_26                     0x7E0026u  /* u16: for the moment: the step of a glide, or where the line with a setting's name ended */
#define to_point_y                       0x7E0026u  /* u8: the point a direction goes to: down */
#define world_object_foot_or_limit       0x7E0026u  /* u8: slot +38: which foot a walker starts with; for the Epoch, frames that rising or sinking takes; also where layer 1 is scrolled to down, for the screen */
#define battle_frame_counter             0x7E0027u  /* u8: counts the frames of a battle; as a record's field the helmet */
#define result_or_point_distance_x       0x7E0027u  /* u16: low word of a product, or the quotient; or the distance across between two points, and its sign */
#define scaler_scale                     0x7E0027u  /* u16: the scaler: how small the picture becomes; the whirl: the point it turns about, across */
#define world_object_old_way             0x7E0027u  /* u8: slot +39: the way the object looked before; also the high byte of where layer 1 is scrolled to down */
#define battle_factor_or_dividend        0x7E0028u  /* u16: first number of the battle's product, or the number to be divided */
#define menu_work_28                     0x7E0028u  /* u16[3]: for the moment: magic points each of the three gets back, or tiles a setting's name took */
#define world_object_way                 0x7E0028u  /* u8: slot +40: the way the object looks: 0 up, 1 down, 2 left, 3 right, bit 7 walking; also where layer 2 is scrolled to down, for the screen */
#define record_weapon                    0x7E0029u  /* u8: offset in a fighter's record: weapon */
#define remainder_or_point_distance_y    0x7E0029u  /* u16: what is left of a division, or third byte of a product; or the distance down between two points, and its sign */
#define scaler_step                      0x7E0029u  /* u16: the scaler: step from dot to dot, twice the scale; the whirl: the point it turns about, down */
#define world_object_plan                0x7E0029u  /* u8: slot +41: what a follower means to do; also the high byte of where layer 2 is scrolled to down */
#define battle_factor_or_divisor         0x7E002Au  /* u16: second number of the battle's product, or the number to divide by */
#define record_accessory                 0x7E002Au  /* u8: in a character's record: the accessory worn */
#define world_object_target_x            0x7E002Au  /* u16: slot +42: x the object goes to; also where layer 3 is scrolled to down, for the screen */
#define record_experience_wanted         0x7E002Bu  /* u16: offset in a record: experience still wanted for the next level */
#define scaler_size                      0x7E002Bu  /* u16: the scaler: bytes to be sent; the whirl: scroll across */
#define world_layer_3_y_high             0x7E002Bu  /* u8: high byte of where layer 3 is scrolled to down */
#define battle_product_or_quotient       0x7E002Cu  /* u16: lower half of the battle's product, or the quotient */
#define world_object_target_y            0x7E002Cu  /* u16: slot +44: y the object goes to; also the first number of the turning matrix, for the screen */
#define scaler_target                    0x7E002Du  /* u16: the scaler: where the picture goes; the whirl: scroll down */
#define scaler_target_or_whirl_scroll    0x7E002Du  /* u16: the scaler: where the picture goes; the whirl: scroll down */
#define world_matrix_a_high              0x7E002Du  /* u8: high byte of the copy of the mode 7 matrix number A */
#define battle_product_high              0x7E002Eu  /* u16: upper half of the battle's product; a division counts it to the dividend */
#define world_object_x_distance_or_tiles 0x7E002Eu  /* u16: slot +46: a follower's way left across; for a craft, properties of the two tiles below its place; also the second number of the turning matrix, for the screen */
#define record_gains                     0x7E002Fu  /* u8: in a character's record: how often the abilities were raised by items */
#define saved_first_strength             0x7E002Fu  /* u8: offset in a saved record: strength at level 1 */
#define scaler_next_or_whirl_row_y       0x7E002Fu  /* u16: the scaler: where the next tile goes; the whirl: where the map's row begins, down */
#define scaler_target_next               0x7E002Fu  /* u16: the scaler: where the next tile goes; the whirl: where the map's row begins, down */
#define world_matrix_b_high              0x7E002Fu  /* u8: high byte of the turning matrix, second number */
#define battle_kept_number               0x7E0030u  /* u16: a product or sum kept for the next step; what is carried over while a share of a number is worked out */
#define world_object_y_distance          0x7E0030u  /* u16: slot +48: a follower's way left down; also the third number of the turning matrix, for the screen */
#define scaler_line_drawn                0x7E0031u  /* u16: the scaler: the picture's line that was drawn last */
#define tile_rows_left_or_whirl_row_x    0x7E0031u  /* u16: rows still to be sent of a tile of 256 colours; the whirl: where the map's row begins, across */
#define world_matrix_c_high              0x7E0031u  /* u8: high byte of the turning matrix, third number */
#define battle_division_rest             0x7E0032u  /* u16: rest of the battle's last division; also keeps a fighter's number */
#define world_matrix_d_or_command_state  0x7E0032u  /* u16: copy of the mode 7 matrix number D; slot +50: what the script command that runs keeps, 0 when it starts */
#define saved_first_evasion              0x7E0033u  /* u8: offset in a saved record: evasion at level 1 */
#define scaler_line_sum                  0x7E0033u  /* u16: the scaler: how far down the picture it is, with 7 bits of fraction */
#define whirl_tiles_left                 0x7E0033u  /* u16: tiles still to be found in this row */
#define world_matrix_d_high              0x7E0033u  /* u8: high byte of the turning matrix, fourth number; also slot +51 */
#define saved_first_magic                0x7E0034u  /* u8: offset in a saved record: magic at level 1 */
#define world_middle_x_or_object_goal    0x7E0034u  /* u16: copy of the mode 7 middle point's column; slot +52: the x or y a script command moves to, or the frames for each step of a colour fade */
#define saved_first_magic_defence        0x7E0035u  /* u8: offset in a saved record: magic defence at level 1 */
#define scaler_blocks_left               0x7E0035u  /* u16: the scaler: pairs of blocks still to be drawn in this line */
#define whirl_rows_left                  0x7E0035u  /* u16: rows still to be found */
#define world_object_new_colours         0x7E0035u  /* u16: slot +53: address of the colours to fade to, while the fade is being started; also the high byte of the middle of turning across */
#define record_strength                  0x7E0036u  /* u8: offset in a fighter's record: strength now, first of the figures the battle uses */
#define shop_quotient                    0x7E0036u  /* u8[4]: the shop's division: the amount going out, the quotient coming in */
#define world_middle_y                   0x7E0036u  /* u16: copy of the mode 7 middle point's row */
#define record_stamina                   0x7E0037u  /* u8: offset in a fighter's record: stamina now */
#define scaler_end_before                0x7E0037u  /* u16: the scaler: where the picture drawn before this one ended */
#define scaler_end_or_whirl_x            0x7E0037u  /* u16: the scaler: where the picture drawn before this one ended; the whirl: the place in the pattern, across */
#define world_object_new_colours_bank    0x7E0037u  /* u8: slot +55: bank of the colours to fade to; also the high byte of the middle of turning down */
#define record_speed                     0x7E0038u  /* u8: offset in a fighter's record: speed now */
#define world_window_layers_1_2          0x7E0038u  /* u8: copy of the register that says how layers 1 and 2 take the windows */
#define picture_waits_or_whirl_y         0x7E0039u  /* u16: set while a scaled picture waits to be sent; the whirl: the place in the pattern, down */
#define record_magic                     0x7E0039u  /* u8: offset in a fighter's record: magic now */
#define world_window_layers_3_4          0x7E0039u  /* u8: copy of the register that says how layers 3 and 4 take the windows */
#define shop_division_rest               0x7E003Au  /* u8[4]: the shop's division: what is left */
#define target_spread_or_accuracy        0x7E003Au  /* u8: how far a member's action spreads; as an offset in a fighter's record, accuracy now */
#define world_window_sprites_colour      0x7E003Au  /* u8: copy of the register that says how sprites and the colour maths take the windows */
#define area_entry_or_evasion            0x7E003Bu  /* u16: which entry of an action's list of areas is worked on; as an offset in a fighter's record, evasion now; also a character's first technique */
#define scaler_points                    0x7E003Bu  /* u8[9]: the scaler: eight points that are being taken apart into planes */
#define scene_work_3b                    0x7E003Bu  /* u8[8]: the bit planes of a tile's row while it is taken apart; the warp: map to be sent and two scrolls; the whirl: set when a turned map waits to be sent */
#define world_window_1_left              0x7E003Bu  /* u8: left edge of the first window */
#define record_magic_defence             0x7E003Cu  /* u8: offset in a fighter's record: magic defence now */
#define world_window_1_right             0x7E003Cu  /* u8: right edge of the first window */
#define area_shape_or_attack             0x7E003Du  /* u8: the shape of the area worked on, or a byte of partners being taken apart; as an offset in a fighter's record, strength of a blow */
#define whirl_window_1_shown             0x7E003Du  /* u16: the size the first round window was last made for */
#define world_window_2_left              0x7E003Du  /* u8: left edge of the second window */
#define record_defence                   0x7E003Eu  /* u8: offset in a fighter's record: defence */
#define shop_product                     0x7E003Eu  /* u8[4]: the shop's multiplication: the result */
#define world_window_2_right             0x7E003Eu  /* u8: right edge of the second window */
#define member_gear_bonus                0x7E003Fu  /* u8[4]: field of a member's record: four figures the bonus of equipment goes to */
#define record_most_hit_points           0x7E003Fu  /* u16: in a character's record: the most hit points with what is worn; also the row below in a tile map */
#define whirl_window_2_shown             0x7E003Fu  /* u16: the size the second round window was last made for */
#define world_window_logic_layers        0x7E003Fu  /* u8: how the two windows are joined for the layers */
#define row_below_or_product_middle      0x7E0040u  /* u16: in a tile map the first tile of the row below; in the shop the middle of the product */
#define screen_script_pointer            0x7E0040u  /* u24: the operands of the screen script opcode being done */
#define state_taken_mark                 0x7E0040u  /* u8: set when a state has been given */
#define world_window_logic_sprites       0x7E0040u  /* u8: how the two windows are joined for the sprites and the colour maths */
#define figure_upload_place              0x7E0041u  /* u16: where in video memory a figure's new picture goes */
#define world_main_screen                0x7E0041u  /* u8: which layers the main screen shows */
#define tile_row_below_second            0x7E0042u  /* u16: in a tile map: the second tile of the row below */
#define world_sub_screen                 0x7E0042u  /* u8: which layers the second screen shows */
#define screen_script_record             0x7E0043u  /* u16: which of the two screen scripts runs: offset of its record, 0 or 16 */
#define warp_column_heights              0x7E0043u  /* u16[32]: how far each column of the warp's ground is moved */
#define world_window_main                0x7E0043u  /* u8: copy of the register that says which layers windows cut on the main screen */
#define scene_work_44                    0x7E0044u  /* u16: the race: set for its other form; the stars: how far away the one being drawn is; the craft: odd and even frames */
#define world_window_sub                 0x7E0044u  /* u8: copy of the register that says which layers windows cut on the sub screen */
#define screen_scratch                   0x7E0045u  /* u16[8]: scratch words of the screen's routines: sums, sizes, results of a multiplication */
#define world_colour_maths_where         0x7E0045u  /* u8: copy of the register that says where on the screen and with what colours are added */
#define double_tech_entry                0x7E0046u  /* u8[7]: the first double tech's entry in a member's list: 7 bytes */
#define scene_work_46                    0x7E0046u  /* u16: the race: the player's bike across the screen; the craft: the line it flies at; the staff roll: how far it has moved up */
#define world_colour_maths_layers        0x7E0046u  /* u8: copy of the register that says which layers take part in the colour maths, and how */
#define world_fixed_blue                 0x7E0047u  /* u8: blue of the fixed colour; red and green follow */
#define player_screen_y_or_roll_line     0x7E0048u  /* u16: the race: the player's bike down the screen; the staff roll: where in video memory its next line goes */
#define record_armour_defence            0x7E0048u  /* u8: offset in a fighter's record: defence of the armour */
#define world_fixed_red                  0x7E0048u  /* u8: red of the colour that is added everywhere */
#define mosaic_step_frames               0x7E0049u  /* u8: frames for a step of the growing blocks */
#define world_fixed_green                0x7E0049u  /* u8: green of the colour that is added everywhere */
#define scene_work_4a                    0x7E004Au  /* u16: the race: the player's speed; the whirl: frames until the blocks' next step; the craft: which bits of the shaking are used; the staff roll: its next line in the text */
#define world_line_channels              0x7E004Au  /* u8: the channels that write to the picture line by line, a bit each */
#define whirl_scripts_allowed            0x7E004Bu  /* u8: not 0: the pattern's scripts may be changed */
#define world_frame_count                0x7E004Bu  /* u8: goes up at every vertical blank */
#define record_accessory_switches        0x7E004Cu  /* u8: offset in a fighter's record: what the accessory does */
#define scene_work_4c                    0x7E004Cu  /* u16: the race: added to the player's speed in the next frame; the whirl: size of the blocks; the craft: frames left of a picture; the flyer: its width */
#define world_picture_flags              0x7E004Cu  /* u8: what the next vertical blank is to do; bit 0: a picture is ready, bit 1: the colours changed */
#define record_accessory_effect          0x7E004Du  /* u8: offset in a fighter's record: the accessory's raise of figures */
#define world_sprites_used               0x7E004Du  /* u16: how many of the 128 hardware sprites this frame has used */
#define scene_work_4e                    0x7E004Eu  /* u24: the race: the player's place across the road, 0 to 7000 hex; the craft: place in the list of its parts' pictures; the flyer: where its picture lies */
#define world_current_object             0x7E004Eu  /* u16: slot of the object that is running */
#define whirl_wave_angle                 0x7E004Fu  /* u16: the angle of the wave that runs up the picture */
#define world_object_routine             0x7E0050u  /* u16: address of the routine of the object that is running */
#define menu_zero                        0x7E0051u  /* u16: always 0 in the menus: clears an index in one instruction */
#define player_place_or_figure_pose      0x7E0051u  /* u16[2]: the race: the player's place along the course, 32 bits; a figure's record: the pose it should have */
#define figure_character                 0x7E0052u  /* u16: a figure's record: which character it is */
#define world_picture_step               0x7E0052u  /* u24: where the picture script of the running object is read */
#define shake_setting                    0x7E0053u  /* u8[16]: setting of the screen's shaking as the script gives it: its length comes first */
#define figure_x                         0x7E0054u  /* u8: a figure's record: its column */
#define menu_cursor                      0x7E0054u  /* u8[2]: the cursor's place among those of the screen */
#define player_limit_ahead_or_figure_y   0x7E0055u  /* u16: the race: the player's top speed while he leads; a figure's record: its line */
#define screen_scratch_offset            0x7E0055u  /* u16: an offset for the moment, or the bank of the pointer before it */
#define world_picture                    0x7E0055u  /* u24: address of the picture to show or to lay out: how many sprites, then four bytes for each */
#define cursor_mirrored                  0x7E0056u  /* u8: not 0: the hand is drawn the other way round */
#define figure_tiles_at_or_flyer_scale   0x7E0056u  /* u16: a figure's record: where its picture lies in video memory; the flyer: the scale its picture was made with */
#define list_can_scroll                  0x7E0057u  /* u8: highest first row of the list the cursor is in, 0 if it fits its window */
#define player_limit                     0x7E0057u  /* u16: the player's top speed in this frame */
#define tile_unpack_pointer              0x7E0057u  /* u24: where the tile map being unpacked goes; while tiles are built also the offset of the set, or the third plane of a row */
#define cursor_tile                      0x7E0058u  /* u16: tile and attributes of the hand */
#define figure_tile_or_drift_x_frames    0x7E0058u  /* u16: a figure's record: its first tile; the stars: frames until their speed across changes */
#define world_script                     0x7E0058u  /* u24: where the script of the running object is read */
#define player_limit_behind              0x7E0059u  /* u16: the player's top speed while he is behind */
#define tile_unpack_pointer_bank         0x7E0059u  /* u8: bank that goes with the word before it */
#define figure_shown_or_drift_y_frames   0x7E005Au  /* u16: a figure's record: the pose whose picture is in video memory; the stars: frames until their speed down changes */
#define pressed_directions               0x7E005Au  /* u8: the directions newly pressed or repeating */
#define player_width_or_figure_angle     0x7E005Bu  /* u16: the race: how wide the player's bike is on the screen; a figure's record: its angle on the circle */
#define tiles_built                      0x7E005Bu  /* u16: how many tiles of a sprite tile set are done */
#define window_command                   0x7E005Bu  /* u8[6]: the numbers of the window command being done */
#define world_script_routine             0x7E005Bu  /* u24: address of the routine a script asks for; its bank counts only for one in another bank */
#define drift_depth_frames               0x7E005Cu  /* u16: frames until the stars' speed in depth changes */
#define player_height_or_figure_distance 0x7E005Du  /* u16: the race: how high the player's bike is on the screen; a figure's record: its distance from the middle */
#define tile_plane_fields                0x7E005Du  /* u8: which bit planes the tiles of this group take, two bits for each */
#define figure_motion                    0x7E005Eu  /* u8: a figure's record: the motion it should have */
#define world_transfers_being_listed     0x7E005Eu  /* u8: not 0 while the list of transfers to video memory is written */
#define mask_bits_left_or_plane_mask     0x7E005Fu  /* u16: bits left of the byte that says which tiles are not empty; or the bits of the two planes a tile keeps */
#define player_right_or_figure_motion    0x7E005Fu  /* u16: the race: the right edge of the player's bike on the screen; a figure's record: the motion whose lists are used */
#define world_transfers_end              0x7E005Fu  /* u8: where the next entry of the list of transfers goes */
#define figure_pose_list                 0x7E0060u  /* u16: a figure's record: the place in its list of poses */
#define world_transfers                  0x7E0060u  /* u8[128]: list of transfers to video memory, 8 bytes each: source with bank, target, length, step */
#define mask_byte_or_mirror_groups       0x7E0061u  /* u16: which of those bytes is next; or the groups of four bytes still to be mirrored */
#define player_foot                      0x7E0061u  /* u16: the line the player's bike stands on */
#define tile_map_place                   0x7E0061u  /* u16: the place in the tile map that is worked on */
#define figure_frames_left               0x7E0062u  /* u8: a figure's record: frames left of this pose */
#define block_place                      0x7E0063u  /* u16: where a block of tiles or a window begins */
#define mask_bits                        0x7E0063u  /* u8: that byte, shifted a bit for each tile */
#define player_hidden_or_figure_times    0x7E0063u  /* u16: the race: set while the player's bike is not drawn; a figure's record: the place in its list of times */
#define names_column                     0x7E0064u  /* u8: the column the next names begin at */
#define map_column_or_list_entry         0x7E0065u  /* u16: column of the tile being unpacked; or the entry of the tile list being built: tile and flip bits */
#define scene_work_65                    0x7E0065u  /* u16: the race: the player's push to the right; a figure's record: the way it should look; the names: the line the next ones begin at */
#define second_block_place               0x7E0065u  /* u16: where the other block of tiles is, or the row being drawn */
#define figure_looks_shown               0x7E0066u  /* u8: a figure's record: the way its lists are for */
#define map_row                          0x7E0066u  /* u8: row of the tile being unpacked */
#define menu_screen                      0x7E0067u  /* u8: number of the screen that is on */
#define packed_tile_or_tiles_left        0x7E0067u  /* u16: the packed byte of the tile; or tiles of the set still to be built */
#define player_push_left                 0x7E0067u  /* u16: the player's push to the left */
#define menu_step                        0x7E0068u  /* u8: the screen's step that is done each frame */
#define map_column_offset_or_tile_row    0x7E0069u  /* u16: offset of the column in a row of the tile map; or a row of a tile while two rows change places */
#define race_points                      0x7E0069u  /* u16: the points of the race, twice what is shown */
#define roll_over                        0x7E006Au  /* u8[2]: counted up when the staff roll's text is at its end */
#define rival_screen_x_or_sway_strength  0x7E006Bu  /* u16: the race: the rival's bike across the screen; the flyer: how far it sways */
#define tile_number_low                  0x7E006Bu  /* u8: low part of the tile's number */
#define map_rows_left                    0x7E006Du  /* u8: rows left of the tile map */
#define rival_screen_y_or_sway_x         0x7E006Du  /* u16: the race: the rival's bike down the screen; the flyer: its sway across */
#define task_running                     0x7E006Eu  /* u8: slot of the task that is running */
#define map_column_shift                 0x7E006Fu  /* u8: added to the column: which way the columns run */
#define member_record_place              0x7E006Fu  /* u16: where the record of the character worked on is */
#define rival_speed_or_sway_y            0x7E006Fu  /* u16: the race: how fast the rival's bike goes; the flyer: its sway up and down */
#define map_turning                      0x7E0070u  /* u8: turning bits that all tiles of the map get besides their own */
#define record_helmet_defence            0x7E0070u  /* u8: offset in a fighter's record: defence of the helmet */
#define map_tile_marks                   0x7E0071u  /* u8: priority and palette bits of the map's tiles */
#define member_row                       0x7E0071u  /* u16: row of the character worked on */
#define rival_gain_or_light_point_x      0x7E0071u  /* u16: the race: added to the rival's speed in the next frame; the light: column of its point, 0 when it has got through */
#define first_tile_set                   0x7E0073u  /* u16: the effect's first tile set; also a mask for the points of a dissolving picture */
#define party_count                      0x7E0073u  /* u8: characters in the active party */
#define rival_side_or_light_height       0x7E0073u  /* u24: the race: the rival's place across the road, 0 to 7000 hex; the light: height of its first corner, in quarters of a line */
#define light_corner_4_height            0x7E0075u  /* u16: the light: height of its fourth corner, in quarters of a line */
#define members_count                    0x7E0075u  /* u8: characters with the party, active and waiting */
#define tile_palette_bit                 0x7E0075u  /* u16: the palette bit of the tile; also a row's offset in a dissolving picture */
#define rival_place                      0x7E0076u  /* u16[2]: the rival's place along the course, 32 bits */
#define equipment_place                  0x7E0077u  /* u8: place on the equipment screen: weapon, armour, helmet, accessory */
#define irq_kept_factor_a                0x7E0077u  /* u8: first factor of the main program's multiplication, begun again after an interrupt */
#define light_corner_3_height            0x7E0077u  /* u16: the light: height of its third corner, in quarters of a line */
#define irq_kept_factor_b                0x7E0078u  /* u8: second factor of a multiplication under way */
#define member_is_waiting                0x7E0078u  /* u8: bit 7: the character worked on is not in the active party */
#define irq_kept_dividend                0x7E0079u  /* u16: number the main program divides, begun again after an interrupt */
#define light_corner_2_height            0x7E0079u  /* u16: the light: height of its second corner, in quarters of a line */
#define save_slot                        0x7E0079u  /* u8: the save slot worked with, 0 to 2 */
#define rival_limit_ahead                0x7E007Au  /* u16: the rival's top speed while he leads */
#define flyer_is_large                   0x7E007Bu  /* u8[2]: not 0: the large flyer, and the picture turns as a whole */
#define irq_kept_divisor                 0x7E007Bu  /* u8: what it is divided by */
#define save_slot_address                0x7E007Bu  /* u16: where that slot begins in the cartridge's memory */
#define battle_frame_count               0x7E007Cu  /* u16: counts the frames of the battle */
#define rival_limit                      0x7E007Cu  /* u16: the rival's top speed in this frame */
#define names_pause                      0x7E007Du  /* u16: frames between two names */
#define text_tile                        0x7E007Du  /* u8: low byte of the tile a stretch is filled with */
#define battle_frame_kind                0x7E007Eu  /* u8: what the frame routine does: 0 the first set-up, 1 the whole work */
#define letter_attributes                0x7E007Eu  /* u8: palette, priority and mirroring of the letters being written */
#define rival_limit_behind               0x7E007Eu  /* u16: the rival's top speed while he is behind */
#define triple_tech_entry                0x7E007Eu  /* u8[7]: the triple tech's entry in a member's list: 7 bytes */
#define battle_interrupt_busy            0x7E007Fu  /* u8: an interrupt of the battle is still at work */
#define list_scroll_first                0x7E007Fu  /* u8: a list's scroll on the first screen, cleared with each choice */
#define names_time                       0x7E007Fu  /* u16: frames a name is shown */
#define gfx_work_1                       0x7E0080u  /* u16: scratch word: a place in a list or a tile map, a fighter, a script's first operand, a first sum */
#define order_list_scroll                0x7E0080u  /* u8: how far the characters who wait are scrolled */
#define rival_width_or_number_port       0x7E0080u  /* u16: the race: how wide the rival's bike is on the screen; also where an unused routine writes its row of numbers */
#define cursor_before                    0x7E0081u  /* u8: the cursor's place in the last frame */
#define names_frames_left                0x7E0081u  /* u16: frames left of a name or of the pause */
#define gfx_work_2                       0x7E0082u  /* u16: scratch word of the battle display: where a line of cells goes, the second of two places */
#define rival_height                     0x7E0082u  /* u16: how high the rival's bike is on the screen */
#define member_before                    0x7E0083u  /* u8: the character's row in the last frame */
#define names_phase                      0x7E0083u  /* u16: odd: names are shown; even: a pause */
#define gfx_work_3                       0x7E0084u  /* u16: scratch word of the battle display: a line's place, the fighter being measured */
#define place_and_member_before          0x7E0084u  /* u8: what the list drawn last was made for */
#define rival_right_edge                 0x7E0084u  /* u16: the right edge of the rival's bike on the screen */
#define members_shown_count              0x7E0085u  /* u16: characters the screens show; only the active party while the story wants it */
#define names_to_come                    0x7E0085u  /* u16: how many names are still to be shown */
#define gfx_work_4                       0x7E0086u  /* u16: scratch word of the battle display: a line of a list, the best distance so far */
#define rival_foot                       0x7E0086u  /* u16: the line the rival's bike stands on */
#define tech_member_shown                0x7E0086u  /* u8: the one it shows, by his place in the list */
#define companion_frames_left            0x7E0087u  /* u16: a companion of the flyer: frames left of this picture */
#define text_length_left                 0x7E0087u  /* u8: letters that may still be written before the text is cut off */
#define gfx_work_5                       0x7E0088u  /* u16: scratch word of the battle display: a record's place, the fighter an area is measured from */
#define rival_hidden                     0x7E0088u  /* u16: set while the rival's bike is not drawn */
#define text_mode                        0x7E0088u  /* u8: bit 7: letters without the row above them */
#define block_width                      0x7E008Au  /* u16: width of the block of tiles or window; in the text codes the routine to jump to */
#define gfx_work_6                       0x7E008Au  /* u16: scratch word of the battle display: the fighter's own place kept while steps are tried */
#define rival_push_right                 0x7E008Au  /* u16: the rival's push to the right */
#define block_height                     0x7E008Cu  /* u16: rows of it that are left */
#define gfx_work_10                      0x7E008Cu  /* u16: scratch word: a tile of a list, two flags for angles past the full turn; not 0 when a way is longer down than across */
#define rival_push_left                  0x7E008Cu  /* u16: the rival's push to the left */
#define gfx_work_11                      0x7E008Eu  /* u16: scratch word: the fighter a search is at, a count for loops, bytes to move a script on by, a distance */
#define number_length                    0x7E008Eu  /* u8: bytes of the number to be written; then its present byte as the bits go out */
#define player_lead                      0x7E008Eu  /* u16: how far the player is ahead of the rival, over 32 */
#define companion_motion_place           0x7E008Fu  /* u16: a companion of the flyer: the place in its motion's list */
#define number_format                    0x7E008Fu  /* u8: how a number is written: zeros in front or blanks, how many digits */
#define script_command_mode              0x7E008Fu  /* u8: what the shared part of a command is to do: arc up or down, motion kind, after-image mark */
#define gfx_work_7                       0x7E0090u  /* u16: scratch word: a leap's height; a place in a list; the square a path has reached */
#define heading_sine                     0x7E0090u  /* u16: the sine of the way the race's camera faces */
#define number_place                     0x7E0090u  /* u16: where in the tile map the number goes */
#define gfx_work_8                       0x7E0092u  /* u16: scratch word of the battle display: a fighter left out of a search, the place in the order */
#define heading_cosine                   0x7E0092u  /* u16: the cosine of the way the race's camera faces */
#define number_count                     0x7E0092u  /* u16: bits of the number that are left to turn into decimals */
#define gfx_work_9                       0x7E0094u  /* u16: scratch word of the battle display: the fighter whose pose is worked on, a colour of letters */
#define heading_sine_negative            0x7E0094u  /* u16: the same sine with the other sign */
#define heading_cosine_negative          0x7E0096u  /* u16: the same cosine with the other sign */
#define members_magic_points             0x7E0096u  /* u16[3]: magic points of the three members while the techs are looked through */
#define companion_x                      0x7E0097u  /* u8: a companion of the flyer: its column */
#define rival_orders_or_companion_y      0x7E0098u  /* u16: the race: whether the rival drives, and which way he steers; a companion of the flyer: its line */
#define boosts_left                      0x7E009Au  /* u16: how many boosts the player has left */
#define bikes_middle                     0x7E009Cu  /* u16[2]: the middle of the two bikes' places along the course, 32 bits */
#define wandering_enemy                  0x7E009Cu  /* u16: the enemy whose animation or way of moving is worked on */
#define battle_frame_awaited             0x7E009Eu  /* u8: set to wait for a frame; the frame's work clears it */
#define frame_row_below                  0x7E009Eu  /* u8[4]: in a row of the tile map: the two tiles of the row below, with their attributes */
#define battle_frame_awaited_2           0x7E009Fu  /* u8: second byte of the mark of waiting for a frame */
#define companions_leave                 0x7E009Fu  /* u16: set by the script: the companions' motion is to end */
#define boost_button_down                0x7E00A0u  /* u16: set until the boost button is let go */
#define window_map_waits                 0x7E00A0u  /* u8: a window tile map is to be sent in the next vertical blank */
#define menu_member                      0x7E00A1u  /* u8: the member whose command menu or gauge a display service is about */
#define menu_member_or_priority          0x7E00A1u  /* u8: the member whose command menu is worked on; while sprites are listed their priority bits, and the member is put back after it */
#define battle_record_offset             0x7E00A2u  /* u16: where the battle record of the fighter worked with lies */
#define strip_changed                    0x7E00A2u  /* u16: whether the strip across the road is the blank one */
#define flyer_ready_picture              0x7E00A3u  /* u8: which of the flyer's ready pictures is asked for */
#define bikes_apart                      0x7E00A4u  /* u16: which bike is ahead and on which side, 0 when they touch */
#define figure_tile_turn                 0x7E00A4u  /* u8: which of the four sets of figure tiles goes out next */
#define flyer_ready_picture_shown        0x7E00A5u  /* u8: which of the flyer's ready pictures was asked for last */
#define product_factor_byte              0x7E00A5u  /* u8: byte factor of a byte by word multiplication */
#define bikes_apart_sideways             0x7E00A6u  /* u16: which side the player is on, 0 when the bikes are level */
#define flyer_part_step                  0x7E00A7u  /* u8: which picture the flyer's moving part has */
#define product_factor_word              0x7E00A7u  /* u16: word factor of a byte by word multiplication */
#define bikes_apart_before               0x7E00A8u  /* u16: the last bikes_apart before they touched */
#define figures_turned_or_flyer_frames   0x7E00A9u  /* u16: the whirl: the angle of the figures' circle; the flyer: frames since its moving part has changed */
#define word_product                     0x7E00A9u  /* u24: 24-bit result of a byte by word multiplication */
#define player_picture_ready             0x7E00AAu  /* u16: set when the player's scaled picture can be sent */
#define figures_left_or_flyer_width      0x7E00ABu  /* u16: the whirl: figures still to be looked at for a new pose; the flyer: the width of its ready picture */
#define rival_ready_or_flyer_height      0x7E00ACu  /* u16: the race: set when the rival's scaled picture can be sent; the flyer: the height of its ready picture */
#define byte_factor_1                    0x7E00ADu  /* u8: first factor of a byte multiplication */
#define figure_turn_or_roll_fast         0x7E00ADu  /* u16: the whirl: the figure whose pose is looked at first; the staff roll: not 0 when it runs eight dots a frame */
#define byte_factor_2                    0x7E00AEu  /* u8: second factor of a byte multiplication, and the radius for a sine */
#define player_steers                    0x7E00AEu  /* u16: which way the player steers: 0, 1 or 2 */
#define byte_product                     0x7E00AFu  /* u16: result of a byte multiplication */
#define order_shown                      0x7E00AFu  /* u8: cleared when a panel is left */
#define menu_tasks                       0x7E00B0u  /* u8[64]: the menu's eight tasks: state, frames to wait, stack and more, eight bytes each */
#define race_step                        0x7E00B0u  /* u16: 0 while the race runs, 1 and 2 after the player's win */
#define dividend                         0x7E00B1u  /* u16: number to be divided */
#define kept_lead                        0x7E00B2u  /* u16: the lead kept when the race was won */
#define division_divisor                 0x7E00B3u  /* u16: number to divide by */
#define line_searched_last               0x7E00B4u  /* u16: the road line the last search ended with */
#define division_quotient                0x7E00B5u  /* u16: result of a division */
#define steer_left_mask                  0x7E00B6u  /* u16: the button that steers left, by the way the camera faces */
#define division_rest                    0x7E00B7u  /* u16: what is left over from a division */
#define steer_right_mask                 0x7E00B8u  /* u16: the button that steers right, by the way the camera faces */
#define battle_wanted_brightness         0x7E00B9u  /* u8: brightness the battle's picture opens to */
#define boost_wait                       0x7E00BAu  /* u16: frames until the boost gauge is full */
#define picture_list_pointer             0x7E00BAu  /* u24: where the tiles of a fighter's picture are listed */
#define race_frames                      0x7E00BCu  /* u16: counts the frames of the race */
#define picture_tiles_address            0x7E00BDu  /* u16: where the tiles of that picture begin */
#define race_leaving                     0x7E00BEu  /* u16: set once the end's fade has begun */
#define enemy_frames_pointer             0x7E00C0u  /* u24: where the frames of an enemy's animation are listed */
#define enemy_times_pointer              0x7E00C3u  /* u24: where the times of an enemy's animation are listed */
#define warp_mosaic_frames               0x7E00C3u  /* u8: frames until the warp's coarse dots become finer */
#define warp_mosaic_size                 0x7E00C4u  /* u8: how coarse the warp's dots are */
#define mover_now                        0x7E00C6u  /* u16: the figure or effect sprite being moved */
#define mover_word_offset                0x7E00C8u  /* u16: twice that number, or a count */
#define mover_long_offset                0x7E00CAu  /* u16: four times that number, or a place across */
#define mover_place                      0x7E00CCu  /* u8[2]: where the mover is, across and down, or a count */
#define mover_goal                       0x7E00CEu  /* u8[2]: where it is to go, across and down */
#define mover_near_goal                  0x7E00D0u  /* u8: 1 when the mover is near its goal */
#define mover_near_limit                 0x7E00D1u  /* u8: how near counts as near */
#define way_start_x                      0x7E00D3u  /* u8: start of a way, across */
#define way_start_y                      0x7E00D4u  /* u8: start of a way, down */
#define way_end_x                        0x7E00D5u  /* u8: end of a way, across */
#define way_end_y                        0x7E00D6u  /* u8: end of a way, down */
#define way_difference_x                 0x7E00D7u  /* u16: a way from left to right with its sign */
#define way_difference_y                 0x7E00D9u  /* u16: a way from top to bottom with its sign */
#define old_shade_work                   0x7E00DBu  /* u8[8]: the older shade routines' working bytes: end of a run, size of a run, lines left over, shade */
#define way_angle                        0x7E00DBu  /* u8: direction of a way, 256 to a full turn */
#define way_angle_work                   0x7E00DCu  /* u16: scratch word while a way's direction is looked up */
#define way_length_x                     0x7E00DEu  /* u16: length of a way across */
#define way_length_y                     0x7E00E0u  /* u16: length of a way down */
#define world_strip_pointer              0x7E00E0u  /* u24: where the next strip of the map is built before it is sent */
#define way_angle_work_2                 0x7E00E2u  /* u16: second scratch word while a way's direction is looked up */
#define world_strip_pointer_bank         0x7E00E2u  /* u8: bank of the same */
#define world_layer_columns              0x7E00E3u  /* u16[2]: the small tile column at the picture's left edge, for layers 1 and 2 */
#define battle_records_prepared          0x7E00E4u  /* u8: set to $40 when the battle's records are prepared */
#define figure_tiles_allowed             0x7E00E5u  /* u8: the main program allows the figures' tiles to be sent */
#define world_layer2_column              0x7E00E5u  /* u16: tile column of layer 2 at the screen's left edge */
#define anim_script_pointer              0x7E00E6u  /* u24: where the animation script being run is */
#define world_layer_rows                 0x7E00E7u  /* u16[2]: the small tile row at the picture's top edge, for layers 1 and 2 */
#define world_layer2_row                 0x7E00E9u  /* u16: tile row of layer 2 at the screen's top */
#define world_region                     0x7E00EBu  /* u8: the region of the world the party is in, for the music; 255 none yet */
#define window_layout_wanted             0x7E00ECu  /* u8: which of the two places of the battle windows the menu is laid out for */
#define world_record                     0x7E00EDu  /* u24: address of the record that says what the world is made of */
#define battle_presses                   0x7E00EEu  /* u16: button presses the battle menu has not dealt with yet */
#define pad_pressed                      0x7E00F0u  /* u8[2]: buttons newly pressed, as the pad has them, and directions */
#define scene_scratch                    0x7E00F0u  /* u8[16]: scratch words of the scene program: factors, quotients, products */
#define system_scene_scratch             0x7E00F0u  /* u8[16]: scratch words of the scene program: factors, quotients, products */
#define pad_held                         0x7E00F2u  /* u8[2]: buttons held, as the pad has them, and directions */
#define pad_repeating                    0x7E00F4u  /* u8[2]: buttons newly pressed or repeating, and directions */
#define action_pressed                   0x7E00F6u  /* u8[6]: the same three by what the buttons are set to do */
#define world_pad_new                    0x7E00F6u  /* u16: buttons pressed since the frame before */
#define direction_pressed                0x7E00F7u  /* u8: directions newly pressed */
#define action_held                      0x7E00F8u  /* u8: buttons held down with the player's own settings worked in: bit 7 confirm, bit 1 dash */
#define battle_buttons                   0x7E00F8u  /* u16: the buttons held in battle */
#define world_pad                        0x7E00F8u  /* u16: buttons held, as the world map reads them */
#define action_held_low                  0x7E00F9u  /* u8: the other byte of the same; its low four bits are the directions */
#define drawn_side_first                 0x7E00FAu  /* u8: where the choice of targets by chance starts for the one side; never set by the battle's rules */
#define drawn_side_second                0x7E00FBu  /* u8: the same for the other side */
#define button_repeat_next               0x7E00FCu  /* u8: frames the next wait for a held button takes */
#define button_repeat_wait               0x7E00FDu  /* u8: frames until a held button counts again */
#define pad_held_before                  0x7E00FEu  /* u16: what was held in the last frame */
#define place_number                     0x7E0100u  /* u16: the place or world the party is in */
#define arrival_column                   0x7E0102u  /* u16: tile column the player comes to in a place; read with the row as one word */
#define party_tile_x                     0x7E0102u  /* u8: tile column of the party, also where it will come out */
#define arrival_row                      0x7E0103u  /* u8: tile row the player comes to in a place */
#define party_tile_y                     0x7E0103u  /* u8: tile row of the party, also where it will come out */
#define entry_facing                     0x7E0104u  /* u8: the way the leader faces on coming in, in the low two bits; bits 2 and 3 set the depth of his sprites */
#define party_way                        0x7E0104u  /* u8: the way the party looks, in the low two bits */
#define left_place_number                0x7E0105u  /* u16: the place come from */
#define left_x                           0x7E0107u  /* u8: map tile column where that place was left */
#define left_y                           0x7E0108u  /* u8: map tile row where that place was left */
#define left_facing                      0x7E0109u  /* u8: the way to face on going back there */
#define last_entry_place                 0x7E010Au  /* u16: the place as it was entered the last time: its number */
#define last_entry_x                     0x7E010Cu  /* u8: the same: column */
#define last_entry_y                     0x7E010Du  /* u8: the same: row */
#define last_entry_facing                0x7E010Eu  /* u8: the same: facing */
#define line_interrupt_off               0x7E010Fu  /* u8: bit 7: the line interrupt does nothing */
#define menu_forbidden                   0x7E0110u  /* u8: not 0: the player cannot open the menu here */
#define pause_forbidden                  0x7E0111u  /* u8: not 0: the player cannot pause here */
#define exit_place_number                0x7E0112u  /* u16: where the exit taken leads: the place */
#define exit_position                    0x7E0114u  /* u8[2]: where the exit taken leads: column and row */
#define exit_facing                      0x7E0116u  /* u8: the way to face at the other side of the exit taken; bit 7 from its record */
#define field_requests                   0x7E0117u  /* u8: a bit for each thing scripts and player ask of the field between two frames */
#define field_requests_done              0x7E0118u  /* u8: bits for the script: which fades still run and what was asked for and is done */
#define field_brightness                 0x7E0119u  /* u8: brightness of the next picture; 0 turns the screen off */
#define brightness_kept                  0x7E011Au  /* u8: brightness before the pause */
#define brightness_target                0x7E011Bu  /* u8: brightness the slow change ends at */
#define brightness_step_frames           0x7E011Cu  /* u8: frames for each step of brightness */
#define brightness_step_left             0x7E011Du  /* u8: frames left until the next step of brightness */
#define no_fade_in                       0x7E011Eu  /* u8: not 0: the next picture comes without fading in */
#define player_control                   0x7E011Fu  /* u8: not 0: the player moves the leader */
#define map_scrolling_on                 0x7E0120u  /* u8: not 0: the layers follow the view */
#define field_fixed_colour               0x7E0121u  /* u8: the fixed colour the field mixes in, as the register takes it */
#define fixed_colour_target              0x7E0122u  /* u8: fixed colour the slow change ends at */
#define fixed_colour_step_frames         0x7E0123u  /* u8: frames for each step of the fixed colour */
#define fixed_colour_step_left           0x7E0124u  /* u8: frames left until the next step of the fixed colour */
#define script_menu_wanted               0x7E0125u  /* u8: the menu a script asks for; with bit 7 also what the menu is told */
#define dialogue_window_place            0x7E0126u  /* u8: 0 no window, 1 at the top, 2 at the bottom */
#define dialogue_window_open_lines       0x7E0127u  /* u8: half the lines of the dialogue window that are open now */
#define line_effect_channels             0x7E0128u  /* u8: channels that change registers from line to line in the next picture */
#define dialogue_step                    0x7E0129u  /* u8: what the dialogue window does next; 0 nothing */
#define dialogue_text_number             0x7E012Au  /* u8: the text to write, in the place's list */
#define dialogue_list                    0x7E012Bu  /* u16: the place's list of texts */
#define dialogue_list_bank               0x7E012Du  /* u8: the bank of that list */
#define speaker_object                   0x7E012Eu  /* u16: the object that speaks, its number times 2 */
#define speaker_object_high              0x7E012Fu  /* u8: the high byte of that number, always 0 */
#define dialogue_place_wanted            0x7E0130u  /* u8: the side the script wants the window at; 0 away from the speaker */
#define dialogue_line                    0x7E0131u  /* u8: line of the text window that is being written, 0 to 3 */
#define dialogue_text_mark               0x7E0132u  /* u8: cleared when a text is asked for; only the many writes of 0 are known */
#define dialogue_opening_mark            0x7E0133u  /* u8: cleared when a window opens; nothing known reads it */
#define dialogue_wait                    0x7E0134u  /* u16: frames the text still stands; all bits set: until a button */
#define letters_upload_wanted            0x7E0136u  /* u8: the text window's letters are to be sent; bit 7: once only */
#define view_align_step                  0x7E0138u  /* u8: not 0: the view is brought to a whole tile before the map is drawn anew */
#define screen_effect                    0x7E0139u  /* u8: number of the effect that cuts a shape out of the picture; 0 none */
#define effect_circle_x                  0x7E013Au  /* u8: the effect's circle: its middle across */
#define effect_circle_y                  0x7E013Bu  /* u8: the effect's circle: the line of its middle */
#define window_shape_step                0x7E013Cu  /* u8: counter of the scene change effects that draw a window's shape; bit 0: which edge of the second window is shown */
#define effect_circle_last_radius        0x7E013Du  /* u8: radius a growing circle ends at */
#define map_copy_first_column            0x7E013Eu  /* u16: the block of the map to copy: its first column; read with the first row as one word */
#define map_copy_first_row               0x7E013Fu  /* u8: first row */
#define map_copy_last_column             0x7E0140u  /* u16: the block of the map to copy: its last column; written with the last row as one word */
#define map_copy_last_row                0x7E0141u  /* u8: last row */
#define map_copy_target                  0x7E0142u  /* u16: tile the block is copied to: column, then row in the high byte */
#define map_copy_layers                  0x7E0144u  /* u8: layers a piece of the map is copied on */
#define layers_to_redraw                 0x7E0145u  /* u8: layers whose tile map is to be drawn anew */
#define map_uploads_wanted               0x7E0146u  /* u8: 1 to 4: a whole background map to send; bits 3 and 4: half of the third one; bit 5: a line of the staff names */
#define window_uploads_wanted            0x7E0147u  /* u8: a bit for each piece of the text window to send at the next blank */
#define video_copy_place                 0x7E0148u  /* u16: where in video RAM the next copy goes */
#define video_copy_mode                  0x7E014Au  /* u8: how the next copy writes its registers: how the place in video RAM moves on */
#define video_copy_from                  0x7E014Bu  /* u16: the place in memory the next copy or clearing is for */
#define video_copy_bank                  0x7E014Du  /* u8: bank of the place the next copy or clearing is for */
#define video_copy_size                  0x7E014Eu  /* u16: bytes of the next copy or clearing */
#define script_action_pressed            0x7E0150u  /* u8: buttons pressed since the scripts last asked, with the player's own settings worked in */
#define script_pad_pressed               0x7E0151u  /* u8: buttons pressed since the scripts last asked, as the pad gives them */
#define frame_ready                      0x7E0152u  /* u8: the frame is made and waits for the vertical blank, which clears this */
#define line_table_state                 0x7E0153u  /* u8: bit 0: which set of line tables comes next; bit 7: scroll positions from the battle */
#define field_state_switches             0x7E0154u  /* u8: bit 0: a party move is under way; bit 1: the leader pushes; bits 2 to 4: the staff's names; bit 5: a text of the field's own; bit 7: sprite palettes stay */
#define leader_height                    0x7E0155u  /* u8: the height level the leader walks on; 3 any */
#define still_frame_count                0x7E0158u  /* u16: frames since the leader last moved, low ten bits and the top bit */
#define door_x                           0x7E015Bu  /* u16: map tile column of the door asked for; read with the row as one word */
#define door_y                           0x7E015Cu  /* u8: map tile row of the door asked for */
#define chest_x                          0x7E015Du  /* u8: map tile column of the chest opened */
#define chest_y                          0x7E015Eu  /* u8: map tile row of the chest opened */
#define tile_changes_wanted              0x7E015Fu  /* u8: map tiles to send: bit 1 a single big tile, bit 4 a thing two big tiles high */
#define tall_change_width                0x7E0160u  /* u8: width of the tall thing that changed on the map, less 1 */
#define single_change_kind               0x7E0161u  /* u8: which of two big tiles the single one changed to */
#define choice_state                     0x7E0162u  /* u8: how far the player is with choosing a line; 0 no choice */
#define choice_line                      0x7E0163u  /* u8: line of the text window the pointer stands at; 4 the choice is made; bit 7 no pointer to draw */
#define choice_first_line                0x7E0164u  /* u8: first line that can be chosen */
#define choice_last_line                 0x7E0165u  /* u8: last line that can be chosen */
#define choice_answer                    0x7E0166u  /* u8: the line chosen, for the script */
#define script_commands_left             0x7E0167u  /* u8: commands the object at work may still do in this turn */
#define script_commands_a_turn           0x7E0168u  /* u8: commands a script may do in one turn, set when a place starts */
#define script_line_limit                0x7E0169u  /* u16: screen line at which running the objects' scripts stops */
#define pose_line_limit                  0x7E016Bu  /* u16: screen line at which making new object pictures stops */
#define current_object                   0x7E016Du  /* u16: the object being worked on, its number times 2 */
#define enemy_tiles_free_place           0x7E0171u  /* u16: where the next enemy's unpacked tiles go */
#define enemy_tiles_loaded               0x7E0173u  /* u8: how many enemies' tiles this place has loaded */
#define script_queue_first               0x7E0174u  /* u8: first object whose script waits for its turn; bit 7: none */
#define script_queue_last                0x7E0175u  /* u8: last object whose script waits for its turn; bit 7: none */
#define pose_queue_first                 0x7E0176u  /* u8: first object that waits for a new picture; bit 7: none */
#define pose_queue_last                  0x7E0177u  /* u8: last object that waits for a new picture; bit 7: none */
#define party_placed_flag                0x7E0178u  /* u8: 2: party members were put in place and go to the front of the picture queue */
#define object_upload_slot               0x7E0179u  /* u8: next free entry of the list of object tiles to send, times 2 */
#define sprite_group_ends                0x7E017Bu  /* u16: where the filled part of each of the three sprite groups ends */
#define sprite_group_end_second          0x7E017Du  /* u16: the same of the second group */
#define sprite_group_end_third           0x7E017Fu  /* u16: the same of the third group */
#define object_sprite_bits_next          0x7E0181u  /* u16: where the next byte of ninth bits and sizes of the ordinary objects' sprites goes */
#define sprite_bits_next_high            0x7E0183u  /* u16: set to 0 beside it */
#define sprite_bits_next_behind          0x7E0185u  /* u16: the same for objects behind the others */
#define sprite_bits_next_behind_high     0x7E0187u  /* u16: set to 0 beside it */
#define sprite_bits_next_before          0x7E0189u  /* u16: the same for objects in front of the others */
#define sprite_bits_next_before_high     0x7E018Bu  /* u16: set to 0 beside it */
#define character_objects                0x7E018Du  /* u8[7]: the object of each of the seven characters; bit 7: not here */
#define known_party                      0x7E0194u  /* u8[3]: the party as the field has it, to notice an exchange */
#define leader_object                    0x7E0197u  /* u16: the leader's object, its number times 2; bit 7 of the low byte: nobody; the objects of the second and third member follow */
#define second_member_object             0x7E0199u  /* u16: the second member's object */
#define third_member_object              0x7E019Bu  /* u16: the third member's object */
#define enemies_near                     0x7E019Du  /* u8[13]: objects of the enemies found in view, ended by a byte with bit 7 */
#define battle_slot_objects              0x7E01A3u  /* u8[8]: the object that stands behind each enemy of the battle; bit 7: none */
#define trail_leader_place               0x7E01ABu  /* u8: where on the leader's trail the next step is noted */
#define trail_second_place               0x7E01ACu  /* u8: where on the leader's trail the second member is */
#define trail_third_place                0x7E01ADu  /* u8: where on the leader's trail the third member is */
#define large_picture_object             0x7E01AEu  /* u8: the object that has the place for a large picture; bit 7: none */
#define figure_tiles_list_at             0x7E01AFu  /* u24: the list of pointers to the figures' tiles */
#define figure_tiles_list_bank           0x7E01B1u  /* u8: its bank */
#define figure_layouts_list_at           0x7E01B2u  /* u24: the list of pointers to the layouts of tiles the figures' poses are made of */
#define figure_layouts_list_bank         0x7E01B4u  /* u8: its bank */
#define figure_movements_list_at         0x7E01B5u  /* u24: the list of pointers to the figures' animations: which pose at each step */
#define figure_movements_list_bank       0x7E01B7u  /* u8: its bank */
#define figure_durations_list_at         0x7E01B8u  /* u24: the list of pointers to the times of those steps */
#define figure_durations_list_bank       0x7E01BAu  /* u8: its bank */
#define layer_3_given_up                 0x7E01BBu  /* u8: not 0: the place has no tiles for layer 3, which is then not the map's */
#define map_shaking                      0x7E01BCu  /* u8: not 0: the map shakes */
#define object_loop_end                  0x7E01BDu  /* u16: twice the number of objects, where a round through them ends */
#define world_line_list_last             0x7E01BEu  /* u16: no place of its own: added to a list's place it gives the last of its 224 words */
#define looks_record_at                  0x7E01BFu  /* u16: offset of the record that says what an object looks like */
#define field_scratch_c1                 0x7E01C1u  /* u16: for the moment: where the times of the present animation start; how much a jump falls more each frame; bytes of a block copy, less 1 */
#define field_scratch_c3                 0x7E01C3u  /* u16: for the moment: x on the screen of the object whose sprites are placed; a script's position; the view's left edge with a margin */
#define shown_right_edge                 0x7E01C4u  /* u8: the right edge */
#define field_scratch_c5                 0x7E01C5u  /* u16: for the moment: line on the screen of the object whose sprites are placed; the view's upper edge or a row; a place in a pose */
#define shown_lower_edge                 0x7E01C6u  /* u8: the lower edge */
#define script_position_kept             0x7E01C7u  /* u16: script position put aside while a command works */
#define field_scratch_counter            0x7E01C9u  /* u16: for the moment: tiles or sprites left to do */
#define field_source_pointer             0x7E01CDu  /* u24: the place in memory a script command reads, or the present object's tiles */
#define field_source_pointer_page        0x7E01CEu  /* u8: middle byte of the same */
#define field_source_pointer_bank        0x7E01CFu  /* u8: bank byte of the same */
#define field_target_pointer             0x7E01D0u  /* u24: the place in memory a script command writes, or where in the tile buffer the next tile of a pose goes */
#define field_target_pointer_page        0x7E01D1u  /* u8: middle byte of the same */
#define field_target_pointer_bank        0x7E01D2u  /* u8: bank byte of the same */
#define pose_pointer                     0x7E01D3u  /* u24: the pose being made: tile words, then the sprites' distances */
#define field_list_pointer               0x7E01D6u  /* u24: entry in a list: the poses of an animation, or the sets of tiles a place is made of */
#define field_list_pointer_bank          0x7E01D8u  /* u8: its bank */
#define field_scratch_word               0x7E01D9u  /* u16: for the moment: first sprite of an object, step of an animation, the look its sprites share, or the first tile or number of a slot for its pictures */
#define field_scratch_count              0x7E01DBu  /* u16: for the moment: a second value, an object called, or the column of the object at work */
#define field_scratch_high               0x7E01DCu  /* u8: for the moment: high byte of the second value, or a row */
#define field_scratch_row                0x7E01DDu  /* u16: for the moment: a tile row or the view's upper edge; also a number, an address, the level and function of a call, or bytes of one shade */
#define field_scratch_df                 0x7E01DFu  /* u16: for the moment: the level of a script call; a place or column across; where the next sprite goes; lines left over by the shades */
#define field_scratch_e1                 0x7E01E1u  /* u16: for the moment: offset of a saved script position; the first column copied to; a tile's properties; the shade being written */
#define field_scratch_place_2            0x7E01E3u  /* u16: for the moment: an object's row of function pointers, or the number of an enemy's tiles */
#define field_scratch_e5                 0x7E01E5u  /* u16: for the moment: a tile's heights; whether the leader is on ground that pushes; ninth bits of x of four sprites */
#define ninth_bit_now                    0x7E01E6u  /* u8: ninth bit of x of the sprite just placed */
#define sprite_row_first                 0x7E01E7u  /* u16: first of the four sprites being placed; also a ninth bit */
#define other_object                     0x7E01E9u  /* u16: the object the one at work is compared with, times 2 */
#define other_object_high                0x7E01EAu  /* u8: high byte of the same, set to 0 */
#define talk_object                      0x7E01EBu  /* u16: the object the leader stands before and can act on, times 2; bit 7 of the low byte: none */
#define direction_or_pose_wanted         0x7E01EEu  /* u16: the direction from one tile to another, 256 to a full turn, or the pose an object is to get; also a counter */
#define direction_or_pose_wanted_high    0x7E01EFu  /* u8: high byte of the same, set to 0 */
#define way_from_column                  0x7E01F0u  /* u16: column of the tile a way begins at; also the view's left edge in map tiles, or where a copied plane begins */
#define way_from_row                     0x7E01F1u  /* u8: row of the tile a way begins at; also the view's upper edge in map tiles */
#define way_to_column                    0x7E01F2u  /* u8: column of the tile a way leads to */
#define way_to_row                       0x7E01F3u  /* u8: row of the tile a way leads to */
#define direction_index_or_shape_frames  0x7E01F4u  /* u16: part of the index of the table of directions; also the frames a drawn shape takes to change */
#define direction_distance_1_or_shape_place 0x7E01F6u  /* u16: distance between two tiles, across or down by the quarter; also the place in the list of a drawn shape's corners */
#define direction_distance_2             0x7E01F7u  /* u8: the other distance */
#define field_random_index               0x7E01F8u  /* u8: where in the table of random numbers the field is */
#define battle_song                      0x7E01FAu  /* u8: the song for battles here */
#define chest_sound                      0x7E01FBu  /* u8: the sound of a chest that opens */
#define door_sound                       0x7E01FCu  /* u8: the sound of a door that opens */
#define place_record_offset              0x7E01FEu  /* u16: offset of the record of the present place */
#define message_fighter                  0x7E0200u  /* u8: the character or enemy the next message names */
#define message_number                   0x7E0200u  /* u16: number, member or technique the next message names */
#define text_money                       0x7E0200u  /* u16: the amount of money a text names */
#define message_hit_points               0x7E0201u  /* u16[2]: hit points and most hit points the next message tells */
#define message_technique                0x7E0201u  /* u8: technique a message after the battle names */
#define message_number_high              0x7E0202u  /* u8: third byte of the number a message names */
#define text_number                      0x7E020Cu  /* u8: the text the text program writes */
#define text_list_pointer                0x7E020Du  /* u24: the list of texts the text is in */
#define text_list_bank                   0x7E020Fu  /* u8: the bank of that list */
#define text_letters_pointer             0x7E0210u  /* u24: where the drawn letters go */
#define text_letters_pointer_bank        0x7E0212u  /* u8: the bank they go to */
#define text_letters_per_call            0x7E0213u  /* u8: how many letters the text program draws in one turn */
#define text_manner                      0x7E0214u  /* u8: how the text program draws its letters: lines in the low half, bit 7 no margin; 0 for the dialogue window */
#define text_stop                        0x7E0215u  /* u8: why the text program stopped: 0 the end of the text, 5 the end of a line, 16 more to come */
#define text_pause_length                0x7E0216u  /* u8: how long the text asks to stand */
#define text_letters_in_line             0x7E0217u  /* u8: letters, in the US version tiles, drawn in this line so far */
#define text_reads_from                  0x7E0230u  /* u8: where the reader is: 0 the text, 1 a common word, 2 digits, 3 finished digits */
#define text_pointer                     0x7E0231u  /* u24: where the text goes on */
#define letter_dots_drawn                0x7E0234u  /* u8: dots drawn in this line so far */
#define text_pixel_x                     0x7E0234u  /* u8: where in the line the next letter goes, in pixels */
#define text_letter                      0x7E0235u  /* u16: the letter to draw */
#define text_word_pointer                0x7E0237u  /* u24: where the common word or the digits go on */
#define text_word_bank                   0x7E0239u  /* u8: bank of the common word or the digits */
#define text_word_left                   0x7E023Au  /* u8: letters left in the word or the number */
#define text_word_code                   0x7E023Bu  /* u8: the code the word was asked for with */
#define text_inserts                     0x7E023Du  /* u24: where the next number to put in lies */
#define text_digits                      0x7E0240u  /* u8[8]: the digits of a number as they are drawn */
#define text_digits_made                 0x7E0260u  /* u8[8]: the digits as they come out of the division */
#define text_letter_row_high             0x7E0261u  /* u8: high byte of a letter's row while it is drawn; else the second digit made */
#define text_letter_low                  0x7E0262u  /* u8: low byte of the letter's number, whose lowest bit picks a half of the font's right part */
#define text_dots_over                   0x7E0263u  /* u16: dots of a row that were shifted into the next tile */
#define text_digit_found                 0x7E0265u  /* u16: the digit a division of a number with up to four digits gives */
#define text_insert_value                0x7E0268u  /* u16: the number to put in */
#define text_insert_value_high           0x7E026Au  /* u16: third byte of the number to put in; also counts the hexadecimal digits */
#define text_long_digit_found            0x7E026Bu  /* u16: the digit a division of a longer number gives */
#define text_long_step                   0x7E026Cu  /* u24: the power of ten, shifted, that a longer number is compared with; for the moment also eight times a letter's number */
#define text_tile_index                  0x7E026Eu  /* u16: the column of tiles a letter goes to, times 2 */
#define text_draw_place                  0x7E0273u  /* u24: where the next row of a letter is drawn */
#define text_font_wide_part              0x7E0276u  /* u24: the letter's left eight dots in the font */
#define text_font_narrow_part            0x7E0279u  /* u24: the letter's right four dots in the font, two letters to a byte */
#define world_main_state                 0x7E027Cu  /* u8: state of the world map's main loop */
#define world_spare_state                0x7E027Du  /* u8: set to 0 when a world is loaded; no reader found in the routines beside it */
#define world_travel_by                  0x7E027Eu  /* u8: who has the pad: 0 on foot, 2 the Epoch, 3 the Dactyls, 4 getting on, 5 getting off */
#define world_travel_by_before           0x7E027Fu  /* u8: the same a frame ago */
#define world_guidance                   0x7E0280u  /* u8: who leads the party: 0 the pad, 1 a script */
#define world_guidance_before            0x7E0281u  /* u8: the same a frame ago */
#define world_place_signs                0x7E0282u  /* u8: bit 0: look for exits and events, bit 1: on a marked place */
#define world_walker_places              0x7E0283u  /* u16[6]: x and y of the leader, who stands for the party, and of the two followers */
#define world_craft_kind                 0x7E028Fu  /* u8: the craft got on or off: 2 the Epoch, 3 the Dactyls */
#define world_epoch_x                    0x7E0290u  /* u16: x of the Epoch */
#define world_epoch_y                    0x7E0292u  /* u16: y of the Epoch */
#define saving_forbidden_1               0x7E0294u  /* u8: bit 6: the game cannot be saved here */
#define world_epoch_status               0x7E0294u  /* u8: bits 0 and 1 how many aboard, 2 visit asked for, 3 place below, 4 in time, 5 can fly, 6 under way, 7 there at all */
#define saving_forbidden_2               0x7E0299u  /* u8: bit 6: the game cannot be saved here */
#define world_dactyl_x                   0x7E029Au  /* u16: x of the leader's Dactyl */
#define world_dactyl_y                   0x7E029Cu  /* u16: y of the leader's Dactyl */
#define saving_forbidden_3               0x7E029Eu  /* u8: bit 6: the game cannot be saved here */
#define world_dactyl_status              0x7E029Eu  /* u8: bits 0 and 1 how many are up, 5 coming down, 6 under way, 7 the party has them */
#define world_of_epoch                   0x7E029Fu  /* u16: number of the world the Epoch is in */
#define text_colour_kind                 0x7E02A1u  /* u8: which colours the letters use */
#define text_number_form                 0x7E02A1u  /* u8: 0: numbers in a text are written the usual way */
#define text_numbers_in_hex              0x7E02A1u  /* u8: not 0: numbers in texts are shown in base 16 */
#define world_air_place_x                0x7E02A2u  /* u16: x of the place that is visited from the air */
#define world_air_place_y                0x7E02A4u  /* u16: y of the place that is visited from the air */
#define world_first_wing_x               0x7E02A6u  /* u16: x of the first follower's Dactyl */
#define world_first_wing_y               0x7E02A8u  /* u16: y of the first follower's Dactyl */
#define world_second_wing_x              0x7E02AAu  /* u16: x of the second follower's Dactyl */
#define world_second_wing_y              0x7E02ACu  /* u16: y of the second follower's Dactyl */
#define world_song                       0x7E02AEu  /* u8: the song that plays on the world map */
#define world_chosen_time                0x7E02AFu  /* u16: where the Epoch goes: a map number, 0 nothing chosen yet, negative stay */
#define world_idle_frames                0x7E02B1u  /* u8[3]: how long the leader and the two followers have stood */
#define unpack_source                    0x7E0300u  /* u16: where the packed data to unpack lies */
#define unpack_source_bank               0x7E0302u  /* u8: bank of the packed data to unpack */
#define unpack_target                    0x7E0303u  /* u16: where unpacked data goes, low word */
#define unpack_target_high               0x7E0304u  /* u16: where unpacked data goes, middle and high byte */
#define unpack_target_bank               0x7E0305u  /* u8: where unpacked data goes, bank */
#define unpacked_size                    0x7E0306u  /* u16: bytes that the last unpacking gave */
#define unpack_part_end                  0x7E0309u  /* u16: the unpacker: where the part being unpacked ends */
#define unpack_pieces_left               0x7E030Bu  /* u8: the unpacker: pieces left in this group */
#define unpack_flags                     0x7E030Du  /* u8: the unpacker: which of the pieces still to come are runs */
#define unpack_run_length                0x7E030Fu  /* u16: the unpacker: the length of a run, less one */
#define unpack_run_back                  0x7E0315u  /* u16: the unpacker: how far back a run lies, then the place in the packed data */
#define window_shape_work_50             0x7E0350u  /* u24: parameters of the window shapes: middle across; which way a wipe goes; where a line table lies */
#define window_shape_work_51             0x7E0351u  /* u16: parameters of the window shapes: how far a wipe is, 0 when it is over */
#define window_shape_work_52             0x7E0352u  /* u16: parameters of the window shapes: line of the middle; where the line tables lie, or their bank */
#define corner_side_from_x               0x7E0353u  /* u16: the four-cornered window: column where the side being drawn starts */
#define window_shape_work_54             0x7E0354u  /* u16: parameters of the window shapes: radius; bank of the line tables */
#define window_shape_work_55             0x7E0355u  /* u24: parameters of the window shapes: line where a side of the four corners starts; where a wipe's next random number lies */
#define round_window_table               0x7E0356u  /* u16: the round window: where its line table lies */
#define corner_side_to_x                 0x7E0357u  /* u16: the four-cornered window: column where the side being drawn ends */
#define round_window_bank                0x7E0358u  /* u8: the round window: the bank of its line table */
#define corner_side_to_y                 0x7E0359u  /* u16: the four-cornered window: line where the side being drawn ends */
#define colours_goal                     0x7E0360u  /* u16: where the colours lie that others change to; the light: column of its first corner */
#define shape_corners                    0x7E0360u  /* u8[8]: the four corners of the shape to draw, across and down */
#define window_corners                   0x7E0360u  /* u8[8]: the four corners of the window, column and line in turn */
#define light_corner_1_y                 0x7E0361u  /* u16: the light: line of its first corner */
#define colours_changing                 0x7E0362u  /* u16: where the colours lie that change; the light: column of its second corner */
#define light_corner_2_y                 0x7E0363u  /* u16: the light: line of its second corner */
#define colours_changing_count           0x7E0364u  /* u16: how many colours change; the light: column of its third corner */
#define light_corner_3_y                 0x7E0365u  /* u16: the light: line of its third corner */
#define colours_steps_left               0x7E0366u  /* u16: steps of the change still to be done; the light: column of its fourth corner */
#define light_corner_4_y                 0x7E0367u  /* u16: the light: line of its fourth corner */
#define corner_window_top                0x7E0368u  /* u16: the four-cornered window: line of its topmost corner */
#define light_top_line                   0x7E0368u  /* u16: the light: line of its topmost corner */
#define corner_window_bottom             0x7E036Au  /* u16: the four-cornered window: line where its other edge begins */
#define scene_result                     0x7E0380u  /* u8: what the scene came to: 1 the race won, 2 lost */
#define scene_result_marks               0x7E0381u  /* u8: marks for special points and for reaching some numbers of points */
#define race_points_or_text_place        0x7E0382u  /* u16: the points the race ended with; the page of the short staff list shown last; where the next names lie in the text */
#define scene_number                     0x7E0384u  /* u16: which scene is shown, and flags for how */
#define scene_random                     0x7E0386u  /* u16: the scene program's last random number */
#define scene_without_sound              0x7E0388u  /* u16: set while the scene runs without sound */
#define scene_music_started              0x7E0389u  /* u8: the music the scenes have started last */
#define scene_music                      0x7E038Au  /* u8: the music to go on with after the scene */
#define line_table_channels              0x7E038Cu  /* u8: the channels that feed line tables to the screen */
#define screen_brightness                0x7E038Du  /* u8: how bright the scene's screen is */
#define scene_fade_frames                0x7E038Eu  /* u16: frames for each step of a fade, and the count of them */
#define scene_can_pause                  0x7E0390u  /* u16: set while the start button may stop the scene */
#define scene_paused                     0x7E0392u  /* u16: set while the start button holds the scene */
#define pause_button_down                0x7E0394u  /* u16: set until the start button is let go */
#define reset_by_buttons_off             0x7E0396u  /* u8: set while the four buttons do not start the game over */
#define watched_race_count               0x7E0397u  /* u16: counts the races only watched: the two views take turns by it */
#define frames_until_restart             0x7E0399u  /* u16: counts down until the game starts over */
#define random_place                     0x7E039Bu  /* u8: the place in the table of random numbers */
#define colour_part_goal                 0x7E03F0u  /* u16: one part of the colour that is the goal */
#define window_scratch                   0x7E03F0u  /* u8[14]: scratch of the window routines: counts, line places, error terms, speeds */
#define colour_parts_done                0x7E03F2u  /* u16: the parts of the new colour that are ready */
#define accessory_marks_base             0x7E03F6u  /* u8: marks of the accessories the leaving sets, counted from the item number */
#define colours_to_do                    0x7E03FEu  /* u16: colours still to be done in this step */
#define play_time                        0x7E0400u  /* u8[7]: the playing time: frames, seconds, minutes and hours, digit by digit */
#define play_time_frames                 0x7E0400u  /* u8: the frames of the playing time */
#define play_time_digit                  0x7E0401u  /* u8: a part of the playing time, which one attack's strength goes by */
#define play_time_stopped                0x7E0407u  /* u8: not 0: the playing time stands still */
#define button_settings_field            0x7E0408u  /* u8[9]: what the buttons do, as the field has it */
#define main_choice                      0x7E0411u  /* u8: the choice on the first screen, 0 to 5 */
#define member_cursor                    0x7E0412u  /* u8: row of the character on the equipment screen */
#define member_scroll                    0x7E0413u  /* u8: how far the characters are scrolled there */
#define last_save_slot                   0x7E0414u  /* u8: the slot the game was saved in last */
#define bag_cursor                       0x7E0415u  /* u8: the cursor's place in the bag's list */
#define bag_scroll                       0x7E0416u  /* u8: first row of the bag that is shown */
#define tech_cursor                      0x7E0417u  /* u8: the cursor's place in the list of techniques */
#define tech_kind                        0x7E0418u  /* u8: 0 single, 1 dual, 2 triple techniques */
#define tech_member_cursor               0x7E0419u  /* u8: row of the character on the technique screen */
#define tech_member_scroll               0x7E041Au  /* u8: how far the characters are scrolled there */
#define weapon_looked_up                 0x7E041Bu  /* u16: the weapon whose colours are looked for */
#define second_pad                       0x7E041Fu  /* u16: the second joypad as it was read */
#define save_tested                      0x7E0479u  /* u8: number of the saved game that is tested */
#define triple_tested                    0x7E04A0u  /* u8: which triple technique is being tested */
#define triple_members_left              0x7E04A1u  /* u8: members of it still to be tested */
#define triple_need                      0x7E04A2u  /* u8: the technique it needs of a member */
#define absent_members                   0x7E04A3u  /* u8: a bit for each character who is not with the party */
#define triples_usable                   0x7E04A4u  /* u8[5]: 1 for each of the last five triple techniques that can be used */
#define job_member                       0x7E04C0u  /* u8: the character a job of the field is about */
#define job_answer                       0x7E04C1u  /* u16: the answer of a job while the party is brought up to date; its second byte also how many places are looked at */
#define order_places                     0x7E04C2u  /* u8: places of the marching order to look at */
#define job_record                       0x7E04C3u  /* u16: where the record of the character is who gets an item */
#define job_item                         0x7E04C5u  /* u8: the item he gets */
#define bag_place_found                  0x7E04C7u  /* u16: place in the bag where an item was found */
#define item_chosen                      0x7E04C9u  /* u8: the item a job or a purchase is about */
#define item_count_shown                 0x7E04CAu  /* u8: how many of it there are, for the text */
#define pieces_chosen                    0x7E04CBu  /* u8: how many pieces are bought or sold */
#define item_class                       0x7E04CCu  /* u16: the item's class: weapon, armour, helmet, accessory, other */
#define item_in_class                    0x7E04CEu  /* u16: its number within the class */
#define song_volume                      0x7E04FBu  /* u8: volume the song goes back to, 0 for the full one */
#define world_return_number              0x7E04FCu  /* u16: the world the party left, kept a second time */
#define world_return_x                   0x7E04FEu  /* u8: tile column in the world the party left, kept a second time */
#define world_return_y                   0x7E04FFu  /* u8: tile row in the world the party left, kept a second time */
#define blank_interrupt_jump             0x7E0500u  /* u8[4]: a long jump to the vertical blank's handler, or a return */
#define nmi_routine                      0x7E0501u  /* u24: the routine the vertical blank jumps to */
#define line_interrupt_jump              0x7E0504u  /* u8[4]: a long jump to the line interrupt's handler, or a return */
#define irq_routine                      0x7E0505u  /* u24: jump to the line interrupt's routine: the address */
#define effect_zero                      0x7E0508u  /* u16: always 0: where the tunnel's loops begin */
#define effect_scratch_byte              0x7E050Au  /* u8: for the moment: a dot's colour, the circle's radius, a line's nearness */
#define effect_scratch_colour            0x7E050Cu  /* u16: for the moment: parts of a colour, a colour put aside, a ray's colour */
#define effect_scratch_word              0x7E050Eu  /* u16: for the moment: a second colour or part, a speed */
#define effect_scratch_end               0x7E0510u  /* u16: for the moment: where a run ends, or a counter */
#define effect_scratch_size              0x7E0512u  /* u16: for the moment: a run's size in bytes, or a step down */
#define tunnel_dot_across                0x7E0514u  /* u16: place of a dot or width of a circle, 8 bits of it a fraction */
#define tunnel_dot_down                  0x7E0516u  /* u16: place of a dot or height in a circle, 8 bits of it a fraction */
#define effect_pointer                   0x7E0518u  /* u24: where colours go to or a list lies; also a counter */
#define tunnel_frame                     0x7E051Bu  /* u16: frames of the flight through the tunnel so far */
#define moving_tiles_turn                0x7E051Du  /* u8: bit 0: which half of the moving tiles is sent */
#define tunnel_frame_passed              0x7E051Eu  /* u8: set by the vertical blank during the flight */
#define round_window_middle_across       0x7E051Fu  /* u8: the round window's middle, in dots from the left */
#define colour_effect_kind               0x7E0520u  /* u8: the first colour effect: which kind, 0 when it is over */
#define palette_animations               0x7E0520u  /* u8[12]: eight animations of the palettes, 12 bytes each: kind, first colour and the rest; this is the first */
#define palette_slot_kind                0x7E0520u  /* u8: moving colours, slot of 12 bytes: kind in the high 4 bits, steps less one in the low 4 */
#define colour_effect_first              0x7E0521u  /* u8[2]: the first colour effect: its first colour and how many */
#define palette_slot_first               0x7E0521u  /* u8: first colour of the slot */
#define colour_effect_count              0x7E0522u  /* u8: the first colour effect: how many colours */
#define palette_slot_count               0x7E0522u  /* u8: number of colours of the slot */
#define colour_effect_speed              0x7E0523u  /* u8[2]: the first colour effect: frames for a step */
#define palette_slot_step                0x7E0523u  /* u8: present step, or how far a fade moves each time */
#define colour_effect_state              0x7E0524u  /* u8: the first colour effect: set to 0 at the start */
#define field_colours_rest               0x7E0524u  /* u8: the field's colour routine is told to rest */
#define palette_slot_clock               0x7E0524u  /* u8: frames since the last step */
#define colour_effect_wait               0x7E0525u  /* u8[2]: the first colour effect: frames until the next step */
#define palette_slot_frames              0x7E0525u  /* u8: frames a step; with bit 7 set a fade's level */
#define colour_effect_step               0x7E0526u  /* u8: the first colour effect: set to 0 or 3 at the start */
#define palette_slot_parts               0x7E0526u  /* u8: which parts of the colour fade; for pictures the low byte of their address */
#define colour_effect_from               0x7E0527u  /* u8[2]: the first colour effect: the shades it starts and ends at */
#define palette_slot_level               0x7E0527u  /* u8: a fade's level; for pictures the high byte of their address */
#define colour_effect_to                 0x7E0528u  /* u8: the first colour effect: the shade it ends at */
#define palette_slot_end_level           0x7E0528u  /* u8: the level a fade ends at, or a wave's strength */
#define palette_slot_list                0x7E0529u  /* u16: address of the slot's list of picture numbers */
#define palette_slot_list_bank           0x7E052Bu  /* u8: bank of that list */
#define colour_effect_2_kind             0x7E052Cu  /* u8: the second colour effect: which kind */
#define palette_animation_2              0x7E052Cu  /* u8[12]: the second palette animation */
#define palette_slots_rest               0x7E052Cu  /* u8[132]: the other eleven slots of moving colours */
#define colour_effect_2_first            0x7E052Du  /* u8[2]: the second colour effect: its first colour and how many */
#define colour_effect_2_count            0x7E052Eu  /* u8: the second colour effect: how many colours */
#define colour_effect_2_speed            0x7E052Fu  /* u8[2]: the second colour effect: frames for a step */
#define colour_effect_2_state            0x7E0530u  /* u8: the second colour effect: set to 0 at the start */
#define colour_effect_2_wait             0x7E0531u  /* u8[2]: the second colour effect: frames until the next step */
#define colour_effect_2_step             0x7E0532u  /* u8: the second colour effect: set to 0 at the start */
#define colour_effect_2_from             0x7E0533u  /* u8[2]: the second colour effect: the shades it starts and ends at */
#define colour_effect_2_to               0x7E0534u  /* u8: the second colour effect: the shade it ends at */
#define colour_effect_3_kind             0x7E0538u  /* u8: the third colour effect: which kind */
#define palette_animation_3              0x7E0538u  /* u8[12]: the third palette animation */
#define colour_effect_3_first            0x7E0539u  /* u8[2]: the third colour effect: its first colour and how many */
#define colour_effect_3_speed            0x7E053Bu  /* u8[2]: the third colour effect: frames for a step */
#define colour_effect_3_wait             0x7E053Du  /* u8[2]: the third colour effect: frames until the next step */
#define colour_effect_3_from             0x7E053Fu  /* u8[2]: the third colour effect: the shades it starts and ends at */
#define palette_animation_4              0x7E0544u  /* u8[12]: the fourth palette animation */
#define colour_change_kind               0x7E0550u  /* u8: colour changes of screen effects, eight records of 12 bytes: kind of the change */
#define colour_change_first              0x7E0551u  /* u8: the same records: first colour */
#define colour_change_count              0x7E0552u  /* u8: the same records: how many colours */
#define colour_change_strength           0x7E0553u  /* u8: the same records: strength, in the upper five bits */
#define colour_change_countdown          0x7E0554u  /* u8: the same records: frames until the next step */
#define colour_change_period             0x7E0555u  /* u8: the same records: frames between two steps */
#define colour_change_step               0x7E0556u  /* u8: the same records: step of the change */
#define colour_change_goal_low           0x7E0557u  /* u8: the same records: the colour it goes to, low byte */
#define colour_change_goal_high          0x7E0558u  /* u8: the same records: the colour it goes to, high byte */
#define palette_animation_6              0x7E055Cu  /* u8[12]: the sixth palette animation */
#define palette_animation_8_colour       0x7E0575u  /* u8: first colour and direction of the eighth palette animation */
#define colour_change_entries            0x7E0580u  /* u8[60]: the field's running colour changes: on, first colour, number of colours; 12 bytes each */
#define tile_slot_clock                  0x7E05B0u  /* u16: moving tiles, slot of 5 bytes: the clock, bits 9 to 11 the step */
#define tile_slot_place                  0x7E05B2u  /* u16: place in video memory; top bit set: none */
#define tile_slot_bank                   0x7E05B4u  /* u8: bank of the slot's pictures */
#define tile_slots_rest                  0x7E05B5u  /* u8[55]: the other eleven slots of moving tiles */
#define sprite_before_tile               0x7E06FEu  /* u8: the tile of the sprite before the one being written */
#define sprite_before_attributes         0x7E06FFu  /* u8: the attributes of the sprite before the one being written */
#define sprite_table                     0x7E0700u  /* u8[512]: the sprites sent to the picture unit: x y tile and marks of 128 */
#define figure_sprites                   0x7E0800u  /* u8[256]: the sprites of the little figures: across, down, tile word */
#define sprite_high_table                0x7E0900u  /* u8[32]: the sprites' high x bit and size: two bits each */
#define figure_sprites_high              0x7E0910u  /* u8[16]: their ninth bits across and sizes, four sprites a byte */
#define enemy_tiles_numbers              0x7E0920u  /* u8[16]: the sets of enemies' tiles this place has loaded; $FF: free entry; also where the work RAM begins that is put aside before a menu */
#define frame_tasks                      0x7E0920u  /* u16[16]: the tasks that run each frame */
#define menu_caller_stack                0x7E0920u  /* u16: stack pointer of the program that opened the menu */
#define world_colours                    0x7E0920u  /* u8[256]: copy of the 256 colours, which is sent to colour memory */
#define enemy_tiles_owners               0x7E0930u  /* u8[16]: the object that loaded each of those sets, times 2 */
#define object_upload_from               0x7E0940u  /* u16[8]: first block of object tiles to send: its place in the tile buffer */
#define vblank_tasks                     0x7E0940u  /* u16[8]: the tasks that run in each vertical blank */
#define frame_tasks_running              0x7E0950u  /* u16[16]: the copy of the frame tasks that is gone through */
#define object_upload_place              0x7E0950u  /* u16[8]: first block of object tiles to send: its place in video RAM */
#define object_upload_from_second        0x7E0960u  /* u16[8]: second block of object tiles to send: its place in the tile buffer */
#define object_upload_place_second       0x7E0970u  /* u16[8]: second block of object tiles to send: its place in video RAM */
#define object_upload_size               0x7E0980u  /* u16[8]: first block of object tiles to send: bytes */
#define object_upload_size_second        0x7E0990u  /* u16[8]: second block of object tiles to send: bytes */
#define object_upload_waiting            0x7E09A0u  /* u16[8]: entries of the list of object tiles to send that are filled; 0 ends it */
#define single_change_places             0x7E09B2u  /* u16[4]: places on the background map of the four parts of a single changed big tile */
#define tall_change_places               0x7E09CAu  /* u16[24]: places on the background map of the parts of a tall changed thing, four for each big tile */
#define menu_code                        0x7E0A00u  /* u8: which screen the menu was opened with */
#define object_screen_x                  0x7E0A00u  /* u16[64]: x of each object on the screen */
#define object_script_words              0x7E0A00u  /* u16[16]: in an object's page: the sixteen words its script counts with */
#define view_size                        0x7E0A00u  /* u16: the race: length of the view; the pictures: how large they are shown */
#define wave_offsets                     0x7E0A00u  /* u16[128]: the wave: an offset across for each line entry, or for each line of a window */
#define menu_argument                    0x7E0A01u  /* u8[2]: what was given with it, for example the shop's number */
#define view_scroll_x                    0x7E0A02u  /* u16: the ground's or picture's scroll across */
#define view_scroll_y                    0x7E0A04u  /* u16: the picture's scroll down; the race: how far the view reaches */
#define view_centre_x                    0x7E0A06u  /* u16: the column the picture turns about */
#define view_centre_y                    0x7E0A08u  /* u16: the line the picture turns about */
#define view_angle                       0x7E0A0Au  /* u16: the way the camera faces or the picture is turned, 1024 for a full turn */
#define horizon_line_or_title_wave       0x7E0A0Cu  /* u16: the line on which the ground begins; the title: how high its waves are */
#define view_backdrop_scroll             0x7E0A0Eu  /* u16: scroll across of the second layer; the craft scene: a count the first picture keeps */
#define ground_nearness                  0x7E0A10u  /* u16: the nearness of the ground's first line */
#define end_script_wait                  0x7E0A12u  /* u16: the race's speeds at a loss, for the end script */
#define matrix_a_or_phase                0x7E0A14u  /* u16: the pictures: first number of the matrix; the race: which of two bike pictures is shown */
#define matrix_b_or_line_step            0x7E0A16u  /* u16: the pictures: second number of the matrix; the race: how the ground's lines follow each other */
#define matrix_c_or_turn_added           0x7E0A18u  /* u16: the pictures: third number of the matrix; the race: added to the way the bikes face */
#define matrix_d                         0x7E0A1Au  /* u16: fourth number of the picture's matrix */
#define view_length                      0x7E0A1Eu  /* u16: how far from its place the view turns about */
#define object_a_script                  0x7E0A20u  /* u16: where the first object's script goes on */
#define object_script_at                 0x7E0A20u  /* u16: in an object's page: where it is in its script */
#define world_sprite_colours_era_map     0x7E0A20u  /* u8[34]: the sprites' first colours in the copy, as the era's map sets them */
#define object_script_counters           0x7E0A22u  /* u16[7]: in an object's page: the script's loop counters */
#define object_script_return             0x7E0A30u  /* u16: in an object's page: the place in the script to return to */
#define shown_view_size                  0x7E0A30u  /* u16: the size the ground's tables were last made for */
#define shown_view_angle                 0x7E0A32u  /* u16: the angle the ground's tables were last made for */
#define shown_horizon                    0x7E0A34u  /* u16: the horizon the ground's tables were last made for */
#define shown_nearness                   0x7E0A36u  /* u16: the nearness the ground's tables were last made for */
#define shown_line_step                  0x7E0A38u  /* u16: the line step the ground's tables were last made for */
#define swing_right                      0x7E0A3Au  /* u16: how strongly the race's view turns by the R button */
#define swing_left                       0x7E0A3Cu  /* u16: how strongly the race's view turns by the L button */
#define object_screen_y                  0x7E0A80u  /* u16[64]: line of each object on the screen */
#define object_a_scratch                 0x7E0AF0u  /* u8[16]: scratch words on the first object's page: factors, quotients, products */
#define object_script_command            0x7E0AF0u  /* u16: in an object's page: the command, or which of the sixteen words is meant */
#define object_b_work_00                 0x7E0B00u  /* u16: the race: how far the camera is from the player's bike; the stars: speed in depth; the warp: slope of its ground; the craft or flyer: how small it is drawn */
#define palette_sharer_before            0x7E0B00u  /* u8: the object that had this object's sprite palette before it; bit 7: none */
#define palette_sharer_after             0x7E0B01u  /* u8: the object that came to share this object's sprite palette after it; bit 7: none */
#define object_b_work_02                 0x7E0B02u  /* u16: the stars: speed across; the warp: scroll down of its ground; the craft or flyer: its column */
#define object_b_work_04                 0x7E0B04u  /* u16: the stars: speed down; the warp: counts down by one a frame; the craft or flyer: its line */
#define object_b_growing_or_flyer_angle  0x7E0B0Au  /* u16: a number of the second object's script that a task makes grow; the flyer: its angle on its course */
#define object_b_work_0c                 0x7E0B0Cu  /* u16: the race: how far the camera is from the rival's bike; the craft: size of the round window; the ending flight: how far the view reaches */
#define object_b_speed                   0x7E0B10u  /* u16: the second object's speed, or the radius of the flyer's course */
#define bike_pictures_change             0x7E0B1Au  /* u16: 0 keeps the bikes on one of their two pictures */
#define object_b_script                  0x7E0B20u  /* u16: where the second object's script goes on */
#define world_colour_fades               0x7E0B20u  /* u8[32]: how many objects are fading each line of 16 colours, one word a line */
#define battler_sprite_sizes             0x7E0B24u  /* u8[11]: high table bytes of the battlers' sprites: four sprites each */
#define craft_window_size                0x7E0B38u  /* u16: the size of round window that fits the craft as it is drawn */
#define lower_window_map                 0x7E0B40u  /* u8[384]: tile map of the battle's lower window */
#define sprite_palette_owners            0x7E0B80u  /* u8[8]: the last object that took each sprite palette, times 2; bit 7: free */
#define sprite_slot_owners               0x7E0B88u  /* u8[30]: the object that has each slot for pictures in the sprites' video RAM, times 2; bit 7: free */
#define sprite_slot_neighbour            0x7E0B89u  /* u8: the same for the slot after, for objects that take two */
#define tile_block_owners                0x7E0BC0u  /* u8[8]: the object that has each block of the tile buffer; bit 7: free */
#define layer2_at_half_speed             0x7E0BC9u  /* u8: bit 7: layer 2 scrolls at half of layer 1's speed */
#define place_layer_settings             0x7E0BCAu  /* u8: the place's settings for its layers; bit 0: the third layer is part of the map */
#define layer1_width                     0x7E0BCBu  /* u8: width of layer 1 in tiles */
#define layer1_width_high                0x7E0BCCu  /* u8: set to 0 beside it */
#define layer1_height                    0x7E0BCDu  /* u8: height of layer 1 in tiles */
#define layer1_height_high               0x7E0BCEu  /* u8: set to 0 beside it */
#define layer2_width                     0x7E0BCFu  /* u8: width of layer 2 in tiles */
#define layer2_width_high                0x7E0BD0u  /* u8: set to 0 beside it */
#define layer2_height                    0x7E0BD1u  /* u8: height of layer 2 in tiles */
#define layer2_height_high               0x7E0BD2u  /* u8: set to 0 beside it */
#define layer3_width                     0x7E0BD3u  /* u8: width of layer 3 in tiles */
#define layer3_width_high                0x7E0BD4u  /* u8: set to 0 beside it */
#define layer3_height                    0x7E0BD5u  /* u8: height of layer 3 in tiles */
#define layer3_height_high               0x7E0BD6u  /* u8: set to 0 beside it */
#define map_main_layers                  0x7E0BD7u  /* u8: the map's layers on the main screen */
#define map_sub_layers                   0x7E0BD8u  /* u8: the map's layers on the sub screen */
#define window_setting_bg12              0x7E0BD9u  /* u8: window masks of backgrounds 1 and 2 */
#define window_setting_bg34              0x7E0BDAu  /* u8: window masks of backgrounds 3 and 4 */
#define window_setting_sprites           0x7E0BDBu  /* u8: window masks of sprites and the fixed colour */
#define second_window_left               0x7E0BDCu  /* u8: left edge of the second window */
#define second_window_right              0x7E0BDDu  /* u8: right edge of the second window */
#define colour_mixing_window             0x7E0BDEu  /* u8: where colours are mixed, as the register takes it */
#define place_colour_mixing              0x7E0BDFu  /* u8: which layers mix and how, as the place's record or a script sets it */
#define field_colour_mixing              0x7E0BE0u  /* u8: which layers mix and how, as the register takes it */
#define credits_text_at                  0x7E0BE1u  /* u16: the next character of the staff names */
#define credits_column                   0x7E0BE3u  /* u8: column the lines of staff names start at */
#define credits_row                      0x7E0BE4u  /* u16: row of the next line of staff names; only the low byte counts */
#define credits_line_place               0x7E0BE5u  /* u16: place in video RAM of the line of staff names to send */
#define credits_line_size                0x7E0BE7u  /* u16: bytes of the line of staff names to send */
#define map_layer_sizes                  0x7E0BE9u  /* u8: sizes of the place's layers, two bits each */
#define object_b_scratch                 0x7E0BF0u  /* u8[16]: scratch words on the second object's page: factors, products */
#define object_upper_depth               0x7E0C00u  /* u8: depth bits of the sprites of each object's upper part; every second byte */
#define scene_buffer_one                 0x7E0C00u  /* u8[2048]: each scene's own: the scaled picture waiting to be sent; the whirl's pattern; the stars' places; how far each column of the title is moved */
#define object_lower_depth               0x7E0C01u  /* u8: depth bits of the sprites of each object's lower part; every second byte */
#define command_window_map               0x7E0CC0u  /* u8[1216]: tile map of the battle's command and name windows */
#define menu_frame_count                 0x7E0D00u  /* u8: counts the frames */
#define object_first_tile                0x7E0D00u  /* u8: first tile of each object in video RAM; every second byte */
#define menu_frame_ready                 0x7E0D01u  /* u8: set by the vertical blank: the tasks may go on */
#define object_first_tile_high           0x7E0D01u  /* u8: ninth bit of that tile number; every second byte */
#define layer_1_scroll_down              0x7E0D06u  /* u16: scroll of layer 1, down */
#define layer_2_scroll_down              0x7E0D0Au  /* u16: scroll of layer 2, down */
#define save_drift                       0x7E0D0Cu  /* u16: how far the picture behind the save screen has drifted */
#define layer_3_scroll_down              0x7E0D0Eu  /* u16: scroll of layer 3, down */
#define menu_brightness                  0x7E0D10u  /* u8: brightness, as the register takes it */
#define transfer_queue_bytes             0x7E0D11u  /* u16: bytes used of the queue of transfers */
#define line_table_marks                 0x7E0D13u  /* u8: which transfers from line to line run; bit 7: copy the new table over the screen's */
#define palettes_changed                 0x7E0D15u  /* u16: not 0: the palettes are to be sent */
#define step_before                      0x7E0D17u  /* u8: the screen's step in the last frame; buttons count only from the second frame on */
#define repeat_afresh                    0x7E0D18u  /* u8: not 0: the waits of held buttons begin anew; bit 7: a list jumps and does not glide */
#define repeat_stage                     0x7E0D19u  /* u16: which wait of the table is next for a held button */
#define menu_buttons                     0x7E0D1Du  /* u8: bit 7 confirm, bit 6 cancel, bits 1 and 0 the page buttons */
#define direction_number                 0x7E0D1Eu  /* u8: the direction pressed as a number: 0 right, 1 left, 2 down, 3 up, 80 hex none */
#define cursor_stays                     0x7E0D1Fu  /* u8: not 0: directions do not move the cursor in this frame */
#define fade_step                        0x7E0D20u  /* u8: what the brightness changes by */
#define fade_frames                      0x7E0D21u  /* u8: frames between two steps */
#define slide_step                       0x7E0D22u  /* u16: lines a sliding list or window goes on in a frame, negative upwards */
#define slide_frames                     0x7E0D24u  /* u16: frames it still slides */
#define glide_frame_change               0x7E0D25u  /* u8: from which frame on the chosen window glides or stands */
#define place_in_record_or_bag           0x7E0D26u  /* u16: where the chosen place lies in a character's record; on the item screen the place in the bag */
#define place_in_record_high             0x7E0D27u  /* u8: its high byte */
#define item_general_entry               0x7E0D28u  /* u16: where the item's entry with price and users is */
#define item_effect_entry                0x7E0D2Au  /* u16: where the item's entry with its effect is */
#define figure_slot_offset               0x7E0D2Cu  /* u16: offset of the slot of the figure looked for */
#define figures_offset_x                 0x7E0D2Eu  /* u16: moves all figures across */
#define figures_offset_y                 0x7E0D30u  /* u16: moves all figures down */
#define not_on_world_map                 0x7E0D32u  /* u16: not 0: the party is not on a world map */
#define no_shelter_here                  0x7E0D34u  /* u16: not 0: no save point and no world map, the item for resting cannot be used */
#define active_members_only              0x7E0D36u  /* u16: not 0: only the active members are shown and exchanged; also what the list of low hit points is counted from */
#define low_hit_points                   0x7E0D38u  /* u16[7]: a tenth of each character's most hit points */
#define face_character                   0x7E0D46u  /* u8: whose face is drawn */
#define frame_first_tile                 0x7E0D47u  /* u8: first tile of the window frame's design */
#define frame_attributes                 0x7E0D48u  /* u8: attributes of the window's tiles */
#define save_slots_used                  0x7E0D49u  /* u8[3]: for each slot, not 0: it holds a game that is whole */
#define new_game_allowed                 0x7E0D4Cu  /* u8: not 0: the place for a new game counts as one with a game */
#define text_values                      0x7E0D4Du  /* u8[16]: numbers and looks the texts of a window take up */
#define hit_points_look                  0x7E0D57u  /* u8: look of the most hit points: the same, better, worse */
#define hit_points_palette               0x7E0D5Du  /* u16: 4 if the character has few hit points left */
#define member_list                      0x7E0D5Fu  /* u8[9]: who is with the party, without gaps, $FF at the end */
#define member_places                    0x7E0D68u  /* u8[9]: the place of each in the marching order */
#define item_users                       0x7E0D71u  /* u8: a bit for each character who can use the item */
#define figure_tiles_word                0x7E0D72u  /* u8: the byte below the count of tiles, read with it to have it 256 times */
#define figure_tiles_sent                0x7E0D73u  /* u8: tile blocks of figures on their way in this frame */
#define figure_tiles_limit               0x7E0D75u  /* u8: how many may go in a frame */
#define effect_pause                     0x7E0D76u  /* u8: frames until the next sound effect may be played */
#define help_text_shown                  0x7E0D77u  /* u8: number of the text at the bottom of the screen, or of the setting shown */
#define help_text_part                   0x7E0D78u  /* u8: bit 7: write the text anew; on the settings screen the choice's text that is shown */
#define save_slot_colours                0x7E0D79u  /* u8[3]: the window colour kept in each saved game */
#define things_taken_away                0x7E0D7Cu  /* u16: not 0: the story keeps the party's things from them */
#define bag_hidden                       0x7E0D7Eu  /* u16: not 0: and the bag is shown empty */
#define object_buffer_place              0x7E0D80u  /* u16[64]: where in the tile buffer each object's new tiles are */
#define wearers_count                    0x7E0D82u  /* u8: how many characters wear the item in the shop */
#define leave_button_held                0x7E0D83u  /* u8: not 0: the way out was asked for with two buttons held */
#define finished_game_asked              0x7E0D84u  /* u16: not 0: a finished game is being chosen for a new game with its things */
#define setting_1                        0x7E0D86u  /* u8: setting from bit 3 of the first saved byte */
#define setting_2                        0x7E0D87u  /* u8: setting from bit 4 */
#define setting_cursors_kept             0x7E0D88u  /* u8: not 0: the cursors stay where they were */
#define setting_4                        0x7E0D89u  /* u8: setting from bit 6 */
#define setting_5                        0x7E0D8Au  /* u8: setting from the third saved byte, 0 to 3 */
#define setting_6                        0x7E0D8Bu  /* u8: setting from bits 0 to 2 of the first saved byte */
#define window_design_chosen             0x7E0D8Cu  /* u8: the window design chosen in the settings */
#define setting_8                        0x7E0D8Du  /* u8: setting from bit 6 of the second saved byte */
#define setting_9                        0x7E0D8Eu  /* u8: setting from bit 7 of the second saved byte */
#define setting_10                       0x7E0D8Fu  /* u8: setting from bit 7 of the first saved byte */
#define setting_11                       0x7E0D90u  /* u8: setting from bits 3 to 5 of the second saved byte */
#define scroll_bar_column                0x7E0D92u  /* u8: where the scroll arrows stand, across */
#define scroll_bar_line                  0x7E0D93u  /* u8: first line of the scroll arrows */
#define scroll_bar_end                   0x7E0D94u  /* u8: the list's last position */
#define scroll_bar_position              0x7E0D95u  /* u16: the list's position */
#define scroll_bar_clock                 0x7E0D96u  /* u8: frames until the arrows appear or vanish */
#define scroll_bar_shown                 0x7E0D97u  /* u8: bit 0: the arrows are shown */
#define scroll_bar_step_fraction         0x7E0D98u  /* u8: 256ths of a line for each position */
#define scroll_bar_step                  0x7E0D99u  /* u8: lines for each position */
#define scroll_bar_off                   0x7E0D9Au  /* u8: not 0: no arrows */
#define cursor_hidden                    0x7E0D9Bu  /* u8: not 0: the hand is not drawn */
#define second_hand_row                  0x7E0D9Cu  /* u8: the cursor's place at which the second hand stays */
#define second_hand_scroll               0x7E0D9Du  /* u8: the list's scroll when it was left there */
#define second_hand_shift                0x7E0D9Eu  /* u16: lines the hand moves with a gliding list */
#define second_hand_blink                0x7E0DA0u  /* u8: the blinking: a bit for each hand */
#define second_hand_look                 0x7E0DA1u  /* u16: tile and attributes of the second hand */
#define second_hand_clocks               0x7E0DA3u  /* u8[3]: frames until each hand appears or vanishes */
#define second_hand_speed                0x7E0DA6u  /* u16: bits of the count that are cut off: how fast it blinks */
#define second_hand_list_scroll          0x7E0DA8u  /* u8: scroll of the waiting characters when the hand was left */
#define slide_first_entry                0x7E0DA9u  /* u8: where in the kept line table the sliding list begins */
#define slide_rows                       0x7E0DAAu  /* u8: rows of the list that slides */
#define slide_distance                   0x7E0DABu  /* u16: lines the list has slid, signed */
#define worn_place                       0x7E0DADu  /* u8: the place whose thing is counted in */
#define worn_abilities                   0x7E0DAEu  /* u8[7]: what the things worn add to each ability */
#define worn_attack                      0x7E0DB5u  /* u8: the weapon's strength */
#define worn_defence                     0x7E0DB6u  /* u8: strength of armour and helmet together */
#define target_first_row                 0x7E0DBBu  /* u8: the cursor's place of the first character to choose from */
#define target_can_use                   0x7E0DBCu  /* u8: bit 0 magic points, bit 1 hit points or ability: the thing would do something; an unused routine takes the bits as sound effects asked for */
#define effect_kind                      0x7E0DBDu  /* u8: what is done: bit 7 hit points, 6 magic points, 3 for all; or which ability rises */
#define target_row                       0x7E0DBEu  /* u16: row of the character it is for */
#define effect_strength                  0x7E0DBFu  /* u8: strength of the healing; bit 7: always the same */
#define effect_amount                    0x7E0DC0u  /* u8: how many times the strength; bit 6 everything, bit 7 less instead of more */
#define help_line_place                  0x7E0DC1u  /* u16: place in the line of tiles of a drawn text; in the American version where the line begins */
#define help_tiles_shown                 0x7E0DC3u  /* u16: tiles or letters of the line that are entered already */
#define help_line                        0x7E0DC5u  /* u16: the line of the tile map a drawn text goes to */
#define help_tile                        0x7E0DC7u  /* u16: the next tile of a drawn text, as a tile word */
#define help_speed                       0x7E0DC9u  /* u16: letters drawn in a frame */
#define help_line_target                 0x7E0DCCu  /* u16: where in video memory the line goes */
#define setting_name_text                0x7E0DCEu  /* u8: the text with the name of the setting under the cursor */
#define setting_choice_text              0x7E0DCFu  /* u8: the text with what its present choice means */
#define help_line_bytes                  0x7E0DD0u  /* u16: length of the line in bytes */
#define help_dots_or_list_rows           0x7E0DD2u  /* u16: dots of the help line that are entered already; Japanese version: rows of a list on the screen */
#define list_top_jp                      0x7E0DD3u  /* u8: Japanese version: first row shown */
#define help_target_or_list_last_top     0x7E0DD4u  /* u16: where in video memory the drawn letters of the help line go; Japanese version: the last row of a list that can be the first shown */
#define list_first_cursor_jp             0x7E0DD5u  /* u8: Japanese version: the cursor's place of the first row */
#define help_letters_or_list_last_cursor 0x7E0DD6u  /* u16: where the drawn letters of the help line are in work RAM; Japanese version: the cursor's place of a list's last row */
#define list_rows_shown                  0x7E0DD8u  /* u8: rows of a list on the screen */
#define list_top                         0x7E0DD9u  /* u8: first row shown */
#define list_last_top                    0x7E0DDAu  /* u8: the last row that can be the first shown */
#define list_first_cursor                0x7E0DDBu  /* u8: the cursor's place of the first row */
#define list_last_cursor                 0x7E0DDCu  /* u8: the cursor's place of the last row */
#define row_first_object                 0x7E0E00u  /* u8: the object drawn first in each row of the screen, bit 7: none; every second byte */
#define star_depths                      0x7E0E00u  /* u8[512]: each star's depth, in the first of its 4 bytes */
#define object_row_state                 0x7E0E01u  /* u8: bit 7: the object is in no row's list; every second byte */
#define object_before_in_row             0x7E0E80u  /* u8: the object before each one in its row's list, bit 7: none; every second byte */
#define object_after_in_row              0x7E0E81u  /* u8: the object after each one in its row's list, bit 7: none; every second byte */
#define name_last_letter                 0x7E0EFFu  /* u8: read with the length of the name: its last letter */
#define object_on_screen                 0x7E0F00u  /* u8: not 0: the object is on the screen; every second byte */
#define screen_work                      0x7E0F00u  /* u8[98]: each screen's own work: techniques listed, new button layout, the place chosen first, the name entered, what can be worn, the item chosen */
#define exchange_second_place            0x7E0F01u  /* u8: the place chosen second for the exchange; on the settings screen the button of the second action */
#define object_pose                      0x7E0F01u  /* u8: number of the pose each object has; every second byte */
#define order_screen_places              0x7E0F02u  /* u8[9]: the places of the screen for the order: bit 7 nobody, bit 6 has to stay, else the place in the party */
#define name_length_or_button            0x7E0F06u  /* u16: letters of the name entered so far; on the settings screen the button of the action before the last */
#define last_action_button               0x7E0F07u  /* u8: on the settings screen the button of the last action */
#define name_letter_column               0x7E0F08u  /* u8: column of the letter under the cursor */
#define settings_shown_or_letter_row     0x7E0F09u  /* u8[10]: the ten settings as their marks are drawn; when a name is entered the row of the letter */
#define setting_shown_or_letter_line     0x7E0F0Au  /* u16: mark of the second setting; when a name is entered the cursor's line in 256ths */
#define setting_shown_or_movable_active  0x7E0F0Bu  /* u8: mark of the third setting; on the screen for the order how many active members can be moved */
#define setting_shown_or_movable_reserve 0x7E0F0Cu  /* u16: mark of the fourth setting; how many of the reserve can be moved; where the entered name belongs */
#define gauge_chosen_or_order_place      0x7E0F0Du  /* u8: not 0: the gauge is being set; on the screen for the order the place under the cursor */
#define speed_chosen_or_song_before      0x7E0F0Eu  /* u8: not 0: a speed is being chosen; on the exchange screen the song that played */
#define colour_chosen_or_song_changed    0x7E0F0Fu  /* u8: not 0: the window colour is being chosen; on the exchange screen that the song was changed */
#define save_wave_place                  0x7E0F10u  /* u8: where in the sine table the waves of the save screen are */
#define save_wave_turns                  0x7E0F11u  /* u8: turns of the waves */
#define setting_shown_or_line_table      0x7E0F12u  /* u8[12]: mark of the last setting; on the exchange screen the line table that moves the picture */
#define tech_list_groups                 0x7E0F30u  /* u8[24]: the group of each technique in the list */
#define tech_first_cursor                0x7E0F48u  /* u8: the cursor's place in the list of techniques when it is opened */
#define techs_listed                     0x7E0F49u  /* u8: how many techniques are in the list */
#define tech_list_scroll                 0x7E0F4Au  /* u8: first technique of the list that is shown */
#define tech_chosen                      0x7E0F4Cu  /* u8: number of the technique under the cursor */
#define tech_user_row                    0x7E0F4Du  /* u8: row of the character who uses it */
#define tech_second_user                 0x7E0F4Eu  /* u8: set to $FF, nobody, for a technique of one character */
#define tech_cost                        0x7E0F4Fu  /* u8: what it costs in magic points */
#define tech_partners                    0x7E0F51u  /* u16: the second and third who take part in the technique */
#define numbers_shown_count              0x7E0F53u  /* u16: figures that get a number */
#define number_figure_line               0x7E0F57u  /* u8: line of the figure a number is over; two bytes a figure */
#define number_figure_column             0x7E0F58u  /* u8: column of that figure */
#define number_kinds                     0x7E0F5Du  /* u16: which numbers are there: bit 0 hit points, bit 1 magic points */
#define number_height_step               0x7E0F60u  /* u8: where in the list of heights the numbers are */
#define number_last_digit                0x7E0F61u  /* u16: number of a number's first digit, 3 or 1 */
#define wearable_counts                  0x7E0F62u  /* u8[98]: how many there are of each thing that can be worn */
#define shown_hit_points                 0x7E0F63u  /* u16[3]: the hit points given back, three characters; then their digits */
#define shown_magic_points               0x7E0F69u  /* u16[3]: the same for the magic points */
#define tech_partner_techs               0x7E0F6Fu  /* u8[3]: the technique each of them uses for it */
#define tech_text_unread                 0x7E0F73u  /* u16: set to the address behind it when a technique is explained; nothing seen to read it */
#define object_depth_rule                0x7E0F80u  /* u8: how an object stands to the map in depth; bit 7: the tile it stands on decides */
#define object_palette                   0x7E0F81u  /* u8: palette bits of each object's sprites; every second byte */
#define member_last_scroll               0x7E0FC4u  /* u8: how far the characters can be scrolled */
#define equipment_place_before           0x7E0FC5u  /* u8: the place on the equipment screen in the last frame */
#define wearable_count                   0x7E0FC6u  /* u8: how many things are in the list */
#define wearable_scroll                  0x7E0FC8u  /* u8[2]: first row of the list that is shown */
#define object_script_delay              0x7E1000u  /* u8: frames from one turn of an object's script to the next; bit 7: the script is switched off */
#define shop_wares                       0x7E1000u  /* u8[32]: what the shop sells, 0 for none */
#define object_script_countdown          0x7E1001u  /* u8: frames still to go until the object's script has its next turn */
#define shop_wares_owned                 0x7E1020u  /* u8[32]: how many of each ware the party has */
#define buy_cursor                       0x7E1040u  /* u8: the cursor's place in the list of wares */
#define buy_scroll                       0x7E1041u  /* u8: first ware shown */
#define sell_cursor                      0x7E1042u  /* u8: the cursor's place in the list of things to sell */
#define sell_scroll                      0x7E1043u  /* u8: first thing to sell that is shown */
#define trade_sum                        0x7E1044u  /* u24: what the chosen pieces cost or bring */
#define piece_price                      0x7E1047u  /* u16: what one piece costs or brings */
#define sell_count                       0x7E1049u  /* u8: how many things can be sold */
#define ware_count                       0x7E104Au  /* u8: how many wares there are */
#define shop_members                     0x7E104Du  /* u8[9]: the characters the shop shows */
#define shop_member_wears                0x7E1056u  /* u8[9]: 1 for each who wears the item already */
#define object_script_next               0x7E1080u  /* u8: object after this one in the queue for a turn of its script; bit 7: none */
#define object_queue_next                0x7E1081u  /* u8: object after this one in the queue for new pictures; bit 7: none; every second byte */
#define object_type                      0x7E1100u  /* u8: type of each object; bit 7: not there; every second byte */
#define object_kind                      0x7E1101u  /* u8: which character, person or enemy each object is; every second byte */
#define object_script_position           0x7E1180u  /* u16[64]: where each object's script goes on */
#define battler_sprites                  0x7E11B0u  /* u8[176]: four sprites of four bytes for each of the eleven battlers */
#define object_tiles_bank                0x7E1200u  /* u8: bank of each object's tiles; every second byte */
#define object_size                      0x7E1201u  /* u8: low two bits: 4, 8, 12 or 24 sprites; every second byte */
#define object_tiles_address             0x7E1280u  /* u16[64]: address of each object's tiles */
#define object_poses_bank                0x7E1300u  /* u8: bank of each object's poses; every second byte */
#define object_fixed_pose                0x7E1301u  /* u8: pose of an object that holds one; every second byte */
#define object_poses_address             0x7E1380u  /* u16[64]: address of each object's poses */
#define object_colours_address           0x7E1400u  /* u16[64]: where in the ROM each object's colours lie */
#define scene_buffer_two                 0x7E1400u  /* u8[2048]: each scene's own: the whirl's turned tile map; the scaler's settings for the player's bike; the flight's scrolls */
#define flight_scroll_y                  0x7E1402u  /* u16: the ground's scroll down, as worked out */
#define line_scroll_ground_x             0x7E1404u  /* u16: what the line transfers read: the ground's scroll across */
#define line_scroll_ground_y             0x7E1406u  /* u8[2]: what the line transfers read: the ground's scroll down */
#define flight_centre_x                  0x7E1408u  /* u16: the column the ground turns about */
#define flight_centre_y                  0x7E140Au  /* u16: the line the ground turns about */
#define line_scroll_sky_x                0x7E140Cu  /* u16: what the line transfers read: the sky's scroll across */
#define rival_request_or_sky_scroll_y    0x7E140Eu  /* u16[7]: the race: the scaler's settings for the rival's bike; the flight: the sky's scroll down, read by the line transfers */
#define flight_offset_x                  0x7E1410u  /* u16: from the view's place to where it turns about, across */
#define flight_offset_y                  0x7E1412u  /* u16: from the view's place to where it turns about, down */
#define roll_line                        0x7E1414u  /* u8[32]: the staff roll's next line, a tile a byte */
#define road_scroll                      0x7E141Cu  /* u16[4]: the scroll of the road's two parts as worked out: across, down, across, down */
#define road_scroll_shown                0x7E1424u  /* u16[4]: the same as the line table reads them */
#define road_centre_x                    0x7E142Cu  /* u16: the column the road turns about */
#define road_centre_y                    0x7E142Eu  /* u16: the line the road turns about */
#define far_layer_x                      0x7E1430u  /* u16: scroll across of the farthest layer */
#define near_layer_x                     0x7E1434u  /* u16: scroll across of the nearer layer */
#define near_layer_y                     0x7E1436u  /* u16: scroll down of the nearer layer */
#define backdrop_base                    0x7E143Eu  /* u16: what the backdrop's scroll starts from */
#define view_offset_x                    0x7E1440u  /* u16: how far the point looked at is off, across */
#define view_offset_y                    0x7E1442u  /* u16: how far the point looked at is off, down */
#define rival_gone                       0x7E1444u  /* u16: set when the rival is out of the picture for good */
#define road_line_of_depth               0x7E1446u  /* u8[256]: the road line for each depth, 0 where it is not found yet */
#define object_facing_list_size          0x7E1480u  /* u16[64]: bytes of the lists of poses for one way of facing */
#define object_pose_lists                0x7E1500u  /* u16[64]: address of the lists of poses of each object's animations */
#define old_dialogue_shades_one          0x7E1530u  /* u8[200]: where the older routine puts the shades of the dialogue window's ground, set one */
#define battle_item_list                 0x7E1580u  /* u8[1280]: the item menu of the battle: 256 entries of 5 bytes, the item and its count at the fourth */
#define held_items                       0x7E1580u  /* u8[1280]: the party's items: five bytes each, the kind first and the count in the fourth */
#define object_pose_times                0x7E1580u  /* u16[64]: address of the lists of times of each object's animations */
#define old_dialogue_shades_two          0x7E15F8u  /* u8[200]: the same, set two */
#define object_facing                    0x7E1600u  /* u8: the way each object faces, 0 to 3; every second byte */
#define object_pose_ticks                0x7E1601u  /* u8: frames the present pose still stands; every second byte */
#define member_part_techs                0x7E1607u  /* u8: read with 64 times the character and the number of a dual or triple technique: his own technique it needs */
#define group_tech_needs                 0x7E1640u  /* u8[448]: for each character, 64 bytes: his technique that each pair's and triple's one needs */
#define object_animation                 0x7E1680u  /* u8: number of each object's animation; every second byte */
#define object_animation_step            0x7E1681u  /* u8: step of each object's animation; every second byte */
#define object_sprite_list               0x7E1700u  /* u16[64]: where each object's sprites start in the sprite lists */
#define object_animation_kind            0x7E1780u  /* u8: 0 and 1: goes round; 2: a number of times; 3: one fixed pose; every second byte */
#define object_counted_animation         0x7E1781u  /* u8: animation that is played a number of times; every second byte */
#define figure_slot_character            0x7E1800u  /* u8: in a figure's slot: the character, FF hex for none */
#define object_map_x                     0x7E1800u  /* u16[64]: place of each object on the map across: the high byte is the tile */
#define figure_slot_list                 0x7E1801u  /* u8: in a figure's slot: which list of figures, 0 the characters */
#define object_map_column                0x7E1801u  /* u8: tile column each object stands on */
#define figure_slot_width                0x7E1802u  /* u8: in a figure's slot: four sprites for each one of these */
#define figure_slot_picture_shown        0x7E1803u  /* u8: in a figure's slot: the picture whose tiles are in video memory */
#define figure_slot_tiles                0x7E1804u  /* u24: in a figure's slot: where its tiles are */
#define figure_slot_layouts              0x7E1807u  /* u24: in a figure's slot: how a picture is put together of them */
#define figure_slot_movements            0x7E180Au  /* u16: in a figure's slot: the pictures of its movements */
#define figure_slot_durations            0x7E180Cu  /* u16: in a figure's slot: the frames each lasts */
#define figure_place                     0x7E180Eu  /* u16: in a figure's slot: its place on the screen */
#define figure_pose                      0x7E1811u  /* u8: in a figure's slot: the pose wanted */
#define figure_slot_movement_shown       0x7E1812u  /* u8: in a figure's slot: the movement it is in */
#define figure_slot_frames_left          0x7E1813u  /* u8: in a figure's slot: frames the picture still stays */
#define figure_slot_turn_bytes           0x7E1814u  /* u16: in a figure's slot: bytes of the movements for one direction */
#define figure_slot_step                 0x7E1816u  /* u8: in a figure's slot: the step of the movement */
#define figure_slot_direction            0x7E1817u  /* u8: in a figure's slot: the way it looks */
#define figure_hidden                    0x7E1818u  /* u8: in a figure's slot: not 0, it is not drawn */
#define figure_slot_first_tile           0x7E1819u  /* u8: in a figure's slot: its first tile in video memory; the second byte has palette and priority */
#define figure_colours                   0x7E181Au  /* u16: in a figure's slot: its palette */
#define figure_slot_steps                0x7E181Bu  /* u24: in a figure's slot: the pictures of the present movement */
#define figure_slot_step_times           0x7E181Eu  /* u24: in a figure's slot: how long each of them stays */
#define figure_slot_step_after           0x7E1821u  /* u8: in a figure's slot: the step to go on from after a movement done once */
#define figure_slot_sprite_places        0x7E1822u  /* u8[30]: in a figure's slot: where each sprite stands, across and down; the first word is also a length for a moment */
#define figure_slots_after_first         0x7E1840u  /* u8[512]: the eight slots after the first one */
#define object_map_y                     0x7E1880u  /* u16[64]: place of each object on the map down: the high byte is the tile */
#define object_map_row                   0x7E1881u  /* u8: tile row each object stands on */
#define object_step_x                    0x7E1900u  /* u16[64]: how far each object goes across in a frame, in 16ths of a dot, with a sign; a byte unless it jumps */
#define object_step_x_high               0x7E1901u  /* u8: the same step's upper byte */
#define last_order_figure                0x7E1980u  /* u8: the last figure slot of the screen for the order */
#define object_step_y                    0x7E1980u  /* u16[64]: how far each object goes down in a frame, in 16ths of a dot, with a sign; a byte unless it jumps */
#define object_step_y_high               0x7E1981u  /* u8: the same step's upper byte */
#define last_order_figure_pose           0x7E1991u  /* u8: its pose */
#define last_order_figure_hidden         0x7E1998u  /* u8: whether it is not drawn */
#define casting_figure                   0x7E19C0u  /* u8: the figure of the one who uses a technique */
#define casting_figure_kind              0x7E19C1u  /* u8: which list the figure under the cursor or the one who uses a technique is from */
#define casting_figure_place             0x7E19CEu  /* u16: his place on the screen */
#define casting_figure_pose              0x7E19D1u  /* u8: his pose */
#define casting_figure_hidden            0x7E19D8u  /* u8: not 0: he is not drawn */
#define casting_figure_colours           0x7E19DAu  /* u8: his palette */
#define casting_figure_picture           0x7E19E1u  /* u8: the picture the pose is held at */
#define object_speed                     0x7E1A00u  /* u8: how fast each object walks */
#define object_steps_left                0x7E1A01u  /* u8: frames the object's present step still goes on */
#define tech_figure_hidden               0x7E1A18u  /* u8: the same mark for the last figure */
#define battle_tech_records              0x7E1A80u  /* u8[455]: the known techs: records of 7 bytes with the tech or $FF first, then flags, costs and partners; those of one member come first */
#define object_command_under_way         0x7E1A80u  /* u8: not 0: a movement command of the object's script has begun and goes on */
#define technique_menu_records           0x7E1A80u  /* u8[420]: records of the party's techniques for the menu, 7 bytes each */
#define object_drawing_state             0x7E1A81u  /* u8: 1 and up: the object is drawn; 0 or bit 7: it is not; every second byte */
#define double_tech_records              0x7E1AC6u  /* u8[56]: known double techs: records of 7 bytes */
#define triple_tech_records              0x7E1AFEu  /* u8[7]: known triple tech: a record of 7 bytes */
#define object_sprite_state              0x7E1B00u  /* u8: parts of the new picture that are made; bit 7: there is a sprite list to show; every second byte */
#define object_solidity                  0x7E1B01u  /* u8: what of an object is in others' way; bit 0: it is solid */
#define world_chance_place               0x7E1B30u  /* u8: where in the table of chance numbers the next one is read */
#define world_chance_spare               0x7E1B31u  /* u8: set to 0 with the place in the chance numbers; nothing else uses it here */
#define world_exit_found                 0x7E1B32u  /* u16: entry of the exit underfoot, negative if none */
#define world_event_found                0x7E1B34u  /* u16: entry of the event underfoot, negative if none */
#define world_mark_found                 0x7E1B36u  /* u16: entry of the third kind of mark underfoot, negative if none */
#define world_exit_count                 0x7E1B38u  /* u8: how many exits the world has */
#define world_event_count                0x7E1B39u  /* u8: how many places of the world start an event */
#define world_mark_count                 0x7E1B3Au  /* u8: how many places of the third kind the world has */
#define world_walker_scripts             0x7E1B3Bu  /* u16[3]: the scripts a world script has given the leader and the followers, 0 none yet */
#define world_last_character_script      0x7E1B41u  /* u16: the script a world script has given the last of the characters, in the party or not */
#define world_event_over                 0x7E1B43u  /* u8: the event's script is over and the pad leads again */
#define world_found_signs                0x7E1B44u  /* u8: what is underfoot: bit 0 an exit, 1 a mark, 2 an event */
#define world_event_script               0x7E1B45u  /* u16: address of the event's script */
#define world_event_script_high          0x7E1B46u  /* u8: high byte of the event's script */
#define world_mark_value                 0x7E1B47u  /* u8: the byte the third kind of mark underfoot holds */
#define world_era_map_closing            0x7E1B48u  /* u8: not 0: the era's map is being closed and its marks end */
#define world_place_name                 0x7E1B58u  /* u8: number of the place's name to show, 0 none */
#define world_place_name_again           0x7E1B59u  /* u8: the name is to be drawn anew */
#define world_trail_at                   0x7E1B5Au  /* u8: where the trail goes on, times 2 */
#define world_trail_x                    0x7E1B5Bu  /* u16[16]: x of the last sixteen tiles the leader stood on */
#define world_trail_y                    0x7E1B7Bu  /* u16[16]: y of the last sixteen tiles the leader stood on */
#define object_jumps                     0x7E1B80u  /* u8: not 0: the object jumps or falls, so its walk needs no free tile */
#define object_fall                      0x7E1B81u  /* u8: added to a jumping object's step down every frame; every second byte */
#define world_region_songs               0x7E1B9Bu  /* u8[11]: the song of each region of the world */
#define world_party_kept                 0x7E1BA3u  /* u8[3]: the party's three members, kept for a while */
#define world_story_point                0x7E1BA6u  /* u8: how far the story has come, copied when the world map starts */
#define world_event_flags                0x7E1BA7u  /* u8[16]: copy of the event flags that the world's scripts look at */
#define world_story_number_bits          0x7E1BA9u  /* u8: copy of a story byte whose bits 2 to 5 are a number scripts ask for */
#define world_era_name_known             0x7E1BADu  /* u8: copy of a story byte; bit 0: the second world's name is known */
#define epoch_dial_era                   0x7E1BB7u  /* u8: the era the dial's needle rests on */
#define epoch_needle_corners             0x7E1BB8u  /* u8[6]: the needle's three corners, a byte across and a byte down each */
#define epoch_needle_side_runs           0x7E1BC4u  /* u16[3]: for each side of the needle: not 0 while the line drawn meets it */
#define epoch_needle_side_step           0x7E1BCAu  /* u16[3]: for each side: its step across from line to line, 8.8 bits */
#define epoch_needle_side_top            0x7E1BD0u  /* u16[3]: for each side: its first line, in the high byte */
#define epoch_needle_side_bottom         0x7E1BD6u  /* u16[3]: for each side: its last line, in the high byte */
#define epoch_needle_side_across         0x7E1BDCu  /* u16[3]: for each side: where it is across, 8.8 bits */
#define epoch_needle_side_lines          0x7E1BE2u  /* u16[3]: for each side: lines left */
#define world_sound_order                0x7E1BE8u  /* u8: what the sound program is asked to do */
#define world_sound_order_song           0x7E1BE9u  /* u8: the song or sound of the order */
#define world_sound_order_volume         0x7E1BEAu  /* u8: the volume of the order */
#define world_sound_order_balance        0x7E1BEBu  /* u8: the balance between left and right of the order */
#define world_sound_waiting              0x7E1BECu  /* u8: 1 a sound order waits, 255 it is just being handed over, 0 none */
#define world_sound_order_rank           0x7E1BEDu  /* u8: how important the order is, against the one still waiting */
#define world_sound_waiting_rank         0x7E1BEEu  /* u8: how important the waiting sound order is */
#define world_epoch_is_up                0x7E1BEFu  /* u8: the Epoch is up in the air */
#define world_dactyl_is_up               0x7E1BF0u  /* u8: the leader's Dactyl is up in the air */
#define world_moved_x                    0x7E1BF1u  /* u16: pixels the party moved across this frame, for effects that go along */
#define world_moved_y                    0x7E1BF3u  /* u16: pixels the party moved down this frame, for effects that go along */
#define world_line_lists_shown           0x7E1BF5u  /* u16: which of two lists the picture is made from: bit 0 the needle or the tilted ground, another for the ripple */
#define world_screen_fades               0x7E1BF6u  /* u8: which way the screen is fading: a bit for dark, a bit for light */
#define world_step_flag                  0x7E1BF7u  /* u8: set to 0 at every step; no reader found */
#define figure_tiles                     0x7E1C00u  /* u8[512]: the tiles of a figure's new picture */
#define object_script_level              0x7E1C00u  /* u8: level of the function the object's script is at, 0 the most urgent; 7: nothing running */
#define object_functions_off             0x7E1C01u  /* u8: not 0: the object can be neither talked to nor called */
#define party_equipment                  0x7E1C48u  /* u8[15]: five bytes for each member: the weapon first, in the form of the item menu's list */
#define picture_pointers                 0x7E1C57u  /* u24[11]: where each battler's pictures lie */
#define picture_list_pointers            0x7E1C78u  /* u24[11]: where the list of each battler's picture parts lies */
#define object_move_switches             0x7E1C80u  /* u8: what may stop an object when it walks; bit 1: other solid objects do */
#define object_arrival_switches          0x7E1C81u  /* u8: how exactly an object's walks end; bit 0: in the middle of the tile */
#define battler_movement_pointers        0x7E1C99u  /* u24[11]: where the lists of each battler's animations lie: which picture at each step */
#define battler_duration_pointers        0x7E1CBAu  /* u24[11]: where the lists of the times of those steps lie */
#define tech_line_marks                  0x7E1CDBu  /* u8[20]: not 0: the hand can stop at this line of the tech list */
#define battle_field_places              0x7E1D00u  /* u8[256]: places and timers of all that moves on the battle field; also what the fighters' places are counted from by figure number, 12 bytes on */
#define scroll_command_state             0x7E1D00u  /* u8: a scripted scrolling: 0 none, 1 under way, more: arrived; first byte of the page of the map's layers, which is cleared as a whole */
#define scroll_goal_reached              0x7E1D01u  /* u8: bit 0: the goal's column is reached, bit 1: its row */
#define scroll_goal_column               0x7E1D02u  /* u8: column a scripted scrolling goes to, in units of 8 dots */
#define scroll_goal_row                  0x7E1D03u  /* u8: row a scripted scrolling goes to, in units of 8 dots */
#define place_exits_first                0x7E1D04u  /* u16: offset of the place's first exit */
#define chest_records_begin              0x7E1D06u  /* u16: offset of the first treasure of the game */
#define place_chests_begin               0x7E1D08u  /* u16: offset of the place's first treasure */
#define view_left                        0x7E1D0Au  /* u8: first column of the map in the picture, in units of 8 dots */
#define fighter_x                        0x7E1D0Cu  /* u8[11]: place across of each fighter: 3 of the party, 8 enemies */
#define view_right                       0x7E1D0Cu  /* u8: the column after the picture's last one, in units of 8 dots */
#define view_top                         0x7E1D0Eu  /* u8: first row of the map in the picture, in units of 8 dots */
#define view_bottom                      0x7E1D10u  /* u8: the row after the picture's last one, in units of 8 dots */
#define slow_view_left                   0x7E1D12u  /* u8: the same first column for a layer 2 that scrolls at half speed */
#define slow_view_right                  0x7E1D14u  /* u8: the same last column for a layer 2 that scrolls at half speed */
#define slow_view_top                    0x7E1D16u  /* u8: the same first row for a layer 2 that scrolls at half speed */
#define fighter_y_from_12                0x7E1D17u  /* u8: the figures' places down, counted from number 12 */
#define slow_view_bottom                 0x7E1D18u  /* u8: the same last row for a layer 2 that scrolls at half speed */
#define scroll_limit_left                0x7E1D1Au  /* u8: first tile column of the place that may be seen */
#define scroll_limit_right               0x7E1D1Bu  /* u8: last tile column of the place that may be seen */
#define scroll_limit_top                 0x7E1D1Cu  /* u8: first tile row of the place that may be seen */
#define scroll_limit_bottom              0x7E1D1Du  /* u8: last tile row of the place that may be seen */
#define layer1_column_mask               0x7E1D1Eu  /* u8: the width of layer 1 in tiles less 1; read with the row mask as one word */
#define layer1_row_mask                  0x7E1D1Fu  /* u8: the height of layer 1 in tiles less 1 */
#define layer2_column_mask               0x7E1D20u  /* u8: keeps a tile column inside layer 2 */
#define layer2_row_mask                  0x7E1D21u  /* u8: keeps a tile row inside layer 2 */
#define layer3_column_mask               0x7E1D22u  /* u8: keeps a tile column inside layer 3 */
#define fighter_y                        0x7E1D23u  /* u8[11]: place down of each fighter */
#define layer3_row_mask                  0x7E1D23u  /* u8: keeps a tile row inside layer 3 */
#define event_scroll_1_x                 0x7E1D24u  /* u16: speed a script gives layer 1, across, in 16ths of a pixel a frame; written with the speed down as one word */
#define event_scroll_1_y                 0x7E1D25u  /* u8: down */
#define event_scroll_2_x                 0x7E1D26u  /* u16: speed a script gives layer 2, across; written with the speed down as one word */
#define event_scroll_2_y                 0x7E1D27u  /* u8: down */
#define event_scroll_3_x                 0x7E1D28u  /* u16: speed a script gives layer 3, across; written with the speed down as one word */
#define event_scroll_3_y                 0x7E1D29u  /* u8: down */
#define ground_push_x                    0x7E1D2Au  /* u8: the push of the ground the leader stands on, across, in 16ths of a pixel a frame */
#define ground_push_y                    0x7E1D2Bu  /* u8: down */
#define pad_speed_x                      0x7E1D2Cu  /* u8: the speed the pad asks for, across */
#define pad_speed_y                      0x7E1D2Du  /* u8: down */
#define frame_step_x                     0x7E1D2Eu  /* u16: the frame's step, across, in 16ths of a pixel; a word while the walls are tested */
#define list_figure_x                    0x7E1D2Eu  /* u16: place across of the figure whose sprites are listed */
#define frame_step_x_high                0x7E1D2Fu  /* u8: its upper byte */
#define frame_step_y                     0x7E1D30u  /* u16: the frame's step, down */
#define list_figure_y                    0x7E1D30u  /* u16: place down of the figure whose sprites are listed, or the last entry of the sorted list */
#define frame_step_y_high                0x7E1D31u  /* u8: its upper byte */
#define leader_step_x                    0x7E1D32u  /* u8: what the leader itself goes in the frame, across */
#define list_sprite_x                    0x7E1D32u  /* u16: place across of the sprite being listed */
#define leader_step_y                    0x7E1D33u  /* u8: down */
#define leader_ground_marks              0x7E1D34u  /* u8: bit 2: the leader is on a ladder, bit 3: on ground that pushes */
#define list_sprites_left                0x7E1D34u  /* u8[2]: how many sprites of the figure are left, or the high bytes of a trail's place */
#define layers_drawn_whole               0x7E1D35u  /* u8: bit 1: layer 2, bit 2: layer 3 drifts or stands still by itself, so all of it is drawn at once and not strip by strip */
#define layers_on_their_own              0x7E1D36u  /* u8: bit 1: layer 2, bit 2: layer 3 does not go along with layer 1 */
#define list_attributes                  0x7E1D36u  /* u16: palette and priority bits for the sprites being listed */
#define layer2_drift_x                   0x7E1D37u  /* u8: layer 2's own movement, across, in 16ths of a pixel a frame */
#define layer2_drift_y                   0x7E1D38u  /* u8: down */
#define list_sprite_y                    0x7E1D38u  /* u16: place down of the sprite being listed */
#define layer3_drift_x                   0x7E1D39u  /* u8: layer 3's own movement, across */
#define list_in_front_from_12            0x7E1D39u  /* u8: which figures stand in front of all others, counted from number 12: bit 7 once that was drawn */
#define layer3_drift_y                   0x7E1D3Au  /* u8: layer 3's own movement, down */
#define list_offset_x                    0x7E1D3Au  /* u16: the figure's offset across as a word with its sign */
#define layer1_travel_x                  0x7E1D3Bu  /* u8: what layer 1 has to go, across; the rest under a pixel stays */
#define layer1_travel_y                  0x7E1D3Cu  /* u8: down */
#define list_offset_y                    0x7E1D3Cu  /* u16: the figure's offset down as a word with its sign */
#define layer2_travel_x                  0x7E1D3Du  /* u8: the same of layer 2, across */
#define layer2_travel_y                  0x7E1D3Eu  /* u8: down */
#define layer3_travel_x                  0x7E1D3Fu  /* u8: movement of layer 3 not yet made into whole pixels, across */
#define layer3_travel_y                  0x7E1D40u  /* u8: movement of layer 3 not yet made into whole pixels, down */
#define layer1_pixels_left               0x7E1D41u  /* u8: whole pixels layer 1's view goes to the left in the frame */
#define layer1_pixels_right              0x7E1D42u  /* u8: to the right */
#define list_offsets_place               0x7E1D42u  /* u16: where the sprite's offsets are in the table */
#define layer1_pixels_up                 0x7E1D43u  /* u8: up */
#define layer1_pixels_down               0x7E1D44u  /* u8: down */
#define layer2_pixels_left               0x7E1D45u  /* u8: layer 2's, to the left */
#define layer2_pixels_right              0x7E1D46u  /* u8: to the right */
#define layer2_pixels_up                 0x7E1D47u  /* u8: up */
#define layer2_pixels_down               0x7E1D48u  /* u8: down */
#define layer3_pixels_left               0x7E1D49u  /* u8: layer 3's, to the left */
#define layer3_pixels_right              0x7E1D4Au  /* u8: to the right */
#define layer3_pixels_up                 0x7E1D4Bu  /* u8: up */
#define layer3_pixels_down               0x7E1D4Cu  /* u8: down */
#define event_scroll_frames              0x7E1D4Du  /* u8: frames the layer speeds given by a script still last; 0 without end */
#define shake_x                          0x7E1D4Eu  /* u8: how far the shaking moves the picture now, across, in 16ths of a pixel */
#define shake_y                          0x7E1D4Fu  /* u8: how far the shaking moves the picture now, down, in 16ths of a pixel */
#define layer_scratch_word               0x7E1D50u  /* u16: for the moment: a byte of the map's settings, or a treasure's number */
#define layer_scratch_column             0x7E1D52u  /* u16: for the moment: a tile's column on the map, or the first word of a row in the tile map */
#define layer_scratch_row                0x7E1D54u  /* u8: for the moment: a tile's row on the map */
#define layer_scratch_row_high           0x7E1D55u  /* u8: the row reached while planes are filled */
#define layer_scratch_end                0x7E1D56u  /* u16: where a list of records ends; also the spot's height in its tile */
#define strip_column_or_ground_shape     0x7E1D58u  /* u8: first column of the strip to draw, in units of 8 dots; or the shape of the walls on the tile looked at */
#define strip_row_or_ground_properties   0x7E1D5Au  /* u8: first row of the strip to draw, in units of 8 dots; or the push, door mark and upper depth of the tile looked at */
#define strip_tiles_or_ground_heights    0x7E1D5Cu  /* u8: tiles of the strip still to draw; or the heights of the two grounds of the tile looked at, and lower depth */
#define strip_rest_or_ground_marks       0x7E1D5Eu  /* u16: rows still to draw, or the place of a row strip's third piece; or marks of the ground, bit 2 a ladder */
#define ground_shape_number              0x7E1D60u  /* u8: the shape's number less 2 */
#define strip_column_or_leader_test_x    0x7E1D62u  /* u16: column in the tile map where a strip starts; or the leader's place across while the walls are tested */
#define strip_row_or_leader_test_y       0x7E1D64u  /* u16: row in the tile map where a column strip starts; or the leader's place down while the walls are tested */
#define spot_x                           0x7E1D66u  /* u16: the spot being tested, across; also counts the pixels of a layer */
#define spot_column                      0x7E1D67u  /* u8: its tile's column */
#define spot_y                           0x7E1D68u  /* u16: the spot, down */
#define spot_row                         0x7E1D69u  /* u8: its tile's row */
#define strip_third_or_spot_height       0x7E1D6Au  /* u16: bytes of a row strip's third piece; or the height at the spot: 0 closed, 3 any */
#define strip_first_or_spot_apart        0x7E1D6Cu  /* u16: tiles, then bytes, of a strip's first piece; or not 0: the ground at the spot is open to all heights but 3 */
#define strip_second_or_spot_upper_depth 0x7E1D6Eu  /* u16: bytes of a strip's second piece; or the sprite priority of the upper part of who stands at the spot */
#define spot_lower_depth                 0x7E1D6Fu  /* u8: of the lower part */
#define door_spot_x                      0x7E1D70u  /* u16: the spot a tile ahead, up or down, where a door may be, across */
#define door_spot_column                 0x7E1D71u  /* u8: its tile's column */
#define door_spot_y                      0x7E1D72u  /* u16: down */
#define door_spot_row                    0x7E1D73u  /* u8: its tile's row */
#define figure_tile_bytes_from_12        0x7E1D73u  /* u8: bytes of sprite data of each figure's picture, counted from number 12 */
#define lower_edge_new                   0x7E1D74u  /* u8: a bit for each layer that needs a new row at the lower edge */
#define upper_edge_new                   0x7E1D75u  /* u8: at the upper edge */
#define right_edge_new                   0x7E1D76u  /* u8: a new column at the right edge */
#define left_edge_new                    0x7E1D77u  /* u8: at the left edge */
#define lower_rows_wanted                0x7E1D78u  /* u8: a bit for each layer whose new row at the bottom is to be sent; three more such bytes follow */
#define upper_rows_wanted                0x7E1D79u  /* u8: a bit for each layer whose new row at the top is to be sent */
#define right_columns_wanted             0x7E1D7Au  /* u8: a bit for each layer whose new column at the right is to be sent */
#define left_columns_wanted              0x7E1D7Bu  /* u8: a bit for each layer whose new column at the left is to be sent */
#define background_map_places            0x7E1D7Cu  /* u16[4]: places in video RAM of the maps of backgrounds 1, 2 and 3, then of the third one's other map */
#define bg1_map_page                     0x7E1D7Du  /* u8: where background 1's map lies in video memory (high byte) */
#define bg2_map_page                     0x7E1D7Fu  /* u8: where background 2's map lies in video memory (high byte) */
#define bg3_map_page                     0x7E1D81u  /* u8: where background 3's map lies in video memory (high byte) */
#define bg1_map_size                     0x7E1D84u  /* u8: size bits of background 1's map */
#define bg2_map_size                     0x7E1D85u  /* u8: size bits of background 2's map */
#define bg3_map_size                     0x7E1D86u  /* u8: size bits of background 3's map */
#define bg1_scroll_across                0x7E1D87u  /* u16: background 1's scroll position, across */
#define bg1_scroll_down                  0x7E1D89u  /* u16: background 1's scroll position, down */
#define sorted_heights                   0x7E1D8Au  /* u8[23]: height at which each listed figure stands, for sorting */
#define bg2_scroll_across                0x7E1D8Bu  /* u16: background 2's scroll position, across */
#define bg2_scroll_down                  0x7E1D8Du  /* u16: background 2's scroll position, down */
#define bg3_scroll_across                0x7E1D8Fu  /* u16: background 3's scroll position, across */
#define bg3_scroll_down                  0x7E1D91u  /* u16: background 3's scroll position, down */
#define layer1_pixel_x                   0x7E1D93u  /* u8: the pixel of a tile the view of layer 1 begins at, 0 to 15, across */
#define layer2_pixel_x                   0x7E1D94u  /* u8: the same of layer 2; 0 to 31 where it goes at half the speed */
#define layer3_pixel_x                   0x7E1D95u  /* u8: the same of layer 3 */
#define layer1_pixel_y                   0x7E1D96u  /* u8: of layer 1, down */
#define layer2_pixel_y                   0x7E1D97u  /* u8: of layer 2, down */
#define layer3_pixel_y                   0x7E1D98u  /* u8: of layer 3, down */
#define layer1_map_column                0x7E1D99u  /* u8: column of layer 1's tile map at the picture's left edge */
#define layer1_map_row                   0x7E1D9Au  /* u8: row of layer 1's tile map at the picture's upper edge */
#define layer2_map_corner                0x7E1D9Bu  /* u8[2]: column and row of layer 2's tile map at the picture's upper left corner */
#define layer3_map_corner                0x7E1D9Du  /* u8[2]: column and row of layer 3's tile map at the picture's upper left corner */
#define layer1_upper_row_places          0x7E1D9Fu  /* u16[3]: places in video RAM of the three pieces of layer 1's row strip at the top */
#define sorted_figures                   0x7E1DA1u  /* u8[23]: the listed figures from front to back, ended by $FF */
#define layer1_lower_row_places          0x7E1DA5u  /* u16[3]: the same for the row strip at the bottom */
#define layer1_left_column_places        0x7E1DABu  /* u16[2]: places in video RAM of the two pieces of layer 1's column strip at the left */
#define layer1_right_column_place        0x7E1DAFu  /* u16: place in video RAM of the first piece of layer 1's column strip at the right */
#define layer1_right_column_rest_place   0x7E1DB1u  /* u16: place of its second piece */
#define layer2_upper_row_places          0x7E1DB3u  /* u16[3]: places in video RAM of the three pieces of layer 2's row strip at the top */
#define layer2_lower_row_places          0x7E1DB9u  /* u16[3]: the same for the row strip at the bottom */
#define layer2_left_column_places        0x7E1DBFu  /* u16[2]: places in video RAM of the two pieces of layer 2's column strip at the left */
#define layer2_right_column_places       0x7E1DC3u  /* u16[2]: places in video RAM of the two pieces of layer 2's column strip at the right */
#define sorted_place                     0x7E1DC3u  /* u16: which entry of the sorted list is being drawn */
#define list_figure                      0x7E1DC5u  /* u16: the figure being drawn, 12 to 22 */
#define layer3_upper_row_places          0x7E1DC7u  /* u16[3]: places in video RAM of the three pieces of layer 3's row strip at the top */
#define list_figure_bytes                0x7E1DC7u  /* u16: bytes of sprite data its picture takes */
#define list_next_sprite                 0x7E1DC9u  /* u16: place of the next free sprite in the sprite table */
#define trail_figure                     0x7E1DCBu  /* u16: the figure whose trail is being drawn */
#define layer3_lower_row_places          0x7E1DCDu  /* u16[3]: the same for the row strip at the bottom */
#define list_groups                      0x7E1DCDu  /* u16: how many groups of four sprites are to be copied */
#define layer3_left_column_places        0x7E1DD3u  /* u16[2]: places in video RAM of the two pieces of layer 3's column strip at the left */
#define layer3_right_column_places       0x7E1DD7u  /* u16[2]: places in video RAM of the two pieces of layer 3's column strip at the right */
#define layer1_row_lengths               0x7E1DDBu  /* u16[3]: bytes of the three pieces of layer 1's row strips */
#define layer1_column_length             0x7E1DE1u  /* u16: bytes of the first piece of layer 1's column strips */
#define layer1_column_rest_length        0x7E1DE3u  /* u16: bytes of the second piece of layer 1's column strips */
#define layer2_row_lengths               0x7E1DE5u  /* u16[3]: bytes of the three pieces of layer 2's row strips */
#define layer2_column_lengths            0x7E1DEBu  /* u16[2]: bytes of the two pieces of layer 2's column strips */
#define layer3_row_lengths               0x7E1DEFu  /* u16[3]: bytes of the three pieces of layer 3's row strips */
#define layer3_column_lengths            0x7E1DF5u  /* u16[2]: bytes of the two pieces of layer 3's column strips */
#define bg3_waves                        0x7E1DF9u  /* u8[2]: not 0: background 3 waves */
#define layer3_wave_line                 0x7E1DFBu  /* u8: line layer 3's wave begins with: goes on by one each frame, and along with the layer's scrolling down */
#define bg2_waves                        0x7E1DFDu  /* u8[2]: not 0: background 2 waves */
#define interrupted_stack                0x7E1DFEu  /* u16: stack pointer when the vertical blank came */
#define circle_scene_count               0x7E1DFFu  /* u8: frames left in the present part of the circle that stops everything */
#define sound_command                    0x7E1E00u  /* u8: the order to the sound program */
#define sound_value_1                    0x7E1E01u  /* u8: the order's first number */
#define sound_value_2                    0x7E1E02u  /* u8: the order's second number */
#define sound_value_3                    0x7E1E03u  /* u8: the order's third number */
#define sound_song_low_byte              0x7E1E04u  /* u8: the byte below the song's number, read with it to have it 256 times */
#define sound_song_loading               0x7E1E05u  /* u8: the song being loaded; E0 hex when none is, and only then requests are taken */
#define sound_unread_flag                0x7E1E0Au  /* u8: cleared before samples are sent; nothing found reads it */
#define sound_length_scratch             0x7E1E0Cu  /* u16: for the moment: length of a piece of data, or a place in the lists of samples */
#define sound_song_list_end              0x7E1E0Eu  /* u16: where the song's list of samples ends in its table */
#define song_change_mark                 0x7E1E10u  /* u8: for the sound program: 0 or all bits set when the field changes to and from the battle's song */
#define sound_effect_set                 0x7E1E10u  /* u8: which set of effects is wanted: 0 or 1 */
#define sound_effect_set_loaded          0x7E1E11u  /* u8: which set of effects the sound program has */
#define sound_data_pointer               0x7E1E12u  /* u16: pointer to the data being sent, low word; also where the next word of a list goes */
#define sound_data_bank                  0x7E1E14u  /* u16: its bank; also where the next missing sample is noted */
#define sound_slot                       0x7E1E1Cu  /* u16: the slot the sample being sent gets */
#define sound_missing_place              0x7E1E1Eu  /* u16: how far the list of missing samples is done */
#define sound_slot_samples               0x7E1E20u  /* u16[16]: the samples in the sound processor's memory by number, 0 for none */
#define sound_slot_lengths               0x7E1E40u  /* u16[16]: their lengths */
#define sound_slot_places                0x7E1E60u  /* u16[17]: where each begins there; the next slot's is where it ends */
#define sound_index_scratch              0x7E1E82u  /* u16: for the moment: a song's or sample's number while its entry is worked out */
#define sound_step_count                 0x7E1E84u  /* u8: the count that goes with the next step of a transfer */
#define sound_block_kind                 0x7E1E86u  /* u8: kind of the block that is opened */
#define sound_echo_delay                 0x7E1EF0u  /* u8: echo delay in steps of 16 ms */
#define sound_echo_delay_high            0x7E1EF1u  /* u8: cleared at the start; nothing found reads it */
#define sound_sample_limit               0x7E1EF2u  /* u8: high byte of where the echo buffer begins, the end of the room for samples */
#define sound_effects_overwritten        0x7E1EF3u  /* u8: not 0: the effects must be sent again after the song */
#define sound_first_free                 0x7E1EF6u  /* u16: first free byte behind the samples */
#define sound_song_samples_start         0x7E1EF8u  /* u16: where the samples of songs begin */
#define sound_unread_byte                0x7E1EFAu  /* u8: cleared at the start; nothing found reads it */
#define sound_home_bank                  0x7E1EFBu  /* u8: bank of the sound data, set at the start; nothing found reads it */
#define sound_first_sample_slot          0x7E1EFCu  /* u16: slot of the song's first sample, the one that can be exchanged */
#define sound_needed_samples             0x7E1F00u  /* u16[16]: the samples the song needs, by number */
#define sound_missing_samples            0x7E1F20u  /* u16[16]: those of them that are not there yet */
#define sound_directory                  0x7E1F80u  /* u16[32]: the song's part of the sample directory: where each begins and where it goes on after its end */
#define screen_palettes                  0x7E2000u  /* u8[512]: the colours as they should be; fades and flashes work from them */
#define window_colours                   0x7E2002u  /* u16[8]: colours of the dialogue window, palette 0 without its first */
#define window_dark_grey                 0x7E2012u  /* u16: a fixed dark grey of the dialogue window */
#define window_middle_grey               0x7E2014u  /* u16: a fixed grey of the dialogue window */
#define window_light_grey                0x7E2016u  /* u16: a fixed light grey of the dialogue window */
#define place_colours                    0x7E2022u  /* u16[111]: the background's colours of the present place: palettes 1 to 7 without their first */
#define effect_colours                   0x7E2030u  /* u8[16]: eight colours a screen effect borrows, as they should be */
#define sprite_palettes                  0x7E2100u  /* u8[256]: the sprites' half of the colours as they should be */
#define object_colours                   0x7E2102u  /* u16[127]: the sprites' colours: eight palettes without their first */
#define party_weapon_colours             0x7E21BAu  /* u8[96]: colours for each of the party by the weapon, 32 bytes apart */
#define text_colour_kept                 0x7E21E2u  /* u16: a colour of the sprites in the set that is kept */
#define shown_palettes                   0x7E2200u  /* u8[512]: the colours as effects change them: sent every frame */
#define effect_colours_shown             0x7E2230u  /* u8[16]: the borrowed colours as they are shown */
#define shown_sprite_palettes            0x7E2300u  /* u8[256]: the sprites' half of the colours as effects change them */
#define sprite_shades                    0x7E2300u  /* u16[4]: the first four colours of the sprites, as sent */
#define text_colour_sent                 0x7E23E2u  /* u16: a colour of the sprites in the set that is sent */
#define bag_items                        0x7E2400u  /* u8[256]: the bag: the item in each place, 0 for none */
#define bag_counts                       0x7E2500u  /* u8[256]: the bag: how many of it */
#define member_records                   0x7E2600u  /* u8[560]: the seven characters' records, 80 bytes each */
#define character_hit_points             0x7E2603u  /* u16: hit points in the first character's record */
#define accessory_worn_base              0x7E27A9u  /* u8: marks for the special accessories worn, counted from the item number */
#define techniques_counted               0x7E2830u  /* u8[7]: how many techniques each character knows */
#define techs_known                      0x7E2837u  /* u8[37]: techniques learnt: a byte for each character, pair and triple, bit 7 the first */
#define group_techs_known                0x7E283Eu  /* u8[24]: techniques learnt together: a byte for each pair and three, bit 7 the first */
#define accessories_worn                 0x7E2857u  /* u8[5]: which of the special accessories somebody wears, bit 7 */
#define battle_without_spoils            0x7E2880u  /* u8: not 0: the battle gives no money, experience or items */
#define marching_order_word              0x7E297Fu  /* u8: the byte before the marching order, read with a place to have it 256 times */
#define party_members                    0x7E2980u  /* u8[9]: the characters of the party: leader, second and third, then those who wait; bit 7: nobody */
#define battle_setup_flags               0x7E2989u  /* u8: how the field wants the battle: bit 2 leaves the party's squares free */
#define game_settings                    0x7E2990u  /* u8[3]: the player's settings in three bytes: battle speed in the low three bits, window kind, cursor memory */
#define message_settings                 0x7E2991u  /* u8: player's settings: message speed in bits 3 to 5 */
#define window_design                    0x7E2991u  /* u8: design of the windows the player has chosen, low three bits */
#define button_settings                  0x7E2993u  /* u8[8]: which button does each of the eight actions */
#define times_saved                      0x7E299Cu  /* u16: how often the game was saved */
#define rounds_finished                  0x7E299Eu  /* u8: how often the game was played to its end */
#define game_begun                       0x7E299Fu  /* u8: 0 until the first name of a new game is entered */
#define fixed_orders_number              0x7E29ACu  /* u8: which table of ready orders a battle with given orders begins with */
#define draw_place_between_battles       0x7E29ADu  /* u8: where the table of random numbers is read on in the next battle */
#define new_game_number                  0x7E29ADu  /* u8: the frame count when the game was begun */
#define song_playing                     0x7E29AEu  /* u8: the song that plays */
#define members_joined                   0x7E29AFu  /* u8: a bit for each character who has joined, bit 7 the first */
#define battle_party_places              0x7E29B0u  /* u8[15]: place and direction of each member as the field gives them: 5 bytes each */
#define figures_stood                    0x7E29B0u  /* u8[20]: where the figures stood and how, before the whirl */
#define battle_enemy_records             0x7E29BFu  /* u8[96]: the enemies of the battle as the field gives them: 12 bytes each */
#define battle_formation                 0x7E29C4u  /* u8[96]: the enemies of the battle as the field gives them: 12 bytes each, with kind and flags first */
#define battle_options                   0x7E2A1Fu  /* u8: how the field wants the battle: bit 7 the party stays apart, bit 6 the music plays on after it, bit 5 it may be lost */
#define battle_scene_marks               0x7E2A21u  /* u8: bit 0 the battle with the darkened scene; bit 4 a special ending; bit 7 the music does not stay */
#define battle_square_walls              0x7E2A23u  /* u8[512]: bit 7 marks squares of the battle field that cannot be used: two layers of 256 */
#define character_names                  0x7E2C23u  /* u8[42]: names of the seven characters: 5 letters and an end */
#define member_names                     0x7E2C23u  /* u8[48]: the names, six bytes each */
#define party_money                      0x7E2C53u  /* u24: the party's money, at most 9999999 */
#define battle_map_addresses             0x7E2C56u  /* u8[4]: place and size of the four backgrounds' maps, for the battle */
#define field_map_places                 0x7E2C56u  /* u8[4]: where the four backgrounds' maps lie, from the field */
#define battle_scroll_start              0x7E2C5Au  /* u16[6]: the six scroll positions, for the battle */
#define battle_main_layers               0x7E2C66u  /* u8: layers on the main screen, for the battle */
#define field_screen_layers              0x7E2C66u  /* u8[2]: layers on the main and the sub screen, from the field */
#define battle_sub_layers                0x7E2C67u  /* u8: layers on the sub screen, for the battle */
#define battle_main_cut                  0x7E2C68u  /* u8: layers the windows cut from the main screen, for the battle */
#define field_window_layers              0x7E2C68u  /* u16: layers the windows cut, from the field */
#define battle_sub_cut                   0x7E2C69u  /* u8: layers the windows cut from the sub screen, for the battle */
#define battle_mixing_window             0x7E2C6Au  /* u8: where colours are mixed, for the battle */
#define field_colour_math                0x7E2C6Au  /* u16: how colours mix, from the field */
#define battle_mixing_layers             0x7E2C6Bu  /* u8: which layers mix and how, for the battle */
#define battle_fixed_colour              0x7E2C6Cu  /* u8: the fixed colour, for the battle */
#define field_fixed_colours              0x7E2C6Cu  /* u16: the fixed colour, from the field */
#define battle_mosaic_start              0x7E2C6Du  /* u8: always 0 when a battle starts */
#define battle_background_mode           0x7E2C6Eu  /* u8: the background mode, for the battle */
#define field_screen_mode                0x7E2C6Eu  /* u16: the picture mode, from the field */
#define battle_picture_spare             0x7E2C6Fu  /* u8: always 0 when a battle starts */
#define battle_scroll_home               0x7E2C70u  /* u16[6]: the same six scroll positions once more */
#define field_scroll_places              0x7E2C70u  /* u16[6]: across and down for three backgrounds, from the field */
#define kept_menu_cursors                0x7E2C7Cu  /* u8[28]: remembered battle cursors of the seven characters: 4 bytes each */
#define saved_place_data                 0x7E2C7Cu  /* u8[30]: cleared for a new game */
#define kept_item_list_top               0x7E2C98u  /* u8: remembered top row of the item list */
#define kept_item_hand_row               0x7E2C99u  /* u8: remembered row of the hand in the item window */
#define effect_tile_buffer               0x7E2D00u  /* u8[1024]: working buffer: tiles of an effect before they go to video RAM, its unpacked sprite layouts, the sprite tiles made at the start of a battle */
#define layer_1_map                      0x7E2E00u  /* u8[2048]: tile map of layer 1, left screen */
#define effect_first_tiles               0x7E2F00u  /* u8[2560]: sprite tiles every battle needs */
#define layer1_map                       0x7E3000u  /* u8[16192]: numbers of layer 1's tiles: 64 rows of 256 bytes, the first 64 of each */
#define main_loop_routine                0x7E3024u  /* u16: written over: the routine the scene's main loop runs */
#define layer2_map                       0x7E3040u  /* u8: numbers of layer 2's tiles: the second 64 bytes of each of those rows */
#define layer3_map                       0x7E3080u  /* u8: numbers of layer 3's tiles: the third 64 bytes of each of those rows */
#define layer_map_extra_bits             0x7E30C0u  /* u8: the last 64 bytes of each of those rows; bits 0 and 1: ninth bits of layer 1's and layer 2's tile numbers */
#define scales_start_routine             0x7E35FDu  /* u16: written over: the routine that gives the lines' scales their start */
#define layer_1_map_right                0x7E3600u  /* u8[2048]: tile map of layer 1, right screen */
#define ground_sine_operand              0x7E360Bu  /* u16: written over in the ground's line builder: the sine times the view's length, without sign */
#define ground_sign_opcode               0x7E3616u  /* u16: written over: whether the cosine's quotient gets a turned sign */
#define ground_cosine_operand            0x7E3623u  /* u16: written over: the cosine times the view's length, without sign */
#define ground_sine_table_operand        0x7E362Bu  /* u16: written over: the table that takes the sine's quotient as it is */
#define ground_negative_sine_operand     0x7E3632u  /* u16: written over: the table that takes the sine's quotient with a turned sign */
#define next_line_opcode                 0x7E3634u  /* u16: written over: how the ground's line builder goes on to the next line */
#define scales_last_line                 0x7E3637u  /* u16: written over: where the ground's line builder stops */
#define next_line_opcode_kept            0x7E368Du  /* u16: instructions the ground's line builder can be given */
#define short_way_opcode                 0x7E368Fu  /* u16: the instruction for the ground builder's short way */
#define number_row_operand_1             0x7E3731u  /* u8: written over in an unused routine: the first number of its row */
#define number_row_operand_2             0x7E3735u  /* u8: written over in an unused routine: the second number */
#define number_row_operand_3             0x7E373Bu  /* u8: written over in an unused routine: the third number */
#define number_row_operand_4             0x7E373Fu  /* u8: written over in an unused routine: the fourth number */
#define digit_sprites                    0x7E3A7Du  /* u8[21]: a number as a list of sprites, last digit first: their count, then 4 bytes each */
#define race_line_transfers              0x7E3D45u  /* u8[31]: the race's line transfers: 5 bytes for each channel, then $FF */
#define race_wipe_table_1                0x7E3D64u  /* u8[7]: the watched race's window: line table that shows the first of the wipe's two tables */
#define race_wipe_table_2                0x7E3D6Bu  /* u8[7]: the same for the second of the wipe's tables */
#define layer_2_map                      0x7E3E00u  /* u8[2048]: tile map of layer 2, left screen */
#define race_script_choices              0x7E3F66u  /* u16[2]: the two pieces of script between which chance decides */
#define stray_hdma_byte                  0x7E420Cu  /* u8: a byte of work RAM written in place of the register of the same address */
#define window_wipe_kind_operand         0x7E4259u  /* u8: written over: which way the round window changes at the end */
#define steer_left_buttons               0x7E4319u  /* u16[8]: the button that steers left for each way the camera faces */
#define steer_right_buttons              0x7E4329u  /* u16[8]: the button that steers right for each way the camera faces */
#define effect_layouts                   0x7E4500u  /* u8[6144]: 32 layouts of up to 48 sprites with four bytes each: across and down and tile and attributes; a screen effect reads 16 places from here */
#define split_matrix_upper               0x7E451Fu  /* u8: line table of the screen's split: lines of the first run */
#define split_matrix_lower               0x7E4522u  /* u8: the same table: lines of the second run */
#define split_layers_upper               0x7E452Bu  /* u8: a second line table of the split: lines of the first run */
#define split_layers_lower               0x7E452Eu  /* u8: the second table: lines of the second run */
#define split_mode_lines                 0x7E4562u  /* u8: a count in the line table of the split screen */
#define split_scroll_upper               0x7E45A6u  /* u8: a third line table of the split: lines of the first run */
#define split_scroll_lower               0x7E45A9u  /* u8: the third table: lines of the second run */
#define player_glide_goal                0x7E46CEu  /* u16: written over: where the player's bike glides after a win */
#define rival_glide_goal                 0x7E46E4u  /* u16: written over: where the rival's bike glides after a win */
#define special_points                   0x7E4770u  /* u16[12]: the numbers of equal digits, from the second word on */
#define text_lines_map                   0x7E4E00u  /* u8[2048]: tile map of help texts and of the picture behind the save screen */
#define item_window_shift_left           0x7E4E1Eu  /* u16[14]: Japanese version: shifts of the columns if the item window stands on the left */
#define gauge_length_operand             0x7E4F74u  /* u8: written over: the course gauge's right end, for its length */
#define gauge_end_operand                0x7E50DAu  /* u8: written over: the course gauge's right end, for the markers */
#define marker_opcode                    0x7E510Du  /* u8: written over: the first instruction of the marker's routine */
#define way_left_operand                 0x7E5171u  /* u16: written over: taken from the way still to go, counts down */
#define rival_bike_pictures              0x7E51B1u  /* u16[16]: the rival's bike picture for each view and phase */
#define player_bike_pictures             0x7E528Bu  /* u16[48]: the player's bike picture for each steering, phase and view */
#define bike_picture_sizes               0x7E52EBu  /* u16[8]: a scaler setting for each view of the player's bike */
#define bike_picture_starts              0x7E52FBu  /* u16[8]: a second scaler setting for each view of the player's bike */
#define bike_sprite_counts               0x7E530Bu  /* u16[8]: how many sprites the player's bike needs in each view, when near */
#define player_bike_sprites              0x7E531Bu  /* u8: the player's bike as a list of sprites: their number, then 4 bytes each */
#define rival_bike_sprites               0x7E535Cu  /* u8: the rival's bike as a list of sprites: their number, then 4 bytes each */
#define race_large_sprites               0x7E5395u  /* u8: the race's fixed large sprites: their number, then 4 bytes each */
#define race_sprite_column_1             0x7E53A0u  /* u8: a column in that list, changed in the race's other form */
#define race_sprite_column_2             0x7E53A4u  /* u8: a second column in that list, changed in the race's other form */
#define race_small_sprites               0x7E53AEu  /* u8: the race's fixed small sprites: their number, then 4 bytes each */
#define sell_items                       0x7E5600u  /* u8[256]: the things that can be sold, 0 at the end */
#define sell_item_counts                 0x7E5700u  /* u8[256]: how many the party has of each */
#define box_top_left                     0x7E5780u  /* u16: tile map of the character's box: upper left corner */
#define box_top                          0x7E5782u  /* u16[14]: its upper edge */
#define box_top_right                    0x7E579Eu  /* u16: its upper right corner */
#define box_left                         0x7E57C0u  /* u16: its left edge */
#define box_middle                       0x7E57C2u  /* u16[14]: its inside */
#define box_right                        0x7E57DEu  /* u16: its right edge */
#define star_priority_opcode             0x7E582Eu  /* u16: written over: the branch that picks a star's priority */
#define box_bottom_left                  0x7E58C0u  /* u16: its lower left corner */
#define box_bottom                       0x7E58C2u  /* u16[14]: its lower edge */
#define box_bottom_right                 0x7E58DEu  /* u16: its lower right corner */
#define tangent_table                    0x7E58F8u  /* u16[64]: tangents times 256, for each two steps of an eighth part of a turn */
#define column_shifts_across             0x7E5CC2u  /* u16[12]: shifts of the columns with a gliding window, first row */
#define single_sprite_layouts            0x7E5D00u  /* u8[128]: sixteen layouts of one sprite: 8 bytes each */
#define column_shifts_line               0x7E5D40u  /* u16: the whole second row of column shifts begins here */
#define column_shifts_down               0x7E5D42u  /* u16[28]: shifts of the columns, second row */
#define title_group_sprites              VER(0x7E5D5Du, 0x7E5D26u)  /* u16[5]: where the sprites of each sliding group are described */
#define title_group_speeds               VER(0x7E5D67u, 0x7E5D30u)  /* u16[5]: how fast each group slides */
#define script_variables                 0x7E5D80u  /* u8[141]: variables that all parts of an animation script share; the first sixteen also serve as points */
#define band_on_sprites_mark             0x7E5D9Au  /* u8: set when the colour band also lies over the sprites; variable 26 of the scripts, which wait for it */
#define effect_running                   0x7E5D9Bu  /* u8: an effect of the screen is still under way */
#define script_number_1                  0x7E5D9Cu  /* u8: first of the four numbers a script works with */
#define script_number_2                  0x7E5D9Du  /* u8: second of these numbers */
#define script_memory_x                  0x7E5D9Eu  /* u8: point remembered by animation scripts, across */
#define script_memory_y                  0x7E5D9Fu  /* u8: point remembered by animation scripts, down */
#define action_points                    0x7E5DA0u  /* u8[12]: the points of the action on the screen, across and down for each */
#define script_part_active               0x7E5DACu  /* u8[17]: not 0 for each of the sixteen parts of the animation script that is under way */
#define script_part_pointers             0x7E5DBDu  /* u32[16]: where each part of the animation script is; in the party's poses the countdowns and steps and marks of the members */
#define column_shifts_rest               0x7E5DC2u  /* u16[12]: the row behind it, cleared to $FFFF */
#define tech_info_line                   0x7E5DE0u  /* u16[12]: line with who takes part in a technique */
#define script_part_waits                0x7E5DFDu  /* u8[16]: frames each part of the animation script still waits */
#define text_letters_drawn               0x7E5E00u  /* u8[1024]: letters drawn for the help texts and the question about a finished game */
#define fighter_wanted_moves             0x7E5E0Au  /* u8[11]: how each fighter stands or walks, for the display; the enemies' part begins three bytes on */
#define dot_tile_routine_jp              0x7E5E0Du  /* u8[2]: written over: the routine that sends one tile dot by dot */
#define enemy_wanted_moves               0x7E5E0Du  /* u8[8]: the way of moving the battle's program wants for each enemy */
#define ram_5E0D                         0x7E5E0Du
#define ram_5E0E                         0x7E5E0Eu
#define enemy_leader_by_fighter          0x7E5E12u  /* u8: base by fighter number for the enemies' leaders that begin three bytes on */
#define dot_tile_step_jp                 0x7E5E13u  /* u8: written over: the step to the next tile, less 16 */
#define ram_5E13                         0x7E5E13u
#define enemy_aims                       0x7E5E15u  /* u8[8]: the member each enemy walks toward */
#define enemy_wanted_targets             0x7E5E15u  /* u8[8]: the fighter the battle's program wants each enemy to watch */
#define enemy_kept_moves                 0x7E5E1Du  /* u8[8]: the way of moving an enemy goes back to when it stops standing */
#define fighter_record                   0x7E5E2Du  /* u8: first byte of the fighters' records: 128 bytes each */
#define fighter_element                  0x7E5E2Eu  /* u8: the fighter's own element, a bit */
#define fighter_marks                    0x7E5E2Fu  /* u8: in a fighter's record: bit 0 is few hit points */
#define fighter_hp                       0x7E5E30u  /* u16: in a fighter's record: hit points; the records are 128 bytes apart */
#define fighter_max_hp                   0x7E5E32u  /* u16: in a fighter's record: most hit points */
#define fighter_mp                       0x7E5E34u  /* u16: in a fighter's record: magic points */
#define fighter_most_magic_points        0x7E5E36u  /* u16: the most magic points he can have */
#define fighter_level                    0x7E5E3Fu  /* u8: level */
#define fighter_technique_points         0x7E5E43u  /* u24: all technique points he ever got */
#define dot_tile_routine                 0x7E5E44u  /* u16: written over: the routine that sends one tile dot by dot */
#define fighter_kind_bits                0x7E5E46u  /* u8: in a fighter's record: what kind of being an enemy is, a bit each */
#define fighter_enemy_kind               0x7E5E47u  /* u8: marks of an enemy's kind */
#define fighter_own_attack               0x7E5E48u  /* u8: which attack an enemy's own record gives him */
#define dot_tile_step                    0x7E5E4Au  /* u8: written over: the step to the next tile, less 16 */
#define fighter_down_state               0x7E5E4Au  /* u8: in a fighter's record, first state byte: bit 7 is down */
#define fighter_ailments                 0x7E5E4Bu  /* u8: in a fighter's record, second state byte: asleep, confused, locked, slow, poisoned, stopped */
#define fighter_third_states             0x7E5E4Cu  /* u8: in a fighter's record, third state byte */
#define fighter_help_states              0x7E5E4Du  /* u8: in a fighter's record, fourth state byte: haste is bit 7 */
#define fighter_barrier_states           0x7E5E4Eu  /* u8: in a fighter's record, fifth state byte: the barriers */
#define fighter_guards_fallen            0x7E5E4Fu  /* u8: in a fighter's record: states of the first row he cannot get; bit 7 brings him back once */
#define fighter_immunities               0x7E5E50u  /* u8: in a fighter's record: states he cannot get */
#define fighter_guards_third             0x7E5E51u  /* u8: states of the third row he cannot get */
#define fighter_gear_help                0x7E5E52u  /* u8: in a fighter's record: fourth state byte as equipment gives it for good */
#define fighter_gear_barriers            0x7E5E53u  /* u8: in a fighter's record: fifth state byte as equipment gives it for good */
#define fighter_weapon                   0x7E5E56u  /* u8: weapon worn */
#define fighter_accessory                0x7E5E57u  /* u8: accessory worn */
#define first_member_accessory           0x7E5E57u  /* u8: accessory of the first member */
#define fighter_points_wanted            0x7E5E5Au  /* u16: technique points still wanted for his next technique */
#define fighter_strength                 0x7E5E63u  /* u8: strength */
#define fighter_stamina                  0x7E5E64u  /* u8: stamina */
#define fighter_magic_power              0x7E5E66u  /* u8: in a fighter's record: magic power */
#define fighter_accuracy                 0x7E5E67u  /* u8: accuracy */
#define fighter_attack                   0x7E5E6Au  /* u8: strength of a plain blow */
#define fighter_element_figures          0x7E5E6Cu  /* u8[4]: how he takes each of the four elements, 4 as usual */
#define fighter_weapon_power             0x7E5E70u  /* u8: power of the weapon */
#define fighter_critical_chance          0x7E5E72u  /* u8: chance of a critical hit in hundredths */
#define fighter_weapon_effect            0x7E5E73u  /* u8: in a fighter's record: added effect of the weapon */
#define fighter_weapon_effect_value      0x7E5E74u  /* u8: in a fighter's record: value of the weapon's added effect */
#define first_armour_effect              0x7E5E76u  /* u8: number of the effect of the first member's armour */
#define first_armour_effect_kind         0x7E5E77u  /* u8: kind of that effect: 1 sets bits in the record */
#define fighter_accessory_uses           0x7E5E78u  /* u8: what the accessory does in battle: bit 6 answers attacks */
#define fighter_accessory_starts         0x7E5E79u  /* u8: what it does when the battle begins: bit 7 gives a state */
#define fighter_accessory_row            0x7E5E7Au  /* u8: row of the state it gives; for answers, bit 7 strike at once */
#define fighter_accessory_value          0x7E5E7Bu  /* u8: bits of the state it gives or the chance of an answer */
#define first_helmet_effect              0x7E5E9Eu  /* u8: number of the effect of the first member's helmet */
#define first_helmet_effect_kind         0x7E5E9Fu  /* u8: kind of that effect */
#define second_member_record             0x7E5EADu  /* u8: first byte of the second member's record */
#define second_member_hp                 0x7E5EB0u  /* u16: hit points of the second member */
#define second_member_most_hit_points    0x7E5EB2u  /* u16: the most hit points of the second member */
#define second_member_mp                 0x7E5EB4u  /* u16: magic points of the second member */
#define second_member_level              0x7E5EBFu  /* u8: level of the second member */
#define fighter_down_state_second        0x7E5ECAu  /* u8: in the second fighter's record, first state byte: bit 7 is down */
#define second_member_guards_ill         0x7E5ED0u  /* u8: states of the second row the second member cannot get */
#define second_member_weapon             0x7E5ED6u  /* u8: weapon of the second member */
#define second_member_accessory          0x7E5ED7u  /* u8: accessory of the second member */
#define second_armour_effect             0x7E5EF6u  /* u8: number of the effect of the second member's armour */
#define second_armour_effect_kind        0x7E5EF7u  /* u8: kind of that effect */
#define second_helmet_effect             0x7E5F1Eu  /* u8: number of the effect of the second member's helmet */
#define second_helmet_effect_kind        0x7E5F1Fu  /* u8: kind of that effect */
#define third_member_record              0x7E5F2Du  /* u8: first byte of the third member's record */
#define third_member_hp                  0x7E5F30u  /* u16: hit points of the third member */
#define third_member_most_hit_points     0x7E5F32u  /* u16: the most hit points of the third member */
#define third_member_mp                  0x7E5F34u  /* u16: magic points of the third member */
#define third_member_level               0x7E5F3Fu  /* u8: level of the third member */
#define fighter_down_state_third         0x7E5F4Au  /* u8: the same in the third fighter's record */
#define third_member_guards_ill          0x7E5F50u  /* u8: states of the second row the third member cannot get */
#define third_member_weapon              0x7E5F56u  /* u8: weapon of the third member */
#define third_member_accessory           0x7E5F57u  /* u8: accessory of the third member */
#define third_armour_effect              0x7E5F76u  /* u8: number of the effect of the third member's armour */
#define third_armour_effect_kind         0x7E5F77u  /* u8: kind of that effect */
#define third_helmet_effect              0x7E5F9Eu  /* u8: number of the effect of the third member's helmet */
#define third_helmet_effect_kind         0x7E5F9Fu  /* u8: kind of that effect */
#define enemy_kind                       0x7E5FADu  /* u8: kind of the enemy; first byte of the enemies' records, 128 bytes each */
#define enemy_hit_points                 0x7E5FB0u  /* u16: hit points of an enemy */
#define first_enemy_hit_points           0x7E5FB0u  /* u16: hit points the first enemy has left */
#define enemy_most_hit_points            0x7E5FB2u  /* u16: the most hit points of an enemy */
#define first_enemy_full_hit_points      0x7E5FB2u  /* u16: hit points the first enemy began with */
#define enemy_level                      0x7E5FBFu  /* u8: level of an enemy */
#define enemy_hard_to_fell               0x7E5FC6u  /* u8: three bytes that end an enemy's table entry; the first, bit 7: he cannot be felled at once */
#define enemy_being_marks                0x7E5FC7u  /* u8: marks of an enemy's kind */
#define enemy_states_fallen              0x7E5FCAu  /* u8: an enemy's first row of states: bit 7 fallen */
#define enemy_states_ill                 0x7E5FCBu  /* u8: an enemy's second row of states */
#define enemy_states_third               0x7E5FCCu  /* u8: an enemy's third row of states */
#define enemy_states_haste               0x7E5FCDu  /* u8: an enemy's fourth row of states */
#define enemy_states_help                0x7E5FCEu  /* u8: an enemy's fifth row of states */
#define enemy_guards                     0x7E5FCFu  /* u8[3]: states of the first three rows an enemy cannot get */
#define enemy_lasting_haste              0x7E5FD2u  /* u8: states of the fourth row an enemy always has */
#define enemy_lasting_help               0x7E5FD3u  /* u8: states of the fifth row an enemy always has */
#define enemy_figures                    0x7E5FE4u  /* u8[12]: an enemy's figures: speed, magic, accuracy, evasion, defences, attack and elements */
#define colours_step_mask                VER(0x7E643Eu, 0x7E63CEu)  /* u8: written over: which frames the colours change in */
#define text_column                      VER(0x7E64D6u, 0x7E6466u)  /* u8: written over: the column the text's lines begin at */
#define text_line                        VER(0x7E64DAu, 0x7E646Au)  /* u8: written over: the line the text begins at */
#define text_attributes                  VER(0x7E6525u, 0x7E64B5u)  /* u8: written over: the attributes of the text's sprites */
#define letter_widths                    VER(0x7E662Fu, 0x7E65BFu)  /* u8: how wide each letter is, by its code; the first letters lie 64 bytes on */
#define light_sprite                     VER(0x7E6640u, 0x7E65D0u)  /* u8[4]: the one sprite description the lights share: tile, attributes, offsets */
#define letter_tiles                     VER(0x7E664Fu, 0x7E65DFu)  /* u8: the tile of each letter, by its code; the first letters lie 64 bytes on */
#define warp_effect_speed_1              VER(0x7E6A5Fu, 0x7E69EFu)  /* u8: written over: the speed of the warp's first colour effect */
#define warp_effect_speed_2              VER(0x7E6A82u, 0x7E6A12u)  /* u8: written over: the speed of the warp's second colour effect */
#define warp_effect_speed_3              VER(0x7E6AABu, 0x7E6A3Bu)  /* u8: written over: the speed of the warp's third colour effect */
#define staff_page_names                 VER(0x7E6CACu, 0x7E6C3Cu)  /* u16[5]: where each staff page's names lie */
#define staff_page_duties                VER(0x7E6CB6u, 0x7E6C46u)  /* u16[5]: where each staff page's duties lie */
#define shop_prices_or_name_lines        0x7E6E00u  /* u16[256]: price of each item in the shop; on the screen where a name is entered its line table */
#define figure_tiles_plain               VER(0x7E6EACu, 0x7E6E3Cu)  /* u16: written over: where a character's tiles lie, for those copied as they are */
#define figure_tiles_plain_bank          VER(0x7E6EB4u, 0x7E6E44u)  /* u8: written over: their bank */
#define figure_tiles_turned              VER(0x7E6EBAu, 0x7E6E4Au)  /* u16: written over: where a character's tiles lie, for those that are mirrored */
#define figure_tiles_turned_bank         VER(0x7E6EC3u, 0x7E6E53u)  /* u8: written over: their bank */
#define map_properties                   0x7E7000u  /* u8: what each tile of the map is to walk on: rows of 256 */
#define figure_drawn_tile                VER(0x7E7035u, 0x7E6FC5u)  /* u16: written over: the first tile of the figure being drawn */
#define map_properties_second            0x7E7040u  /* u8: the second such byte */
#define map_exit_numbers                 0x7E7080u  /* u8: the number of the exit on each tile of the map, $80 for none; 64 of a row's 256 bytes */
#define map_chest_numbers                0x7E70C0u  /* u8[16192]: the number of the treasure on each tile, $80 for none; 64 of a row's 256 bytes */
#define whirl_scripts                    VER(0x7E729Cu, 0x7E722Cu)  /* u16[4]: the scripts for the pattern */
#define whirl_map_rows                   VER(0x7E7442u, 0x7E73D2u)  /* u16: written over: a number in the routine that turns the map: how many rows it has */
#define whirl_row_step_y                 VER(0x7E749Eu, 0x7E742Eu)  /* u16: written over: step down the pattern from row to row */
#define whirl_row_step_x                 VER(0x7E74A7u, 0x7E7437u)  /* u16: written over: step across the pattern from row to row */
#define whirl_tile_step_y                VER(0x7E74B0u, 0x7E7440u)  /* u16: written over: step down the pattern from tile to tile */
#define whirl_tile_step_x                VER(0x7E74BBu, 0x7E744Bu)  /* u16: written over: step across the pattern from tile to tile */
#define character_whirl_motions          VER(0x7E7642u, 0x7E75D2u)  /* u8[7]: the motion each character has in the whirl */
#define circle_looks_jp                  0x7E76ADu  /* u8[4]: the way a figure looks in each quarter of its circle */
#define ram_76AD                         0x7E76ADu
#define item_or_tech_flags               0x7E7700u  /* u8[256]: marks of each item, or of each technique: bit 7 can be used in the menu, bit 6 comes next; for items bit 1 used in the menu, bit 3 one of the story */
#define circle_looks                     0x7E771Du  /* u8[4]: the way a figure looks in each quarter of its circle */
#define item_values                      0x7E7800u  /* u16[256]: value of each item; the shop pays half */
#define whirl_map_target                 VER(0x7E7841u, 0x7E77D1u)  /* u16: written over: where in the picture memory the turned map goes */
#define item_wearers                     0x7E7A00u  /* u8[256]: a bit for each character who can use the item */
#define item_ability_extras              0x7E7B00u  /* u8[256]: which entry of extras to the abilities the item has */
#define craft_opening_above              VER(0x7E7BE2u, 0x7E7B72u)  /* u8: line table of the opening: its first count of lines */
#define craft_opening_middle             VER(0x7E7BE5u, 0x7E7B75u)  /* u8: line table of the opening: its second count of lines */
#define craft_opening_shown              VER(0x7E7BE6u, 0x7E7B76u)  /* u8: line table of the opening: the value for the second run */
#define craft_opening_grows              VER(0x7E7BE8u, 0x7E7B78u)  /* u8: line table of the opening: its third count of lines */
#define craft_opening_grows_slowly       VER(0x7E7BEBu, 0x7E7B7Bu)  /* u8: line table of the opening: its fourth count of lines */
#define ground_map                       0x7E7BFDu  /* u8[256]: what the ground of the battle field is, one byte for 16 by 16 dots; $80 and $40 block */
#define item_strengths                   0x7E7C00u  /* u8[256]: attack or defence of each item to wear */
#define craft_band_lines_1               VER(0x7E7C36u, 0x7E7BC6u)  /* u8: first line table with the craft's band: a count of lines */
#define craft_band_lines_2               VER(0x7E7C44u, 0x7E7BD4u)  /* u8: second line table with the craft's band: a count of lines */
#define craft_band_lines_3               VER(0x7E7C52u, 0x7E7BE2u)  /* u8: third line table with the craft's band: a count of lines */
#define craft_band_scroll_x              VER(0x7E7C58u, 0x7E7BE8u)  /* u16: line table: scroll across of the craft's band */
#define craft_band_scroll_y              VER(0x7E7C5Au, 0x7E7BEAu)  /* u8: line table: scroll down of the craft's band */
#define craft_window_above_1             VER(0x7E7C5Cu, 0x7E7BECu)  /* u8: line table: lines above the craft's round window */
#define craft_window_lines_1             VER(0x7E7C5Fu, 0x7E7BEFu)  /* u8: line table: lines of the craft's round window */
#define craft_window_above_2             VER(0x7E7C66u, 0x7E7BF6u)  /* u8: second line table: lines above the craft's round window */
#define craft_window_lines_2             VER(0x7E7C69u, 0x7E7BF9u)  /* u8: second line table: lines of the craft's round window */
#define taken_squares                    0x7E7CFDu  /* u8[256]: the squares of the battle field with those fighters stand on; the search for a path marks its way here */
#define item_names                       0x7E7D00u  /* u16[256]: where each item's name is */
#define path_squares_reached             0x7E7DFDu  /* u8[256]: squares the search for a path goes on from: ended with 0 */
#define world_exits                      0x7E7E00u  /* u8[896]: the world's exits, 7 bytes each: place with bit 7 while there, then the map and the place there */
#define world_exit_names                 0x7E7E02u  /* u8: in an exit's record: number of the place's name */
#define path_squares_next                0x7E7EFDu  /* u8[256]: squares it goes on from in the next round */
#define techs_shown                      0x7E7F00u  /* u8[37]: techniques the screen shows: those known and the next ones */
#define path_maps_or_message_map         0x7E7FFDu  /* u8[2816]: the marked field with each fighter's own path, 256 bytes each; at the start of the battle the tile map for its numbers and marks */
#define spark_tiles                      VER(0x7E80E1u, 0x7E8071u)  /* u16[4]: tiles and colours of the craft's sparks */
#define spark_sprites                    VER(0x7E80E9u, 0x7E8079u)  /* u8[32]: the sparks' sprites, four bytes each */
#define panel_window_map                 0x7E80FDu  /* u8[512]: tile map of the panel above the battle windows */
#define spark_1_tile                     VER(0x7E810Au, 0x7E809Au)  /* u16: list of the craft's sparks: tile and colours of the first */
#define spark_2_tile                     VER(0x7E810Eu, 0x7E809Eu)  /* u16: list of the craft's sparks: tile and colours of the second */
#define world_marks                      0x7E8180u  /* u8[384]: the world's places of the third kind, 3 bytes each: place with bit 7 while there, what it is for */
#define world_mark_values                0x7E8183u  /* u8: in the third kind of mark's record: the byte it holds */
#define craft_sprites                    VER(0x7E82B0u, 0x7E8240u)  /* u8[33]: the sprites of the craft's scaled picture, their number first */
#define world_events                     0x7E8300u  /* u8[384]: the world's events, 3 bytes each: place with bit 7 while there, number of the script */
#define world_event_numbers              0x7E8302u  /* u8: in an event place's record: number of the script */
#define world_event_scripts              0x7E8480u  /* u16[192]: addresses of the scripts that exits and events start */
#define world_event_scripts_high         0x7E8481u  /* u8: high byte in the list of the events' scripts */
#define world_place_name_picture         0x7E8600u  /* u8[29]: animation and sprites of the place's name */
#define world_place_name_letters         0x7E8621u  /* u8[1024]: the drawn letters of the place's name */
#define window_pattern_tiles             0x7E8800u  /* u8[641]: the pattern of the window design shown in the settings */
#define small_flyer_sprites              VER(0x7E88B9u, 0x7E8849u)  /* u8[33]: the sprites of the small flyer, their number first */
#define large_flyer_sprites              VER(0x7E88DAu, 0x7E886Au)  /* u8[65]: the sprites of the large flyer, their number first */
#define world_lines_upper_1              0x7E8A21u  /* u16: list that channel 1 writes from in the upper 112 lines; the words of the other channels follow */
#define world_lines_lower_1              0x7E8A23u  /* u16: list that channel 1 writes from in the lower 112 lines */
#define world_lines_upper_2              0x7E8A25u  /* u16: list that channel 2 writes from in the upper 112 lines */
#define world_lines_lower_2              0x7E8A27u  /* u16: list that channel 2 writes from in the lower 112 lines */
#define world_lines_upper_3              0x7E8A29u  /* u16: list that channel 3 writes from in the upper 112 lines */
#define world_lines_lower_3              0x7E8A2Bu  /* u16: list that channel 3 writes from in the lower 112 lines */
#define world_lines_upper_4              0x7E8A2Du  /* u16: list that channel 4 writes from in the upper 112 lines */
#define world_lines_lower_4              0x7E8A2Fu  /* u16: list that channel 4 writes from in the lower 112 lines */
#define world_lines_upper_5              0x7E8A31u  /* u16: list that channel 5 writes from in the upper 112 lines */
#define world_lines_lower_5              0x7E8A33u  /* u16: list that channel 5 writes from in the lower 112 lines */
#define world_channel_1_upper_lines      0x7E8A35u  /* u8: channel 1's table: how many lines the first list is for */
#define world_line_table_1               0x7E8A36u  /* u8[13]: first table read line by line that the words go into */
#define world_channel_1_lower_lines      0x7E8A38u  /* u8: channel 1's table: how many lines the second list is for */
#define world_channel_1_end              0x7E8A3Bu  /* u8: channel 1's table: 0, the end */
#define world_channel_2_upper_lines      0x7E8A42u  /* u8: channel 2's table: how many lines the first list is for */
#define world_line_table_2               0x7E8A43u  /* u8[13]: second table read line by line that the words go into */
#define world_channel_2_lower_lines      0x7E8A45u  /* u8: channel 2's table: how many lines the second list is for */
#define world_channel_2_end              0x7E8A48u  /* u8: channel 2's table: 0, the end */
#define world_channel_3_upper_lines      0x7E8A4Fu  /* u8: channel 3's table: how many lines the first list is for */
#define world_line_table_3               0x7E8A50u  /* u8[13]: third table read line by line that the words go into */
#define world_channel_3_lower_lines      0x7E8A52u  /* u8: channel 3's table: how many lines the second list is for */
#define world_channel_3_end              0x7E8A55u  /* u8: channel 3's table: 0, the end */
#define world_channel_4_upper_lines      0x7E8A5Cu  /* u8: channel 4's table: how many lines the first list is for */
#define world_line_table_4               0x7E8A5Du  /* u8[13]: fourth table read line by line that the words go into */
#define world_channel_4_lower_lines      0x7E8A5Fu  /* u8: channel 4's table: how many lines the second list is for */
#define world_channel_4_end              0x7E8A62u  /* u8: channel 4's table: 0, the end */
#define world_channel_5_upper_lines      0x7E8A69u  /* u8: channel 5's table: how many lines the first list is for */
#define world_line_table_5               0x7E8A6Au  /* u8[13]: fifth table read line by line that the words go into */
#define world_channel_5_lower_lines      0x7E8A6Cu  /* u8: channel 5's table: how many lines the second list is for */
#define world_channel_5_end              0x7E8A6Fu  /* u8: channel 5's table: 0, the end */
#define path_map                         0x7E8AFDu  /* u8[256]: the marked field of the fighter whose walk goes on */
#define world_line_list_1a               0x7E8B56u  /* u8[672]: what channel 1 writes line by line, first list; the light's list goes on through both */
#define world_line_list_1a_right         0x7E8B57u  /* u8: in a list of window edges: the right edge */
#define sprite_high_keep_bits            0x7E8C2Du  /* u8[512]: by sprite number: the bits of the high table byte that are not its own */
#define world_light_list_dark            0x7E8D26u  /* u8[224]: the part of the light's list without light */
#define world_line_list_1b               0x7E8DF6u  /* u8[672]: what channel 1 writes line by line, second list */
#define sprite_high_x_bits               0x7E8E2Du  /* u8[512]: by sprite number: its high x bit in the high table byte */
#define sprite_high_offsets              0x7E902Du  /* u8[512]: by four times the sprite number: the byte of the high table */
#define horizon_table_1_upper            VER(0x7E902Fu, 0x7E8FBFu)  /* u8: first line table split at the horizon: lines of the first run */
#define horizon_table_1_lower            VER(0x7E9032u, 0x7E8FC2u)  /* u8: first line table split at the horizon: lines of the second run */
#define horizon_table_2_upper            VER(0x7E9039u, 0x7E8FC9u)  /* u8: second line table split at the horizon: lines of the first run */
#define horizon_table_2_lower            VER(0x7E903Cu, 0x7E8FCCu)  /* u8: second line table split at the horizon: lines of the second run */
#define horizon_table_3_upper            VER(0x7E9043u, 0x7E8FD3u)  /* u8: third line table split at the horizon: lines of the first run */
#define horizon_table_3_lower            VER(0x7E9046u, 0x7E8FD6u)  /* u8: third line table split at the horizon: lines of the second run */
#define horizon_table_4_upper            VER(0x7E904Du, 0x7E8FDDu)  /* u8: fourth line table split at the horizon: lines of the first run */
#define horizon_table_4_lower            VER(0x7E9050u, 0x7E8FE0u)  /* u8: fourth line table split at the horizon: lines of the second run */
#define horizon_table_5_upper            VER(0x7E9057u, 0x7E8FE7u)  /* u8: fifth line table split at the horizon: lines of the first run */
#define horizon_table_5_lower            VER(0x7E905Au, 0x7E8FEAu)  /* u8: fifth line table split at the horizon: lines of the second run */
#define flyer_window_above_1             VER(0x7E9070u, 0x7E9000u)  /* u8: the flyer's window: half the lines above it */
#define flyer_window_above_2             VER(0x7E9073u, 0x7E9003u)  /* u8: the flyer's window: the rest of the lines above it */
#define flyer_window_lines_1             VER(0x7E9076u, 0x7E9006u)  /* u8: the flyer's window: half its lines */
#define flyer_window_left_1              VER(0x7E9077u, 0x7E9007u)  /* u8: the flyer's window: left edge, upper half */
#define flyer_window_right_1             VER(0x7E9078u, 0x7E9008u)  /* u8: the flyer's window: right edge, upper half */
#define flyer_window_lines_2             VER(0x7E9079u, 0x7E9009u)  /* u8: the flyer's window: the rest of its lines */
#define flyer_window_left_2              VER(0x7E907Au, 0x7E900Au)  /* u8: the flyer's window: left edge, lower half */
#define flyer_window_right_2             VER(0x7E907Bu, 0x7E900Bu)  /* u8: the flyer's window: right edge, lower half */
#define world_line_lists_2               0x7E9176u  /* u8[1344]: what channel 2 writes line by line, two lists of 672 bytes each */
#define world_ground_light_lower         0x7E91E6u  /* u8[112]: the light's list for the lower half of the screen */
#define number_sprites                   0x7E922Du  /* u8[176]: sprites of the numbers over the fighters: four for each with four bytes; in the party's poses the times of the steps */
#define save_wave_lines                  0x7E9240u  /* u16[16]: scroll values of the waving picture behind the save screen */
#define pose_step_pictures               0x7E9245u  /* u8[24]: pictures of the eight steps of each member's pose */
#define number_ninth_bits                0x7E92DDu  /* u8[11]: high table byte for the sprites of each fighter's number */
#define cursor_place_column              0x7E9380u  /* u8: the hand's place for each cursor place: column; two bytes each */
#define cursor_place_line                0x7E9381u  /* u8: and line */
#define cursor_place_up                  0x7E9382u  /* u8: the place it goes to by up */
#define cursor_place_down                0x7E9383u  /* u8: the place it goes to by down */
#define cursor_place_left                0x7E9384u  /* u8: the place it goes to by left */
#define cursor_place_right               0x7E9385u  /* u8: the place it goes to by right */
#define second_place_column              0x7E9386u  /* u8: column of the second cursor place */
#define third_place_column               0x7E938Cu  /* u8: column of the third cursor place */
#define new_game_column                  0x7E9392u  /* u8: column of the cursor's place at the new game, which has two choices */
#define button_setting_place             0x7E93A4u  /* u16: where the hand stands for the settings of the buttons */
#define last_member_goes_down            0x7E93CCu  /* u8: where down leads from the shop's last member */
#define last_member_goes_left            0x7E93CDu  /* u8: where left leads from him: back to the first */
#define member_menu_entries              0x7E93EEu  /* u8[21]: each member's order, 7 bytes: whether open or given, kind, command, target, free, partners, tech or item */
#define party_name_letters               0x7E9403u  /* u8[15]: names of the three members */
#define target_column_1                  0x7E940Au  /* u8: column of the hand at the first character of the item window */
#define target_column_2                  0x7E9410u  /* u8: the same at the second */
#define party_name_rows                  0x7E9412u  /* u8[30]: the same as tile rows: letters then the marks above them */
#define target_column_3                  0x7E9416u  /* u8: the same at the third */
#define all_name_letters                 0x7E9430u  /* u8[35]: names of the seven characters: 5 letters each */
#define all_name_rows                    0x7E9453u  /* u8[70]: the same as tile rows */
#define menu_colours                     0x7E9480u  /* u16[256]: all colours of the menus as they are sent */
#define number_to_print                  0x7E9499u  /* u16: the number being turned into digits */
#define number_digit_tiles               0x7E949Bu  /* u8[5]: the tiles of its digits */
#define printed_digits                   0x7E949Cu  /* u8[4]: tiles of its four digits, thousands first */
#define text_letters                     0x7E94A0u  /* u8[16]: the text to split and afterwards its letters */
#define text_marks                       0x7E94B0u  /* u8[16]: the row of marks above those letters */
#define text_copy                        0x7E94C0u  /* u8[16]: the text as it was before it was split */
#define tech_lists                       0x7E94D0u  /* u8[129]: the techs each member can choose with headings: 20 apart */
#define tech_list_places                 0x7E9551u  /* u8[129]: the record number of each tech in those lists */
#define battle_mark_95d2                 0x7E95D2u  /* u8: set to $FF at the start of a battle and not seen read */
#define active_menu_member               0x7E95D5u  /* u8: the member who chooses now; bit 7: nobody */
#define members_in_line                  0x7E95D6u  /* u8[4]: the members whose gauge is full and whose window still has to open */
#define members_in_line_count            0x7E95DAu  /* u8: how many of them there are */
#define open_window_kind                 0x7E95DBu  /* u8: what the battle menu shows: 0 the commands, 1 the techs, 2 the items */
#define command_hands                    0x7E95DCu  /* u8[3]: the command each member's hand is at */
#define tech_window_hands                0x7E95DFu  /* u8[3]: the line of the tech window each member's hand is at */
#define item_hand_row                    0x7E95E5u  /* u8: the row of the item window the hand is at */
#define item_list_top                    0x7E95E6u  /* u8: the row of the item list at the top of its window */
#define tech_list_tops                   0x7E95EBu  /* u8[3]: the line of the tech list at the top of each member's window */
#define open_windows_less_one            0x7E95F1u  /* u8: how many command windows are open, less one */
#define search_area_figures              0x7E9604u  /* u8[5]: figures of the area the display is to search: side, places, size */
#define picking_target                   0x7E9609u  /* u8: not 0: the buttons move the hand among targets */
#define one_target_only                  0x7E960Au  /* u8: not 0: one target is taken, and the help line may name it */
#define target_hands_turn                0x7E960Bu  /* u8: where in the list of targets the next hands are taken from: three at a time */
#define whole_group_mark                 0x7E960Cu  /* u8: bit 7: all in the list are targets and the hand does not move */
#define target_kind                      0x7E960Du  /* u8: which targets the choice in the menu can have; bit 7: the panel is shown while they are picked */
#define target_pick_unused               0x7E960Eu  /* u8: cleared whenever the picking of a target begins or ends */
#define targeting_member                 0x7E960Fu  /* u16: the member the targets are looked for */
#define no_target_mark                   0x7E9613u  /* u8: bit 7: nobody can be a target */
#define target_hand                      0x7E9614u  /* u8: the place of the hand in the list of targets */
#define order_kind                       0x7E9615u  /* u8: what is being ordered: 0 an attack, 1 a tech, 2 an item */
#define pose_list_lengths                0x7E966Eu  /* u8[11]: low byte of the number of steps in each battler's pose lists */
#define figure_size_from_12              0x7E9670u  /* u8: the figures' size kinds, counted from number 12 */
#define picture_fighter                  0x7E9679u  /* u8[2]: the fighter whose next picture is made and sent */
#define picture_number                   0x7E967Bu  /* u8: which picture it is to be */
#define battler_sizes                    0x7E967Cu  /* u8[11]: size class of each battler's picture: 0 to 7 */
#define window_registers                 0x7E9680u  /* u8[16]: values for the picture unit's window and mixing registers */
#define member_frame_waits               0x7E9689u  /* u8[3]: frames until a member's next picture; while all are drawn anew the first word counts through the fighters */
#define member_frame_wait_second         0x7E968Au  /* u8: the second member's of the same */
#define member_frame_wait_third          0x7E968Bu  /* u8: the third member's of the same */
#define member_pose_steps                0x7E968Cu  /* u8[8]: the step of each member's animation; $FF begins it anew */
#define block_move_code                  0x7E9690u  /* u8[4]: block move and return, written here with the banks wanted: opcode, bank to, bank from, return */
#define enemy_frame_waits                0x7E9694u  /* u8[8]: rounds until an enemy's next picture */
#define line_table_source                0x7E9694u  /* u16: the table the vertical blank copies over the screen's */
#define line_table_target                0x7E9696u  /* u16: the line table the screen uses */
#define enemy_frame_waits_last_four      0x7E9698u  /* u8[4]: the last four enemies' of the same */
#define line_table_bytes                 0x7E9698u  /* u16: its length */
#define slide_table                      0x7E969Au  /* u8[118]: line table of a sliding list: lines and scroll value, three bytes each */
#define enemy_pose_steps                 0x7E969Cu  /* u8[8]: the step of each enemy's animation, 0 to 3 */
#define party_place_records              0x7E96A4u  /* u8[15]: the members' places as the field gave them */
#define enemy_place_records              0x7E96B3u  /* u8[40]: the enemies' places as the field gave them: 5 bytes each */
#define fighter_facing                   0x7E96DBu  /* u8[11]: direction each fighter faces, 0 to 3 */
#define enemy_facing_before_by_fighter   0x7E96E6u  /* u8[3]: base by the fighter's number for the bytes that begin three on */
#define enemy_facing_before              0x7E96E9u  /* u8[8]: the direction each enemy's animation was last taken for; also what the marks of fighters present are counted from by figure number, 12 bytes on */
#define battle_frames                    0x7E96F1u  /* u32: the battle's clock, a frame at a time */
#define fighter_present                  0x7E96F5u  /* u8[11]: 1 for each fighter in the battle: 3 of the party and 8 enemies */
#define enemies_present                  0x7E96F8u  /* u8[8]: 1 for each enemy in the battle */
#define enemy_kind_marks                 0x7E9700u  /* u8[8]: marks of the enemy's kind: floats or leads others or faces away */
#define fighter_body_dx                  0x7E9708u  /* u8[11]: from a fighter's place to the middle of its body, across */
#define enemy_body_dx                    0x7E970Bu  /* u8[8]: the enemies' part of the same */
#define slide_table_before               0x7E9710u  /* u8[64]: the screen's line table as it was before the list slid */
#define fighter_body_dy                  0x7E9713u  /* u8[11]: from a fighter's place to the middle of its body, down, with a sign */
#define enemy_body_dy                    0x7E9716u  /* u8[8]: the enemies' part of the same */
#define fighter_half_widths              0x7E971Eu  /* u8[11]: half the width of a fighter's box */
#define enemy_half_widths                0x7E9721u  /* u8[8]: half the width of an enemy */
#define fighter_box_heights              0x7E9729u  /* u8[11]: how far a fighter's box goes up */
#define enemy_box_heights                0x7E972Cu  /* u8[8]: the enemies' part of the same */
#define fighter_step_sizes               0x7E9734u  /* u8[11]: how far each fighter gets in a step */
#define enemy_step_distance              0x7E9737u  /* u8[8]: how far an enemy has walked from its start */
#define fighter_usual_delay              0x7E973Fu  /* u8[11]: frames between two steps of a fighter's own walk */
#define enemy_usual_delay                0x7E9742u  /* u8[8]: the enemies' part of the same */
#define enemy_walk_kinds                 0x7E974Au  /* u8[8]: how each enemy moves now, and what its animation was last taken for; $FF: none yet */
#define enemy_walk_targets               0x7E9752u  /* u8[8]: the battler an enemy walks towards or $FF */
#define box_lefts                        0x7E975Au  /* u8[11]: left edge of each fighter's box */
#define box_tops                         0x7E9765u  /* u8[11]: top edge of each fighter's box */
#define box_rights                       0x7E9770u  /* u8[11]: right edge of each fighter's box */
#define box_bottoms                      0x7E977Bu  /* u8[11]: bottom edge of each fighter's box */
#define enemy_heading                    0x7E9786u  /* u8[8]: direction each enemy goes in: 256 to a full circle */
#define slide_table_kept                 0x7E9790u  /* u8[48]: entries of the list's rows at rest, with one more at each end */
#define enemy_turned_aside               0x7E9791u  /* u8[8]: not 0: the enemy's way was closed and it tries another one */
#define world_line_lists_3               0x7E9796u  /* u8[1344]: what channel 3 writes line by line, two lists of 672 bytes each */
#define enemy_frame_times                0x7E9799u  /* u8[64]: how long each picture of an enemy's animation stays: 8 for each; 0 is the end */
#define enemy_frames                     0x7E97D9u  /* u8[64]: the pictures of an enemy's animation: 8 for each */
#define enemy_step_countdowns            0x7E9819u  /* u8[8]: frames until an enemy's next step */
#define fighter_stands_watching          0x7E9826u  /* u8: not 0: a fighter who walks may break it off to act, by number of the fighter */
#define enemy_stands_watching            0x7E9829u  /* u8[8]: not 0: the enemy has stopped near the fighter it watches */
#define watched_place_x                  0x7E9831u  /* u8[8]: where that fighter stood then: across */
#define watched_place_y                  0x7E9839u  /* u8[8]: where that fighter stood then: down */
#define figure_in_group                  0x7E9841u  /* u8: which of a group's three figures is worked on */
#define enemy_walk_marks                 0x7E9842u  /* u8[17]: set to $FF at the start of a battle */
#define fighter_name_numbers             0x7E984Du  /* u8[22]: the name the help line shows for each fighter: every second byte */
#define enemy_kinds                      0x7E9853u  /* u16[8]: the kind number of each enemy */
#define distance_question                0x7E986Eu  /* u8: which question about places the display is asked */
#define search_kind                      0x7E986Eu  /* u8: how the nearest fighter is looked for */
#define distance_asker                   0x7E986Fu  /* u8: the fighter the distances are measured from */
#define search_fighter                   0x7E986Fu  /* u8: the fighter the question is about */
#define distance_other                   0x7E9870u  /* u8: the other fighter of the question */
#define search_other                     0x7E9870u  /* u8: the fighter that is compared with him */
#define distance_way_switches            0x7E9871u  /* u8: what the question about a free way is to look out for */
#define search_third                     0x7E9871u  /* u8: a third fighter, or whether others stand in the way too */
#define distance_answer                  0x7E9872u  /* u8: the answer, 0 or 255 */
#define too_far_mark                     0x7E9872u  /* u8: bit 7: the two fighters are further apart than asked; also the answer yes to other questions */
#define found_fighter                    0x7E9873u  /* u8[2]: the fighter that was found */
#define ground_free_mark                 0x7E9875u  /* u8: not 0: the kind of ground is not looked at when a step is tried */
#define action_ended                     0x7E9876u  /* u8: the animation script has come to its end */
#define look_script                      0x7E9877u  /* u8: number of the action's script; the record of what an action uses begins here */
#define look_script_pointer              0x7E9878u  /* u16: where that script lies */
#define look_pictures                    0x7E987Au  /* u8: first number of the pictures the action shows */
#define look_pictures_2                  0x7E987Bu  /* u8: second number of them */
#define look_layer_effect                0x7E987Cu  /* u8: the action's effect on the layers behind or $FF */
#define look_layouts                     0x7E987Eu  /* u8: number of the action's packed sprite layouts */
#define look_layouts_pointer             0x7E987Fu  /* u16: where they lie */
#define look_colours                     0x7E9881u  /* u8: number of the action's list of colours */
#define action_colour_list               0x7E9882u  /* u16: where in the bank the action's colour loop list begins */
#define look_frames                      0x7E9884u  /* u8: number of the action's lists of frames */
#define look_frames_pointer              0x7E9885u  /* u16: where they lie */
#define fighter_palettes                 0x7E9888u  /* u8[11]: the line of colours each fighter is usually drawn in */
#define enemy_palettes                   0x7E988Bu  /* u8[8]: palette bits of the enemies' sprites */
#define menu_work_block                  0x7E9890u  /* u8[256]: for the moment: a transfer to video memory, a figure's record or layout, a list of blocks to move */
#define reach_squared                    0x7E9893u  /* u16: the square of the distance two fighters may be apart */
#define anim_script_command              0x7E9895u  /* u8: the command of the animation script that is being run */
#define enemy_walk_countdowns            0x7E9897u  /* u8[8]: frames until an enemy walks on */
#define enemy_walk_pauses                0x7E989Fu  /* u8[8]: frames an enemy stays before it walks on */
#define enemy_walks                      0x7E98A7u  /* u8[8]: 1 while an enemy takes a short walk */
#define enemy_walk_start_x_by_fighter    0x7E98ACu  /* u8[3]: base by the fighter's number for the places that begin three bytes on: across */
#define enemy_walk_start_x               0x7E98AFu  /* u8[8]: where an enemy's own walk began, across; an action sets it to where the enemy ended up */
#define enemy_walk_start_y_by_fighter    0x7E98B4u  /* u8[3]: base by the fighter's number for the places that begin three bytes on: down */
#define enemy_walk_start_y               0x7E98B7u  /* u8[8]: where an enemy's own walk began, down; an action sets it to where the enemy ended up */
#define fighter_usual_speed              0x7E98BFu  /* u8[11]: dots of a step in a fighter's own walk */
#define enemy_usual_speed                0x7E98C2u  /* u8[8]: the enemies' part of the same */
#define start_copy_step                  0x7E98CAu  /* u8: which part of the first video RAM copies is next: 4 when all are done */
#define enemy_kind_counts                0x7E98CCu  /* u8[3]: how many enemies there are of each listed kind */
#define listed_enemy_kinds               0x7E98FFu  /* u16[3]: the kinds of enemy in the list of names or $FFFF */
#define shown_directions                 0x7E9907u  /* u8[11]: the way each battler looks in the picture last made */
#define picture_made                     0x7E9912u  /* u8: a picture was made in this round: others have to wait */
#define recalled_command_cursors         0x7E9916u  /* u8[3]: remembered command of each member */
#define window_cursor_marks              0x7E9919u  /* u8[7]: where the menu's cursor was last drawn or $FF */
#define drawn_item_hand                  0x7E991Fu  /* u8: the row the item window's hand was last drawn at or $FF */
#define drawn_item_row                   0x7E9920u  /* u8: row of the item list last drawn or $FF */
#define picture_put_off                  0x7E9922u  /* u8[11]: not 0: the fighter's picture had to wait and goes first in the next round */
#define group_order                      0x7E992Du  /* u8[3]: the order a group's three figures are looked at in; $FF for none */
#define attack_reach                     0x7E9930u  /* u8: 0: the attacker can walk up to the target; 1: he strikes from where he stands; also what the battlers' palettes are counted from by figure number, 12 bytes on */
#define action_frame_count               0x7E9931u  /* u8: frames since the action began */
#define quarter_frame_count              0x7E993Au  /* u8: counts every fourth frame */
#define group_before                     0x7E993Bu  /* u8: the group of figures this round began with */
#define battler_palettes                 0x7E993Cu  /* u8[11]: palette bits of each battler's sprites as shown now */
#define sorted_counts                    0x7E9990u  /* u8[256]: while the bag is sorted, how many of each item; for the facts of an item the word for its strength */
#define window_colour_copy               0x7E999Fu  /* u8[16]: colours for the windows kept for the end of an effect */
#define battler_priorities_from_12       0x7E99A9u  /* u8: priority bits of the figures, counted from number 12 */
#define action_start_x                   0x7E99AFu  /* u8[3]: where the one who acts and the helpers stood when the action began, across */
#define action_start_y                   0x7E99B2u  /* u8[3]: where the one who acts and the helpers stood when the action began, down */
#define battler_priorities               0x7E99B5u  /* u8[11]: priority bits of each battler's sprites; an enemy with 0 is taken away when beaten and does not dissolve */
#define area_fighters_found              0x7E99C0u  /* u8[12]: the fighters who can be targets, or were found in an area, ended by $FF */
#define search_area_shape                0x7E99CCu  /* u8: the shape of the area the display is to search */
#define escape_effort                    0x7E99CDu  /* u16: not 0: the party got away */
#define escape_held_frames               0x7E99CFu  /* u16: frames L and R have been held */
#define escape_tried                     0x7E99D1u  /* u8: L and R are being held to run away */
#define special_enemy_kind               0x7E99D2u  /* u8: which special enemy the battle has, 0 for none; bit 7 when it ends in its own way */
#define special_enemy_colours            0x7E99D3u  /* u8: first colour the special enemy keeps for itself */
#define command_queue                    0x7E99D4u  /* u8[4]: members whose orders wait to be carried out, or $FF */
#define command_queue_length             0x7E99D8u  /* u8: how many members wait in that queue */
#define busy_battler                     0x7E99D9u  /* u8: the battler an action holds: 3 at the start */
#define nearest_enemies                  0x7E99DAu  /* u8[3]: the enemy nearest to each member */
#define gauge_wait_shown                 0x7E99DDu  /* u8[3]: the wait of each member as the time gauge shows it */
#define battle_waits                     0x7E99E0u  /* u8: not 0: the enemies stand still while the player chooses */
#define battle_mode_setting              0x7E99E1u  /* u8: set when the battle waits while the player chooses */
#define panel_map_changed                0x7E99E2u  /* u8: the panel's tile map is to be sent */
#define list_window_map                  0x7E99E3u  /* u8[1280]: tile map of the item and tech lists */
#define figure_transfer                  0x7E9A88u  /* u8[8]: a figure's transfer to video memory: target, source with bank, length */
#define member_copy                      0x7E9A90u  /* u8[80]: copy of a character's record the menus work on */
#define member_copy_name                 0x7E9AE0u  /* u8[5]: the name put into the copy of a record */
#define new_values_base                  0x7E9AE6u  /* u8: the values worked out, counted like those in the record */
#define new_abilities                    0x7E9B1Cu  /* u8[7]: the seven abilities with what is worn */
#define new_attack                       0x7E9B23u  /* u8: attack with what is worn */
#define new_defence                      0x7E9B24u  /* u8: defence with what is worn */
#define new_most_hit_points              0x7E9B25u  /* u16: most hit points with what is worn */
#define blank_letters                    0x7E9B76u  /* u8[32]: blanks to write over a line with */
#define bag_put_by                       0x7E9B96u  /* u8[512]: the bag while an empty one is shown */
#define companion_motions                VER(0x7E9C4Eu, 0x7E9BDEu)  /* u16[5]: the motions of the flyer's companions */
#define flyer_ready_tiles                VER(0x7E9D25u, 0x7E9CB5u)  /* u16: the flyer's ready pictures, eight bytes each: where the tiles lie */
#define flyer_ready_sprites              VER(0x7E9D27u, 0x7E9CB7u)  /* u16: the flyer's ready pictures: the list of sprites */
#define flyer_ready_widths               VER(0x7E9D29u, 0x7E9CB9u)  /* u8: the flyer's ready pictures: the width */
#define flyer_ready_heights              VER(0x7E9D2Bu, 0x7E9CBBu)  /* u8: the flyer's ready pictures: the height */
#define money_shown                      0x7E9D96u  /* u16: the money as the screen shows it, low word */
#define money_shown_high                 0x7E9D98u  /* u8: and its high byte */
#define shading_plan                     0x7E9D99u  /* u8[80]: the parts of the screen from top to bottom: gaps and windows with their heights */
#define world_line_lists_4               0x7E9DB6u  /* u8[1344]: what channel 4 writes line by line, two lists of 672 bytes each */
#define shading_scale                    0x7E9DE9u  /* u16[16]: shades of a window from top to bottom */
#define shading_tables                   0x7E9E19u  /* u8[512]: two line tables with the windows' shading, one shown while the other is made */
#define ram_9E73                         0x7E9E73u
#define roll_field_branch_jp             0x7E9E73u  /* u8: written over: the branch that lets the staff roll move in one of two fields */
#define ram_9EB3                         0x7E9EB3u
#define roll_scroll_register_1_jp        0x7E9EB3u  /* u8: written over: which layer the staff roll scrolls, first byte */
#define ram_9EB8                         0x7E9EB8u
#define roll_scroll_register_2_jp        0x7E9EB8u  /* u8: written over: which layer the staff roll scrolls, second byte */
#define roll_field_branch                0x7E9EE3u  /* u8: written over: the branch that lets the staff roll move in one of two fields */
#define tech_at_hand                     0x7E9EE3u  /* u8[7]: the record of the tech at the hand: number, kind of target, flags, costs and partners; $FF for none */
#define partner_target_mark              0x7E9EE7u  /* u8: the battler chosen with a tech or $FF */
#define map_transfer_kind                0x7E9EEAu  /* u8[6]: how the hardware copies a waiting tile map */
#define map_transfer_register            0x7E9EF0u  /* u8[6]: the register it is copied to */
#define map_transfer_source_low          0x7E9EF6u  /* u8[6]: low byte of its address */
#define map_transfer_source_high         0x7E9EFCu  /* u8[6]: high byte of its address */
#define map_transfer_bank                0x7E9F02u  /* u8[6]: bank of its address */
#define map_transfer_size_low            0x7E9F08u  /* u8[6]: low byte of its size */
#define map_transfer_size_high           0x7E9F0Eu  /* u8[6]: high byte of its size */
#define map_transfer_vram_low            0x7E9F14u  /* u8[6]: low byte of its place in video RAM */
#define map_transfer_vram_high           0x7E9F1Au  /* u8[6]: high byte of its place in video RAM */
#define gauge_style                      0x7E9F20u  /* u8: how the time gauges look: from the settings */
#define gauge_length_shown               0x7E9F22u  /* u8[3]: the whole wait of each member the time gauge is drawn against */
#define roll_scroll_register_1           0x7E9F23u  /* u8: written over: which layer the staff roll scrolls, first byte */
#define has_double_techs                 0x7E9F25u  /* u8[3]: 1 if the member knows a double tech */
#define has_triple_tech                  0x7E9F28u  /* u8[3]: 1 if the member knows a triple tech */
#define roll_scroll_register_2           0x7E9F28u  /* u8: written over: which layer the staff roll scrolls, second byte */
#define hit_points_can_be_seen           0x7E9F29u  /* u8[11]: not 0: the help line may tell the fighter's hit points */
#define enemy_kind_shown                 0x7E9F2Cu  /* u8[8]: set for an enemy whose kind lacks bit 1 of its marks */
#define enemy_life_shown                 0x7E9F34u  /* u8: a member's accessory lets the menu show the enemies' life */
#define item_picked                      0x7E9F35u  /* u8: the item that was picked */
#define item_picked_place                0x7E9F36u  /* u16: where its record lies in the list of items */
#define order_partner_bits               0x7E9F38u  /* u8[3]: further bits put into a member's order beside his number */
#define battler_usual_priorities         0x7E9F3Bu  /* u8[11]: the priority bits each battler's sprites had at the start of the battle, to go back to */
#define cursor_sprite_marks              0x7E9F46u  /* u8: palette bits of the cursor's sprites */
#define figure_sprite_offsets            0x7E9F47u  /* u16[88]: offset across and down of each sprite of a figure: 16 bytes a figure */
#define fighter_hidden_from_12           0x7E9FEBu  /* u8: the marks of hidden fighters, counted by figure number from 12 */
#define fighter_hidden                   0x7E9FF7u  /* u8[11]: a fighter who is not drawn; bit 7: he cannot be aimed at either */
#define enemy_hidden                     0x7E9FFAu  /* u8[8]: bit 7: an enemy cannot be aimed at and has no name shown */
#define leading_enemy                    0x7EA002u  /* u8: the enemy the others keep their places to */
#define fighter_has_body_middle          0x7EA003u  /* u8[11]: not 0: a number stands over the middle of the fighter's body and not over his place */
#define enemy_faces_away                 0x7EA006u  /* u8[8]: 1 for an enemy whose kind asks for it */
#define script_part_offset               0x7EA00Eu  /* u8: four times the number of the script's part being run */
#define script_run_on                    0x7EA00Fu  /* u8: not 0: the next command is run in the same frame */
#define anim_script_slot                 0x7EA010u  /* u16: which animation script is run: 0 to 3 a fighter, 4 the targets, 8 to 15 effect sprites */
#define picture_send_state               0x7EA012u  /* u8: how the sending of a battler's picture stands */
#define action_playing                   0x7EA013u  /* u8: an action's animation plays */
#define action_fighters                  0x7EA014u  /* u8[11]: fighters of the action: who acts, two helpers, then the targets, ended by $FF */
#define first_two_targets                0x7EA017u  /* u8[2]: the first two battlers aimed at */
#define action_targets                   0x7EA018u  /* u8[12]: list of all targets of the action: ended by a byte of $80 or more */
#define shading_strip_height             0x7EA019u  /* u16: sixteenth of a window's height, in 256ths of a line */
#define shading_height_sum               0x7EA01Bu  /* u16: the sum of those; its high byte the lines */
#define battler_vanish_marks_base        0x7EA01Du  /* u8[2]: base by battler number for the enemies' marks that begin three bytes on; bit 0: goes in a screen effect */
#define shading_table_shown              0x7EA01Du  /* u16: which of the two tables was made last */
#define effect_maps_sent                 0x7EA01Fu  /* u8: counts the tile maps sent */
#define enemy_kind_low_marks             0x7EA020u  /* u8[8]: bits 0 and 1 of the marks of each enemy's kind */
#define sprites_held                     0x7EA028u  /* u8: the battle's sprites stand still while an effect asks for it */
#define irq_kept_sum_divides             0x7EA029u  /* u8: the sum to begin again is a division */
#define tech_list_lengths                0x7EA02Au  /* u8[3]: entries in each member's tech list */
#define box_middle_x                     0x7EA039u  /* u8[11]: place a fighter's box is put round, across */
#define box_middle_y                     0x7EA050u  /* u8[11]: place a fighter's box is put round, down */
#define layout_sprite_counts             0x7EA05Bu  /* u8[48]: how many sprites each layout of the effect sprites has */
#define sprites_below_branch             VER(0x7EA074u, 0x7EA004u)  /* u16: written over: the branch that leaves out sprites below the screen, or nothing */
#define background_colours_round         0x7EA08Bu  /* u8: not 0: the colours of a special enemy drawn as background go round too */
#define special_enemy_parts              0x7EA08Cu  /* u8[11]: 1 for a battler that is part of the special enemy */
#define enemy_kind_mark_04               0x7EA08Fu  /* u8[8]: bit 2 of the marks of the enemy's kind */
#define sprites_unused_test              VER(0x7EA090u, 0x7EA020u)  /* u16: written over: a test nothing reaches */
#define demo_button_pressed              0x7EA097u  /* u8: a button was pressed during a demo battle */
#define turning_member                   0x7EA098u  /* u8: the member who may turn to an enemy next; bit 7: he has asked for it */
#define techs_checked                    0x7EA099u  /* u8: the techs in the window have been looked through: whether they can be used is known */
#define panel_held                       0x7EA09Au  /* u8: not 0: the panel stays while a target is picked */
#define fighter_sits_out                 0x7EA09Bu  /* u8[11]: not 0: a member who does not take part in what the party does now, as the field gave it */
#define member_sits_out                  0x7EA09Bu  /* u8[3]: not 0: the member takes no part in this battle */
#define member_extra_on                  0x7EA0A6u  /* u8: the members have been given such bytes */
#define no_escape                        0x7EA0A7u  /* u8: the battle cannot be left */
#define fighter_is_out                   0x7EA0A8u  /* u8[11]: not 0: the fighter was taken out of the picture or a state keeps it out of the battle, so it cannot be aimed at */
#define second_script_mark               0x7EA0B3u  /* u16: not 0: the second set of the action's script is wanted */
#define member_holds_item                0x7EA0B5u  /* u8[3]: a member has taken an item out of the list */
#define stolen_item_shown                0x7EA0B5u  /* u8[3]: 1 when a member's stolen item is to be put into the menu */
#define items_picked                     0x7EA0B8u  /* u8[24]: the item each member has picked in the menu, 8 bytes each in the form of the menu's list */
#define member_held_item                 0x7EA0B8u  /* u8[24]: the item each member holds: 8 bytes, the kind first */
#define item_window_redraw               0x7EA0D0u  /* u8: the item window is to be drawn again */
#define member_techs_locked              0x7EA0D1u  /* u8[3]: 1 for a member who cannot use techniques */
#define keep_command_cursor              0x7EA0D4u  /* u8: the player wants the command cursor remembered */
#define keep_list_cursors                0x7EA0D5u  /* u8: the player wants the list cursors remembered */
#define framed_target                    0x7EA0D7u  /* u8: the target the panel was last drawn for */
#define recalled_techs                   0x7EA0D8u  /* u8[3]: the tech each member chose last */
#define help_window_setting              0x7EA0DBu  /* u8: bit 7 of the settings: explains the choice above the windows */
#define shadow_off                       0x7EA0DCu  /* u8[11]: 1 for a battler whose shadow is not shown */
#define number_bounce_height             0x7EA0E7u  /* u8[11]: how far up a damage number is in its bounce */
#define flyer_part_tile_1                VER(0x7EA0F6u, 0x7EA086u)  /* u8: the flyer's sprites: a tile of the moving part */
#define flyer_part_tile_2                VER(0x7EA0FAu, 0x7EA08Au)  /* u8: the flyer's sprites: a tile of the moving part */
#define enemy_walks_held                 0x7EA0FDu  /* u8: counted up when an action begins: enemies take no steps of their own until it is cleared */
#define battle_over_mark                 0x7EA0FEu  /* u8: counted up when the battle ends and the party shows its pose: the marks of states are no longer drawn */
#define frog_equipment_offset            0x7EA0FFu  /* u16: offset of Frog's equipment in the party's */
#define other_palettes_count             0x7EA101u  /* u8: counts how often the fighters changed to the other sprite palettes */
#define poses_round_done                 0x7EA102u  /* u8: not 0: every fighter has had its turn in the stepping of poses */
#define member_poses_before              0x7EA103u  /* u8[3]: the pose each member's picture was last made for */
#define defeat_shown                     0x7EA10Eu  /* u8: 1 while the pictures of the defeat run */
#define escape_not_looked_at             0x7EA10Eu  /* u8: not 0: the held buttons for running away are left alone */
#define hit_points_lit                   0x7EA10Fu  /* u8: not 0: the member's hit points are written in the colour of danger now */
#define low_life_blink                   0x7EA110u  /* u8: 0 and 1 by turns: low hit points blink */
#define start_frame_countdown            0x7EA112u  /* u8: frames until a mark that blinks changes */
#define joined_enemy_mark                0x7EA113u  /* u8: 4 if the battle has an enemy made of parts */
#define quick_attack                     0x7EA114u  /* u8: the attack was ordered by its own button: the command's hand is not remembered */
#define magus_place                      0x7EA115u  /* u16: the place of Magus in the party */
#define magus_present                    0x7EA117u  /* u8: 1 if Magus is in the party */
#define tiles_resend_countdown           0x7EA118u  /* u8: frames until the first set of figure tiles is sent once more after an action */
#define member_falls                     0x7EA119u  /* u8[3]: 1 for each member this action brings down */
#define fighter_animation                0x7EA124u  /* u8[11]: animation a script has started for a fighter: 1 once and 2 over and over */
#define fighter_picture_time             0x7EA12Fu  /* u8[11]: frames the fighter's picture still stays */
#define fighter_animation_step           0x7EA13Au  /* u8[11]: the step its animation is at */
#define fighter_played_once              0x7EA145u  /* u8[11]: not 0: a script's playing once has begun */
#define fighter_single_step              0x7EA150u  /* u8[11]: one more than the only step to be shown */
#define fighter_on_path                  0x7EA15Bu  /* u8[11]: not 0: the fighter is on a walk round what is in the way */
#define fighter_walks_begun              0x7EA166u  /* u8[11]: counts the walks of this kind a fighter has begun */
#define flicker_countdown                0x7EA17Cu  /* u8[11]: frames until a fighter's flicker changes */
#define after_image_from_12              0x7EA186u  /* u8: which figures leave a trail, counted from number 12 */
#define flicker_side                     0x7EA187u  /* u8[11]: 1 while a flickering fighter is in the effect's colours */
#define after_image_mark                 0x7EA192u  /* u8[11]: not 0: the fighter draws after-images */
#define fighter_motion_over              0x7EA19Du  /* u8[11]: set when a fighter's motion has ended */
#define sprite_animation                 0x7EA1A8u  /* u8[8]: animation a script has started for an effect sprite: 1 once and 2 over and over */
#define sprite_picture_time              0x7EA1B0u  /* u8[8]: frames the effect sprite's picture still stays */
#define sprite_animation_step            0x7EA1B8u  /* u8[8]: the step an effect sprite's animation is at */
#define sprite_played_once               0x7EA1C0u  /* u8[8]: not 0: a script's playing once has begun */
#define sprite_single_step               0x7EA1C8u  /* u8[8]: one more than the only step to be shown of an effect sprite's animation; 0: all of them */
#define sprite_shown                     0x7EA1D8u  /* u8[8]: not 0: the effect sprite is drawn */
#define sprite_motion_over               0x7EA1E0u  /* u8[8]: set when an effect sprite's motion has ended */
#define fighter_picture_lists            0x7EA1E8u  /* u16[11]: where the pictures of a fighter's animation are listed */
#define fighter_time_lists               0x7EA1FEu  /* u16[11]: where the times of its steps are listed */
#define fighter_animation_facing         0x7EA214u  /* u8[11]: the way the fighter faced at the last step */
#define animation_turn                   0x7EA21Fu  /* u8: the fighter looked at first for a due picture */
#define sprite_frame_lists               0x7EA220u  /* u16[8]: where the list of frames each effect sprite plays begins */
#define sprite_facing                    0x7EA230u  /* u8[8]: direction each effect sprite faces, 0 to 3 */
#define sprite_frame_list_marks          0x7EA238u  /* u8[8]: number of the step with the middle mark in that list or 0 */
#define sprite_x                         0x7EA240u  /* u16[8]: place across of each effect sprite */
#define sprite_y                         0x7EA250u  /* u16[8]: place down of each effect sprite */
#define sprite_shift_x                   0x7EA260u  /* u16[8]: shift across of each effect sprite from its place */
#define sprite_shift_y                   0x7EA270u  /* u16[8]: shift down of each effect sprite from its place */
#define frame_lists                      0x7EA280u  /* u16[16]: where each of the action's lists of frames begins */
#define frame_list_marks                 0x7EA2A0u  /* u8[16]: number of the step with the middle mark in each list or 0 */
#define script_point_x                   0x7EA2B0u  /* u16: point a script's command named, across */
#define script_point_y                   0x7EA2B2u  /* u16: point a script's command named, down */
#define script_facing                    0x7EA2B4u  /* u8: direction a script's command named, 0 to 3 */
#define enemy_move_kind                  0x7EA2B5u  /* u8: the way of moving that is being worked on */
#define script_sprite                    0x7EA2B6u  /* u16: effect sprite the script being run is for */
#define part_script_mark                 0x7EA2B7u  /* u8: cleared at the start of an action */
#define sprite_facing_before             0x7EA2B8u  /* u8[8]: compared with the direction the effect sprite faces now */
#define sprite_pictures                  0x7EA2C0u  /* u8[8]: the picture an effect sprite shows with mirror and stop marks */
#define pose_list_lengths_high           0x7EA2C8u  /* u8[11]: high byte of the number of steps in each battler's pose lists */
#define layout_rows                      0x7EA2D3u  /* u8[24]: the rows of a packed layout: a bit for each sprite */
#define fighter_step_countdown           0x7EA2EBu  /* u8[11]: frames until a fighter's next step */
#define sprite_step_countdown            0x7EA2F6u  /* u8[8]: frames until an effect sprite's next step */
#define fighter_step_delay               0x7EA2FEu  /* u8[11]: frames between two steps of a fighter */
#define sprite_step_delay                0x7EA309u  /* u8[8]: frames between two steps of an effect sprite */
#define fighter_walked                   0x7EA311u  /* u8[11]: dots a fighter has walked since it set out */
#define sprite_walked                    0x7EA31Cu  /* u8[8]: dots an effect sprite has walked since it set out */
#define fighter_speed                    0x7EA324u  /* u8[11]: dots a fighter moves a step */
#define sprite_speed                     0x7EA32Fu  /* u8[8]: dots an effect sprite moves a step */
#define fighter_moving                   0x7EA337u  /* u8[11]: not 0: the frame work moves the fighter */
#define sprite_moving                    0x7EA342u  /* u8[8]: not 0: the frame work moves the effect sprite */
#define fighter_walk_heading             0x7EA34Au  /* u8[11]: direction a fighter walks in, 256 to a full turn */
#define sprite_walk_heading              0x7EA355u  /* u8[8]: direction an effect sprite walks in */
#define fighter_from_x                   0x7EA35Du  /* u8[11]: where a fighter's motion began, across */
#define sprite_from_x                    0x7EA368u  /* u8[8]: where an effect sprite's motion began, across */
#define fighter_from_y                   0x7EA370u  /* u8[11]: where a fighter's motion began, down */
#define sprite_from_y                    0x7EA37Bu  /* u8[8]: where an effect sprite's motion began, down */
#define fighter_goal_x                   0x7EA383u  /* u8[11]: where a fighter's motion ends, across */
#define sprite_goal_x                    0x7EA38Eu  /* u8[8]: where an effect sprite's motion ends, across */
#define fighter_goal_y                   0x7EA396u  /* u8[11]: where a fighter's motion ends, down */
#define sprite_goal_y                    0x7EA3A1u  /* u8[8]: where an effect sprite's motion ends, down */
#define script_part_move_length          0x7EA3A9u  /* u8[16]: length of the moving command each part is at */
#define colour_loop_on                   0x7EA3B9u  /* u8[4]: 1 while a colour loop runs */
#define colour_loop_steps                0x7EA3BDu  /* u8[4]: the present step of a colour loop */
#define colour_loop_countdowns           0x7EA3C1u  /* u8[4]: frames until a colour loop's next step */
#define colour_loop_periods              0x7EA3C5u  /* u8[4]: frames for each step */
#define colour_loop_first                0x7EA3C9u  /* u8[4]: first entry of the loop */
#define colour_loop_last                 0x7EA3CDu  /* u8[4]: last entry of the loop */
#define numbers_shown                    0x7EA3D1u  /* u8: the numbers of damage are on the screen */
#define number_bounce_step               0x7EA3D2u  /* u8: which step of their bounce the damage numbers are at */
#define number_hit                       0x7EA3D3u  /* u8: which of up to six hits the numbers are for */
#define number_sprite_marks              0x7EA3D4u  /* u8[11]: 1 for a battler whose number is on the screen */
#define world_line_lists_5               0x7EA3D6u  /* u8[1344]: what channel 5 writes line by line, two lists of 672 bytes each */
#define sprite_order_marks               0x7EA3DFu  /* u8[88]: a row of eleven fighters for each effect sprite: its number with bit 7 for before and bit 6 for behind the fighter */
#define sprite_leader                    0x7EA437u  /* u8[8]: whom an effect sprite goes along with: a fighter; bit 6 another effect sprite; bit 7 nobody */
#define command_hand_redraw              0x7EA43Fu  /* u8: the hand at the commands is to be drawn again */
#define pose_found                       0x7EA440u  /* u8: the pose that was found for the fighter being looked at */
#define wanted_state_looks               0x7EA441u  /* u8[11]: the way of showing its state, a mark or colours, that each battler should have; $FF none, $80 weakness */
#define shown_state_looks                0x7EA44Cu  /* u8[11]: the way of showing its state that each battler has now */
#define state_look_cleared               0x7EA457u  /* u8[11]: cleared when a battler shows no state */
#define member_glow                      0x7EA46Du  /* u8[11]: a member's colours glow by its state */
#define state_own_colours                0x7EA478u  /* u8[11]: set while two colours of a battler's figure are others by its state */
#define state_look_cleared_too           0x7EA483u  /* u8[11]: cleared as well when a battler shows no state */
#define state_mark_on                    0x7EA48Eu  /* u8[11]: a mark of its state is shown at a battler */
#define fighter_shift_x_from_12          0x7EA498u  /* u8: the fighters' shifts across, counted by figure number from 12 */
#define member_glow_place                0x7EA499u  /* u8[11]: where a member's glow is in its table of colours */
#define fighter_shift_y_from_12          0x7EA4A3u  /* u8: the fighters' shifts down, counted by figure number from 12 */
#define fighter_shift_x                  0x7EA4A4u  /* u8[11]: dots a fighter is drawn beside its place, with a sign */
#define fighter_shift_y                  0x7EA4AFu  /* u8[11]: dots a fighter is drawn below its place, with a sign */
#define state_mark_countdown             0x7EA4BAu  /* u8[11]: frames until the mark's next picture */
#define state_mark_delay                 0x7EA4C5u  /* u8[11]: frames each picture of the mark stays */
#define state_mark_kind                  0x7EA4D0u  /* u8[11]: where the mark's pictures are in their table */
#define state_mark_picture               0x7EA4DBu  /* u8[11]: which picture of the mark is shown */
#define start_directions                 0x7EA4DCu  /* u8[11]: the way each battler looks at the start */
#define attack_weapon                    0x7EA4E7u  /* u8: the weapon the attacker holds */
#define effect_point_ties                0x7EA4E8u  /* u8[6]: whom each of the screen effects' points goes along with: one more than the number of a fighter in the action or of an effect sprite, or 0 */
#define target_changed                   0x7EA4EEu  /* u8: the hand has gone to another target: the help line may have to move */
#define sort_step                        0x7EA4EFu  /* u8: counts to 62 and begins again */
#define script_part_walk_length          0x7EA4F0u  /* u8[16]: length of the walking command each part is at */
#define path_step_countdown              0x7EA500u  /* u8[11]: what is left of a fighter's step on its path: bit 7 when done */
#define path_start_square                0x7EA513u  /* u8: the square a path begins at */
#define path_goal_square                 0x7EA515u  /* u8: the square it leads to */
#define path_turn                        0x7EA517u  /* u8[11]: which movement the fighter's step on the path is */
#define path_step_count                  0x7EA522u  /* u8[11]: cleared when a fighter sets out on a path */
#define path_square                      0x7EA53Du  /* u8[11]: the square a fighter has come to */
#define path_way_back                    0x7EA548u  /* u8[11]: the way a fighter must not go on because it came from there */
#define path_step_x                      0x7EA553u  /* u8[11]: where a fighter is on its path: across */
#define path_step_y                      0x7EA55Eu  /* u8[11]: where a fighter is on its path: down */
#define script_part_return               0x7EA569u  /* u32[16]: where each part of the script goes on after a common piece */
#define victory_mark                     0x7EA5A9u  /* u8: 255 when all enemies are beaten, not read again */
#define fighter_heading                  0x7EA5AAu  /* u8[11]: direction a fighter is heading, 256 to a full turn */
#define sprite_heading                   0x7EA5B5u  /* u8[8]: direction an effect sprite is heading */
#define script_walk_steps                0x7EA5BDu  /* u8: steps operand of a walk command */
#define heading_goal_x                   0x7EA5BEu  /* u8: the second place of a direction: across */
#define heading_first_place              0x7EA5BFu  /* u8: the number that names its first place */
#define heading_goal_y                   0x7EA5C0u  /* u8: the second place of a direction: down */
#define battler_in_front_from_12         0x7EA5C1u  /* u8: which figures are to stand in front of all others, counted from number 12 */
#define member_square_marks              0x7EA5C2u  /* u8[3]: $C0 for each member */
#define enemy_square_marks               0x7EA5C5u  /* u8[8]: $80 for an enemy that floats else $C0 */
#define battler_has_shadow_from_12       0x7EA5CCu  /* u8: which figures have a shadow, counted from number 12 */
#define fighter_in_front                 0x7EA5CDu  /* u8[11]: 1: the fighter is drawn before everybody; bit 7: nobody is stopped by it */
#define enemy_floats                     0x7EA5D0u  /* u8[8]: $80 for an enemy that floats */
#define fighter_unread_mark              0x7EA5D8u  /* u8[11]: counted up and cleared by two script commands, read by nothing */
#define enemy_float_step                 0x7EA5DBu  /* u8[8]: cleared when an enemy is placed */
#define sprite_priority_bits             0x7EA5E3u  /* u8: priority bits the battle's sprites start with */
#define enemy_spot_x                     0x7EA5E4u  /* u8[8]: the spot an enemy makes for: across */
#define enemy_spot_y                     0x7EA5ECu  /* u8[8]: the spot an enemy makes for: down */
#define orbit_turns_back                 0x7EA5F4u  /* u8[8]: which way round an enemy circles */
#define orbit_radius                     0x7EA5FCu  /* u8: how far from the watched fighter it circles */
#define pace_middle_kept                 0x7EA5FDu  /* u8[8]: not 0: the enemy that walks round its first place has taken its middle */
#define pace_middle_x                    0x7EA605u  /* u8[8]: middle an enemy walks round: across */
#define pace_middle_y                    0x7EA60Du  /* u8[8]: middle an enemy walks round: down */
#define pace_angle                       0x7EA615u  /* u8[8]: where on that round it is */
#define pace_turns_back                  0x7EA61Du  /* u8[8]: which way round it goes */
#define pace_radius                      0x7EA625u  /* u8: how wide the round is */
#define targets_shown                    0x7EA62Du  /* u8[12]: the fighters the hands point at, ended by $FF */
#define fighter_steps_left               0x7EA639u  /* u8[11]: steps a walking fighter still has to do */
#define sprite_steps_left                0x7EA644u  /* u8[8]: steps a walking effect sprite still has to do */
#define named_target                     0x7EA64Eu  /* u8: the fighter the help line names */
#define target_mark_cleared              0x7EA64Fu  /* u8: cleared when targets are looked for */
#define layout_number                    0x7EA650u  /* u16: the layout being made */
#define layout_from                      0x7EA652u  /* u16: where in the unpacked layouts the reading is */
#define picture_upper_buffers            0x7EA654u  /* u16[11]: where the upper row of a battler's picture is made */
#define picture_lower_buffers            0x7EA66Au  /* u16[11]: where the lower row is made */
#define picture_upper_vram               0x7EA680u  /* u16[11]: where the upper row goes in video RAM */
#define picture_lower_vram               0x7EA696u  /* u16[11]: where the lower row goes in video RAM */
#define picture_upper_sizes              0x7EA6ACu  /* u16[11]: bytes of the upper row */
#define picture_lower_sizes              0x7EA6C2u  /* u16[11]: bytes of the lower row */
#define target_mark_cleared_too          0x7EA6D8u  /* u8: cleared as well when targets are looked for */
#define command_window_members           0x7EA6D9u  /* u8[4]: the member of each open command window; bit 7: closed */
#define active_window                    0x7EA6DDu  /* u8: the command window that is in front; bit 7: none */
#define open_window_count                0x7EA6DEu  /* u8: how many command windows are open */
#define drawn_window                     0x7EA6DFu  /* u8: the command window drawn last; $FE and $FF have it drawn again */
#define panel_member_turn                0x7EA6E0u  /* u8: the member whose line of the panel is written next */
#define shown_list_map                   0x7EA6E1u  /* u8[384]: the part of the list window's tile map that is shown */
#define shown_list_map_right_jp          0x7EA7E5u  /* u8[82]: the right half of the shown list's tile map */
#define tech_list_part                   0x7EA861u  /* u8: which part of the tech list is made next */
#define tech_list_being_made             0x7EA862u  /* u8: not 0: the tech list is still being made: the buttons wait */
#define recalled_tech_rows               0x7EA863u  /* u8[3]: remembered row of each member's tech list */
#define recalled_tech_scrolls            0x7EA866u  /* u8[3]: remembered top of each member's tech list */
#define tech_frame_step                  0x7EA869u  /* u8: how far the tech window's frame has been put up */
#define tech_frame_wanted                0x7EA86Au  /* u8: the tech window's frame is to be put up */
#define menu_to_return_to                0x7EA86Bu  /* u8: what the menu showed before a target was picked, and one more; 0: nothing was put aside */
#define fighter_motion                   0x7EA86Du  /* u8[11]: kind of motion: 0 line, 1 arc, 2 walk, 3 circle, 4 high leap, 5 ellipse, 6 shake, 7 curve */
#define sprite_motion                    0x7EA878u  /* u8[8]: kind of motion of an effect sprite */
#define way_step_x                       0x7EA880u  /* u16: step across of the way just worked out, 8 bits after the point */
#define way_step_y                       0x7EA882u  /* u16: step down of the way just worked out, 8 bits after the point */
#define fighter_step_x                   0x7EA888u  /* u16[11]: step across of a fighter's motion */
#define sprite_step_x                    0x7EA89Eu  /* u16[8]: step across of an effect sprite's motion */
#define fighter_step_y                   0x7EA8AEu  /* u16[11]: step down of a fighter's motion */
#define sprite_step_y                    0x7EA8C4u  /* u16[8]: step down of an effect sprite's motion */
#define fighter_moved_x                  0x7EA8D4u  /* u16[11]: how far across a fighter's motion has come */
#define sprite_moved_x                   0x7EA8EAu  /* u16[8]: how far across an effect sprite's motion has come */
#define fighter_moved_y                  0x7EA8FAu  /* u16[11]: how far down a fighter's motion has come */
#define sprite_moved_y                   0x7EA910u  /* u16[8]: how far down an effect sprite's motion has come */
#define world_wave_list                  0x7EA916u  /* u16: where layer 3's wave list lies */
#define world_wave_lines_1               0x7EA918u  /* u8: table for layer 3's wave: how many lines the first part is for */
#define world_line_value_entries         0x7EA919u  /* u8[12]: entries of that table, 3 bytes each: the address goes into four of them */
#define world_wave_lines_2               0x7EA91Bu  /* u8: table for layer 3's wave: how many lines the second part is for */
#define world_wave_lines_3               0x7EA91Eu  /* u8: table for layer 3's wave: how many lines the third part is for */
#define fighter_rise                     0x7EA920u  /* u32[11]: how fast a leaping fighter rises or falls now */
#define world_wave_lines_4               0x7EA921u  /* u8: table for layer 3's wave: how many lines the last part is for */
#define world_wave_end                   0x7EA924u  /* u8: table for layer 3's wave: 0, the end */
#define sprite_rise                      0x7EA94Cu  /* u32[8]: how fast a leaping effect sprite rises or falls now */
#define fighter_height                   0x7EA96Cu  /* u32[11]: how high a leaping fighter is */
#define sprite_height                    0x7EA998u  /* u32[8]: how high a leaping effect sprite is */
#define fighter_gravity                  0x7EA9B8u  /* u16[11]: what a leaping fighter's rise changes by each step */
#define sprite_gravity                   0x7EA9CEu  /* u16[8]: what a leaping effect sprite's rise changes by each step */
#define fighter_falling                  0x7EA9DEu  /* u16[11]: not 0: the leaping fighter is on its way down */
#define sprite_falling                   0x7EA9F4u  /* u16[8]: not 0: the leaping effect sprite is on its way down */
#define fighter_leap_height              0x7EAA04u  /* u16[11]: height setting of a fighter's leap; 0 doubles it */
#define sprite_leap_height               0x7EAA1Au  /* u16[8]: height setting of an effect sprite's leap */
#define fighter_leap_downwards           0x7EAA2Au  /* u8[11]: 0: a fighter's leap goes upwards first */
#define sprite_leap_downwards            0x7EAA35u  /* u8[8]: 0: an effect sprite's leap goes upwards first */
#define fighter_first_rise               0x7EAA3Du  /* u16[11]: rise a fighter's leap began with */
#define sprite_first_rise                0x7EAA53u  /* u16[8]: rise an effect sprite's leap began with */
#define leading_enemy_present            0x7EAA63u  /* u8: set when the enemies keep their places to one of them */
#define enemy_leader_distance_x          0x7EAA64u  /* u8[8]: x from that enemy to each other */
#define enemy_leader_distance_y          0x7EAA6Cu  /* u8[8]: y from that enemy to each other */
#define fighter_circle_x                 0x7EAA74u  /* u8[11]: middle a fighter goes round, across */
#define sprite_circle_x                  0x7EAA7Fu  /* u8[8]: middle an effect sprite goes round, across */
#define fighter_circle_y                 0x7EAA87u  /* u8[11]: middle a fighter goes round, down */
#define sprite_circle_y                  0x7EAA92u  /* u8[8]: middle an effect sprite goes round, down */
#define fighter_circle_angle             0x7EAA9Au  /* u8[11]: angle a fighter is at on its circle */
#define sprite_circle_angle              0x7EAAA5u  /* u8[8]: angle an effect sprite is at on its circle */
#define fighter_circle_steps             0x7EAAADu  /* u16[11]: steps a fighter still goes round */
#define sprite_circle_steps              0x7EAAC3u  /* u16[8]: steps an effect sprite still goes round */
#define fighter_circle_turn              0x7EAAD3u  /* u8[11]: what a fighter's angle changes by each step, with a sign */
#define sprite_circle_turn               0x7EAADEu  /* u8[8]: what an effect sprite's angle changes by each step */
#define fighter_circle_radius            0x7EAAE6u  /* u8[11]: how far from the middle a fighter goes round */
#define sprite_circle_radius             0x7EAAF1u  /* u8[8]: how far from the middle an effect sprite goes round */
#define leap_peak_x                      0x7EAAF9u  /* u8: point in the air above half of a high leap, across */
#define leap_peak_y                      0x7EAAFAu  /* u8: point in the air above half of a high leap, down */
#define turn_speed_high                  0x7EAAFBu  /* u8: cleared at the start of an action */
#define leap_wait                        0x7EAAFCu  /* u16: frames until the leaper of a pair starts */
#define dash_wait                        0x7EAAFEu  /* u16: length of a way, then frames until the dash to the leap's peak starts */
#define fighter_leap_part                0x7EAB00u  /* u8[11]: part of its high leap a fighter is in */
#define sprite_leap_part                 0x7EAB0Bu  /* u8[8]: part of its high leap an effect sprite is in */
#define fighter_shake_frames             0x7EAB13u  /* u8[11]: frames a fighter still shakes */
#define fighter_shake_width              0x7EAB1Eu  /* u8[11]: how far a fighter shakes */
#define world_tile_colours               0x7EAB25u  /* u8[896]: the colour each tile of the world stands for in the small picture */
#define fighter_shake_countdown          0x7EAB29u  /* u8[11]: frames until the next change of a shake */
#define fighter_shake_delay              0x7EAB34u  /* u8[11]: frames between two changes of a shake */
#define fighter_shake_side               0x7EAB3Fu  /* u8[11]: which of its two places a shaking fighter is at */
#define colour_round_countdown           0x7EAB4Au  /* u8: frames until the effect's colours on the fighters go one further */
#define colour_round_period              0x7EAB4Bu  /* u8: frames for each step of that */
#define colour_round_on                  0x7EAB4Eu  /* u8: not 0: these colours go round */
#define sprite_order_fighter             0x7EAB4Fu  /* u8[8]: the fighter an effect sprite is drawn before or behind, also while it circles him */
#define sprite_usual_priorities          0x7EAB57u  /* u8[8]: the priority bits each effect sprite had at the start of the battle, to go back to */
#define sprite_priorities                0x7EAB5Fu  /* u8[8]: priority bits of each effect sprite */
#define after_image_delay                0x7EAB67u  /* u8[11]: frames between two after-images */
#define after_image_delay_from_12        0x7EAB71u  /* u8: frames between two drawings of a trail, counted from number 12 */
#define after_image_countdown            0x7EAB72u  /* u8[11]: frames until the next after-image */
#define after_image_countdown_from_12    0x7EAB7Cu  /* u8: frames until a trail is drawn again, counted from number 12 */
#define after_image_second_delay         0x7EAB7Du  /* u8[11]: second number of the after-image command, read by nothing */
#define after_image_1_x_from_12          0x7EAB87u  /* u8: the first copy's place across, counted from number 12 */
#define after_image_second_countdown     0x7EAB88u  /* u8[11]: set to 1 with the second number, read by nothing */
#define after_image_1_y_from_12          0x7EAB92u  /* u8: the first copy's place down, counted from number 12 */
#define after_image_1_x                  0x7EAB93u  /* u8[11]: first after-image of each fighter, across */
#define after_image_2_x_from_12          0x7EAB9Du  /* u8: the second copy's place across, counted from number 12 */
#define after_image_1_y                  0x7EAB9Eu  /* u8[11]: first after-image, down */
#define after_image_2_y_from_12          0x7EABA8u  /* u8: the second copy's place down, counted from number 12 */
#define after_image_2_x                  0x7EABA9u  /* u8[11]: second after-image, across */
#define after_image_3_x_from_12          0x7EABB3u  /* u8: the third copy's place across, counted from number 12 */
#define after_image_2_y                  0x7EABB4u  /* u8[11]: second after-image, down */
#define after_image_3_y_from_12          0x7EABBEu  /* u8: the third copy's place down, counted from number 12 */
#define after_image_3_x                  0x7EABBFu  /* u8[11]: third after-image, across */
#define after_image_4_x_from_12          0x7EABC9u  /* u8: the fourth copy's place across, counted from number 12 */
#define after_image_3_y                  0x7EABCAu  /* u8[11]: third after-image, down */
#define after_image_4_y_from_12          0x7EABD4u  /* u8: the fourth copy's place down, counted from number 12 */
#define after_image_4_x                  0x7EABD5u  /* u8[11]: fourth after-image, across */
#define after_image_4_y                  0x7EABE0u  /* u8[11]: fourth after-image, down */
#define fighter_line_steps               0x7EABEBu  /* u8[11]: steps a fighter still has on its straight way */
#define sprite_line_steps                0x7EABF6u  /* u8[8]: steps an effect sprite still has on its straight way */
#define fighter_leap_steps               0x7EABFEu  /* u8[11]: steps a fighter still has in its leap */
#define sprite_leap_steps                0x7EAC09u  /* u8[8]: steps an effect sprite still has in its leap */
#define fighter_homing_angle             0x7EAC11u  /* u8[11]: direction a fighter flies in while it turns to its goal */
#define sprite_homing_angle              0x7EAC1Cu  /* u8[8]: direction an effect sprite flies in while it turns to its goal */
#define fighter_homing_straight          0x7EAC24u  /* u8[11]: not 0: the fighter has turned to its goal and flies straight on */
#define sprite_homing_straight           0x7EAC2Fu  /* u8[8]: not 0: the effect sprite has turned to its goal and flies straight on */
#define fighter_homing_left              0x7EAC37u  /* u8[11]: which way a fighter turns to its goal: 0 its angle grows, 1 it shrinks */
#define sprite_homing_left               0x7EAC42u  /* u8[8]: which way an effect sprite turns to its goal: 0 its angle grows, 1 it shrinks */
#define heading_from                     0x7EAC4Au  /* u8[2]: place across and down that a heading is worked out from */
#define heading_goal                     0x7EAC4Cu  /* u8[2]: place across and down that it points to */
#define heading_way_x                    0x7EAC4Eu  /* u8[2]: way across between them: low byte and sign */
#define heading_way_y                    0x7EAC50u  /* u8[2]: way down between them: low byte and sign */
#define heading_angle                    0x7EAC52u  /* u8: the heading worked out */
#define heading_column                   0x7EAC53u  /* u16: column in the table of angles */
#define heading_size_x                   0x7EAC55u  /* u16: size of the way across */
#define heading_size_y                   0x7EAC57u  /* u16: size of the way down */
#define after_image_1_x_high_from_12     0x7EAC58u  /* u8: high byte of the first copy's place across, counted from number 12 */
#define heading_entry                    0x7EAC59u  /* u16: entry in the table of angles; its high byte falls on the mark that has the damage numbers bounce */
#define numbers_bounce                   0x7EAC5Au  /* u8: the damage numbers bounce: set as they appear and cleared after the last step; the next ones wait for it */
#define kept_action_targets              0x7EAC5Cu  /* u8[13]: the battlers aimed at: a second list ended by $FF */
#define after_image_1_y_high_from_12     0x7EAC63u  /* u8: high byte of the first copy's place down, counted from number 12 */
#define after_image_1_x_high             0x7EAC64u  /* u8[11]: high byte of the first copy's place across */
#define after_image_2_x_high_from_12     0x7EAC6Eu  /* u8: high byte of the second copy's place across, counted from number 12 */
#define after_image_1_y_high             0x7EAC6Fu  /* u8[11]: high byte of the first copy's place down */
#define after_image_2_y_high_from_12     0x7EAC79u  /* u8: high byte of the second copy's place down, counted from number 12 */
#define after_image_2_x_high             0x7EAC7Au  /* u8[11]: high byte of the second copy's place across */
#define after_image_3_x_high_from_12     0x7EAC84u  /* u8: high byte of the third copy's place across, counted from number 12 */
#define after_image_2_y_high             0x7EAC85u  /* u8[11]: high byte of the second copy's place down */
#define after_image_3_y_high_from_12     0x7EAC8Fu  /* u8: high byte of the third copy's place down, counted from number 12 */
#define after_image_3_x_high             0x7EAC90u  /* u8[11]: high byte of the third copy's place across */
#define after_image_4_x_high_from_12     0x7EAC9Au  /* u8: high byte of the fourth copy's place across, counted from number 12 */
#define after_image_3_y_high             0x7EAC9Bu  /* u8[11]: high byte of the third copy's place down */
#define after_image_4_y_high_from_12     0x7EACA5u  /* u8: high byte of the fourth copy's place down, counted from number 12 */
#define after_image_4_x_high             0x7EACA6u  /* u8[11]: high byte of the fourth copy's place across */
#define after_image_4_y_high             0x7EACB1u  /* u8[11]: high byte of the fourth copy's place down */
#define enemy_name_rows                  VER(0x7EACBCu, 0x7E98CFu)  /* u8[72]: names of the listed enemies as tile rows */
#define shown_results_before             0x7EAD70u  /* u8[4]: the page before the first of the shown list, for pages counted from 1 */
#define points_in_hand                   0x7EAD89u  /* u16: the damage or gain being worked out */
#define targets_left                     0x7EAD8Du  /* u8: how many targets of the action are still to be dealt with */
#define turn_targets                     0x7EAD8Eu  /* u8[11]: the targets of the action, $FF for none */
#define fallen_partners                  0x7EAD9Au  /* u8: fallen members counted for an attack that grows with them */
#define shown_page                       0x7EAD9Bu  /* u8: page of the list of numbers shown that is written to */
#define number_records                   0x7EAD9Cu  /* u32[66]: numbers to show for six hits on eleven fighters: the amount and its kind in a word each */
#define shown_points                     0x7EAD9Cu  /* u8[176]: numbers to be shown, by page and fighter: points in two bytes and their kind */
#define shown_number_kinds               0x7EAD9Eu  /* u16: the kind in the first of those records: 0 none and 3 damage and 5 a miss */
#define turn_cleared_byte                0x7EAE4Cu  /* u8: cleared at the start of a turn, not seen read */
#define attack_flags                     0x7EAE4Du  /* u8: flags of the attack: bit 5 never misses, 4 ignores the kind of enemy, 2 gives a state, 1 steals */
#define attack_switches_more             0x7EAE4Eu  /* u8: more of the same: bit 7 the attack has no added effect */
#define attack_cleared_byte              0x7EAE4Fu  /* u8: cleared before each step of an attack, not seen read */
#define member_state_spare               0x7EAE51u  /* u8[3]: a mark of each member cleared when his states end, never set */
#define attack_answer_switches           0x7EAE55u  /* u8: byte of the action that says whether enemies answer it */
#define strength_loop_spare              0x7EAE56u  /* u8: cleared before the party's strength is worked out, read by nothing */
#define kept_step_effect                 0x7EAE57u  /* u8: the step's added effect, kept while targets are struck again and again */
#define shown_targets_together           0x7EAE58u  /* u16: all targets of both lists before one is taken off */
#define loot_marks_or_member_checked     0x7EAE5Au  /* u8[11]: by the fighter's number what an enemy still has: bit 7 to be robbed of, bit 6 to be dropped; the first byte counts the members whose menus are looked at */
#define payer_record_or_mp               0x7EAE5Bu  /* u16: record of the one who pays for a tech, then the magic points he has */
#define kept_fall_mark_by_fighter        0x7EAE62u  /* u8: base by fighter number for the kept marks that begin three bytes on */
#define kept_enemy_fall_marks            0x7EAE65u  /* u8[8]: the marks of enemies who fall, kept while others are shown */
#define fighter_stand_in                 0x7EAE6Du  /* u8[11]: who is struck in a fighter's place when he is gone */
#define effect_number_kept               0x7EAE78u  /* u8: number of the added effect while the weapon's own effect acts */
#define reserve_bits_left                0x7EAE79u  /* u16: bits of the known characters still to be looked at for experience */
#define confusion_seen_by_fighter        0x7EAE7Au  /* u8: base by fighter number for the confusion bit as last looked at; only enemies have room there */
#define action_whole_damage              0x7EAE7Bu  /* u16: all the damage of the action so far */
#define enemy_spare_marks                0x7EAE7Du  /* u8[8]: cleared at the start, read by nothing */
#define enemy_gone_by_fighter            0x7EAE82u  /* u8: base by fighter number for the marks that begin three bytes on */
#define enemy_gone_marks                 0x7EAE85u  /* u8[8]: 1 for an enemy whose fall was shown */
#define action_order_start               0x7EAE90u  /* u8: first byte of the order for the display, always 0 */
#define action_actor                     0x7EAE91u  /* u8: the battler who acts */
#define action_kind                      0x7EAE92u  /* u8: 0 nothing; 1 attack; 2 tech; 3 item */
#define action_number                    0x7EAE93u  /* u8: number of the attack, tech or item for the display */
#define shown_action_number              0x7EAE93u  /* u8: number of the tech or item */
#define action_attack_look               0x7EAE94u  /* u8: how a plain attack looks, for the display; bit 6 is read */
#define action_script_flags              0x7EAE94u  /* u8: bit 6: the second set of the script is wanted */
#define action_main_target               0x7EAE95u  /* u16: bit of the battler aimed at first */
#define action_partners                  0x7EAE97u  /* u8[2]: the battlers who act along or $FF */
#define action_all_targets               0x7EAE99u  /* u16: bits of all battlers aimed at */
#define action_critical                  0x7EAE9Bu  /* u8: bit 7: a critical hit */
#define action_look_mark                 0x7EAE9Bu  /* u8: cleared for a plain attack; the display reads its bit 7 */
#define enemy_defeated                   0x7EAEB0u  /* u8[8]: an enemy has been defeated and is to leave the picture */
#define enemy_falls_by_fighter           0x7EAEB0u  /* u8: base by fighter number for the marks that begin three bytes on */
#define any_enemy_falls                  0x7EAEB2u  /* u8: 1 when the fall of an enemy is to be shown */
#define enemy_falls                      0x7EAEB3u  /* u8[8]: 1 for each enemy whose fall is to be shown */
#define script_place_kept                0x7EAEBBu  /* u8: the entry of the enemies' order while an answer uses its place */
#define turn_spare_1                     0x7EAEBDu  /* u16: cleared at the start, read by nothing */
#define turn_spare_2                     0x7EAEBFu  /* u16: cleared at the start, read by nothing */
#define turn_spare_3                     0x7EAEC1u  /* u16: cleared at the start, read by nothing */
#define timer_bit                        0x7EAEC3u  /* u16: bit of the timer now being looked at */
#define party_counted                    0x7EAEC5u  /* u8: how many members are in the battle */
#define enemies_counted                  0x7EAEC6u  /* u8: how many places for enemies there are, always 8 */
#define fighters_counted                 0x7EAEC7u  /* u8: both together */
#define acting_enemy                     0x7EAEC8u  /* u8: the enemy whose script acts, 0 to 7 */
#define enemy_tested                     0x7EAEC9u  /* u16: which enemy a search goes through now */
#define chosen_count                     0x7EAECBu  /* u8: how many targets a script's choice found */
#define chosen_targets                   0x7EAECCu  /* u8[11]: the targets a script's choice found, $FF for none */
#define script_target_remembered         0x7EAED8u  /* u8[11]: the target a script has remembered, in the first byte */
#define script_action_kind               0x7EAEE3u  /* u8: kind of the enemy's action: 1 attack, 2 tech */
#define script_action_number             0x7EAEE4u  /* u8: number of the enemy's attack or tech */
#define script_action_reach              0x7EAEE5u  /* u8: code for the reach of the enemy's action */
#define attack_step                      0x7EAEE6u  /* u8[12]: the record of the attack's step in hand: kind, figures, effects */
#define service_argument                 0x7EAEF7u  /* u16: item or amount an item or money service was asked for */
#define service_place_or_rest            0x7EAEF9u  /* u16: first empty place of the bag, or the money left */
#define service_place_found              0x7EAEFBu  /* u8: 1 when an empty place of the bag was found */
#define who_stands                       0x7EAEFFu  /* u8[11]: by fighter: the character or kind of enemy who stands, $FF for nobody */
#define who_takes_part                   0x7EAF0Au  /* u8[11]: by fighter: the character or kind of enemy in the battle, standing or not */
#define fighter_place_flags              0x7EAF12u  /* u8[11]: marks by the fighter's number: bit 7 kept back, bit 6 does not count; used for enemies only */
#define enemy_place_flags                0x7EAF15u  /* u8[8]: bit 7: the enemy is held back and not yet in the battle */
#define show_spare_mark                  0x7EAF1Du  /* u8: cleared when a show's party is made, read by nothing */
#define member_asked                     0x7EAF1Eu  /* u8: the member a search for states looks at */
#define states_asked                     0x7EAF1Fu  /* u8: the bits of states a search looks for */
#define decoys_found                     0x7EAF20u  /* u8: how many of those found send enemies to others */
#define favoured_found                   0x7EAF21u  /* u8: how many of those found are to be aimed at first */
#define member_turn_runs                 0x7EAF22u  /* u8: 1 while a member's turn is carried out */
#define action_failed                    0x7EAF23u  /* u8: not 0: the action finds no target or cannot be done */
#define script_result                    0x7EAF24u  /* u8: how a script's condition or action came out: 0 done, 1 failed, 2 nothing more */
#define timers_held                      0x7EAF25u  /* u16: not 0: the turn timers stand still */
#define state_countdowns                 0x7EAF27u  /* u8[132]: what is left of each fighter's states: 12 kinds, 11 fighters each */
#define turn_waits                       0x7EAFABu  /* u8[11]: what each fighter still has to wait for his turn */
#define state_timer_marks                0x7EAFB6u  /* u8[132]: which of the state countdowns run, twelve lists of 11: 1 runs, more when it ran out; the first list is for stop */
#define poison_clock_marks               0x7EAFC1u  /* u8[11]: 1 for a fighter whom poison hurts again and again */
#define slow_clock_marks                 0x7EAFCCu  /* u8[11]: 1 for a fighter whose slowness runs out */
#define haste_clock_marks                0x7EAFD7u  /* u8[11]: 1 for a fighter whose haste runs out */
#define fourth_row_40_clock_marks        0x7EAFE2u  /* u8[11]: 1 for a fighter whose state of bit 6 in the fourth row runs out */
#define fifth_row_40_clock_marks         0x7EAFEDu  /* u8[11]: 1 for a fighter whose state of bit 6 in the fifth row runs out */
#define help_number_tiles                0x7EB000u  /* u8[3200]: tiles with the numbers 0 to 99, 32 bytes each */
#define layer_tiles                      0x7EB000u  /* u16[2048]: the four 8-dot tiles each of the 512 tiles of layers 1 and 2 is made of */
#define second_row_10_clock_marks        0x7EB00Eu  /* u8[11]: 1 for a fighter whose state of bit 4 in the second row runs out */
#define fifth_row_20_clock_marks         0x7EB019u  /* u8[11]: 1 for a fighter whose state of bit 5 in the fifth row runs out */
#define fifth_row_04_clock_marks         0x7EB024u  /* u8[11]: 1 for a fighter whose state of bit 2 in the fifth row runs out */
#define fourth_row_02_clock_marks        0x7EB02Fu  /* u8[11]: 1 for a fighter whose state of bit 1 in the fourth row runs out */
#define turn_clock_marks                 0x7EB03Au  /* u8[11]: not 0 for a fighter whose wait for a turn runs */
#define state_rounds_left                0x7EB045u  /* u8[143]: how many rounds each countdown still makes */
#define state_lengths                    0x7EB0D4u  /* u8[132]: full length of each countdown */
#define usual_turn_waits                 0x7EB158u  /* u8[11]: the whole wait of each fighter between two turns */
#define fighter_order_drawn              0x7EB163u  /* u8[11]: the drawn order in which timers and scripts go through the fighters */
#define script_places                    0x7EB16Eu  /* u8[11]: the order the scripts go by: who is in each place */
#define timer_next_fighter               0x7EB179u  /* u8[13]: for each timer the next place in the order */
#define timers_run_out                   0x7EB186u  /* u16: bits of the timers that ran out for a fighter */
#define member_ready                     0x7EB188u  /* u8[3]: not 0 for a member who may choose: his menu is open or waits */
#define turn_actor                       0x7EB18Bu  /* u8: the fighter whose action it is */
#define turn_action                      0x7EB18Cu  /* u8: number of the tech or item of that action */
#define attack_note                      0x7EB18Eu  /* u8[4]: what a target remembers of an attack: who and which way, its number, its element */
#define last_attack_notes                0x7EB192u  /* u8[44]: that note for each fighter: 4 bytes each */
#define member_place_of                  0x7EB1BEu  /* u8[7]: by character: his place in the party, bit 7 for not there */
#define second_condition_mark            0x7EB1CFu  /* u8: whether a script's part has a second condition, and whether its target is kept */
#define script_part_start                0x7EB1D0u  /* u16: where the part of an enemy's script being tested begins */
#define script_place                     0x7EB1D2u  /* u16: where an enemy's script is read */
#define script_next_actions              0x7EB1D4u  /* u16[8]: where each enemy's script goes on */
#define script_prepared_actions          0x7EB1E4u  /* u16[8]: the place of the action that was prepared for each enemy */
#define attacker_record                  0x7EB1F4u  /* u16: the attacker's record, from the first */
#define target_record                    0x7EB1F6u  /* u16: the target's record, from the first */
#define other_record                     0x7EB1F8u  /* u16: where a third fighter's record is */
#define attack_marks                     0x7EB1FCu  /* u8: marks of the attack in hand: bit 1 is a member's plain attack */
#define struck_fighter                   0x7EB1FDu  /* u8: the fighter being struck */
#define step_missed                      0x7EB200u  /* u8: how the last step came out: $80 for a miss */
#define points_kind                      0x7EB202u  /* u8: what the points entered are: bit 7 a gain, bit 6 magic points */
#define result_flags_entered             0x7EB203u  /* u8: the same while they are entered in the list */
#define script_condition_code            0x7EB239u  /* u8: the code of the script's condition being tested */
#define enemy_search_order               0x7EB23Au  /* u8[8]: the order in which enemies aim at the fighters */
#define enemy_script_break_by_fighter    0x7EB23Fu  /* u8: base by fighter number for the marks that begin three bytes on */
#define enemy_script_marks               0x7EB242u  /* u8[8]: $FF for an enemy whose script starts over */
#define enemy_script_results             0x7EB24Au  /* u8[8]: how each enemy's script came out last */
#define script_enemy                     0x7EB252u  /* u8: the enemy whose script is read, 0 to 7 */
#define script_spare_mark                0x7EB253u  /* u8: cleared at the start, read by nothing */
#define script_part_numbers              0x7EB263u  /* u8[8]: which part of its script each enemy is in */
#define confusion_target_by_fighter      0x7EB268u  /* u8: base by fighter number: $FF makes a confused fighter choose anew; only enemies have room there */
#define enemy_script_parts_begun         0x7EB26Bu  /* u8[8]: the part whose first action was already taken or $FF */
#define script_action_found              0x7EB273u  /* u16: the place of the action just found */
#define growing_record                   0x7EB285u  /* u16: the saved record whose levels are worked out */
#define second_growing_record            0x7EB287u  /* u16: the record of the second in the order */
#define third_growing_record             0x7EB289u  /* u16: the record of the third in the order */
#define level_reached                    0x7EB28Bu  /* u8: not 0: the experience was enough for a level */
#define spoils_experience                0x7EB28Cu  /* u16: experience of the battle */
#define growth_place                     0x7EB294u  /* u16: place of the character's growth in its table */
#define states_given_marks               0x7EB29Au  /* u8[11]: the states a step has given to each fighter */
#define spoils_money                     0x7EB2A5u  /* u16: money of the battle */
#define spoils_items                     0x7EB2A7u  /* u8[6]: items left by enemies: three by chance, three for certain */
#define chosen_target                    0x7EB2AEu  /* u8: the fighter the actor aimed at */
#define spoils_to_tell                   0x7EB2AFu  /* u8: what there is to tell: bit 7 experience, 6 money, 5 items, 4 technique points */
#define member_level_news                0x7EB2B0u  /* u8[3]: bit 7: the member has reached a level */
#define member_tech_news                 0x7EB2B3u  /* u8[3]: techniques just learnt: bit 3 one's own, bit 2 of a pair, bit 1 of all three; also what the enemies' script marks are counted from */
#define enemy_script_ready               0x7EB2B6u  /* u8[8]: 1 for an enemy whose script stands at an action, 0 when it is to be searched anew */
#define random_spread                    0x7EB2BEu  /* u16: random part of the damage */
#define answers_due                      0x7EB2C0u  /* u8: not 0: enemies who were struck may answer */
#define tech_group_offset                0x7EB2C1u  /* u16: where the characters of the tech stand in the table of groups */
#define tech_record_offset               0x7EB2C3u  /* u16: where the record of the tech in hand begins */
#define step_record_offset               0x7EB2C5u  /* u16: where the record of the step in hand begins */
#define attack_step_number               0x7EB2C7u  /* u8: which step of the attack is being done, 0 to 2 */
#define attack_step_record               0x7EB2C8u  /* u8: the number of that step's record */
#define attack_step_count                0x7EB2C9u  /* u8: counts the steps along with the number, not seen read */
#define tech_wide_flags                  0x7EB2CAu  /* u8: flags of the tech that go to each of its steps */
#define step_actor                       0x7EB2CBu  /* u8: who does the step */
#define step_effect                      0x7EB2CCu  /* u8: added effect of the step */
#define element_place                    0x7EB2CDu  /* u8: place of the element in the record's four figures */
#define element_figure                   0x7EB2CEu  /* u8: how the target takes that element */
#define element_divisor                  0x7EB2CFu  /* u8: what the figure counts as 1 */
#define battle_count_in_hand             0x7EB2D0u  /* u8: a count for the moment: strikes still to come, the place in the group of the one who pays, the member whose techniques are looked at */
#define learning_character               0x7EB2D1u  /* u8: his character */
#define group_in_hand                    0x7EB2D2u  /* u8: which group of characters is looked at */
#define fighter_checked_or_character_bits 0x7EB2D3u  /* u8[3]: the fighter whose standing is being looked at; while techniques are learnt, the bit of each member's character */
#define walk_kept_for_answer             0x7EB2D5u  /* u8: how an enemy walked before he answers a hit */
#define group_character_bits             0x7EB2D6u  /* u8[4]: the bits of the three pairs and of all three */
#define technique_learnt                 0x7EB2DAu  /* u8: 0: the points were enough for the technique */
#define spoils_technique_points          0x7EB2DBu  /* u24: technique points of the battle */
#define group_bits_in_hand               0x7EB2DEu  /* u8: bits of the characters of the group in hand */
#define group_technique_bit              0x7EB2DFu  /* u8: bit of the technique in the group's byte */
#define group_techniques_left            0x7EB2E0u  /* u8: techniques of the group still to be looked at */
#define known_by_character               0x7EB2E1u  /* u8[8]: how many techniques each character of the group knows, $FF for the others */
#define group_knows_too_little           0x7EB2E9u  /* u8: $FF: one of the group knows too little */
#define tech_characters                  0x7EB2EAu  /* u8[3]: the characters who take part in the tech, $FF for nobody */
#define kept_target_count                0x7EB2EDu  /* u8: how many targets the attack has, for each of its steps */
#define group_technique_number           0x7EB304u  /* u8: number of the technique of two or three in hand */
#define pair_techniques_new              0x7EB305u  /* u8[10]: new techniques of pairs or $FF */
#define pair_techniques_place            0x7EB30Fu  /* u8: place in that list */
#define triple_technique_new             0x7EB310u  /* u8: new technique of all three */
#define levels_reached                   0x7EB311u  /* u8[3]: how many levels each member has reached */
#define struck_place                     0x7EB315u  /* u8: place in the list of fighters struck */
#define usual_most_hit_points            0x7EB316u  /* u16[3]: the most hit points of each member without his accessory */
#define draw_highest                     0x7EB31Eu  /* u8: end of the range of a random draw */
#define demonstration_kept               0x7EB31Fu  /* u8: the switch of the demonstration battle while the battle is set up */
#define script_counters                  0x7EB320u  /* u8[8]: a counter each enemy's script can use */
#define fighter_point_changes            0x7EB328u  /* u8[132]: what each fighter loses or gains: 4 bytes each, 44 for each part of the action */
#define fighters_struck                  0x7EB3ACu  /* u8[11]: the fighters the action was aimed at, kept for their answers */
#define turn_attacker                    0x7EB3B7u  /* u8: who acted in the turn that is answered now */
#define script_next_step                 0x7EB3B8u  /* u8: how a script goes on after an action: strike, show or read on */
#define party_may_answer                 0x7EB3B9u  /* u8: 1 when an enemy's action has given the party occasion to strike back */
#define member_accessories               0x7EB3BAu  /* u8[3]: accessory of each member, for the saving of magic points */
#define money_for_experience             0x7EB3BDu  /* u8: how many wear what turns experience into money */
#define next_menu_member                 0x7EB3BEu  /* u8: member whose menu is looked at next */
#define theft_outcome                    0x7EB3BFu  /* u8: how a theft ended: 0 none, $FE it failed, $FF nothing was left, 1 got the item, bit 1 it goes into the item menu */
#define countdown_or_order_fighter       0x7EB3C0u  /* u16: the fighter whose countdown is stepped, or the member looked at while the order of waiting is set out */
#define wait_order_spare                 0x7EB3C2u  /* u16: cleared at the start, read by nothing */
#define countdown_or_order_place         0x7EB3C4u  /* u16: place in the list of all countdowns, or in the list of waits */
#define script_message                   0x7EB3C7u  /* u8: message an action shows, 0 for none */
#define tech_cannot_be_used              0x7EB3C8u  /* u8: $FF when somebody has not the magic points or his techs are locked */
#define member_order_kind                0x7EB3C9u  /* u8: kind of the member's order: bit 7 attack, 6 item, 5 tech */
#define action_place_kept                0x7EB3CAu  /* u16: the place in an enemy's script while he answers a hit */
#define tech_news_place                  0x7EB3CCu  /* u16: place in the list of new techniques */
#define member_techniques_new            0x7EB3CEu  /* u8[24]: new techniques of each member, 8 places each, $FF for none */
#define second_draw_place                0x7EB3E6u  /* u8: place in the table of random numbers for the second kind of draw */
#define members_to_withdraw              0x7EB3E7u  /* u8[3]: 1 for each member whose order is taken back */
#define fighter_cannot_act               0x7EB3EAu  /* u8: answer of the look whether a fighter is down, asleep, confused or stopped */
#define order_groups                     0x7EB3EBu  /* u8[9]: for each member himself and the partners of his order, $FF for nobody */
#define last_member_to_act               0x7EB3F4u  /* u8: the member whose order was carried out last */
#define message_tiles_before             0x7EB3FEu  /* u8[2]: the word before the message band's tiles: the clearing counts down to it */
#define message_tiles_upper              0x7EB400u  /* u8[512]: tiles of the message band, upper half */
#define map_data_sizes                   0x7EB500u  /* u8: the unpacked map: sizes of layers 1 and 2 */
#define map_data_switches                0x7EB501u  /* u8: layer 3's size, and what layers there are and how they go */
#define map_data_drift_2                 0x7EB502u  /* u8: layer 2's own movement */
#define map_data_drift_3                 0x7EB503u  /* u8: layer 3's own movement */
#define map_data_screens                 0x7EB504u  /* u8: what the main and the sub screen show */
#define map_data_colour_mixing           0x7EB505u  /* u8: the colour arithmetic */
#define message_tiles_lower              0x7EB600u  /* u8[512]: tiles of the message band, lower half */
#define circle_width_before              0x7EB7FFu  /* u8: the byte before the widths: base for lines counted from 1 */
#define big_tile_parts                   0x7EB800u  /* u16[1024]: the four small tiles of each of the 256 big tiles of a map */
#define circle_widths                    0x7EB800u  /* u8[256]: half the width of a circle at each line from its middle */
#define circle_edges_above               0x7EB900u  /* u8[256]: edges of a circle for the lines above its middle */
#define circle_edges_below               0x7EBA00u  /* u8[256]: edges of a circle for the lines from its middle down */
#define battle_brightness                0x7EBB00u  /* u8: brightness of the picture */
#define scene_drift_x                    0x7EBB01u  /* u16: the scene's own movement across */
#define scene_drift_y                    0x7EBB03u  /* u16: the scene's own movement down */
#define cleared_line_block               0x7EBB05u  /* u8[384]: 384 bytes cleared at the battle's start and not used by name */
#define colour_band_blue                 0x7EBB06u  /* u8[127]: the colour band, blue: four bytes an entry, first the layers it is mixed with, then the intensity */
#define colour_band_green                0x7EBB86u  /* u8[127]: the colour band, green: four bytes an entry, first the layers it is mixed with, then the intensity */
#define colour_band_red                  0x7EBC06u  /* u8[127]: the colour band, red: four bytes an entry, first the layers it is mixed with, then the intensity */
#define line_bg1_map                     0x7EBC85u  /* u8: background 1's map place for the line tables */
#define line_bg2_map                     0x7EBC86u  /* u8: background 2's map place */
#define line_bg3_map                     0x7EBC87u  /* u8: background 3's map place */
#define line_bg4_map                     0x7EBC88u  /* u8: background 4's map place */
#define line_bg1_scroll                  0x7EBC89u  /* u16[64]: background 1's position, across and down, for 32 line entries */
#define line_bg2_scroll                  0x7EBD09u  /* u16[64]: background 2's position */
#define line_bg3_scroll                  0x7EBD89u  /* u16[128]: background 3's position, 64 line entries */
#define hundreds_tiles                   0x7EBDC0u  /* u8[960]: tiles with the hundreds and the left part of the tens */
#define screen_layers                    0x7EBE89u  /* u16: layers on the main and the sub screen */
#define window_layers                    0x7EBE8Bu  /* u16: layers the windows cut on both screens */
#define screen_layers_sent               0x7EBE8Du  /* u16: layers of the picture as the line tables send them this frame */
#define window_layers_sent               0x7EBE8Fu  /* u16: layers the windows cut, as the line tables send them this frame */
#define colour_math                      0x7EBE91u  /* u16: how colours mix, and which layers do */
#define fixed_colour_now                 0x7EBE93u  /* u16: the fixed colour that is mixed in */
#define colour_math_sent                 0x7EBE95u  /* u16: colour mixing as the line tables send it this frame */
#define fixed_colour_sent                0x7EBE97u  /* u16: the fixed colour as the line tables send it this frame */
#define screen_mode                      0x7EBE99u  /* u16: the picture mode */
#define menu_maps                        0x7EBE9Bu  /* u16[2]: tile map places on the lines of the menu's windows */
#define menu_scroll_bg1                  0x7EBE9Fu  /* u16[4]: scroll places of background 1 on the lines of the menu's windows, across and down, two pairs */
#define menu_scroll_bg2                  0x7EBEA7u  /* u16[2]: scroll place of background 2 on those lines */
#define menu_text_lines_upper            0x7EBEABu  /* u16[96]: scroll places of background 3 for 48 lines of the windows at the top, across and down */
#define menu_text_lines_lower            0x7EBF6Bu  /* u16[96]: the same for the windows at the bottom */
#define layer3_tiles                     0x7EC000u  /* u16[1024]: the four 8-dot tiles each of the 256 tiles of layer 3 is made of */
#define menu_layers                      0x7EC02Bu  /* u16[2]: layers shown on the lines of the menu's windows */
#define menu_shading                     0x7EC02Fu  /* u8[288]: colour mixing on the lines of the menu's windows, four bytes a line */
#define menu_picture_mode                0x7EC14Fu  /* u8[2]: picture mode on the lines of the menu's windows */
#define whole_window_edges_one           0x7EC151u  /* u16: edges of the first window where it covers all or nothing, this frame */
#define whole_window_edges_two           0x7EC153u  /* u16: the same for the second window */
#define window_edges_one_wanted          0x7EC155u  /* u16: what the first becomes in the next frame */
#define window_edges_two_wanted          0x7EC157u  /* u16: what the second becomes */
#define menu_edges_spare_one             0x7EC159u  /* u16: edges of the first window on lines that do not change */
#define menu_edges_spare_two             0x7EC15Bu  /* u16: edges of the second window on lines that do not change */
#define line_table_one_lead              0x7EC15Du  /* u8[4]: entry before the first line table: filling loops count down to it and a ripple begins its scroll table here */
#define line_table_one                   0x7EC161u  /* u8[896]: made in even frames while the other is shown, four bytes a line: left and right edge of both windows, or the scroll of a rippled layer */
#define line_table_two_lead              0x7EC4DDu  /* u8[4]: entry before the second line table */
#define line_table_two                   0x7EC4E1u  /* u8[896]: the same table made in odd frames */
#define layer1_strip_buffer              0x7EC800u  /* u16[64]: a drawn row of layer 1; at the start the buffer of 4096 bytes for a whole layer */
#define whirl_pattern_map                0x7EC800u  /* u8[2048]: the pattern's tile map, unpacked behind the program */
#define window_choice_bg12               0x7EC861u  /* u8: which windows backgrounds 1 and 2 use */
#define window_choice_bg34               0x7EC862u  /* u8: which windows backgrounds 3 and 4 use */
#define window_choice_sprites            0x7EC863u  /* u8: which windows sprites and colours use */
#define window_logic_layers              0x7EC864u  /* u8: how the two windows combine for the backgrounds */
#define window_logic_sprites             0x7EC865u  /* u8: how they combine for sprites and colours */
#define fixed_colour_wanted              0x7EC866u  /* u8: the fixed colour as scripts set it */
#define line_table_maps                  0x7EC867u  /* u8[45]: line table: map places */
#define layer1_column_buffer             0x7EC880u  /* u16[32]: a drawn column of layer 1 */
#define line_table_bg1                   0x7EC894u  /* u8[45]: line table: background 1's position */
#define line_table_bg2                   0x7EC8C1u  /* u8[45]: line table: background 2's position */
#define line_table_bg3                   0x7EC8EEu  /* u8[45]: line table: background 3's position */
#define line_table_layers                0x7EC91Bu  /* u8[45]: line table: layers and their windows */
#define line_table_math                  0x7EC948u  /* u8[45]: line table: colour mixing */
#define line_table_mode                  0x7EC975u  /* u8[45]: line table: picture mode */
#define flight_colours                   0x7EC995u  /* u8[257]: the landscape's first set of colours, unpacked behind the program */
#define line_table_windows_a             0x7EC9A2u  /* u8[45]: line table: window edges, one frame */
#define line_table_windows_b             0x7EC9CFu  /* u8[45]: line table: window edges, the other frame */
#define effect_map_count                 0x7EC9FCu  /* u8: record of the effect: number of tile maps, and a bit of the tile set's number */
#define effect_tile_set                  0x7EC9FDu  /* u8: record of the effect: first tile set */
#define effect_map_number                0x7EC9FEu  /* u16: record of the effect: first packed tile map */
#define effect_map_base                  0x7ECA00u  /* u8: record of the effect: number its scripts count maps from */
#define effect_map_rows                  0x7ECA01u  /* u8: record of the effect: rows of a tile map */
#define fixed_scroll_places              0x7ECA02u  /* u16[10]: scroll places of parts of the picture that never move, across and down, five pairs */
#define effect_map_place                 0x7ECA16u  /* u8: which of four places in video RAM the next tile map goes to */
#define effect_map_ready                 0x7ECA17u  /* u8: a tile map waits to be sent */
#define effect_map_source                0x7ECA18u  /* u16: where that tile map lies */
#define effect_map_base_kept             0x7ECA1Bu  /* u16: copy of two bytes of the effect's record */
#define line_channels_on                 0x7ECA1Du  /* u8: which line channels run */
#define window_move                      0x7ECA1Eu  /* u8: 0 the windows stand; 1 opening; $80 closing; $FF start opening */
#define window_move_steps                0x7ECA1Fu  /* u8: steps left of opening or closing */
#define frame_wait_mark                  0x7ECA20u  /* u8: set by the program that waits; the vertical blank clears it */
#define window_layout                    0x7ECA21u  /* u8: which of the two places the battle windows are at */
#define window_layout_shown              0x7ECA22u  /* u8: the layout whose line tables are loaded */
#define layout_button_held               0x7ECA23u  /* u8: the button that changes the layout is still held */
#define load_line_tables                 0x7ECA24u  /* u8: the line tables are to be loaded */
#define screen_layout                    0x7ECA25u  /* u8: which set of line tables: 0 the windows, 2 opened, 8 leaving, 12 closing, 14 closed */
#define transfer_part_waits              0x7ECA26u  /* u8: a part of a large transfer waits for the vertical blank */
#define transfer_source                  0x7ECA27u  /* u16: where that part comes from */
#define transfer_source_bank             0x7ECA29u  /* u8: bank of its source */
#define transfer_target                  0x7ECA2Au  /* u16: the word of video memory it goes to */
#define transfer_part_size               0x7ECA2Cu  /* u16: how many bytes that part has */
#define transfer_size_left               0x7ECA2Eu  /* u16: bytes of the large transfer still to go */
#define transfer_last_part               0x7ECA30u  /* u16: set with the last part of a large transfer */
#define script_running                   0x7ECA32u  /* u8: screen scripts, two records 16 bytes apart: the script runs */
#define script_map_base                  0x7ECA33u  /* u16: screen scripts, two records 16 bytes apart: first tile map of the effect and rows of a map */
#define script_pointer                   0x7ECA35u  /* u16: screen scripts, two records 16 bytes apart: the next step */
#define script_bank                      0x7ECA37u  /* u8: screen scripts, two records 16 bytes apart: its bank */
#define script_step_frames               0x7ECA38u  /* u8: screen scripts, two records 16 bytes apart: frames a step lasts */
#define script_step_countdown            0x7ECA39u  /* u8: screen scripts, two records 16 bytes apart: frames until the next step */
#define script_frame_offset              0x7ECA3Au  /* u16: screen scripts, two records 16 bytes apart: added to the number of a frame */
#define script_swing_way                 0x7ECA52u  /* u16: screen scripts, two records 16 bytes apart: which way a bobbing layer goes */
#define script_swing_middle              0x7ECA54u  /* u16: screen scripts, two records 16 bytes apart: the middle it bobs about */
#define script_layer_x                   0x7ECA5Au  /* u16: screen scripts, two records 16 bytes apart: place of the layer across, as scroll */
#define script_layer_y                   0x7ECA5Cu  /* u16: screen scripts, two records 16 bytes apart: place of the layer down, as scroll */
#define script_moved_x                   0x7ECA5Eu  /* u16: screen scripts, two records 16 bytes apart: how far the layer has moved across */
#define script_moved_y                   0x7ECA60u  /* u16: screen scripts, two records 16 bytes apart: how far the layer has moved down */
#define script_loop_start                0x7ECA72u  /* u16: screen scripts, two records 16 bytes apart: where a loop goes back to */
#define script_loop_count                0x7ECA74u  /* u8: screen scripts, two records 16 bytes apart: rounds of the loop done */
#define script_return_place              0x7ECA75u  /* u16: screen scripts, two records 16 bytes apart: where a call goes back to */
#define script_line_positions            0x7ECA77u  /* u16: screen scripts, two records 16 bytes apart: positions of the two turning lines */
#define script_curve_step                0x7ECA79u  /* u8: screen scripts, two records 16 bytes apart: step in the table of a fall */
#define script_variables_kept            0x7ECA7Au  /* u16[4]: screen scripts, two records 16 bytes apart: random numbers, saved line positions, or the angles of a path */
#define scroll_builder                   0x7ECA92u  /* u8: how the scroll tables are built: 0 plain, 1 with the effect, 2 and 3 with waves */
#define effect_script_numbers            0x7ECA93u  /* u8[2]: the effect's two scripts, $FF for none */
#define effect_colour_sets               0x7ECA95u  /* u8[2]: the effect's two colour sets, $FF for none */
#define line_start                       0x7ECA9Bu  /* u16: turning line: one end, across and down */
#define line_end                         0x7ECA9Du  /* u16: turning line: other end, across and down */
#define line_directions                  0x7ECA9Fu  /* u8[2]: a slanting line: which way it goes across and down, 1 or -1 */
#define line_length_x                    0x7ECAA1u  /* u8: a slanting line: dots across */
#define line_length_y                    0x7ECAA2u  /* u8: a slanting line: lines down */
#define line_angle                       0x7ECAA3u  /* u8: direction of a slanting line, 256 to the circle, 0 to the right */
#define circle_radius                    0x7ECAA4u  /* u8[2]: radius of each of the two circles */
#define circle_x                         0x7ECAA6u  /* u8[2]: middle of each circle, across */
#define circle_y                         0x7ECAA8u  /* u8[2]: middle of each circle, down */
#define circle_number                    0x7ECAAAu  /* u8: the circle being drawn */
#define map_byte_step                    0x7ECAABu  /* u16: step between the bytes of a packed tile map; bit 7: a ring of 32 */
#define map_ring_count                   0x7ECAADu  /* u8: counts the bytes of such a ring */
#define map_masks                        0x7ECAAEu  /* u8[32]: two bytes a row: which tiles are not empty */
#define tile_set_count                   0x7ECACEu  /* u8: counts the tile sets built */
#define sprite_set_place                 0x7ECACFu  /* u8: which place in video memory the next sprite tile set goes to */
#define sprite_set_places_end            0x7ECAD0u  /* u8: the place at which the tile sets end */
#define circle_style                     0x7ECAD1u  /* u8[2]: how each circle is drawn: inside or outside, whole or in part */
#define first_tiles_wait                 0x7ECAD3u  /* u8: the battle's first tiles are to be sent */
#define triangle_x                       0x7ECAD4u  /* u8[2]: two triangles, side by side: middle, across */
#define triangle_y                       0x7ECAD6u  /* u8[2]: two triangles, side by side: middle, down */
#define triangle_depth                   0x7ECAD8u  /* u8[2]: two triangles, side by side: depth */
#define triangle_corner_distances        0x7ECADAu  /* u8[6]: two triangles, side by side: distance of each of the three corners from the middle */
#define triangle_squeeze_x               0x7ECAE0u  /* u8[2]: two triangles, side by side: angle whose sine makes it narrower */
#define triangle_squeeze_y               0x7ECAE2u  /* u8[2]: two triangles, side by side: angle whose sine makes it lower */
#define triangle_corner_angles           0x7ECAE4u  /* u8[6]: two triangles, side by side: angle of each of the three corners */
#define triangle_corners                 0x7ECAEAu  /* u8[12]: two triangles, side by side: the three corners on the screen, across and down for each */
#define triangle_turns                   0x7ECAF6u  /* u8[6]: two triangles, side by side: its angles about the three axes */
#define triangle_scale                   0x7ECAFCu  /* u8[2]: two triangles, side by side: size, 255 for the whole */
#define turned_x                         0x7ECAFEu  /* u8: the turned point, across */
#define turned_y                         0x7ECB00u  /* u8: the turned point, down */
#define turned_depth                     0x7ECB02u  /* u8: the turned point, depth */
#define point_x                          0x7ECB06u  /* u8: the point to turn, across */
#define point_y                          0x7ECB08u  /* u8: the point to turn, down */
#define point_depth                      0x7ECB0Au  /* u8: the point to turn, depth */
#define saved_triangles                  0x7ECB0Eu  /* u8[336]: eight places to save both triangles in, 42 bytes each */
#define window_number                    0x7ECC64u  /* u8: which of the two windows is drawn */
#define interrupt_kept_scratch           0x7ECC65u  /* u8[44]: the main program's scratch bytes while an interrupt works */
#define wave_angle                       0x7ECC90u  /* u8: angle the waves have come to */
#define battle_bg1_waves                 0x7ECC91u  /* u16: background 1 is to wave */
#define battle_bg2_waves                 0x7ECC93u  /* u16: background 2 is to wave */
#define battle_bg3_waves                 0x7ECC95u  /* u16: background 3 is to wave */
#define presses_now                      0x7ECC97u  /* u16: buttons that count this frame */
#define buttons_held_now                 0x7ECC99u  /* u16: buttons held this frame */
#define repeat_countdown                 0x7ECC9Bu  /* u16: frames until held buttons count again */
#define sprite_set_planes                0x7ECC9Du  /* u8[4]: which planes the four groups of a sprite tile set take, two copies of a word */
#define window_layout_at_start           0x7ECCA1u  /* u8: which place the menu's windows had at the battle's start */
#define effect_number                    0x7ECCA2u  /* u16: number of the screen effect */
#define shake_bg1_x                      0x7ECCA4u  /* u16: shaking of background 1 across */
#define shake_bg1_y                      0x7ECCA6u  /* u16: shaking of background 1 down */
#define shake_bg2_x                      0x7ECCA8u  /* u16: shaking of background 2 across */
#define shake_bg2_y                      0x7ECCAAu  /* u16: shaking of background 2 down */
#define shake_bg3_x                      0x7ECCACu  /* u16: shaking of background 3 across */
#define shake_bg3_y                      0x7ECCAEu  /* u16: shaking of background 3 down */
#define shake_x_on                       0x7ECCB0u  /* u8: the picture shakes across */
#define shake_x_distance                 0x7ECCB1u  /* u8: the scattered distance across */
#define shake_x_count                    0x7ECCB2u  /* u8: frames since that distance was drawn */
#define shake_x_period                   0x7ECCB3u  /* u8: frames until the next is drawn */
#define shake_x_fade_count               0x7ECCB4u  /* u8: frames since the strength changed */
#define shake_x_fade_period              0x7ECCB5u  /* u8: frames until it changes again */
#define shake_x_strength                 0x7ECCB6u  /* u8: strength of the shaking across */
#define shake_x_goal                     0x7ECCB7u  /* u8: strength it goes to */
#define shake_y_on                       0x7ECCB8u  /* u8: the picture shakes down */
#define shake_y_distance                 0x7ECCB9u  /* u8: the scattered distance down */
#define shake_y_count                    0x7ECCBAu  /* u8: frames since that distance was drawn */
#define shake_y_period                   0x7ECCBBu  /* u8: frames until the next is drawn */
#define shake_y_fade_count               0x7ECCBCu  /* u8: frames since the strength changed */
#define shake_y_fade_period              0x7ECCBDu  /* u8: frames until it changes again */
#define shake_y_strength                 0x7ECCBEu  /* u8: strength of the shaking down */
#define shake_y_goal                     0x7ECCBFu  /* u8: strength it goes to */
#define shake_layers                     0x7ECCC0u  /* u8: which backgrounds shake: two bits each from the top */
#define ordered_colour_changes           0x7ECCC1u  /* u8[23]: two colour changes ordered for the field's routine */
#define ordered_fade                     0x7ECCD8u  /* u8[13]: a fade ordered for the field's routine */
#define colour_order                     0x7ECCE5u  /* u8: bit 7: the fade is ordered; else the two changes */
#define layers_to_restore                0x7ECCEAu  /* u8: a screen effect is over and the background's tiles are to come back */
#define message_countdown                0x7ECCEBu  /* u8: frames until the message goes */
#define message_band_open                0x7ECCECu  /* u8: $10 while the message band is shown */
#define message_timed                    0x7ECCEDu  /* u8: the countdown of the message runs */
#define kept_effect_colours              0x7ECCEEu  /* u8[16]: the eight colours effects borrow, kept */
#define dissolve_step                    0x7ECCFEu  /* u8: steps of the dissolve done */
#define dissolve_point                   0x7ECCFFu  /* u8: number of the point that vanished last */
#define dissolving_battler               0x7ECD00u  /* u8: the battler that dissolves */
#define dissolve_pattern                 0x7ECD01u  /* u8: which of eight numbers separates the vanishing points */
#define battle_paused                    0x7ECD02u  /* u8: the start button has paused the battle: the program waits and the music stands still until it is pressed again; slow motion stops frames with it too */
#define pause_button_held                0x7ECD03u  /* u8: Start is still held */
#define colour_band_dimming              0x7ECD04u  /* u8: how much is taken off the brightness of the colour band; starts at $1F and goes down by 1 a call, so the band fades in */
#define help_printing                    0x7ECD05u  /* u8: an explanation still has letters to print */
#define help_subject                     0x7ECD06u  /* u8: what is being explained, $FF for nothing */
#define keep_effect_screen               0x7ECD07u  /* u8: the screen is not to be brought back after the effect */
#define beam_angle                       0x7ECD08u  /* u8: direction of a beam, 256 to the circle */
#define cleared_word_at_start            0x7ECD0Au  /* u16: cleared at the battle's start and not used again */
#define background_tiles_used            0x7ECD0Cu  /* u8: an effect's tiles stand where the background's were */
#define beam_corners                     0x7ECD0Du  /* u8[16]: four corners of the beam of each window, across and down */
#define speech_shown                     0x7ECD1Du  /* u16: an enemy's speech is shown: explanations stay away */
#define sent_map_place                   0x7ECD1Fu  /* u8: place of the tile map sent last */
#define sent_map_source                  0x7ECD20u  /* u24: the tile map sent last; the third byte is only cleared along with it */
#define effect_sound_wait                0x7ECD23u  /* u8: a sound ordered by an effect waits */
#define effect_sound                     0x7ECD24u  /* u8: the sound an effect has ordered */
#define effect_sound_place               0x7ECD25u  /* u16: its place between the speakers, $80 in the middle */
#define kept_battle_setup_flags          0x7ECD27u  /* u8: the field's marks for the battle, kept from its start; bit 5: the layout cannot be changed */
#define spiral_count                     0x7ECD28u  /* u8: counts the turns of an effect that spirals */
#define effect_holds_sprites             0x7ECD29u  /* u8: the effect wants the battle's sprites to stand still */
#define effect_keeps_sprites             0x7ECD2Du  /* u8: the effect does not want the sprites hidden before they are drawn */
#define effect_no_line_wait              0x7ECD2Eu  /* u8: the effect does not want the wait for a picture line */
#define kept_animation_kinds             0x7ECD2Fu  /* u8[8]: the first byte of each palette animation, kept to go back to */
#define line_split_distance              0x7ECD37u  /* u8: how far even and odd lines have been drawn apart */
#define window_fill_count                0x7ECD38u  /* u16: grows while a window is filled */
#define window_wave_count                0x7ECD3Au  /* u16: grows while a window's edge waves */
#define effect_colour_count              0x7ECD3Cu  /* u8: counts the calls of an effect's colour step */
#define scene_sheet_entry                0x7ECD3Du  /* u16: which entry of the list of tile sheets is being loaded */
#define scene_sheet_vram                 0x7ECD3Fu  /* u16: where in video RAM that sheet goes */
#define scene_sheet_count                0x7ECD41u  /* u8: how many of the four sheets are done */
#define scene_picture                    0x7ECD42u  /* u8: the background picture being loaded */
#define extra_tiles_loading              0x7ECD43u  /* u8: extra tiles for an effect are being loaded */
#define extra_tiles_wanted               0x7ECD44u  /* u8: a script has asked for extra tiles */
#define extra_tiles_number               0x7ECD45u  /* u8: which extra tiles */
#define layers_allowed                   0x7ECD46u  /* u8: the layers that opcodes may switch on */
#define scene_waves                      0x7ECD47u  /* u8[128]: offsets across and down of the second background for 32 line entries, in the last battle */
#define scene_wave_step                  0x7ECDC7u  /* u8: step of the background's waves, one more each frame */
#define scene_waves_off                  0x7ECDC8u  /* u8: not 0: the background does not wave */
#define scene_colour_count               0x7ECDC9u  /* u8: counts from 13 to 0, a step of the scene's colours */
#define scene_colour_set                 0x7ECDCCu  /* u16[14]: the fourteen running colours of the last battle's background */
#define scene_colour_set_again           0x7ECDE8u  /* u16[14]: the same fourteen, so that they can be read from any start */
#define scene_colours_moving             0x7ECE0Au  /* u8: the darkened scene's colours still change */
#define scene_colours_step               0x7ECE0Bu  /* u8: which stage they are in */
#define scene_colours_shown              0x7ECE0Cu  /* u8: which set of running colours is shown, 1 to 8 */
#define scene_colours_frames             0x7ECE0Du  /* u8: frames left of the change to another set */
#define scene_colours_order              0x7ECE0Eu  /* u8: bit 7: the scene's colours are to go to a new state */
#define long_transfer                    0x7ECE0Fu  /* u8: a large transfer has the vertical blank to itself */
#define script_signal                    0x7ECE10u  /* u8: one screen script signals to the other */
#define transfer_busy                    0x7ECE11u  /* u8: a transfer in several parts is under way */
#define palette_animations_held          0x7ECE12u  /* u8: the palettes' animations are stopped */
#define scene_colours_pace               0x7ECE13u  /* u8: mask of the frame counter: when the scene's colours change */
#define message_half                     0x7ECE14u  /* u8: which half of the message band is sent next */
#define cleared_byte_at_start            0x7ECE15u  /* u8: cleared at the battle's start and not used again */
#define pause_locked                     0x7ECE16u  /* u8: the battle cannot be paused while the windows move */
#define speech_line                      0x7ECE17u  /* u8: the enemy's line that is shown, $FF for none */
#define speech_line_next                 0x7ECE18u  /* u8: the line being prepared */
#define slow_motion_count                0x7ECE19u  /* u8[2]: counts frames of the slow motion left from the game's making */
#define hold_colour_cycles               0x7ECFFFu  /* u8: the cycling colours of the background stand still */
#define effect_maps                      0x7ED000u  /* u8[12288]: room for the unpacked tile maps of a screen effect */
#define layer2_strip_buffer              0x7ED000u  /* u16[64]: a drawn row of layer 2 */
#define layer2_column_buffer             0x7ED080u  /* u16[32]: a drawn column of layer 2 */
#define layer3_row_or_credits_tiles      0x7ED800u  /* u16[32]: a drawn row of layer 3, or the tiles of a line of staff names, before it is sent */
#define layer3_column_buffer             0x7ED880u  /* u16[32]: a drawn column of layer 3 */
#define craft_window_edges               0x7EE060u  /* u8[128]: the edges of the craft's round window as made */
#define craft_window_edges_shown         0x7EE0E0u  /* u8[128]: the edges of the craft's round window at the craft's place */
#define boost_gauge_left                 0x7EE111u  /* u8[3]: the boost gauge's left tile: the two bytes of the bar */
#define boost_gauge_right                0x7EE131u  /* u8[3]: the boost gauge's right tile: the two bytes of the bar */
#define line_drifts                      0x7EE500u  /* u8[848]: how far each line of the picture has drifted, four bytes a line */
#define line_drift_marks                 0x7EE850u  /* u8[848]: not 0 for a line that drifts, four bytes a line */
#define era_map_buffer                   0x7EF000u  /* u8[1024]: room in which strips of the era's map are made */
#define letter_tiles_buffer              0x7EF000u  /* u8[1024]: where the text window's letters and tiles are drawn before they are sent */
#define warp_shift_table                 0x7EF000u  /* u16[224]: how far each line of the warp's picture is shifted */
#define ground_matrix_ab_line_before     0x7EF0FCu  /* u8[4]: the line before the next table: places counted from one line back */
#define ground_matrix_ab                 0x7EF100u  /* u16[448]: the ground's line table: matrix numbers A and B of each line */
#define ground_matrix_cd_line_before     0x7EF484u  /* u8[4]: the line before the next table: places counted from one line back */
#define ground_matrix_cd                 0x7EF488u  /* u16[448]: the ground's line table: matrix numbers C and D of each line */
#define wave_scrolls                     0x7EF500u  /* u16[224]: line by line the scroll of the wave */
#define second_bank_start                0x7F0000u  /* u8[64]: start of the second bank of work RAM, what places in it are counted from; also the planes of a tile sent dot by dot */
#define story_progress                   0x7F0000u  /* u8[512]: what has happened so far, a bit each; the first byte is how far the story has come; also what places in the second bank are counted from */
#define system_second_bank_start         0x7F0000u  /* u8: start of the second bank of work RAM, what places in it are counted from */
#define chests_opened                    0x7F0001u  /* u8[64]: a bit for each chest that is empty */
#define unpacked_object_tiles_next       0x7F0020u  /* u8[32]: the same for the tile next to it */
#define title_left_by_button             0x7F0060u  /* u8: set when a button other than L or R ended the title */
#define game_in_memory                   0x7F0061u  /* u8: 0 no game yet, 1 a new one begun, 2 there are saved games */
#define watched_race_mark                0x7F0062u  /* u8: cleared when a button ends the race that is only watched */
#define world_shared_byte_cleared        0x7F0062u  /* u8: set to 0 by a world script and by code that runs in work RAM; what it is for is not seen there */
#define story_flags_world_script_a       0x7F00AAu  /* u8: story byte whose bit 0 a world script sets */
#define party_extra_marks                0x7F00B4u  /* u8[7]: a byte for each character that the field can give to its fighter */
#define weapon_change_marks              0x7F00B4u  /* u8[6]: cleared when a character gets another weapon */
#define party_extra_flags                0x7F00BAu  /* u8: bit 0 the fighters get those bytes, bit 1 escape is allowed */
#define story_marks                      0x7F00BAu  /* u16: bit 0: the party's things are taken away; bit 1: the bag is shown anyway */
#define story_flags_epoch_arrival        0x7F00CCu  /* u8: story flag set when the Epoch without wings goes to one of the worlds */
#define story_byte_epoch_arrival         0x7F00CDu  /* u8: story byte set to 0 when the Epoch comes out at a fixed place; world scripts set it too */
#define story_byte_world_script_a        0x7F00CEu  /* u8: story byte a world script writes a number to */
#define story_byte_world_script_b        0x7F00DAu  /* u8: another story byte a world script writes a number to */
#define story_flags_world_script_ask     0x7F00F7u  /* u8: story byte whose bit 1 a world script asks for */
#define story_flags_world_script_b       0x7F019Au  /* u8: story byte whose bit 3 a world script sets */
#define shop_price_factor                0x7F01CDu  /* u16: what the shop's prices are multiplied by, in 256ths */
#define place_marks                      0x7F01CEu  /* u16: bit 15: resting is allowed here */
#define story_song_flags                 0x7F01CFu  /* u8: story byte; bit 6: the screen for exchanging members keeps the song */
#define members_who_stay                 0x7F01DFu  /* u8: a bit for each character whom the story does not let leave the party */
#define magic_taught                     0x7F01E0u  /* u8: a bit for each character who was taught magic, bit 0 the first */
#define battle_result                    0x7F01ECu  /* u8: how the battle ended */
#define story_battle_ending              0x7F01ECu  /* u8: a place of the story that chooses the battle's special ending */
#define battle_song_off                  0x7F01EDu  /* u8: not 0: battles keep the place's song */
#define enemies_fallen                   0x7F01EEu  /* u8: which enemies fell in the battle, for the field: a bit each, bit 0 the first */
#define world_stays_closed_flags         0x7F01F4u  /* u8[2]: event flags; three of them keep the world from coming back after the screen for time travel */
#define story_flags_world_song           0x7F01F5u  /* u8: story byte; bit 1: the world map starts without its song */
#define event_script_variables           0x7F0200u  /* u16[256]: the variables of the event scripts; a text can name one as an item */
#define message_value                    0x7F0200u  /* u8: number the next message shows */
#define scene_unpack_buffer              0x7F0200u  /* u8[4096]: tiles just unpacked, or a picture as the scaler has drawn it; while tiles are mirrored the first word is the distance between two rows */
#define text_item                        0x7F0200u  /* u16: the item a text names */
#define mirror_blocks_or_row_place       0x7F0202u  /* u16: the mirroring of tiles: blocks of eight lines still to be done, or where the row lies */
#define mirror_rows_left                 0x7F0204u  /* u8[2]: the mirroring of tiles: rows still to be done */
#define window_edge_choice               0x7F0351u  /* u8: bit 0 chooses the list for one edge of the second window */
#define party_sending                    0x7F03FCu  /* u8: how far the walk of the party to tiles of their own is; 0 none */
#define party_gathering                  0x7F03FEu  /* u8: how far the followers are with coming back to the leader */
#define tile_slot_speeds                 0x7F0400u  /* u16[8]: moving tiles, lists of 32 bytes for each slot: how fast the clock runs in each step */
#define world_scripts                    0x7F0400u  /* u8[9216]: the world's scripts; before they are unpacked, its lists of places */
#define tile_slot_pictures               0x7F0410u  /* u16[8]: and the address of each step's picture */
#define tile_slot_lists_rest             0x7F0420u  /* u8[352]: the same lists of the other eleven slots */
#define saved_script_positions           0x7F0580u  /* u16[512]: for each of the eight levels, where each object's script goes on after an interruption; 0: nothing saved */
#define object_awaits_call               0x7F0980u  /* u8: not 0: the function the object called has begun, and it waits for the end */
#define object_text_shown                0x7F0A00u  /* u8: not 0: a text of the object's was asked for and has not been taken as read; every second byte */
#define object_wait_turns                0x7F0A01u  /* u8: turns of its script the object has waited; every second byte */
#define object_result                    0x7F0A80u  /* u16[64]: the answer or value the object's script last fetched */
#define object_walk_state                0x7F0B00u  /* u8: what an object's walk to a place keeps from turn to turn */
#define object_animation_turns           0x7F0B01u  /* u8: times an object's counted animation is still played; every second byte */
#define object_colour_effect             0x7F0B80u  /* u16[64]: place in the list of colour effects of the one an object has begun; $FFFF: none */
#define trail_steps_x                    0x7F0C00u  /* u8[128]: the leader's last 128 steps: movement across */
#define trail_steps_y                    0x7F0C80u  /* u8[128]: movement down */
#define trail_speeds_x                   0x7F0D00u  /* u8[128]: the leader's last 128 steps: speed the pad asked for, across */
#define trail_speeds_y                   0x7F0D80u  /* u8[128]: down */
#define trail_upper_depths               0x7F0E00u  /* u8[128]: sprite priority of the upper part */
#define trail_lower_depths               0x7F0E80u  /* u8[128]: of the lower part */
#define trail_ground_marks               0x7F0F00u  /* u8[128]: the leader's last 128 steps: marks of the ground, such as a ladder */
#define line_maps_one                    0x7F0F80u  /* u8[87]: line table, set one: the backgrounds' map addresses */
#define line_bg1_one                     0x7F0FD7u  /* u8[87]: line table, set one: background 1's scroll position */
#define line_bg2_one                     0x7F102Eu  /* u8[87]: line table, set one: background 2's scroll position */
#define line_bg3_one                     0x7F1085u  /* u8[87]: line table, set one: background 3's scroll position */
#define line_layers_one                  0x7F10DCu  /* u8[87]: line table, set one: the layers on both screens */
#define line_window_one                  0x7F1133u  /* u8[87]: line table, set one: the first window's edges */
#define line_colour_one                  0x7F118Au  /* u8[87]: line table, set one: the colour mixing */
#define line_edge_one                    0x7F11E1u  /* u8[87]: line table, set one: one edge of the second window */
#define line_maps_two                    0x7F1238u  /* u8[87]: line table, set two: the backgrounds' map addresses */
#define line_bg1_two                     0x7F128Fu  /* u8[87]: line table, set two: background 1's scroll position */
#define line_bg2_two                     0x7F12E6u  /* u8[87]: line table, set two: background 2's scroll position */
#define line_bg3_two                     0x7F133Du  /* u8[87]: line table, set two: background 3's scroll position */
#define line_layers_two                  0x7F1394u  /* u8[87]: line table, set two: the layers on both screens */
#define line_window_two                  0x7F13EBu  /* u8[87]: line table, set two: the first window's edges */
#define line_colour_two                  0x7F1442u  /* u8[87]: line table, set two: the colour mixing */
#define line_edge_two                    0x7F1499u  /* u8[87]: line table, set two: one edge of the second window */
#define lines_map_addresses              0x7F14F0u  /* u8[4]: the four backgrounds' map addresses on the map's lines */
#define lines_dialogue_addresses         0x7F14F4u  /* u8[4]: the same on the dialogue window's lines */
#define top_dialogue_bg1_scroll          0x7F14F8u  /* u16[2]: background 1 on the lines of a window at the top: across, down */
#define top_dialogue_bg3_scroll          0x7F14FCu  /* u16[2]: background 3 on the lines of a window at the top: across, down */
#define bottom_dialogue_bg1_scroll       0x7F1500u  /* u16[2]: background 1 on the lines of a window at the bottom: across, down */
#define bottom_dialogue_bg3_scroll       0x7F1504u  /* u16[2]: background 3 on the lines of a window at the bottom: across, down */
#define lines_bg1_scroll_one             0x7F1508u  /* u16[2]: set one: background 1's position on the map's lines */
#define lines_bg1_scroll_two             0x7F150Cu  /* u16[2]: set two: background 1's position on the map's lines */
#define lines_bg2_scroll_one             0x7F1510u  /* u16[2]: set one: background 2's position */
#define lines_bg2_scroll_two             0x7F1514u  /* u16[2]: set two: background 2's position */
#define lines_bg3_scroll_one             0x7F1518u  /* u16[2]: set one: background 3's position on the map's lines */
#define lines_bg3_scroll_two             0x7F151Cu  /* u16[2]: set two: background 3's position on the map's lines */
#define lines_map_layers                 0x7F1520u  /* u8[4]: layers on the map's lines: main screen, sub screen, what the windows cut from each */
#define story_layers_left                0x7F1520u  /* u8: layers of the screen left by a special enemy's end */
#define lines_dialogue_layers            0x7F1524u  /* u8[4]: the same on the dialogue window's lines */
#define lines_dialogue_edge_layers       0x7F1528u  /* u8[4]: the same on the dialogue window's first and last lines */
#define lines_colour_one                 0x7F152Cu  /* u8[2]: set one: colour mixing and fixed colour on the map's lines */
#define lines_colour_two                 0x7F152Eu  /* u8[2]: set two: colour mixing and fixed colour on the map's lines */
#define lines_no_colour_one              0x7F1530u  /* u8[2]: set one: colour mixing with a black fixed colour */
#define lines_no_colour_two              0x7F1532u  /* u8[2]: set two: colour mixing with a black fixed colour */
#define lines_whole_window_one           0x7F1534u  /* u16: set one: a first window as wide as the line */
#define lines_whole_window_two           0x7F1536u  /* u16: set two: a first window as wide as the line */
#define dialogue_shades_one              0x7F1538u  /* u8[200]: set one: colour mixing and fixed colour of each line of the dialogue window's ground */
#define dialogue_shades_two              0x7F1600u  /* u8[256]: set two: the same */
#define window_edges_one                 0x7F17C8u  /* u8[224]: set one: the first window's two edges on each line; also a list of one edge of the second window */
#define window_edges_one_rest            0x7F18A8u  /* u8[224]: the second half of the same, also the other list of an edge of the second window */
#define window_edges_two                 0x7F1AC8u  /* u8[448]: set two: the first window's two edges on each line */
#define doors_opened                     0x7F1CC8u  /* u16[16]: the doors opened since the place was entered; bit 15: free */
#define corners_frames_left              0x7F1CE8u  /* u8: frames the four-cornered shape still moves */
#define corner_places                    0x7F1CE9u  /* u16[8]: the shape's corners, across and down, in 256ths */
#define corner_speeds                    0x7F1CF9u  /* u16[8]: what is added to each every frame */
#define party_kept_x                     0x7F1D09u  /* u16[3]: places of the party across, kept over a menu */
#define party_kept_y                     0x7F1D0Fu  /* u16[3]: places of the party down, kept over a menu */
#define party_kept_depth                 0x7F1D15u  /* u16[3]: depth bits of the party's sprites, kept over a menu */
#define trail_places_kept                0x7F1D1Bu  /* u8[3]: the three places on the leader's trail, kept over a menu */
#define follower_words_kept              0x7F1D1Eu  /* u16[4]: four words of the followers' work, kept over a menu */
#define waves_kept                       0x7F1D26u  /* u8: whether background 3 waves, kept over a menu */
#define wave_lines_one                   0x7F1D27u  /* u16[64]: set one: across and down for the 16 lines of the wave, twice */
#define wave_lines_two                   0x7F1DA7u  /* u16[64]: set two: the same */
#define script_object_count              0x7F2000u  /* u8: the unpacked event script of the place: its first byte is the number of objects; the field's work RAM is kept here during a menu */
#define script_data                      0x7F2001u  /* u8[5887]: the script after that byte: 16 words for each object with the starts of its functions, then the commands */
#define script_data_high                 0x7F2002u  /* u8: second byte of the same, for the pointers' high bytes */
#define script_place_function            0x7F2003u  /* u16: start of the second function of object 0, which stands for the place itself */
#define battle_colour_mixing             0x7F22C0u  /* u8: the colour mixing as the battle keeps it */
#define battle_drifting_layers           0x7F3415u  /* u8: bit 1: background 2, bit 2: background 3 drifts in battle */
#define battle_bg2_drift_across          0x7F3417u  /* u8: speed of background 2 in 16ths of a dot, across */
#define battle_bg2_drift_down            0x7F3418u  /* u8: speed of background 2 in 16ths of a dot, down */
#define battle_bg3_drift_across          0x7F3419u  /* u8: speed of background 3 in 16ths of a dot, across */
#define battle_bg3_drift_down            0x7F341Au  /* u8: speed of background 3 in 16ths of a dot, down */
#define battle_bg2_rest_across           0x7F341Du  /* u8: 16ths of a dot background 2 has still to move, across */
#define battle_bg2_rest_down             0x7F341Eu  /* u8: 16ths of a dot background 2 has still to move, down */
#define battle_bg3_rest_across           0x7F341Fu  /* u8: 16ths of a dot background 3 has still to move, across */
#define battle_bg3_rest_down             0x7F3420u  /* u8: 16ths of a dot background 3 has still to move, down */
#define battle_bg1_across                0x7F3467u  /* u16: background 1's scroll position as the battle keeps it, across */
#define battle_bg1_down                  0x7F3469u  /* u16: background 1's scroll position as the battle keeps it, down */
#define battle_bg2_across                0x7F346Bu  /* u16: background 2's scroll position as the battle keeps it, across */
#define battle_bg2_down                  0x7F346Du  /* u16: background 2's scroll position as the battle keeps it, down */
#define battle_bg3_across                0x7F346Fu  /* u16: background 3's scroll position as the battle keeps it, across */
#define battle_bg3_down                  0x7F3471u  /* u16: background 3's scroll position as the battle keeps it, down */
#define own_script_gather                0x7F3700u  /* u8[32]: the game's own little script in which a follower goes to the leader */
#define own_script_first                 0x7F3720u  /* u8[32]: the game's own little script for the party's first member, who walks to a tile and turns */
#define leader_walk_goal                 0x7F3728u  /* u8[4]: in the leader's walking script: column, row, a byte left alone, the way to face; the first word is kept over a menu */
#define own_script_second                0x7F3740u  /* u8[32]: the same for the second member */
#define second_walk_goal                 0x7F3748u  /* u8[4]: in the second member's walking script: column, row, a byte left alone, the way to face; the first word is kept over a menu */
#define own_script_third                 0x7F3760u  /* u8[32]: the same for the third member */
#define third_walk_goal                  0x7F3768u  /* u8[4]: in the third member's walking script: column, row, a byte left alone, the way to face; the first word is kept over a menu */
#define own_script_short                 0x7F3780u  /* u8[6]: the last of the game's own little scripts */
#define follower_word_four               0x7F3781u  /* u16: the fourth such word */
#define tunnel_star_tiles                0x7F4000u  /* u8[8192]: the star's tiles, drawn dot by dot */
#define next_sprite_list                 0x7F4800u  /* u8[832]: sprites of the poses made ready: x, line, distances across and down, tile, look; 8 bytes each */
#define sprite_bits_rows_3_4             0x7F4B40u  /* u8[128]: ninth bits and sizes of each object's third and fourth row of four sprites */
#define shown_sprite_list                0x7F4BC0u  /* u8[832]: sprites of the poses shown: x, line, distances across and down, tile, look; 8 bytes each */
#define sprite_bits_rows_1_2             0x7F4F00u  /* u8[128]: ninth bits and sizes of each object's first and second row of four sprites */
#define sprite_bits_rows_5_6             0x7F4F80u  /* u8[128]: ninth bits and sizes of each object's fifth and sixth row of four sprites */
#define kept_background_tiles            0x7F5080u  /* u8[3968]: background tiles kept while an effect uses their room */
#define layer3_tile_pictures             0x7F5080u  /* u8[4096]: unpacked pictures of layer 3's tiles */
#define tunnel_row_1_lines               0x7F6000u  /* u8: line table for the matrix's first row: number of lines */
#define tunnel_row_1_upper               0x7F6001u  /* u16: where the upper lines' values lie */
#define tunnel_row_1_lines_lower         0x7F6003u  /* u8: number of lines */
#define tunnel_row_1_lower               0x7F6004u  /* u16: where the lower lines' values lie */
#define tunnel_row_1_end                 0x7F6006u  /* u8: 0: end of the line table */
#define tunnel_row_2_lines               0x7F6007u  /* u8: line table for the matrix's second row: number of lines */
#define tunnel_row_2_upper               0x7F6008u  /* u16: where the upper lines' values lie */
#define tunnel_row_2_lines_lower         0x7F600Au  /* u8: number of lines */
#define tunnel_row_2_lower               0x7F600Bu  /* u16: where the lower lines' values lie */
#define tunnel_row_2_end                 0x7F600Du  /* u8: 0: end of the line table */
#define tunnel_centre_lines              0x7F600Eu  /* u8: line table for the matrix's centre: number of lines */
#define tunnel_centre_upper_at           0x7F600Fu  /* u16: where the upper half's value lies */
#define tunnel_centre_lines_lower        0x7F6011u  /* u8: number of lines */
#define tunnel_centre_lower_at           0x7F6012u  /* u16: where the lower half's value lies */
#define tunnel_centre_end                0x7F6014u  /* u8: 0: end of the line table */
#define tunnel_scroll_lines              0x7F6015u  /* u8: line table for the scroll position: number of lines */
#define tunnel_scroll_upper_at           0x7F6016u  /* u16: where the upper half's value lies */
#define tunnel_scroll_lines_lower        0x7F6018u  /* u8: number of lines */
#define tunnel_scroll_lower_at           0x7F6019u  /* u16: where the lower half's value lies */
#define tunnel_scroll_end                0x7F601Bu  /* u8: 0: end of the line table */
#define tunnel_row_1_values              0x7F601Cu  /* u16[512]: the matrix's first row for 256 lines: size and 0 */
#define tunnel_row_2_values              0x7F681Cu  /* u16[512]: the matrix's second row for 256 lines: 0 and size */
#define tunnel_centre_upper              0x7F701Cu  /* u16[2]: upper half of the picture: the matrix's centre, across and down */
#define tunnel_centre_lower              0x7F7020u  /* u16[2]: lower half: the matrix's centre */
#define tunnel_scroll_upper              0x7F7024u  /* u16[2]: upper half: the ground's scroll position, across and down */
#define tunnel_scroll_lower              0x7F7028u  /* u16[2]: lower half: the ground's scroll position */
#define round_window_widths              0x7F702Cu  /* u8[128]: half the round window's width on each line from its middle */
#define round_window_one                 0x7F70ACu  /* u8[32]: left and right edge of the round window: 16 lines above the picture, list one */
#define round_window_one_shown           0x7F70CCu  /* u8[480]: the same, the lines of the picture */
#define round_window_two                 0x7F72ACu  /* u8[32]: list two: 16 lines above the picture */
#define round_window_two_shown           0x7F72CCu  /* u8[480]: list two: the lines of the picture */
#define tunnel_window_lines              0x7F74ACu  /* u8: line table for the round window: number of lines */
#define tunnel_window_upper              0x7F74ADu  /* u16: where the upper lines' edges lie */
#define tunnel_window_lines_lower        0x7F74AFu  /* u8: number of lines */
#define tunnel_window_lower              0x7F74B0u  /* u16: where the lower lines' edges lie */
#define tunnel_window_lines_end          0x7F74B2u  /* u8: 0: end of the line table */
#define event_memory_kept                0x7F74B3u  /* u8[512]: the events' memory, put aside during the flight */
#define flyer_tiles_left                 0x7F8000u  /* u16: tiles of the flyer's pictures still to be put together */
#define world_text_colours               0x7F8D00u  /* u16[4]: the four colours of the texts, among the world's unpacked colours */
#define epoch_dial_colour_209            0x7F8DA2u  /* u16: one of the dial's unpacked colours, set to white */
#define unpacked_dot_patterns            0x7F9000u  /* u8[256]: eight tiles for patterns of dots; also where the small picture of the world begins */
#define unpacked_full_tiles              0x7F9100u  /* u8[64]: two tiles filled with ones */
#define tiles_to_send                    0x7FFFFEu  /* u16: how many tiles are still to be sent */
#endif
