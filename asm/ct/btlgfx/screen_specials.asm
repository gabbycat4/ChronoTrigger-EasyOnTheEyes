; Full-screen effects of battle: the special effects. One script opcode does something else for each
; value of its operand, work that only one effect of the game or two of them need.

; @routine CD:2A4A BattleGfxScreenSpecial
; WHAT IT DOES: Screen script opcode: does one of 29 special effects.
; HOW: The operand is its number.
; WAITS: no.
; Entry: only the high byte of the accumulator. Exit: the accumulator, of which only the high byte
; counts.
    %at($CD2A4A, $CD2A4A)
BattleGfxScreenSpecial:
    lda.b [screen_script_pointer]
    asl a
    tax
    jmp.w (BattleGfxScreenSpecialKind,x)

; @routine CD:2A8B BattleGfxSpecialCountEnemies
; WHAT IT DOES: Special effect 27: counts up the byte of each of the 8 enemies whose top bit says it
; cannot be aimed at.
; HOW: Adds 1; it does not look at what is there.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2A8B, $CD2A8B)
BattleGfxSpecialCountEnemies:
    tdc
    tax
.L1:
    inc.w enemy_hidden,x
    inx
    cpx.w #$0008
    bne .L1
    rts

; @routine CD:2A97 BattleGfxSpecialSpritesWhite
; WHAT IT DOES: Special effect 28: turns the colours of three sprite palettes white.
; HOW: Calls the routine that fills them.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2A97, $CD2A97)
BattleGfxSpecialSpritesWhite:
    jsl BattleGfxWhiteUpperSprites
    rts

; @routine CD:2A9C BattleGfxSpecialAllWhite
; WHAT IT DOES: Special effect 26: turns the background's colours and three sprite palettes white.
; HOW: Calls the routine that fills them.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2A9C, $CD2A9C)
BattleGfxSpecialAllWhite:
    jsl BattleGfxWhiteScene
    rts

; @routine CD:2AA1 BattleGfxSpecialSignal
; WHAT IT DOES: Special effect 25: gives the signal another screen script waits for.
; HOW: Counts it up.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2AA1, $CD2AA1)
BattleGfxSpecialSignal:
    inc.w script_signal
    rts

; @routine CD:2AA5 BattleGfxSpecialColorsAway
; WHAT IT DOES: Special effect 24: moves the background's colours away and puts black in their place,
; and moves the colour changes that run on them as well.
; HOW: Calls the routine that does it.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2AA5, $CD2AA5)
BattleGfxSpecialColorsAway:
    jsl BattleGfxMoveScenePalettes
    rts

; @routine CD:2AAA BattleGfxSpecialOtherColors
; WHAT IT DOES: Special effect 23: gives the background a set of colours from the ROM, and moves the
; colour changes that run on it as well.
; HOW: Calls the routine that does it.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2AAA, $CD2AAA)
BattleGfxSpecialOtherColors:
    jsl BattleGfxLoadScenePalettes
    rts

; @routine CD:2AAF BattleGfxLoosenLine
; WHAT IT DOES: Marks one line of the picture, taken at random, as one that has begun to move.
; HOW: A counter goes through the table of random bytes. The mark counts up; there is one a line, four
; bytes apart.
; WAITS: no.
; Entry: only the high byte of the accumulator. Exit: 0.
    %at($CD2AAF, $CD2AAF)
BattleGfxLoosenLine:
    lda.w window_wave_count+1
    inc.w window_wave_count+1
    tax
    lda.l random_numbers,x
    rep #$20
    asl a
    asl a
    tax
    inc.w line_drift_marks,x
    tdc
    sep #$20
    rts

; @routine CD:2AC6 BattleGfxSpecialLinesDrift
; WHAT IT DOES: Special effect 22: lets the lines of the picture drift off to one side, more and more
; of them.
; HOW: Each time three more lines are marked at random, and every marked line moves 16 dots. A line
; may be taken twice, and random numbers above 211 mark nothing that shows.
; WAITS: no.
; Entry: only the high byte of the accumulator. Exit: 0.
    %at($CD2AC6, $CD2AC6)
