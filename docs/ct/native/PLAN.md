# Chrono Trigger on the native engine: the design and the standard

> Easy on the Eyes is in English alone (step 7): what is said here of Japanese and of two languages is the original port's.

The record is `src/ct` (certified C) and `asm/ct`; they are never edited. The native game is `native/ct`: ordinary typed C on the nativeshvc
engine, whose contract is `../nativeshvc/docs/api.md`. It is one game, in English and in Japanese, and changes from one to the other
while it is played.

**Native end to end.** The picture is the engine's layers, sprites, windows and blends, the sound its own synthesizer through the engine's
`mix`, the input, saves and frame the engine's. Nothing of the console is imitated anywhere: no processor, no video or sound registers, no
transfers, no console format read by the running game. Art is a byte a dot, maps are cells, samples are 16-bit sound, scripts are read as
commands; the converter makes them so. The one exception is the movies of the PlayStation version, played from that disc's own data.

**In one line:** the game's behaviour is the record's, but for the original's bugs, which are fixed (section 5, item 9); its form is a native
C game's, with no processor, no address, no register, no imitated hardware, and no byte that stands for part of a value.

It runs 60 updates a second, each one frame of the original.

## 1. How it is laid out

| Where | What | Owner |
|---|---|---|
| `src/system` | types, the frame, `flow.h` (routines that wait), `state.h`, `game.h` (the saved game and what the parts hand each other), `window_shapes.h` | shared |
| `src/input`, `src/pause`, `src/video`, `src/data` (`data.h`, `parts.h`) | controls, pause screen, the picture, the game's data | shared: the shell |
| `src/<area>` | `field`, `world`, `battle`, `btlgfx`, `menu`, `scene`, `sound`, as in the record | the area's writers |
| `src/movie` | the PlayStation version's movies and their decoder | shared: the shell |
| `src/data/<part>_tables.{h,c}` | a part's tables, typed | its writer |
| `tools/convert/<part>.py` | how each of them is made from the cartridge | its writer |

File names and routine names are the record's. A record file becomes one native file of the same name; a file left with nothing (an unpacker, a
transfer) has none, and its routines are listed (section 6). The record's `system` has its scene tasks and object scripts go to `src/scene`.

