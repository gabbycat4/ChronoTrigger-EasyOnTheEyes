# The movies

> Easy on the Eyes is in English alone (step 7): what is said here of Japanese and of two languages is the original port's.

The PlayStation version of 1999 has movies that the original does not. The native game plays them where that version does,
if the player has its disc. Without the disc it is whole without them.

Only the movies are taken from the disc, by `native/ct/tools/convert/movies.py`, sector for sector into files of their own
beside `game.dat`. The disc is the American one of Final Fantasy Chronicles (Rev 1). None of its files, and no picture from
them, is part of this repository.

| Movie (`movie/movie.h`) | On the disc | Beside game.dat | Frames | Time | What it shows |
|---|---|---|---|---|---|
| `MOVIE_OPENING` | `OP.STR` | `opening.str` | 2345 | 2:36 | the opening, up to the game's name |
| `MOVIE_ROBO` | `M1.STR` | `robo.str` | 335 | 0:22 | the dome in the future: the robot is found, Lucca takes up her tool |
| `MOVIE_REPTITES` | `M2.STR` | `reptites.str` | 545 | 0:36 | Reptites all round Crono; Ayla leaps in |
| `MOVIE_MASAMUNE` | `M3.STR` | `masamune.str` | 965 | 1:04 | Frog raises the Masamune, and the mountain splits |
| `MOVIE_MAGUS` | `M4.STR` | `magus.str` | 695 | 0:46 | Frog goes through the dark, flames light at his sides, Magus stands at the altar |
| `MOVIE_DACTYLS` | `M5.STR` | `dactyls.str` | 530 | 0:35 | the Dactyls come to the peak and carry all to the lair |
| `MOVIE_EPOCH` | `M6.STR` | `epoch.str` | 350 | 0:23 | the Epoch is boarded and takes off |
| `MOVIE_OCEAN_PALACE` | `M7.STR` | `ocean_palace.str` | 785 | 0:52 | Crono stands up against Lavos |
| `MOVIE_ENDING` | `ENOSP1.STR` | `ending.str` | 2390 | 2:39 | the wedding, what became of the others, the child in the wood |
| `MOVIE_ENDING_LAST` | `ENOSP2.STR` | `ending_last.str` | 470 | 0:31 | the year 1005: the kingdom's end, the sword taken |
| `MOVIE_ENDING_WRITTEN` | `ESP1.STR` | `ending_written.str` | 2390 | 2:39 | the wedding, with that version's staff in Japanese |
| `MOVIE_ENDING_LAST_WRITTEN` | `ESP2.STR` | `ending_last_written.str` | 470 | 0:31 | the year 1005, with what happens in Japanese |

The two of the end are on the disc with writing and without. A game in Japanese shows those with it, a game in English
those without. `ocean_palace.str` has a page of Japanese text in its pictures, on the American disc too.

## The form

All are alike: frames of 320 by 240, 15 a second, packed as the PlayStation's own decoder wants them (version 2), ten
sectors a frame at 150 sectors a second. The last of every eight sectors is sound: stereo, 37800 Hz, four bits a value. A
frame shows for four updates. The picture is on rows 30 to 207; those above and below it are black and are not drawn.

`movie_stream.c` reads a file on and tells frames from sound, `movie_frame.c` and `movie_sound.c` unpack them, and
`movie_smooth.c` takes the traces of the packing out. The disc's own data is what is played: nothing is converted
beforehand.

## Drawn larger

The pictures are 320 by 178 dots and are shown at six times that size and more. How they are made larger was worked out for
the Final Fantasy VI port's movies, and is the same here:

1. **A small neural net draws each frame anew at four times its size** (`movie_net.c`): seven layers with 15,672 numbers,
   which are in the program (`movie_net_weights.h`). It is plain C on the processor, with no library, no connection and
   nothing asked of the GPU. Two of the engine's other threads make a frame while the one before it shows.