BattleGfxSpecialLinesDrift:
    jsr.w BattleGfxLoosenLine
    jsr.w BattleGfxLoosenLine
    jsr.w BattleGfxLoosenLine
    rep #$20
    tdc
    tax
.L1:
    lda.w line_drift_marks,x
    beq .L2
    lda.w line_drifts,x
    sec
    sbc.w #$0010
    sta.w line_drifts,x
.L2:
    inx
    inx
    inx
    inx
    cpx.w #$0350
    bne .L1
    tdc
    sep #$20
    rts

; @routine CD:2AEF BattleGfxSpecialLinesReset
; WHAT IT DOES: Special effect 21: puts all lines back in place and takes their marks away.
; HOW: Clears the ways and the marks, which lie one behind the other.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2AEF, $CD2AEF)
BattleGfxSpecialLinesReset:
    rep #$20
    tdc
    tax
.L1:
    stz.w line_drifts,x
    stz.w line_drifts+2,x
    inx
    inx
    inx
    inx
    cpx.w #$06A0
    bne .L1
    sep #$20
    rts

; @routine CD:2B05 BattleGfxSpecialPresetCounters
; WHAT IT DOES: Special effect 20: sets the counter of the screen effects to $60 and the frame counter
; to $40.
; HOW: Both as words, so the byte behind each becomes 0. A wave that follows the frame counter so
; starts at its crest.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2B05, $CD2B05)
BattleGfxSpecialPresetCounters:
    ldx.w #$0060
    stx.w window_wave_count
    ldx.w #$0040
    stx.w battle_frame_count
    rts

; @routine CD:2B12 BattleGfxSpecialKeepPointDown
; WHAT IT DOES: Special effect 18: keeps the first point of the action between lines 49 and 212.
; HOW: Only its place down the screen.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2B12, $CD2B12)
BattleGfxSpecialKeepPointDown:
    lda.w action_points+1
    cmp.b #$31
    bcs .L1
    lda.b #$31
    bra .L2
.L1:
    cmp.b #$D4
    bcc .L2
    lda.b #$D4
.L2:
    sta.w action_points+1
    rts

; @routine CD:2B27 BattleGfxSpecialFreeColors
; WHAT IT DOES: Special effect 17: stops the sparing of a special enemy's colours, which lie among the
; background's, and points two colour changes at just these colours.
; HOW: The top bit of the enemy's kind stops it. The changes get the enemy's first colour and the
; count up to colour 128.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2B27, $CD2B27)
BattleGfxSpecialFreeColors:
    lda.w special_enemy_kind
    ora.b #$80
    sta.w special_enemy_kind
    lda.w special_enemy_colours
    sta.w colour_change_entries+37
    sta.w colour_change_entries+25
    lda.b #$80
    sec
    sbc.w special_enemy_colours
    sta.w colour_change_entries+38
    sta.w colour_change_entries+26
    rts

; @routine CD:2B45 BattleGfxSpecialBandBlack
; WHAT IT DOES: Special effect 16: makes the colour band over the screen black.
; HOW: All three tables of 32 entries get intensity 0 for all three colours.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2B45, $CD2B45)
BattleGfxSpecialBandBlack:
    tdc
    tay
    lda.b #$E0
.L1:
    sta.w colour_band_blue+1,y
    sta.w colour_band_green+1,y
    sta.w colour_band_red+1,y
    iny
    iny
    iny
    iny
    cpy.w #$0080
    bne .L1
    rts

; @routine CD:2B5C BattleGfxSpecialNoDissolve
; WHAT IT DOES: Special effect 15: keeps the fighter the effect was started for from dissolving when it
; is taken out of the battle.
; HOW: Clears its byte; a beaten fighter whose byte is 0 is only taken away.
; WAITS: no.
; Entry: only the high byte of the accumulator. Exit: nothing.
    %at($CD2B5C, $CD2B5C)
