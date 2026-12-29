# Chrono Trigger: Easy on the Eyes

**The Super Nintendo's Chrono Trigger as a native Linux program, for people whose eyes notice everything.**

Crono, Marle, Lucca and Frog from 1995, now gliding at 240 pictures a second, a quarter of a pixel at a time. The camera starts and stops softly. The people of Truce stroll instead of hopping. A critical hit no longer flashes white in your face. And with a pull of the left trigger, the whole game is saved right where you stand.

It started with one question: *why does this game hurt my eyes?* The answer is a chain of small things: whole-pixel jumps, a clock that is almost right, sudden stops, hard flashes. Each one was measured in the running game first, then fixed. This page shows how.

**Linux only, released as an AppImage of about 3 MB. You need your own copy of the game (ROM).**

| | |
|---|---|
| **240** | pictures a second, from a game that takes 60 steps |
| **¼** | of a pixel: how far the world moves from one picture to the next while you walk |
| **99.96 %** | of 73,906 game steps stayed on the screen for exactly 4 refreshes, in 20 minutes of real play. Before: 98.76 % |
| **695,965** | times a person standing still was checked against the moving ground, in all 495 places. Not one was sliding |
| **11** | save states: one on a button, nine to choose from, and one that undoes your last load |
| **0** | changes to the story, the enemies or the music |