2. **The GPU makes it as large as the window, along its edges**, and a little sharper (`shaders/movie.shade`, after the first
   pass of AMD's FidelityFX Super Resolution 1.0).
3. **The grain of film lies over it** (`movie_grain.c`), because a picture drawn so much larger looks too smooth. It is another
   one 24 times a second, strongest in the middle tones, and black and white have none. `grain` in `movie_draw.c` says how strong.

**What the net has learnt.** It began as ArtCNN C4F16 DS, which draws clean lines, by way of the net that the Final Fantasy
VII port's films were taught with, and was then taught on these movies by the example of a net a hundred times as large
(Real-ESRGAN's realesr-general-x4v3), which cannot keep up in a game. That was done once, beforehand: neither the converter
nor the game does any of it. The large net shifts light and colour a little, so its examples were held to the disc's where
the picture is even. There are 19 tables of numbers, each for the scenes it draws best. They change at the cuts; where one
scene turns into another without a cut the two are mixed over ten frames. The frames with Japanese writing were taught too;
where there is none, the movies with writing use the tables of those without.

**How near it comes.** 330 frames were kept out of the teaching and drawn by the game's own code. All of them are nearer to
the large net's than evenly enlarged ones: 34.1 dB on the average against 27.4 for the brightness, 42.4 against 39.3 for the
colour. Over all 12,270 frames of the twelve movies a picture is never more than 1.5 of 255 shades lighter or darker than
the disc's.

**What it costs.** A frame is 20 ms of work on an M4 Pro, shared by two threads, of the 67 it shows. The game's own thread
spends about half a millisecond on a picture. When frames have to be waited for too long, ten more than not, the net rests,
and the GPU makes the first step too, a little softer. The net is then tried on a frame now and then that is not shown, and
comes back when three in a row were quick. With one core alone it is never used, nor in a window no wider than 640.

## Showing one

`Flow MoviePlay(Movie movie)` is all that the rest of the game calls. The picture that is there goes dark, a step a
frame, the sound is held, the movie plays, and then picture and sound are as they were. The A button, or a touch, skips
it: it fades out in half a second. The touch controls show the arrow that goes on with a dialogue meanwhile. The pause
screen stops a movie, and a quick save goes on in the middle of it.

It is over at once, in the same frame, when the movie's file is not there, and in the scenes that the title runs by itself
while nobody touches it (story byte 0x62 counts those), except for the opening.

## Where each belongs

Every movie comes just before the scene of the original that shows the same, and that scene plays after it as ever. The
places are given by the event script's number, the place, the object and its function, and the command in front of which
the call belongs, by its address in work RAM (`script_data` is $7F:2001) and its bytes. They are the same in both
languages.

| Movie | Script, place | Object, function | In front of | What is there |
|---|---|---|---|---|
| `MOVIE_OPENING` | $046, $1B1 | 0, 0 | $7F:2060 `FF 02` | the title scene, when it comes by itself; behind `EA 00` |
| `MOVIE_ROBO` | $15B, $0E2 | 8, 3 | $7F:2C68 `02 04 36` | the function's first command: all go to the robot, "Lucca: Let me get to work now, okay?" |
| `MOVIE_REPTITES` | $16C, $111 | 6, 4 | $7F:2528 `EB 20 00` | the function's first command: the music goes, Ayla comes |
| `MOVIE_MASAMUNE` | $025, $0A3 | 0, 0 | $7F:2438 `02 0A 38` | behind Frog's vow (`04 0A 37`): he raises the sword |
| `MOVIE_MAGUS` | $0FD, $0AC | 9, 1 | $7F:24E9 `87 01` | the function's first command: "Frog: Magus!!" |
| `MOVIE_DACTYLS` | $17E, $127 | 1, 1 | $7F:22D8 `5A 93` | all have mounted, the picture has gone (`F0 04`), and the flight over the world follows |
| `MOVIE_EPOCH` | $0A3, $0F3 | 16, 4 | $7F:278D `56 09 CD 00` | the picture is dark (`F0 01`); this way is gone on the first flight alone |
| `MOVIE_OCEAN_PALACE` | $0E3 to $0E6, $1A3 to $1A7 | 22, 3 | $7F:3116 `E3 00` | the function's first command: Crono steps out before Lavos |
| `MOVIE_ENDING`, then `MOVIE_ENDING_LAST` | none | scenes 10 and 14 | $7E:9314 (Japanese: $7E:92A4) `FD` | the ending flight's own script, where it stands still for good behind the staff roll |

What the record says for certain is what each scene shows, and so which movie belongs to it. The very frame at which the
PlayStation version changes to a movie is in its program, not in the record. For most the scene has one place that fits.
For three it has more than one: `MOVIE_ROBO` could also come as the dome is entered for the first time, `MOVIE_MAGUS` as
his dark hall is, and `MOVIE_ENDING_LAST` by itself elsewhere behind the end.