BattleGfxSpecialNoDissolve:
    lda.w dissolving_battler
    tax
    stz.w battler_priorities,x
    rts

; @routine CD:2B64 BattleGfxSpecialWindowWaves
; WHAT IT DOES: Special effect 13: lets the edges of the window sway in waves.
; HOW: Calls the routine that adds the wave table to them.
; WAITS: no.
; Entry: the carry, which goes into its first sum. Exit: nothing.
    %at($CD2B64, $CD2B64)
BattleGfxSpecialWindowWaves:
    jsl BattleGfxBendWindows
    rts

; @routine CD:2B69 BattleGfxSpecialWaveTable
; WHAT IT DOES: Special effect 12: fills the wave table with four sines 11 high, for windows that sway.
; HOW: 256 bytes, four steps of the angle each. The factor is set once and stays in the hardware.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2B69, $CD2B69)
BattleGfxSpecialWaveTable:
    sep #$10
    ldx.b #$00
    lda.b #$0C
    sta.l WRMPYA
    tdc
    tay
.L1:
    txa
    bpl .L2
    lda.l sine_sizes,x
    sta.l WRMPYB
    nop
    nop
    nop
    lda.l RDMPYH
    eor.b #$FF
    inc a
    bra .L3
.L2:
    lda.l sine_sizes,x
    sta.l WRMPYB
    nop
    nop
    nop
    lda.l RDMPYH
.L3:
    sta.w wave_offsets,y
    inx
    inx
    inx
    inx
    iny
    bne .L1
    rep #$10
    rts

; @routine CD:2BA8 BattleGfxSpecialLayerCurveDown
; WHAT IT DOES: Special effect 11: moves the script's layer down the screen by the next step of a
; table, such as a bounce that dies away.
; HOW: The scroll goes the other way than the picture. Each script has its own place in the table.
; WAITS: no.
; Entry: only the high byte of the accumulator. Exit: 0.
    %at($CD2BA8, $CD2BA8)
BattleGfxSpecialLayerCurveDown:
    ldx.b screen_script_record
    lda.w script_curve_step,x
    tax
    lda.l fall_curve,x
    sta.b screen_scratch
    bpl .L1
    lda.b #$FF
    sta.b screen_scratch+1
    bra .L2
.L1:
    stz.b screen_scratch+1
.L2:
    ldx.b screen_script_record
    rep #$20
    lda.w script_moved_y,x
    sec
    sbc.b screen_scratch
    sta.w script_moved_y,x
    tdc
    sep #$20
    inc.w script_curve_step,x
    rts

; @routine CD:2BD2 BattleGfxSpecialLayerCurveUp
; WHAT IT DOES: Special effect 10: moves the script's layer up the screen by the next step of the same
; table.
; HOW: As the way down, with the step added to the scroll.
; WAITS: no.
; Entry: only the high byte of the accumulator. Exit: 0.
    %at($CD2BD2, $CD2BD2)
BattleGfxSpecialLayerCurveUp:
    ldx.b screen_script_record
    lda.w script_curve_step,x
    tax
    lda.l fall_curve,x
    sta.b screen_scratch
    bpl .L1
    lda.b #$FF
    sta.b screen_scratch+1
    bra .L2
.L1:
    stz.b screen_scratch+1
.L2:
    ldx.b screen_script_record
    rep #$20
    lda.w script_moved_y,x
    clc
    adc.b screen_scratch
    sta.w script_moved_y,x
    tdc
    sep #$20
    inc.w script_curve_step,x
    rts

