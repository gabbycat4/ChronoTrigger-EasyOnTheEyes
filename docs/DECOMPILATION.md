> This is the README of the project that this version is built on, [jeff-strutb/chronotrigger](https://github.com/jeff-strutb/chronotrigger),
> as it was in December 2026. Easy on the Eyes itself is described in [the README](../README.md).

# Chrono Trigger: bit-exact decompilation

A decompilation of *Chrono Trigger* (Super Famicom and Super NES, 1995): the
Japanese and the American version, from one C and one assembly tree, with the
sound driver they share. The game is decompiled twice, to one standard:

| | Decompilation | Exact when |
|---|---|---|
| **ASM** | symbolic, commented 65816 and SPC700 assembly | it reassembles to the original: both ROMs rebuilt with 0 differing bytes |
| **C** | readable C per routine, documented, over named RAM and typed records | it does exactly what the assembly does |

It is done when every routine of the original's code is decompiled to
both, code nothing reaches included ([the standard](ct/STANDARD.md)).

**Maintainer:** Jeffrey Wilbur, Strut B, LLC\
**Contact:** [retro@strutb.com](mailto:retro@strutb.com)

## License, and no claim to the game

**I claim no ownership whatsoever of the decompiled source code.**
*Chrono Trigger*, its code and its assets belong to its rights holders.
The assembly and C in this repository are a reconstruction of their work,
recovered so that they rebuild the original bytes. It is not mine to own,
license or give away, and nothing here says otherwise. No game data ships
in this repository: every build starts from your own copies of the ROMs.

This project exists for preservation and for love of this game, so that
the game Square made for the Super NES in 1995 can still be read, studied,
built and played long after the cartridges and hardware it shipped on are
gone.

The work that is my own (the tools) is dedicated to the public domain under
[CC0 1.0 Universal](https://creativecommons.org/publicdomain/zero/1.0/).
Anyone may use it for any purpose, with no permission or credit needed.

**Why CC0.** A preservation project should claim as little as possible.
CC0 asserts nothing over the reconstructed game, and it gives everything
that is mine to the public domain, with a fallback licence for countries
where copyright cannot be waived outright. That fallback is why CC0 was
chosen over the Unlicense, which has the same intent but no fallback.

## The Decompilation Standard

The purpose of a decompilation, as opposed to a recompilation, is
preservation: recovering the game itself, as written, in a form that
outlives the original hardware and media. Playability and portability are
welcome side effects, not the direct goal. With a bit-exact decompilation,
every function, built with the original compiler, must reproduce the
original machine code byte for byte. This game was written by hand in
assembly, so there is no original compiler to match, and the standard has
two proofs instead: the symbolic assembly must rebuild both ROMs byte for
byte, and every routine's C must do what its assembly does. A bit-exact
match is 100% reliability that the source is accurate to the original,
ensuring preservation for future generations.

## Project Purpose

A decompilation of *Chrono Trigger* in two forms. In assembly, every routine
symbolic and commented, and both ROMs rebuilt from it byte for byte. In C,
every routine rewritten as proper C, documented with what it does and how,
filed by what it is for, and doing what the assembly does. Playability is a
consequence, never a reason to reorder the work.

## Game background

Square released *Chrono Trigger* in Japan in March 1995 and in North America
that August. It came to the PlayStation in 1999, and in 2001 in America as
part of *Final Fantasy Chronicles*.

Both cartridges are 4 MB HiROM FastROM with 8 KB of battery backed RAM for
the saved games and no coprocessor. Two processors run the game: the SNES
CPU (a 65816) runs everything but the sound, and the SPC700 sound CPU runs a
driver the main CPU uploads
([docs/ct/SOUND_DRIVER.md](ct/SOUND_DRIVER.md)). The ROMs have no
compiler footprint: both programs were written in assembly. One part of the
code is not in the ROM as it runs: the scene program is packed, and is
unpacked into work RAM and run there. It writes over some of its own
instructions while it runs.

### Bank map

Addresses are the US version's; the Japanese ones differ by small shifts
that the tools work out.

| Where | What |
|---|---|
| `C0` | Field: the main loop, maps, people, the event engine and its commands, the vectors |
| `C1:0000-7FFF` | Battle display: menus, animation scripts |
| `C1:8000-FFFF` | Battle logic: the loop, turns, enemy scripts, attacks and damage |
| `C2:0000-7FFF`, `C6:E000-EE42` | World map: its engine, objects and scripts, the Epoch, text windows |
| `C2:8000-FFFF`, `FF:F548-FC56` | Menus, shops, name entry, saved games |
| `C3:0000-10CB` | Unpacking and the scene loader |
| `C3:1313` | Scene program, packed; it is unpacked to `$7E:3000` and runs there |
| `C7` | Sound: the S-CPU's side, and the SPC700 sound driver |
| `CC:E000`, `CD`, `CE`, `CF:E300`, `D1` | Battle display: battle start, effect scripts, transfers, interrupts |
| `FD:A8A5-B956` | Battle logic: a fighter's figures, items, experience |
| `FD:C000-FFFF` | Start-up, the field's line tables, the title |

Two small pieces of code are in no ROM as they run: the game writes a block
move at `$7E:9690` and an unrolled copy loop at `$7E:B574` itself.

Everything else is data. It stays in your ROM: the assembly includes it
from there.

## Two decompilations, one game

When a game was compiled from C, the right C fed to the original compiler
gives back the original bytes, so one source carries both proofs. No
compiler produced these bytes, so no C can rebuild them. Each routine
therefore has two decompilations, as in the Aladdin, Stunt Race FX and
Rondo of Blood decomps:

- **ASM, byte exact.** Symbolic, commented assembly that reassembles to both
  ROMs byte for byte: every address a name, every routine with the same
  header as its C. Where the two disagree, the assembly and the original
  ROM are right.
- **C, behaviour exact.** Readable, documented, typed C per routine that does
  what its assembly does: every write to memory and to the hardware in its
  order and number, and the registers and flags a caller really reads. It
  runs no original code and is not written instruction by instruction. It
  states no instruction time: behaviour exact is not cycle exact. An
  original bug that would wreck the machine is documented rather than
  reproduced.

**Two versions, one source.** Most routines are the same in both. Where the
versions differ, both readings stand side by side under a version condition,
in the C and in the assembly, so the source shows what changed between Japan
and America.

## The native game

`native/ct` is the whole game on
[nativeshvc](https://github.com/jeff-strutb/nativeshvc), a native engine that
provides what the Super NES provided with zero emulation. Each update is one
60 Hz frame of the original's work. The game is ordinary typed C written from
the certified decompilation, routine by routine: no processor instructions
run, and there is no imitated video chip, transfer, sound chip or bus. The
decompilation stays as it is, the record the native game was written from.

- **English** alone in this version (Easy on the Eyes); the original port has Japanese too.
- **The picture takes the window's shape**, from 8:7 to 32:9, with new scenery
  made of the game's own art where a place ends; 4:3 is the original's picture
  ([WIDE_VIEW.md](ct/native/WIDE_VIEW.md)).
- **No limits of the console:** no slowdown, no flicker, no voice taken from the
  music by an effect; whatever turns, tilts or grows is drawn at the window's
  own resolution.
- **Touch controls made for the game** on phones and tablets: what is seen is
  touched ([TOUCH.md](ct/native/TOUCH.md)).
- **A pause screen** in the game's own look, with keys and buttons to choose and
  a quick save that works anywhere ([PAUSE.md](ct/native/PAUSE.md)).
- **The movies of the PlayStation version**, for those who have its disc, each
  frame drawn anew at four times its size as it plays, by a small neural net
  taught on these movies ([MOVIES.md](ct/native/MOVIES.md)).
- The original's bugs are fixed, and each is listed
  ([ORIGINAL_BUGS.md](ct/native/ORIGINAL_BUGS.md)).

How it is built is in [BUILD.md](ct/native/BUILD.md), its design and rules
in [PLAN.md](ct/native/PLAN.md).

### Playing it: the Builder

[Chrono Trigger Builder](../builder/README.md) makes the game from your own two
ROMs, and from the PlayStation version's disc if you have it. It is an app of
its own: nothing has to be installed or compiled, and it holds no game data.

| The Builder on | builds for |
|---|---|
| macOS | the Mac, the iPhone and iPad, Android on ARM or x86-64 |
| Windows | Windows, Android on ARM or x86-64 |
| Linux, x86-64 or ARM | Linux on either processor, Android on ARM or x86-64 |

Your files are checked by MD5. `builder/build.sh` builds it for all three
systems.

## Current Status

**M1** is the code in routines whose C is written and certified by the
equivalence check. **M2** is the part of it whose assembly is also byte
exact and symbolic. Both are measured in bytes, never in routines, over
every code byte of the game. The numbers and pictures below come from
`python3 tools/ct/progress.py`: do not hand-edit them.

<!-- progress:start -->
**M1 100.0%, M2 100.0%** of 548,063 B of code: both versions, the sound driver they share counted once, and code nothing reaches included.

```
M1  C written and certified by the equivalence check
    US  ████████████████████████████████████████  100.0%   277,163 / 277,163 B
    JP  ████████████████████████████████████████  100.0%   277,443 / 277,443 B
M2  assembly byte exact and symbolic as well
    US  ████████████████████████████████████████  100.0%   277,163 / 277,163 B
    JP  ████████████████████████████████████████  100.0%   277,443 / 277,443 B
```

![Progress of each version by part of the game](ct/progress.svg)

![Every routine by part of the game, coloured by status](ct/progress-map.svg)

Every box is one routine, sized by its code bytes (the US version's where it has the routine) and grouped by part of the game: blue M2, light blue M1 only, amber C written but not certified, grey to do. A routine both versions have is drawn once, with the lower status of the two. Hover a box for its name and place.

| | US | Japan |
|---|---|---|
| ROM image rebuilt from source | 0 differing bytes | 0 differing bytes |
| Routines certified | 3,825 of 3,825, and 152 of 152 in the sound driver | 3,820 of 3,820, and 152 of 152 in the sound driver |
| Instructions the check ran, sound driver aside | 124,908 of 125,940; 70 routines have some that never ran | 125,034 of 126,059; 66 routines have some that never ran |

A routine counts in M1 with all its bytes once every state tried agrees, those of instructions no state reached included. Percentages are rounded down. Written C counts in neither M1 nor M2 until it is certified. Generated by `tools/ct/progress.py`.
<!-- progress:end -->

Query the tree; do not trust a number in this file.

## More

- [docs/ct/STANDARD.md](ct/STANDARD.md): the standard: what each
  decompilation must do, and how the C is certified.
- [docs/ct/WRITING.md](ct/WRITING.md): how a routine is read, written,
  named, filed and checked.
- [docs/ct/SOUND_DRIVER.md](ct/SOUND_DRIVER.md): the SPC700 sound
  driver: its memory, its commands and how its C is proven.

## Progress in detail

**What the bars measure.** Bytes of code, not routines. The denominator is
every code byte of the game the code map finds by following calls, jumps,
tables and handler pointers, with the code nothing is known to reach. The
numerator is the bytes of the routines whose C is certified, for M1, and of
those whose assembly is byte exact and symbolic too, for M2.

<!-- progress-detail:start -->
**Chrono Trigger (US)**

| Part | Code | Written, not certified | M1 | M2 |
|---|--:|--:|---|---|
| Field and events | 72,646 B | 0.0%: 0 B | `████████████` 100.0%: 72,646 B | `████████████` 100.0%: 72,646 B |
| Battle logic | 35,981 B | 0.0%: 0 B | `████████████` 100.0%: 35,981 B | `████████████` 100.0%: 35,981 B |
| Battle graphics | 68,394 B | 0.0%: 0 B | `████████████` 100.0%: 68,394 B | `████████████` 100.0%: 68,394 B |
| Menus and shops | 32,476 B | 0.0%: 0 B | `████████████` 100.0%: 32,476 B | `████████████` 100.0%: 32,476 B |
| World map | 33,376 B | 0.0%: 0 B | `████████████` 100.0%: 33,376 B | `████████████` 100.0%: 33,376 B |
| Scene program | 21,042 B | 0.0%: 0 B | `████████████` 100.0%: 21,042 B | `████████████` 100.0%: 21,042 B |
| Unpacking and scene loader | 4,037 B | 0.0%: 0 B | `████████████` 100.0%: 4,037 B | `████████████` 100.0%: 4,037 B |
| Sound, S-CPU side | 2,668 B | 0.0%: 0 B | `████████████` 100.0%: 2,668 B | `████████████` 100.0%: 2,668 B |
| Sound driver (SPC700) | 6,543 B | 0.0%: 0 B | `████████████` 100.0%: 6,543 B | `████████████` 100.0%: 6,543 B |
| **All** | 277,163 B | 0.0%: 0 B | `████████████` 100.0%: 277,163 B | `████████████` 100.0%: 277,163 B |

**Chrono Trigger (Japan)**

| Part | Code | Written, not certified | M1 | M2 |
|---|--:|--:|---|---|
| Field and events | 72,646 B | 0.0%: 0 B | `████████████` 100.0%: 72,646 B | `████████████` 100.0%: 72,646 B |
| Battle logic | 35,981 B | 0.0%: 0 B | `████████████` 100.0%: 35,981 B | `████████████` 100.0%: 35,981 B |
| Battle graphics | 68,548 B | 0.0%: 0 B | `████████████` 100.0%: 68,548 B | `████████████` 100.0%: 68,548 B |
| Menus and shops | 32,716 B | 0.0%: 0 B | `████████████` 100.0%: 32,716 B | `████████████` 100.0%: 32,716 B |
| World map | 33,305 B | 0.0%: 0 B | `████████████` 100.0%: 33,305 B | `████████████` 100.0%: 33,305 B |
| Scene program | 20,999 B | 0.0%: 0 B | `████████████` 100.0%: 20,999 B | `████████████` 100.0%: 20,999 B |
| Unpacking and scene loader | 4,037 B | 0.0%: 0 B | `████████████` 100.0%: 4,037 B | `████████████` 100.0%: 4,037 B |
| Sound, S-CPU side | 2,668 B | 0.0%: 0 B | `████████████` 100.0%: 2,668 B | `████████████` 100.0%: 2,668 B |
| Sound driver (SPC700) | 6,543 B | 0.0%: 0 B | `████████████` 100.0%: 6,543 B | `████████████` 100.0%: 6,543 B |
| **All** | 277,443 B | 0.0%: 0 B | `████████████` 100.0%: 277,443 B | `████████████` 100.0%: 277,443 B |
<!-- progress-detail:end -->

```bash
python3 tools/ct/build.py          # both images assembled from source and compared with the ROMs
python3 tools/ct/equiv.py          # the C certified against the assembly, each routine alone
python3 tools/ct/equiv.py --linked # the same with the C calling C
python3 tools/ct/equiv.py --plant 200  # break 200 routines on purpose; the check must notice
python3 tools/ct/ccheck.py all     # every C file compiles for both versions and is filed
python3 tools/ct/spcbuild.py       # the sound driver assembled and compared
python3 tools/ct/spcequiv.py       # the sound driver's C certified
python3 tools/ct/progress.py       # the blocks and pictures here, from what the runs measured
```

### How the C is verified

"Behaviour exact" means same input, same output, against the original's own
code. For each routine and each version, `equiv.py` runs the original's
bytes in a 65816 interpreter and the C from the same made-up state, many
states each, and compares:

- every write to memory and to the hardware, in its order;
- all of memory at the end;
- the registers and flags a caller reads.

Any difference fails the routine. It does so twice: with each routine
**alone**, calling the original's code, and **linked**, C calling C. The
sound driver has a check of its own on the same plan (`spcequiv.py`), in
which every instruction runs.

Every routine agrees in the linked run as well, in both versions, the ones
that first failed after they were corrected. It counts in neither M1 nor M2,
which rest on the first. The American version's linked run used up to 200
random states a routine in place of 1,500.

It is a test over many states, not a proof over all of them. Reads are not
compared one by one, some instructions are never reached by any state (the
table above counts them), and a small part of the faults planted by
`--plant` goes unnoticed. The states are made up, not recorded from play.
[The standard](ct/STANDARD.md), section 6, has the whole of it.

### Keeping it that way

A routine is not done until it says what it does and how, and lives in the
file for what it is for. The pre-commit hook refuses an `@routine` without
its full header, a file named for an address, a raw address in the assembly
and any ROM data. Every commit and commit message also passes the
provenance check.

### Architecture

    src/ct/                 the C decompilation, behaviour exact, by area: field, battle, btlgfx,
                            menu, world, scene, system, sound, and the headers in include/
    asm/ct/                 the ASM decompilation, byte exact, same areas
    config/ct/              names of RAM and ROM tables, jump tables, entries, places that are not code
    tools/ct/               ROM reader, code map, version match, generators, build, checks, progress
    tools/common/           the commit checks
    .githooks/              the hooks that run them
    docs/ct/                the standard, how to write and check a routine, the sound driver, the pictures
    native/ct/              the native game
    builder/                Chrono Trigger Builder, which makes the native game from a player's own ROMs
    references/             your ROMs (not tracked)
    build/                  everything generated (not tracked)

### Building & Setup

- **`./setup.sh`**: checks both ROMs, fetches asar 1.91 at its pinned commit
  and builds it into `build/ct/asar`, installs the git hooks and generates
  the C headers and assembly includes. Nothing is installed on the host.
  `./setup.sh roms`, `asar`, `hooks` or `generate` runs one part. It needs
  Python 3, a C++ compiler and git; the checks of the C need clang.
- **`python3 tools/ct/build.py`**: assembles both images. Data is included
  from your ROMs at build time, so the tree carries none of it.

### Reference ROMs (you supply; not tracked in git)

```
references/Chrono Trigger (USA).sfc
    SHA-1  de5822f4f2f7a55acb8926d4c0eaa63d5d989312     4,194,304 bytes
    MD5    a2bc447961e52fd2227baed164f729dc
references/Chrono Trigger (Japan).sfc
    SHA-1  a82f0fba9bb111ffd0a878853a4563917d9b67bb     4,194,304 bytes
    MD5    9d56fb54af198d43dcd62550767999df
```

Neither has a copier header. Every tool checks the SHA-1 and refuses any
other dump.
