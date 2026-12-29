# Played by touch

> Easy on the Eyes is in English alone (step 7): what is said here of Japanese and of two languages is the original port's.

What is seen on the picture is touched itself: an answer, a command, a line of a list, a member, an enemy, an era. Beside
the picture stand controls only for what has no picture of its own, and each only while it does something. Nothing is done
by a gesture that cannot be seen. The console's buttons are nowhere, and there is no way to bring them up.

Everything here is `native/ct/src/input`. `touch_game.h` is what each area says of itself, sixty times a second; what
lies on the windows of a menu and of a battle is found by those areas (`menu/menu_touch.c`, `btlgfx/battle_touch.c`).

## On a map

| Control | What it does | There when |
|---|---|---|
| Stick | walks, in the game's eight directions. Its middle goes where the left thumb lands, and comes along when the thumb goes further than it reaches | the party can be led |
| Prompt | over the very person, chest or thing: a balloon for somebody, the hand for a thing or a chest, the pencil on a save point. A tap on it does it | the leader stands before it |
| The deed, under the right thumb | the same, with its word: Talk, Look, Open, Save | the leader stands before it |
| Run | held, the party runs. A tap switches it on until the next tap, through doors and scenes too, so the stick is never let go for it | the party can be led |
| Menu, the leader's face | the menu | the place lets it be opened |
| Party | who goes along | the exchange is allowed |

A prompt that would cover the leader hangs under what it means. The prompt and the button are one thing in two places: the
thumb need not leave its side, and the finger may go to the person itself.

The original walks, and runs for as long as its button is held (`walk_pad.c`). A thumb that held it could do nothing else, so
here a tap is enough.

### What a script asks for

Some places have a play of their own, whose text says which button does what. On the screen each of those has a control
that shows what it does, and all of a play come together, since a lock does not say which letter is next. Meanwhile a
touch beside them is nothing: it would be a wrong letter.

| Place | What the original has | Controls |
|---|---|---|
| Save points, everywhere | confirm on the light | Save, and the prompt with the pencil |
| Pillars of light, the ways out of ducts | confirm on the spot | Enter, and the prompt with the door |
| `$004` the machine in Lucca's house | a password: L, A, R, A | the keypad: A, B, L, R, X, Y |
| `$0E7`, `$0EB` the factory's crane and its door | X, A, B, Y | the keypad: A, B, X, Y |
| `$005` Leene's bell | confirm where the leader is to stand still | Stop, with the leader standing |
| `$007` the dance of old | X, Y, L, R, a figure each | 1 to 4, each with the leader in that figure |
| `$118` the feast in Ioka | X, Y, L, R, B, a figure each, and A to end it; A as fast as one can for the soup | 1 to 5, each with the leader in that figure, and Stop; Drink |
| `$179` the Epoch's first flight | X, then Y, for the levers that the others shout for | X and Y |
| `$1B2` Norstein Bekkler's tent | L, R, Y, A for what the double does | Left, Right, Laugh, Gasp, each with the leader doing it |
| `$1B7` the drinking | confirm, as fast as one can | Drink |
| `$0D8` the consoles | L and R held, with A | Code, before a console once its code is known |
| `$139`, `$13A` | talk while the run is held | Run and Talk together: two fingers, or Run switched on |
| `$01B`, `$0DB`, `$0E6`, `$0F3` | any button | a touch anywhere |

Letters are shown for the locks, the consoles and the Epoch's levers only. They are the story's own, written as the
dialogues write them; the whole pad is there at once, so it gives nothing away.

A text that names a button of the console says it anew while the touch controls are there, with the word that stands on
the control, in both languages (`data/touch_texts.c`). The letters of locks and levers stay as they are.

## While somebody speaks

An arrow under the right thumb is there while the text waits to be read. It goes on, and so does a touch anywhere else.
An answer is touched itself: the hand goes to the one the finger is on, and it is taken when the finger is lifted there.
One that slides off takes none. Move puts the window to its other place, where the game lets it be put.

## On the world

The stick has the four directions that the game has there. A place underfoot has the door over it, and Enter is under the
thumb. The Epoch and the Dactyls, when the party stands by them, have the hand over them: Board, and Fly.

| Control | What it does | There when |
|---|---|---|
| Land | in the air: down, where it can come down | the ground below allows it |
| Time | the dial | in the Epoch |
| Map | the era from above. A touch anywhere leaves it | the era has one |
| Menu, Party | as on a map | on foot |

The sign with the year stands beside the stick.

**The dial** is touched itself. A tap on an era turns the needle there, and a tap on the era it stands on goes there, as
does Go. Back closes the dial.

The party answers on the world only when it stands square on a tile. So a tap on Menu, Party, Time or Map is kept in mind
for 40 updates, and the stick rests meanwhile until the party has come to a stand.

## In a battle

| What is touched | What it does |
|---|---|
| A member, or the member's line in the window | gives that one the commands, when the gauge is full |
| A command | chooses it |
| A line of a list | chooses it. A finger that goes up or down drags the list |
| An enemy, a member, to choose a target | the hand goes there while the finger lies on it, and lifting it strikes |
| An enemy, for something that reaches an area | aims there, and the hands show all whom it would reach; a tap on the same one, or Done, strikes |
| Any of a group that is reached as a whole, Done | strikes |
| An enemy while the commands are open | an attack, aimed at that enemy; a second tap strikes |
| Something behind the choice of a target | gives the choice up and does what it does there |
| Back | one step back |
| Run, the leader running | held: the party runs from the battle |
| Pages | a list that is longer than its window, of items or of techniques |
| Move | the windows, to the other edge |
| The arrow | a message has been read |