; @routine CD:2BFC BattleGfxSpecialSpritesInFront
; WHAT IT DOES: Special effect 9: draws a picture of 16 large sprites that scrolls with the script's
; layer, in front of the fighters.
; HOW: The list of sprites from the fifth on moves 16 places back, with its table of sizes. The gap is
; filled from a ready list, moved by the layer's scroll. Sprites that leave the screen above or below
; are hidden.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2BFC, $CD2BFC)
BattleGfxSpecialSpritesInFront:
    rep #$20
    ldx.w #$08BF
    ldy.w #$08FF
    lda.w #$01AF
    mvp $7E,$7E
    ldx.w #$091B
    ldy.w #$091F
    lda.w #$001A
    mvp $7E,$7E
    ldx.b screen_script_record
    lda.w script_layer_x,x
    clc
    adc.w script_moved_x,x
    sta.b screen_scratch
    lda.w script_layer_y,x
    clc
    adc.w script_moved_y,x
    sta.b screen_scratch+2
    tdc
    sep #$20
    tdc
    tax
.L1:
    lda.b screen_scratch
    clc
    adc.w effect_layouts,x
    sta.w sprite_table+16,x
    lda.b screen_scratch+2
    clc
    adc.w effect_layouts+1,x
    sta.w sprite_table+17,x
    lda.b screen_scratch+3
    adc.b #$00
    and.b #$01
    beq .L3
    lda.w sprite_table+17,x
    cmp.b #$F0
    bcs .L4
.L2:
    lda.b #$F0
    sta.w sprite_table+17,x
    bra .L4
.L3:
    lda.w sprite_table+17,x
    cmp.b #$D5
    bcs .L2
.L4:
    lda.w effect_layouts+2,x
    sta.w sprite_table+18,x
    lda.w effect_layouts+3,x
    ora.b #$30
    sta.w sprite_table+19,x
    inx
    inx
    inx
    inx
    cpx.w #$0040
    bne .L1
    ldx.w #$AAAA
    stx.w sprite_high_table+1
    stx.w sprite_high_table+3
    rts

; @routine CD:2C7F BattleGfxSpecialClearAngles
; WHAT IT DOES: Special effect 8: sets the three corner angles of both triangles to 0.
; HOW: Three words, as the two triangles lie side by side.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2C7F, $CD2C7F)
BattleGfxSpecialClearAngles:
    tdc
    tax
    stx.w triangle_corner_angles
    stx.w triangle_corner_angles+2
    stx.w triangle_corner_angles+4
    rts

; @routine CD:2C8B BattleGfxSpecialCloseInTwo
; WHAT IT DOES: Special effect 7: moves the first corner of the first triangle down and the second up,
; by 2 lines each.
; HOW: Two counts each.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2C8B, $CD2C8B)
BattleGfxSpecialCloseInTwo:
    inc.w triangle_corners+2
    inc.w triangle_corners+2
    dec.w triangle_corners+6
    dec.w triangle_corners+6
    rts

; @routine CD:2C98 BattleGfxSpecialTriangleFromLeft
; WHAT IT DOES: Special effect 6: sets the first triangle to one with a side along the left edge of
; the screen that points to the right.
; HOW: Corners at lines 1 and 159 of the edge, and 192 across at line 80.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2C98, $CD2C98)
BattleGfxSpecialTriangleFromLeft:
    stz.w triangle_corners
    stz.w triangle_corners+4
    lda.b #$01
    sta.w triangle_corners+2
    lda.b #$9F
    sta.w triangle_corners+6
    lda.b #$50
    sta.w triangle_corners+10
    lda.b #$C0
    sta.w triangle_corners+8
    rts

; @routine CD:2CB3 BattleGfxSpecialRotateCorners
; WHAT IT DOES: Special effect 5: passes the first triangle's corners on: the first becomes the second,
; the second the third, the third the first.
; HOW: The third is held back while the others move.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2CB3, $CD2CB3)
BattleGfxSpecialRotateCorners:
    lda.w triangle_corners+8
    pha
    lda.w triangle_corners+10
    pha
    lda.w triangle_corners+4
    sta.w triangle_corners+8
    lda.w triangle_corners+6
    sta.w triangle_corners+10
    lda.w triangle_corners
    sta.w triangle_corners+4
    lda.w triangle_corners+2
    sta.w triangle_corners+6
    pla
    sta.w triangle_corners+2
    pla
    sta.w triangle_corners
    rts

