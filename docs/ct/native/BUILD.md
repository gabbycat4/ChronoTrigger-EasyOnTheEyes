# The native game: building

`native/ct` is the game as C on [nativeshvc](https://github.com/jeff-strutb/nativeshvc), whose checkout is expected beside this one, in version
6.33 or later. Run everything from the root of the repository. To play, use the [Builder](../../../builder/README.md) instead: it needs none
of this.

## 1. The game's data, from your own cartridge

The data is copyrighted and never committed. `convert.py` checks the ROM and writes `native/ct/assets/game.dat`, which the build puts beside the
program. It holds data only, in the form the game uses: no program code, no addresses of the console.

```bash
python3 native/ct/tools/convert.py
```

| Version | File in `references/` | SHA-1 |
|---|---|---|
| Chrono Trigger (USA) | `Chrono Trigger (USA).sfc` | `de5822f4f2f7a55acb8926d4c0eaa63d5d989312` |

That one is all: this version (Easy on the Eyes) is in English alone.

With the disc of *Final Fantasy Chronicles* (Rev 1) in `references/` as well, its movies are put beside `game.dat` ([MOVIES.md](MOVIES.md)).
Without it the game is whole without them.

The Builder has the same converter in C (`builder/src/convert`), a file for each part. What is changed in a part here is changed there too:
`builder/build.sh` stops when the two do not make the same bytes. **Not yet done for the English-only data (FORMAT 3): the Builder still
makes the form for two languages, which this game does not read.**

## 2. The icon

Both forms of it are in `native/ct/icon`. After a change of the square picture `icon_phone.png` this makes the computer's form, `icon.png`,
anew. It needs `rsvg-convert` (librsvg):

```bash
native/ct/icon/make.sh
```

## 3. The game

The engine's own tool configures and builds each platform (`headless`, `macos`, `ios`, `android`, `windows`, `windows-vulkan`, `linux`):

```bash
../nativeshvc/tools/nshvc-build macos native/ct
```

On Linux the compiler has to be Clang, so there it is `CC=clang ../nativeshvc/tools/nshvc-build linux native/ct`.

The result is in `native/ct/build/<platform>`. The game has no code of its own for any platform but what keeps its state together in memory
(`src/system/state.h`, `CMakeLists.txt`); hosts and renderers are the engine's.

`python3 native/ct/tools/check_state.py` reads the source and says whether every pointer in the game's state is known to the quick save and to
running ahead.