**Headers.** `src/<area>/<area>.h` holds only what other areas call and see; it exists already. Each part of an area (a writer's files) has a
header `src/<area>/<part>.h` with its typed state (`extern`, defined in one of its files) and the prototype of every routine that other files
call. `battle/fighters.h` has what battle and btlgfx share, `field/field_video.h` the picture the field and the battle share.

**The doors between the areas** are those headers and `game.h`. What one area needs of another is declared there and nowhere else.

## 2. The frame and waits

Each update: the pads, the frame work of the program that has the screen, then the main program to its next wait (`system/system.h`). A
routine that waits is a `Flow` routine by the rules in `system/flow.h`; read them whole. A wait is an explicit, named step. No coroutines,
threads, `goto`, or macros that hide a step.

- **The top** is `GameMain` (`field/field.h`): it goes round by `game.arrival`. Where the original jumped back to the field's front door from
  the depth of another program (`FieldEnter`), the native routine sets `game.arrival` and finishes, all the way up.
- **The menus' tasks** take turns within a frame: each is a `FlowChain` of its own.
- **Not waits, and gone:** waiting for a part of a line, for the multiplier, for the sound program's answer, for a transfer. A wait for the
  vertical blank, or for a number of frames, is a wait. Work the record spreads over frames only because the console could not send or unpack it
  in one is done at once, unless something is seen or timed by it (a fade that runs meanwhile, a window that opens in steps): then the
  frames stay. Where the original stood still for frames while it loaded, with nothing to see, the native game does not.
- **Interrupt work** that belongs to the game (counters, fades, scrolls, timers, moving tiles) is in the area's frame work routine. Handlers as
  such, register shadows and transfer queues are gone: a change to a tile set, a map, the colours or the sprites is made where the record
  queues it, or where it is sent if the game depends on the frame it appears in.
- **Slowdown is gone.** What the original did only every other frame because it had not the time is still done so when the game's pace hangs on
  it; the comment says so.

**Run-ahead.** Most programs show in one frame what they worked out in the frame before. Each names in its `FrameWork.frames_late` how many frames
lie between reading a button and its answer; the engine then shows the game that far ahead and puts it all back. So:

- every variable is in the state by itself, by the file it is declared in (`system/state.h`, `CMakeLists.txt`);
- memory that an update makes comes from `state_room`, never from `malloc`, and is not given back;
- a pointer in the state has a `STATE_LINK` line under its variable, and no record of `flow.h` and no union holds one;
- `draw` changes nothing of the game or of its tiles and maps;
- an update goes by nothing but the state and the pads. Random numbers too: what the original took from a counter of the hardware is
  taken from the frame count and the state.

**The quick save** is that same state in a file, with the sound program's. It is made and loaded anywhere.

## 3. The picture

`video/picture.h` is all of it. An area says what is shown by setting `picture`, writing its own named `TileSet`s and `TileMap`s, and filling
`picture_lines` for what changes by line. Each block of video memory the record uses becomes a named set or map; there is no table from video
addresses to them. A place in a map is a column and a row, never an offset. Sprites are `Sprite`s, not bytes. Per-line tables are values a line,
not runs with counts, and there are no two buffers of them that take turns. A cell is a `Cell`; a colour is one 15-bit number. A tile is a
`Tile`, 64 dots; a routine that makes or changes art (letters, a picture that is scaled or turned) works on dots, never on bit planes.

Registers map to fields: INIDISP `brightness`, `off`; TM, TS `main`, `sub`; BGnSC, BGnNBA `layer[n]`; W12SEL and the rest `window_use` with
`NSHVC_WIN` bits; CGWSEL `math_black`, `math_off`, `math_with_sub`; CGADSUB `math_subtract`, `math_half`, `math_layers`; COLDATA `fixed_colour`;
M7SEL `mode7.outside`, flips; a second plane of mode 7 (EXTBG) as the engine has it (`docs/api.md`).

**No limits of the console.** What the original could not do because of its machine, the native game does; no number of that kind is carried over.

- *Sprites:* as many as there is something to show, on a line and in the picture (`SPRITES`, and lists of a part's own behind them); nothing flickers, is
  left out, or waits because a list, a slot or a line is full. A sprite may be of any size (`wide`, `high`) and have a palette beyond the eight
  (`picture.more_colours`), so nobody has to share, search for or give up colours, tiles or a place among them. Sets of tiles are as large as
  they have to be.
- *Sound:* no limit of voices; the song is never cut into; every sample is there at full quality, and none is dropped for lack of memory.
- *Time:* no copy waits for its turn, nothing is spread over frames for want of time, and there is no slowdown.
- *Resolution:* whatever is turned, tilted, scaled or bent is drawn at the window's own resolution, not in the console's dots and lines. A ground or a
  turning picture is given in full precision by `picture_ground` (`video/picture.h`), which joins the lines without steps; `Mode7` is only for a
  plane whose parts lie over sprites and under them by the two priorities of its dots; a figure that is scaled or turned is given with its whole art and its four corners by
  `picture_figure`, never as a smaller picture made of tiles. A ground is as large as the world it shows and does not come round again in sight.
  Where the original changed a scale or an angle by coarse steps or every second frame only for want of time or precision, the native game goes
  by the true value in each frame.
- *Colours:* 15-bit colours stay, since the art is made so; a fade goes by the original's levels.
- What stays is what belongs to the game and not to the machine: its rules and balance (9999, 99 of an item, eight enemies in a formation), its
  pace, the shape of its art, and what sounds as its composers heard it.

**A line that shows another map** (the dialogue over a place, a battle's windows) shows other rows of the same map by its own scroll
(`field/field_video.h`).

**Width and height.** The game's screen is columns 0 to 255 and lines 0 to 223 in the middle of the picture. A wide window has more beside it, up
to 32:9 and beyond; one narrower than 4:3 has more above and below, down to 8:7. 4:3 stays the same to the dot. What each part shows there is in
`WIDE_VIEW.md`. The rules:

- A place shows more of itself: its own map, its people, its layers. The view's limits are widened with the window, and a place that is
  narrower than the window stands in the middle with new scenery beside it, composed of the game's own art (`video/scenery.h`), never the picture
  mirrored or repeated, and no cut or seam that anyone could spot. Rooms that end in black in the original end in black.
- Objects that come and go at the screen's edge do so at the window's edge. What the game itself decides by the screen (which enemies are near
  enough to fight, where scripts put people) stays by the original's screen.
- Windows of text, the battle's panels, and the menus keep their size and stand in the middle, or at the picture's foot, as `WIDE_VIEW.md`
  says for each; the menus' ground goes on to the edges.
- Shapes of light (fades, circles, polygons, tints) cover the whole window.

**Sound.** The rules of the sound program (tracks, notes, slides, fades, effects) are native C on the audio thread that drive the game's own
synthesizer: 16-bit samples, envelopes, noise, echo. The song and the effects have voices of their own: no effect takes a voice from the song, and
no effect cuts another off unless it is the same one or the game says so. What is heard is otherwise true to the original in every respect, also
where its sound program is at fault: faults that can be heard are kept.

## 4. The game's data

Tables are structs with named fields, read as `table[n].field`, from `data/<part>_tables.h`; the converter makes each from the cartridge
(`tools/convert/pack.py`, `cartridge.py`, `pictures.py`). A record of 14 bytes with four meanings is a struct of named fields. A packed block is unpacked by
the converter (`rom.unpack`). A pointer in the data becomes an index or an offset into its section, made by the converter. The places of
everything in both cartridges are in the record: `config/ct`, the `VER(us, jp)` of `src/ct`, `src/ct/include`. A part has its line in
`src/data/parts.h`. What is the same in both languages is stored once by itself; what the game goes by is the US version's in both (`share` in `pack.py`),
unless the Japanese one is a fuller form of the game's art.

A short table that is the program's own (a few masks, steps, places) is a `static const` array in the file that uses it, written out with its
values' meaning, only when it is program logic and not the game's art, text or balance; when in doubt it comes from the cartridge. No game data is
committed, and none stands in the source.

## 5. The standard (a closed list)

1. No `rd8`, `wr8`, `rd16`, `AT`, `DP`, `W(`, `HI(`, `LO(`, `PTR`, `BANK` or anything like them under another name; no byte array that stands for
   work RAM; no address, bank or register anywhere but the `@routine` tag and the comments beside state fields.
2. No register habits: no value passed through because an accumulator held it, no `struct r_...` results, no carry or zero flag as a
   parameter or a result, no high byte of nothing. A routine takes what it needs, named, and gives back what it finds.
3. One value, one variable of its true type. No `_low` and `_high`, no halves joined by hand; a signed value is signed, a yes or no is `bool`,
   a choice is an `enum`. Fractions are fixed point held whole, with the form in the comment.
4. Records are structs in arrays. An index is a number of a thing, never a byte offset. "None" is a named value.
5. A flag set the game really tests bit by bit may stay a bit set, with named bits.
6. Scratch places are locals. A variable one file uses is `static` there. A place the record uses for two things is two variables.
7. Wrapping is written only where the original can really reach it and it shows; then a comment says so in game terms.
8. Jump tables are arrays of functions or a `switch` on a named number.
9. A bug of the original is fixed, not kept: the game does what was meant. Every one is listed in `ORIGINAL_BUGS.md` with what the original did,
   what happens now, where, and that it is resolved, but only once the fix is in the code. An odd rule that was meant (balance, an item's
   drawback, a difference between the versions) stays. What comes from the machine alone and changes nothing is dropped. The sound is the exception.
10. Every routine keeps its header: `@routine BB:AAAA Name` (every one it stands for when several are merged) and `WHAT IT DOES:`, with `HOW:`
    where the code does not say it. No `Entry`, `Exit` or `WAITS` lines, no opcodes, registers or addresses in the text. Where the original's
    versions differ both readings are kept: `VER(english, japanese)` for a value, `if (JP)` for the rest. Both are asked as the game runs, so
    neither can size an array or stand in a `static` table: such a table is there twice, `x_english` and `x_japanese`.
11. Warnings clean at `-Wall -Wextra`. C11. Four spaces, braces on every body, lines up to 120 columns. No em or en dashes.
12. No console format at run time: no bit planes, packed map words, packed samples, unpackers, port or register values.
13. No stub, no "later", no TODO, no silent default. A routine that is missing is an error at link, never a stand-in.
14. No mention of tools or of who wrote what, in code, comments or documents.

## 6. What is not converted

Each area lists, in `docs/ct/native/areas/<area>.md`, every `@routine` that has no native form or is merged into another, one line each: the
tag, the name, and why (hardware only, merged into X, nothing reaches it, the converter does it). A routine nothing reaches (the record's header
says so) is left out and listed.

## 7. Controls

What each action is: `input/controls.h`. Keys and a controller are the player's to choose on the pause screen. On a phone or a tablet the controls are those of
`TOUCH.md`: what is seen is touched, and beside it stands only what has no picture of its own, for as long as it does something. The
console's buttons are nowhere.

## 8. Writing and checking

How the game is built is in [BUILD.md](BUILD.md). A file by itself is looked at by the compiler with

    clang -std=gnu11 -Wall -Wextra -fsyntax-only -Inative/ct/src -I../nativeshvc/include <file>

and a part of the converter with `python3 native/ct/tools/part.py <part>`, which prints its sections and their sizes.

The game plays recorded input without a window (`--headless`, `docs/api.md` of the engine) and writes its pictures and sound, so that it can be
laid beside the original at the same moment. At 4:3 the picture is the original's to the dot but for what this plan and `ORIGINAL_BUGS.md` say.