**Jump to:** [Features](#features) · [Download and play](#download-and-play) · [Controls](#controls) · [Save states](#save-states) · [What computer you need](#what-computer-you-need) · [How the tricks work](#how-the-tricks-work) · [Troubleshooting](#troubleshooting) · [Building it yourself](#building-it-yourself)

---

## Features

### Easy on the eyes

These are the rows of the **Comfort page**: press **Esc** (or **Options** on a PS4 controller) and choose **Comfort**. Don't like something? Turn it off. It changes at once and is remembered.

| Row | Choices (**default**) | What it does |
|---|---|---|
| **Flashes** | **Calm** / Original | No white flash at critical hits, and none when a boss is destroyed. |
| **Camera** | **Gentle** / Soft / Instant | The view picks up speed and slows down, instead of jerking into motion. |
| **Diagonals** | **Even** / Original | Walking diagonally is as fast as walking straight. In the original it's 41 % faster. |
| **Softening** | Off / Light / **Medium** / Strong | No sudden snap to razor sharpness when the picture stops. |
| **Frame Rate** | **Smooth** / 60 | As many pictures as your screen can show (*Smooth 240* on a 240 Hz monitor), or one for every game step. |

### Always on

- **Everything glides:** the map, the party, townspeople, clouds, water, the world map, the Epoch in flight, enemies in battle and their damage numbers.
- **Your screen is the clock.** On 240, 120 and 60 Hz screens every game step stays exactly as long as the one before.
- **Everybody walks evenly.** The little halts of townspeople and wandering enemies are gone.
- **Bosses who finish what they started.** At the end of a charge, many fighters used to stand still for 1/60 of a second and then jump up to 7 pixels.

### Save states

Save anywhere, even in the middle of a fight. **L2** saves and **R2** loads, or **F5** and **F6**. Nine more slots show the date, the level and the time played. And there's an **Undo** for the moment you load by mistake. [More below.](#save-states)

### From the native port underneath

This version stands on [Jeffrey Wilbur's native port](https://github.com/jeff-strutb/chronotrigger), which already brings a lot:

- **Not an emulator.** The whole game was rewritten as readable C, routine by routine, and checked against the original.
- **Widescreen**, up to 32:9, with more of the map at the sides and new scenery made from the game's own art where a room ends.
- **No slowdown and no flickering sprites**, and sound effects never cut a voice out of the music.
- **Many bugs of the original fixed**, each one [on the list](docs/ct/native/ORIGINAL_BUGS.md).
- **A pause screen in the game's own style**, where you can change every key and button.

> **If you are sensitive to flashing lights:** *Calm* removes the flashes listed above, and only those. Magic, techs, story scenes and the time gates can still flash or shake, and not every effect in the game has been checked.

---

## Download and play

1. Download the `.AppImage` from the [Releases](../../releases/latest) page.
2. Make it executable: right-click it, open **Properties → Permissions**, and tick **Allow executing as program**. Or run `chmod +x` on the file in a terminal.
3. Double-click it. When asked, choose your own ROM of **Chrono Trigger (USA)**. The game checks that it's the right one, takes what it needs from it in a few seconds, and never asks again.

**Which ROM?** The USA release: 4 MB, a `.sfc` or `.smc` file, not patched or translated.

| | |
|---|---|
| **MD5** | `a2bc447961e52fd2227baed164f729dc` |
| **SHA-1** | `de5822f4f2f7a55acb8926d4c0eaa63d5d989312` |

An extra 512 bytes at the start (a "copier header") are no problem. Your ROM file is only read, never changed.

Saved games, save states and settings are kept in `~/.local/share/chrono-trigger-eote`, so they survive updates.

**From a terminal**, or if no window appears to choose the file:

```sh
./ChronoTrigger-EasyOnTheEyes-x86_64.AppImage "/path/to/Chrono Trigger (USA).sfc"
```

**How far has it been played?** Towns, fights, menus and the world map, with new and older saves, all of it at 240 Hz. **Not from start to finish yet.** Save often, and please report anything odd on the Issues page.

---

## Controls

| What | Keyboard | PS4 controller |
|---|---|---|
| Move | Arrow keys | D-pad or left stick |
| Confirm, talk, open | **X** | ✕ |
| Cancel, **hold to dash** | **Z** | ○ |
| Menu | **S** | △ |
| Change the party, warp | **A** | □ |
| Page back / next page (hold both to flee) | **Q** / **W** | L1 / R1 |
| Map of the world | **Tab** | Share |
| Pause screen | **Esc** or **Enter** | Options |
| **Save state / load state** | **F5** / **F6** | **L2** / **R2** |
| Fullscreen | **F11** or **Alt+Enter** | |

Everything but the function keys can be changed on the pause screen. Other controllers work too, with the buttons in the same places.

---

## Save states

| | |
|---|---|
| **F5** or **L2** | Saves the exact moment at once, without a question. A small **Saved** fades in at the edge. |
| **F6** or **R2** | Loads it again, also at once. |
| **Esc → Save State** | Nine more slots, each with its date and time, the leader's level and the time played. |
| **Esc → Load State** | The same list, plus **Undo**. |

**Undo saves you from yourself.** Before every load, the game you were just playing is put aside. Loaded the wrong one? Load *Undo*, and you're back on the very same pixel. Do it again, and you're where you came from.

**The triggers are careful.** L2 and R2 count from halfway down, and only again once you've let go. A finger that rests on the trigger won't load over and over.

**The colours in the list tell you what you'll get:**

| Colour | What happens |
|---|---|
| Green | The very moment, with every enemy, every spark and the music |
| Yellow | Made by an older version of the program: you come back to the same place, with everything you own |
| Grey | An older version, saved in the middle of a fight or a scene: it can't be loaded |

> **Before you update to a new version, save the normal way as well.** Normal saves always work. A save state is a copy of the running program, and an exact copy only fits the version that made it.

---

## What computer you need

| | |
|---|---|
| **System** | 64-bit Linux (x86-64) with glibc 2.31 or newer: about everything since 2020 |
| **Graphics** | A graphics card with a Vulkan driver |
| **Screen** | Any. 240 Hz is the most fun. 120 and 60 Hz are just as even, only with fewer pictures |

**Really tested:** CachyOS (KDE Plasma) with a 2560 × 1440 monitor at 240 Hz and a PS4 controller. Anything similar should be fine, but that's my guess. If you try something else, I'd love to hear how it went.

**Other refresh rates** like 144 or 165 Hz work, but 60 game steps don't divide evenly into them, so some steps stay on the screen a little longer than others. If your monitor offers 120 Hz, try that.

**Windows and Mac:** there is no build, because I couldn't test one. The [original port](https://github.com/jeff-strutb/chronotrigger) has both, without the comfort features.

---

## How the tricks work

The game itself still thinks in 1995: 60 steps a second, and every step has its picture. All the comfort work happens *between* the game and your screen. Walls, doors, enemies and scripts are exactly where they always were. (One row is the exception, and [it says so](#even-diagonals-the-41--nobody-asked-for).)

**In this section:** [A quarter of a pixel](#a-quarter-of-a-pixel) · [The clock](#the-screen-is-the-clock) · [People](#the-cook-in-the-truce-inn) · [Battles](#battles-the-boss-who-was-a-little-off) · [Gentle camera](#a-camera-with-weight) · [Diagonals](#even-diagonals-the-41--nobody-asked-for) · [Still softening](#still-softening-blurring-the-picture-so-it-looks-sharper) · [Calm flashes](#calm-flashes) · [240 or 60](#240-or-60) · [How it was checked](#trust-but-check)

### A quarter of a pixel

Crono walks exactly **1 pixel per game step**. A 240 Hz monitor shows each of those pictures four times, and then the whole world jumps. Eyes that follow him see that as judder and smear.

![The original stands for four refreshes and then jumps a whole pixel, this version goes a quarter of a pixel in every refresh](docs/images/quarter-pixel.svg)

Here every picture is drawn on the way from one step to the next: a quarter of a pixel when you walk, half a pixel when you run or fly the Epoch.

- **Nothing is guessed.** The game always knows where everything was one step ago and where it is now. The pictures lie between those two, never past them. That costs at most one step of delay, 17 milliseconds.
- **People never tear.** Crono is a stack of little squares. All squares of a person travel together, by the one spot where that person stands. When he lifts a foot, the whole pose changes at once.
- **Every layer has its own path.** Distant mountains move at half speed and clouds drift by themselves, so each layer follows its own true position, kept to 1/256 of a pixel.
- **A cut stays a cut.** Doors, menus and sudden jumps don't slide across the screen. And the words in a text box stand still, even when the camera moves behind them.

### The screen is the clock

My 240 Hz monitor doesn't show 240 pictures a second. It shows **239.79**. The game's clock counted a perfect 60 steps, the screen gave 59.95, and the two slowly drifted apart. About three times every four seconds, one step stayed on the screen a little too long or too short. You can't name it when you see it. It just isn't calm.

Now the game measures the screen it is really on, and follows it: one step every four pictures, whatever the other clocks say. It runs 0.09 % slower than before, and nobody will ever notice that.

| | Before | Now |
|---|---|---|
| Steps that stayed exactly 4 refreshes | 98.76 % | **99.96 %** |
| Steps that stayed 3 or 5 | 250 in 6 minutes | **9 in 20 minutes** |

Most of what's left are the moments when a menu or the world map opens.

### The cook in the Truce inn

He walks up and down his kitchen, and for a while he was the most famous person in this project.

After the map was smooth, he looked wrong. He glided along nicely, but at the end of each walk he crept to a halt in tiny hops. A slow-motion video at 240 pictures a second showed why: **that's how he has walked since 1995.** His script gets its turn only every fourth step. So on his last tile he moves one pixel, stands for three steps, moves one pixel, stands for three steps. At 60 pictures a second it hid behind the general judder. Once everything else was smooth, it stood out.

![The original cook hops one pixel every four steps at the end of his walk, here he walks evenly to the same place](docs/images/the-cook.svg)

Now everybody is shown at the middle of their last few places. That leaves nothing of the hops, and people also set out and stop softly. Only the picture changes: talk to the cook, and he's standing exactly where the game says he is.

Someone who stands still is always shown on a whole pixel, as crisp as in the original. If a walk ends between two pixels, that person is nudged to the nearest one afterwards, so slowly that you won't see it.

### Battles: the boss who was a little off

Enemies in battle wander one pixel every four steps, so they needed the same cure as the cook. Their shadows, status marks, damage numbers and the pointing hand glide with them.

Then there was a boss who felt *a little off*. It was hard to say more than that. Measuring found it: when a fighter charges or leaps, the movement ran out **one step before** the script put him on his final spot. So he stood still for 1/60 of a second, and then made up 3 to 7 pixels at once. In 15 test fights, twelve of them with bosses, it happened 11 times. Now it happens 0 times.

### A camera with weight

The original camera has no weight. One step it stands still, the next it moves at full speed. When you run, that jolt is twice as big.

![The original camera is at full speed in one step, Gentle and Soft ramp up and down](docs/images/gentle-camera.svg)

The camera you see is the weighted average of where the game's camera was in the last 13 steps (*Gentle*) or 27 steps (*Soft*). The nice thing about an average is what it can't do:

- **It can't overshoot.** It has never been anywhere the game's camera hasn't.
- **It can't wobble.** It ends exactly where the game's camera stands, after 0.2 seconds (*Gentle*) or 0.45 (*Soft*).
- **It bends evenly.** Across and down ease together, so a diagonal is diagonal from the first moment.

The biggest change of speed in a single step drops from **2.0 pixels to 0.28** with *Gentle*, and to 0.14 with *Soft*. While you walk, the picture trails by about 6 pixels, or 13.

### Even diagonals: the 41 % nobody asked for

Hold right, and Crono goes 1 pixel per step. Hold right *and* down, and he goes 1 pixel each way at the same time. By Pythagoras that's 1.41 pixels. So the whole world suddenly rushes by 41 % faster whenever you turn a corner.

![Straight on 1.00, diagonally in the original 1.41, diagonally here 1.01](docs/images/diagonals.svg)

With *Even*, the party pauses for 2 of every 7 steps on a diagonal, which makes it 1.01. You never see the pauses, because the picture is averaged over the same 7 steps. And since every step that *is* made is one of the original's own, on whole pixels, no wall, door or script notices anything.

This is **the only row that changes the game itself** a little: diagonals take longer. *Original* brings the old speed back.

### Still softening: blurring the picture so it looks sharper

This is the strangest trick here, and the one you'll miss most when it's off.

On an LCD or OLED monitor, every picture stays lit until the next one arrives. While your eyes follow a moving map, each held picture smears a tiny bit across your retina. So a scrolling map always looks *slightly* soft. The moment you stop walking, the smear is gone and the picture snaps to razor sharp. That snap happens every time you stop, hundreds of times an hour, and sensitive eyes read it as a small flash.

The usual cures work on the moving side. This one goes the other way: **it softens the still picture to match the moving one.**

![The softening fades out while walking and comes back after stopping](docs/images/still-softening.svg)

- It's a very light 3 × 3 blur with a reach of **one screen pixel**, mixed in at **40 %** (*Medium*). *Light* is 30 %, *Strong* 50 %. Pixel art stays pixel art, and text stays easy to read.
- **It's tied to the camera.** At walking speed it's gone completely, and the moving picture is bit for bit the sharp one. Together with the gentle camera it fades in and out over about a quarter of a second, and never switches.
- The pause screen always stays sharp.

It was first made for [Final Fantasy Mystic Quest](https://github.com/gabbycat4/FinalFantasyMysticQuestWidescreenEasyOnTheEyes).

### Calm flashes

A critical hit in the original is two sudden white flashes, 0.6 seconds apart. When a boss is destroyed, it's three, and the brightest turns the whole picture up to **90 %** white.

| Sudden jumps in brightness | Original | Calm |
|---|---|---|
| Critical hit | 2 | **0** |
| Boss destroyed | 3 | **0** |

The flash still *happens*: it takes its time, and the battle waits for it as always. It's just painted without the white. The boss still glows and falls apart as dramatically as ever.

### 240 or 60

*Smooth* gives you as many pictures as your screen can show, and tells you how many that is. *60* shows one picture for each game step, and reacts a tiny bit faster: up to one step, since there's nothing to wait for in between.

Try it once. Set it to **60**, run across a field, and then switch back to **Smooth**.

### Trust, but check

A comfort feature that breaks the game isn't comfortable. So every change had to prove two things: that it does its job, and that it leaves everything else alone.

- **Switched off means off.** With the comfort features off, the pictures were compared with those of the original port **bit for bit**: hundreds at a time, in towns, in battles and on the world map. No difference.
- **Nobody slides.** Someone who stands still must stay glued to the ground, however the camera moves. That was checked in all 495 places of the game, 695,965 times.
- **The same data, twice.** Two separate converters read your ROM, one in Python and one in C. Both make exactly the same 25.6 MB, byte for byte.

[`notes.txt`](notes.txt) is the diary of this version, with every measurement, wrong turn and fix, including the day Crono forgot how to run diagonally. The figures on this page are drawn by [`docs/readme_figures.py`](docs/readme_figures.py) with the game's own formulas.

---

## Troubleshooting

- **"The game could not start":** it needs a Vulkan driver. On Arch and CachyOS that's `vulkan-radeon`, `vulkan-intel` or `nvidia-utils`; on Ubuntu and Fedora it's in the Mesa packages or the NVIDIA driver. What the game said is in `~/.local/share/chrono-trigger-eote/last-start.txt`.
- **The ROM is refused:** the message says why. Most often it's still zipped, it's the Japanese version, or it has been patched.
- **No window asks for the ROM:** start the game once from a terminal [with the ROM behind it](#download-and-play), or install `zenity` or `kdialog`.
- **It stutters:** close busy programs, check that your screen really runs at 120 or 240 Hz, or set *Frame Rate* to 60.
- **The snap when you stop is still there:** check that Camera is *Gentle* or *Soft* and Softening is *Medium*, then try *Strong*.
- **The sound comes out of the controller:** a wired PS4 controller is also a sound card. Pick your speakers in your system's sound settings.
- **The AppImage won't start:** if FUSE is missing, run it with `--appimage-extract-and-run`.
- **Start over with another ROM file:** run it with `--new-data`. Your saves stay.

---

## Building it yourself

Only needed if you want to change the code. **None of the game's data is in this repository**, so you need your own ROM for this as well.

You need Git, CMake 3.20 or newer, Ninja, Clang, Python 3, and the headers of Vulkan, X11 and ALSA. The [engine](https://github.com/gabbycat4/nativeshvc) has to lie beside this repository.

Arch / CachyOS:

```sh
sudo pacman -S --needed git cmake ninja clang python vulkan-headers glslang libx11 alsa-lib
git clone -b easy-on-the-eyes https://github.com/gabbycat4/nativeshvc.git
git clone -b easy-on-the-eyes https://github.com/gabbycat4/ChronoTrigger-EasyOnTheEyes.git
cd ChronoTrigger-EasyOnTheEyes
mkdir -p references
cp "/path/to/your/rom.sfc" "references/Chrono Trigger (USA).sfc"
python3 native/ct/tools/convert.py
CC=clang ../nativeshvc/tools/nshvc-build linux native/ct
./native/ct/build/linux/ct
```

`convert.py` takes about two minutes. The AppImage is made by [`packaging/linux/make_appimage.sh`](packaging/linux/make_appimage.sh), which also searches the finished file for anything that comes from the ROM.

**Where to look:** the comfort features live in [`native/ct/src/eyes/`](native/ct/src/eyes). About the decompilation this all rests on, read [its own README](docs/DECOMPILATION.md).

---

## Legal

You must own *Chrono Trigger*. No ROM is included here or in the download, and none of the game's graphics, music or text.

*Chrono Trigger* is a trademark of Square Enix. This is an unofficial fan project, not affiliated with or endorsed by Square Enix or Nintendo.

Nobody here claims any rights to the game or its decompiled code. The tools and the Easy-on-the-Eyes additions in this repository are dedicated to the public domain ([CC0 1.0](LICENSE)). The engine, nativeshvc, is under the [GNU Affero General Public License 3.0](https://github.com/gabbycat4/nativeshvc/blob/easy-on-the-eyes/LICENSE), and that applies to the finished program.

## Credits

- **[Jeffrey Wilbur](https://github.com/jeff-strutb)** (Strut B, LLC): the [decompilation of Chrono Trigger](https://github.com/jeff-strutb/chronotrigger), the native port with its widescreen, and [nativeshvc](https://github.com/jeff-strutb/nativeshvc), the engine it runs on. Without his work there would be nothing here to make smooth.
- The controller layouts come from [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB).
- Easy-on-the-Eyes work by gabbycat4, with Claude (Anthropic).