; @routine CD:2CDC BattleGfxSpecialClearRipple
; WHAT IT DOES: Special effect 4: clears the scroll table of a ripple and the angle of the waves.
; HOW: 224 entries of 4 bytes.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2CDC, $CD2CDC)
BattleGfxSpecialClearRipple:
    rep #$20
    tdc
    tax
.L1:
    stz.w line_table_one_lead,x
    stz.w line_table_one_lead+2,x
    inx
    inx
    inx
    inx
    cpx.w #$0380
    bne .L1
    sep #$20
    stz.w wave_angle
    rts

; @routine CD:2CF5 BattleGfxSpecialClosedCone
; WHAT IT DOES: Special effect 2: sets the first triangle to a line down the middle of the screen, a
; cone of light that is still shut.
; HOW: The tip at the top, the other two corners together at line 212.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2CF5, $CD2CF5)
BattleGfxSpecialClosedCone:
    lda.b #$80
    sta.w triangle_corners
    sta.w triangle_corners+4
    sta.w triangle_corners+8
    stz.w triangle_corners+2
    lda.b #$D4
    sta.w triangle_corners+6
    sta.w triangle_corners+10
    rts

; @routine CD:2D0C BattleGfxSpecialOpenCone
; WHAT IT DOES: Special effect 3: opens the cone a little: its two lower corners move 2 dots apart from
; the middle each.
; HOW: The second to the right, the third to the left.
; WAITS: no.
; Entry: nothing. Exit: nothing.
    %at($CD2D0C, $CD2D0C)
BattleGfxSpecialOpenCone:
    lda.w triangle_corners+4
    clc
    adc.b #$02
    sta.w triangle_corners+4
    lda.w triangle_corners+8
    sec
    sbc.b #$02
    sta.w triangle_corners+8
    rts

; @routine CD:2D1F BattleGfxSpecialBandScroll
; WHAT IT DOES: Special effect 1: moves the colour band up the screen by one entry.
; HOW: The three tables lie one behind the other and are passed on as one, so that what leaves one
; colour's table comes into the next. The first entry comes in at the end.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2D1F, $CD2D1F)
BattleGfxSpecialBandScroll:
    tdc
    tax
    lda.w colour_band_blue+1,x
    pha
.L1:
    lda.w colour_band_blue+5,x
    sta.w colour_band_blue+1,x
    inx
    inx
    inx
    inx
    cpx.w #$017C
    bne .L1
    pla
    sta.w colour_band_blue+1,x
    rts

; @routine CD:2D39 BattleGfxSpecialBandOnSprites
; WHAT IT DOES: Special effect 19: lets the colour band grow brighter over the effect's layer and the
; sprites.
; HOW: Sets variable 26 of the animation scripts, which wait for it, then the layers, and goes on in the
; common routine.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2D39, $CD2D39)
BattleGfxSpecialBandOnSprites:
    lda.b #$01
    sta.w band_on_sprites_mark
    lda.b #$14
    sta.b screen_scratch
    bra BattleGfxDrawColorBand

; @routine CD:2D44 BattleGfxSpecialBandGrow
; WHAT IT DOES: Special effect 14: lets the colour band grow brighter over the effect's layer.
; HOW: Sets the layer and goes on in the common routine.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2D44, $CD2D44)
BattleGfxSpecialBandGrow:
    lda.b #$04
    sta.b screen_scratch
    bra BattleGfxDrawColorBand

; @routine CD:2D4A BattleGfxSpecialBandFull
; WHAT IT DOES: Special effect 0: puts the colour band over the effect's layer at its full brightness.
; HOW: Nothing is left to be taken off; runs on into the common routine.
; WAITS: no.
; Entry: nothing. Exit: 0.
    %at($CD2D4A, $CD2D4A)
BattleGfxSpecialBandFull:
    stz.w colour_band_dimming
    lda.b #$04
    sta.b screen_scratch