Run is the original's L and R held together. Held while a list is open, it leaves the list, and no page turns.

On a tablet Pause stands below the windows at the upper edge.

Of two fingers the later one has the windows, and the other can stay on Run.

## In a menu

Its choices, lines, members, letters and settings are touched themselves. Beside the picture, or in the ground that the
windows leave free where the screen has no room beside it, are:

| At the left | At the right |
|---|---|
| Back | Done, or Next where something has been said |
| Less, and ten less in a shop | More, and ten more |
| the member before | the next member |
| Move, in the bag: takes hold of a thing, to put it elsewhere | |
| Reset, for the player's own buttons: the standard ones again | |
| Erase, for a name | Keyboard, for a name; Pages; Delete, for a saved game; Close, out of the whole menu |

What leads back and makes less is always at the left, what goes on and makes more at the right, and each is as high as its
counterpart.

**Deleting a saved game** has no control in the original but both shoulder buttons of the second pad, the only use of
that pad. Here Delete stands beside the choice of files, and the game asks whether it is meant.

**A name** is given by touching letters. In English the phone's keyboard can be had for it (`typing.h`). Japanese names are
kana, which are all on the screen.

## The race, and the rest

- **The race on the jet bikes:** the stick, which has eight directions there, and Boost. Where the race lets the view be
  turned there are two arrows for it, and two glasses for nearer and farther. All stand above the gauges.
- **The title, a watched scene, a movie, the end:** a touch anywhere does what any button does.
- **Pause** is in the upper left corner, always. It opens the pause screen (`PAUSE.md`), which is touched itself.

## Fingers

- Any number of fingers at once: the stick, Run and Talk are three.
- A finger keeps what it came down on. When something else comes under it (a scene, a battle, a menu) it does nothing more
  until it is lifted, so that nothing is chosen by chance. Only the stick and Run stay, for when the party can go on.
- A tap is not lost because the game is busy. How long it is kept is by what it is: 40 updates for Menu, Party, Time and
  Map; 150 for Back and Go on the dial, while the needle turns; 10 for the deed, the dance and Boost; 4 for Back, Done
  and the letters, where a late one would do something else.
- A control that is gone for a few frames only, while a door opens or a window changes, does not flicker.
- What the controls do does not go by the player's own choice of buttons: Menu is the menu, whichever button has it.

## Where they are

All of it is in dots, each a whole number of pixels and as large as the picture's own where the game fills the screen's shorter
side. On a tablet a dot is never larger than 2.3 of the system's points, so the thumbs still reach everything.

- They keep inside what the screen's corners and cameras leave free, by 6 dots.
- The largest are what is done again and again: the deed, Menu, Stop, Drink and Boost have 48 dots, the others 40; what is
  beside a menu is 40 by 32. The stick has 88. On a phone 40 dots are about 11 millimetres.
- On a small phone the dots become smaller together, and never lie over each other: the stick and two buttons beside each
  other, and three over each other, always have room. A finger counts up to 3 dots outside a button, and up to 6 outside an
  answer or an era.
- On a narrow screen a menu's buttons, and a battle's, go into the lines that the windows leave free (`free_from`, `free_to`).
- When the screen turns or changes its size they are at once where it has them.
- They are there from the start on a phone and a tablet, elsewhere from the first touch. A key or a controller's button puts
  them away until the next touch.

## How they look

Each is a window in the design that the player has chosen, with a picture of the game's on it and a word in the game's letters
where the picture alone might leave a doubt. The words are in the language that is played.

| Picture | From |
|---|---|
| Menu | the leader's face, from the menus |
| Run, the dance, the tent, Stop, Talk, Look, Enter | the leader, in the poses the game has for it |
| Party, Save | the signs of the menu's own choices |
| Open | a chest of the maps |
| Board, Fly, Land | the Epoch and the Dactyls, from the world |
| Map | the era itself, made small from its own map |
| Arrows, the stick's too | the menus' pointer; the hand is theirs as well |

`tools/convert/shell.py` takes them from the cartridge, and `data/shell_tables.h` has them. Where the game has no picture there
is one drawn in dots like its own (`touch_signs.c`): the balloon, the door, the clock, the cup, the keyboard, the bin, the
arrow of Reset and the like. The stick and its ball are no picture but a shape, and are drawn in the screen's own pixels.

A control lets a little of the game through until it is held; then it is whole, lighter, and a dot lower.

## Who does what

| File | |
|---|---|
| `touch_game.h` | what an area says: the layout, the controls there is a use for, the deed, the prompt's place, the answers |
| `touch_game.c` | asks the area that has the screen |
| `touch_asked.c` | what a script asks for, and the controls of its play |
| `touch.c` | where the controls are, what the fingers hold, and what is kept in mind |
| `touch_draw.c`, `touch_art.c`, `touch_signs.c` | the pictures; nothing in them is the game's state |
| `pads.c` | adds what is touched to the keys and the controller |
