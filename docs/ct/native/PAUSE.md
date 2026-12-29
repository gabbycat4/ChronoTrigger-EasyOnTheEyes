# The pause screen

The game's own menu can be opened only where the party is free to go. The pause screen (`native/ct/src/pause`) comes
up anywhere: on a map, in a battle, a menu, a scene or a movie. While it is up no update of the game runs, the sound
holds, and the picture stands still under it.

It opens with Escape, with the key or the button of the action Pause, and with the pause control on a touch screen.
The same, or the way back, closes it.

## What it looks like

Like the settings of the game's menu, on the game's screen of 256 by 224 dots in the middle of the picture. All of it
is the cartridge's:

| What | From (US, Japanese) |
|---|---|
| Windows: the design that the player has chosen, 20 tiles and 8 colours each | `$FF:9E10`, `$FF:B210` |
| The order of the tiles inside a window | `$C2:EEF5`, `$C2:F027` |
| Shading: a window's height in sixteen steps, from 8 brighter to 7 darker | `$C2:8771`, `$C2:876D` |
| Small letters | `$FF:8E60`, `$FF:C9FC` |
| Their colours: white, dim for what is not in force, the large letters', yellow | `$FF:9C68`, `$FF:9C70`, `$FF:9C78`, `$FF:CBB4`, `$FF:CA4E` |
| Large letters: those of the texts (part `text`) | `$FF:2060` and on |
| The hand and its colours | `$FF:9CF0`, `$FF:9D30`, `$FF:9DF0` |
| The characters' small faces | `$FF:E55C`, `$FF:DD90`; colours `$FF:CC84`, `$FF:CB1E` |
| The chapters' names and where in the story each begins | `$FF:D03E`, `$FF:CE34`; `$FF:D024`, `$FF:CE1A` |
| The eras' names and the era of each place | `$FF:D396`, `$FF:D090`; `$FF:D296`, `$FF:CF90` |

`tools/convert/pause.py` takes them, and `data/pause_tables.h` has them. They are a part of their own and lean on
none of the menus' tables.

`pause_art.c` draws windows, letters and pictures on a screen of its own; the touch controls use it as well.
`pause_panel.c` lays the page out, makes it as large as the picture is shown, dot for dot, and puts it over the
picture. Nothing is blurred and the picture is not darkened.

## The first page

| Window | What is in it |
|---|---|
| Left | Resume, Default Controls, Quick Save, Quick Load, Fullscreen or Windowed, Quit to Title, Quit Game |
| Right | the twelve actions of `input/controls.h`, each with its key, or with its button on the controller that was used last |
| Foot | what the item under the hand is, and in yellow how it stands: the whole name of the key, the screen |

- **A key or a button** is chosen anew by choosing the action and pressing it. What had it before gets the other's.
  Escape, or a click, leaves it as it was. The game has one player, so there is one set.
- **The two that quit** ask "Really?" and are done when they are chosen a second time. Whatever else is done in
  between takes the question back.
- **Of two choices** the one in force is white and the other dim, as in the game's settings. Quick Load is dim while
  there is nothing to load.
- **Quick Save and Quit to Title** are not there at the title: there is no game to save or to leave.

Up and down go round a window, left and right go over to the other. The mouse and a finger choose what they touch.

On a phone or a tablet the actions, and with them the controls as they were, are there only while a controller is
connected. Without one there is a single window in the middle, and each item is 24 dots high. There is no window to
switch and no program to end there.

## The quick save's page

Before a quick save is written over or loaded it is shown as the menu's screen for saving shows a game, in the window
design of that game: the chapter in the window above; the era, the time, the money and how often it was saved below;
and the three of the party with faces, names, levels and points. The two windows below lie where the menu has them.
The window of the chapter is as wide as the screen's, for a quick save has no number.

The question is the menu's own when it is to be written over, and the like of it when it is to be loaded. After
saving the page shows the game that was just saved, until a button is pressed.

A quick save from another version of the game that cannot be gone on with is said to be so in the line at the foot.

## Sound

The sound is held with the sound program's own command (`SOUND_PAUSE`) and let go when the screen closes. A movie
holds the game's sound for itself, so then it stays held.