; @routine CD:2D51 BattleGfxDrawColorBand
; WHAT IT DOES: Draws three bands of the fixed colour over the screen, blue, green and red, each
; brightest in its middle.
; HOW: 32 entries a band. The intensity goes from 0 to 30 in steps of 2 and back again, less a number
; that goes down by 1 at every call, so that the bands fade in.
; WAITS: no.
; Entry: the layers they are mixed with in a scratch byte. Exit: 0.
    %at($CD2D51, $CD2D51)
BattleGfxDrawColorBand:
    lda.w colour_band_dimming
    beq .L1
    dec.w colour_band_dimming
.L1:
    lda.w colour_band_dimming
    sta.b screen_scratch+2
    sep #$10
    tdc
    tax
    tay
.L2:
    lda.b screen_scratch
    sta.w colour_band_blue,y
    sta.w colour_band_green,y
    sta.w colour_band_red,y
    txa
    sec
    sbc.b screen_scratch+2
    bcs .L3
    tdc
.L3:
    sta.b screen_scratch+4
    ora.b #$80
    sta.w colour_band_blue+1,y
    lda.b screen_scratch+4
    ora.b #$40
    sta.w colour_band_green+1,y
    lda.b screen_scratch+4
    ora.b #$20
    sta.w colour_band_red+1,y
    inx
    inx
    iny
    iny
    iny
    iny
    cpy.b #$40
    bne .L2
    dex
    dex
.L4:
    lda.b screen_scratch
    sta.w colour_band_blue,y
    sta.w colour_band_green,y
    sta.w colour_band_red,y
    txa
    sec
    sbc.b screen_scratch+2
    bcs .L5
    tdc
.L5:
    sta.b screen_scratch+4
    ora.b #$80
    sta.w colour_band_blue+1,y
    txa
    lda.b screen_scratch+4
    ora.b #$40
    sta.w colour_band_green+1,y
    lda.b screen_scratch+4
    ora.b #$20
    sta.w colour_band_red+1,y
    dex
    dex
    iny
    iny
    iny
    iny
    cpy.b #$80
    bne .L4
    rep #$10
    rts

; The jump table of BattleGfxScreenSpecial.
    %at($CD2A51, $CD2A51)
BattleGfxScreenSpecialKind:
    dw lo16(BattleGfxSpecialBandFull)
    dw lo16(BattleGfxSpecialBandScroll)
    dw lo16(BattleGfxSpecialClosedCone)
    dw lo16(BattleGfxSpecialOpenCone)
    dw lo16(BattleGfxSpecialClearRipple)
    dw lo16(BattleGfxSpecialRotateCorners)
    dw lo16(BattleGfxSpecialTriangleFromLeft)
    dw lo16(BattleGfxSpecialCloseInTwo)
    dw lo16(BattleGfxSpecialClearAngles)
    dw lo16(BattleGfxSpecialSpritesInFront)
    dw lo16(BattleGfxSpecialLayerCurveUp)
    dw lo16(BattleGfxSpecialLayerCurveDown)
    dw lo16(BattleGfxSpecialWaveTable)
    dw lo16(BattleGfxSpecialWindowWaves)
    dw lo16(BattleGfxSpecialBandGrow)
    dw lo16(BattleGfxSpecialNoDissolve)
    dw lo16(BattleGfxSpecialBandBlack)
    dw lo16(BattleGfxSpecialFreeColors)
    dw lo16(BattleGfxSpecialKeepPointDown)
    dw lo16(BattleGfxSpecialBandOnSprites)
    dw lo16(BattleGfxSpecialPresetCounters)
    dw lo16(BattleGfxSpecialLinesReset)
    dw lo16(BattleGfxSpecialLinesDrift)
    dw lo16(BattleGfxSpecialOtherColors)
    dw lo16(BattleGfxSpecialColorsAway)
    dw lo16(BattleGfxSpecialSignal)
    dw lo16(BattleGfxSpecialAllWhite)
    dw lo16(BattleGfxSpecialCountEnemies)
    dw lo16(BattleGfxSpecialSpritesWhite)
