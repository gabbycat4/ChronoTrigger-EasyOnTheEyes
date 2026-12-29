# Chrono Trigger Builder

> This is the original project's Builder. Easy on the Eyes is given away as an AppImage instead (`packaging/linux`), which uses the
> converter in `src/convert`; that one makes the data of the American cartridge alone now, so **the Builder itself is not usable from this
> repository**. The original is at [jeff-strutb/chronotrigger](https://github.com/jeff-strutb/chronotrigger).

A native app for macOS, Windows and Linux that builds the native game (`native/ct`) from the player's own copies of
it. It is for people who want to play, not to compile: nothing else has to be installed. Nothing in it is game data.

1. What to build for:

   | The Builder on | builds for |
   |---|---|
   | macOS | the Mac (`.app`), the iPhone and iPad (`.ipa`), Android on ARM or x86-64 (`.apk`) |
   | Windows | Windows (a folder with the game in it), Android on ARM or x86-64 (`.apk`) |
   | Linux, x86-64 or ARM | Linux on either processor (a folder with the game in it), Android on ARM or x86-64 (`.apk`) |

2. The player's files, and the folder to build into. The files can be chosen one by one or all at once: the Builder tells which
   is which. It shows the MD5 it expects of each and the file's own, and builds only from what matches. A copier's header,
   512 bytes before a ROM, is left out; a file in another's place, another disc, a `.cue`, an archive and a compressed image
   are named as what they are. The disc only adds to the game: one that does not match is left out, and its line says so.
3. The build: the code ships inside the Builder, the data comes from the files. The game takes about 30 MB, with the movies
   320 MB, for an `.ipa` twice that while it is made.
4. The result, with what to do with it, or the reason the build stopped. A build that failed or was cancelled leaves
   nothing in the folder, and the earlier build as it was. An earlier build is replaced after a question, and only one
   this Builder made: anything else of that name is left alone.

| File | What it is for | MD5 |
|---|---|---|
| Chrono Trigger (USA), ROM of 4 MB | needed: the game, and English | `a2bc447961e52fd2227baed164f729dc` |
| Chrono Trigger (Japan), ROM of 4 MB | needed: Japanese, which the pause screen switches to while playing | `9d56fb54af198d43dcd62550767999df` |
| Final Fantasy Chronicles (USA) (Rev 1), the Chrono Trigger disc, PlayStation (`.bin`) | adds the movies ([MOVIES.md](../docs/ct/native/MOVIES.md)) | `ea9a248a933657f72641eccb5b372413` |

The disc is also taken from another image of it, when the movies on it are the same; its line then says so.
The finished game needs none of the files, nor the Builder.

## Saved games

They are not in what the Builder makes, so building again leaves them alone.

| The game on | keeps them, and its settings, in |
|---|---|
| macOS | `~/Library/Application Support/chrono-trigger` |
| Windows | `%APPDATA%\chrono-trigger` |
| Linux | `~/.local/share/chrono-trigger`, or that folder of `$XDG_DATA_HOME` |
| a phone or tablet | the app's own storage |

The pause screen's quick save is there too, but only the version of the game that made it can load it.

## What each needs

| | |
|---|---|
| The Builder, and the game it builds for the computer it runs on | macOS 12 or later, Apple silicon or Intel; 64-bit Windows 10 or later, Direct3D 12 or 11; Linux on x86-64 with glibc 2.31 or later, or on 64-bit ARM with glibc 2.35 or later, a Vulkan driver, and GTK 3 for the Builder |
| iPhone and iPad | iOS and iPadOS 15 or later |
| Android | 8 or later, a 64-bit ARM or x86-64 processor, and Vulkan |

### iPhone and iPad: signing

Where the Mac has a code-signing certificate and an unexpired provisioning profile made for it, either for any app or for
this one, the `.ipa` is signed with them, ready to install from Xcode's Devices and Simulators or with Apple Configurator
(`src/mac/ios_sign.sh`). Where it has not, the Builder says so in red, and the `.ipa` is unsigned, for a tool such as
AltStore or Sideloadly to sign.

### Android: signing

Android installs only what is signed, and a newer build over an older one only when both have the same key. So the first
Android build makes a key of the player's own and every later one uses it:

| | |
|---|---|
| macOS | `~/Library/Application Support/Chrono Trigger Builder/android-signing.key` |
| Windows | `%APPDATA%\Chrono Trigger Builder\android-signing.key` |
| Linux | `~/.local/share/Chrono Trigger Builder/android-signing.key` |

The result page names the file and asks the player to keep it: with another key the game has to be removed from the phone
before a newer build goes on, and its saves go with it. A key that cannot be read is an error, never replaced.
`RB_ANDROID_KEY=FILE` names another place for it.

No Android tools are needed. The Builder ships the game's package without a signature, puts the data into it and signs it
itself (`src/core/apk.c`: APK Signature Scheme v2, ECDSA over P-256 with SHA-256, `src/core/crypto.c`).

## How the data gets in

`src/convert` is the converter, in C and part of the Builder, so nothing is run. It makes `game.dat` of the two ROMs, and
copies the movies from the disc sector for sector. It writes what the Python programs in `native/ct/tools` write for a build
from the source tree, byte for byte: `tools/compare.sh` compares the two, in every `build.sh`. **A change to one of the Python
converter's parts has to be made in the part of the same name here too**; the comparison fails until it is. The places in the
wide view's scenery that were set by hand have one source for both, the Python files (`tools/patches.py`).

To come to the same bytes on every system and processor, the converter has sines, angles, powers and random numbers of its own
(`python.c`), and is compiled with `-ffp-contract=off` and
without vectorized loops (`build.sh` says why).

The game's own shaders (`native/ct/shaders`) are no data of the cartridges: they are in every package already, compiled for its
renderer, and `build.sh` stops if one is missing.

The files go straight where the game reads them: the resources of a Mac or iPhone app, beside the program on Windows and
Linux, an Android package's assets. The game is compiled without any data (`-DCT_DATA=OFF`, `native/ct/CMakeLists.txt`).

The same files always give the same data. `build.sh` converts them itself and gives the Builder the MD5 of the whole, with the
movies and without: the Builder puts nothing in place that differs.

## Layout

| Path | What |
|---|---|
| `src/core/` | portable C: the checks and the build (`build.c`), zip files (`zip.c`), the Android package's signature (`apk.c`, `crypto.c`), MD5, files on each system (`util.c`), the build without a window (`cli.c`), what the pages say (`text.c`) |
| `src/convert/` | the converter: `convert.h` and `movies.h` are what the core sees of it (`src/core/data.c`), `base.h` is what its parts are written with |
| `src/mac/` | the AppKit front end, its Info.plist, and `ios_sign.sh` |
| `src/win/` | the Win32 front end, its manifest and resources |
| `src/linux/` | the GTK 3 front end |
| `linux/` | the game's menu entry on Linux, its installer, and the compiler's settings |
| `README.game.txt` | the README in the Windows and the Linux game's folder |
| `android/` | the Android package's manifest and icon |
| `tools/` | the converter alone (`data_main.c`), its comparison with the Python programs, and its lists of patches |
| `build.sh` | builds the three Builders into `build/builder/dist/` |
| `release.sh` | builds and publishes them as a GitHub release |
| `check_payload.py` | proves that what is shipped has none of the game's data |
| `VERSION` | the version, MAJOR.MINOR: the game's too. It never goes down, or Android refuses the newer build |

The icon is the game's, `../native/ct/icon`.

## Building it

```sh
builder/build.sh                 # ChronoTriggerBuilder-VERSION-{macOS,Windows}.zip and -Linux-{x86_64,arm64}.AppImage
builder/build.sh linux           # one of them (macos, windows, linux)
HERE=1 builder/build.sh          # from the files as they are, not from the last commit
builder/release.sh --dry-run     # the files and the release's notes, nothing published
builder/release.sh               # tag vVERSION at HEAD, which is pushed already, and publish
```

It runs on a Mac and builds the rest from there; `build.sh` lists what it needs, both ROMs and the disc among it. Everything
is built from the last commit of this repository and of nativeshvc, laid out in `build/builder`: changes that are not
committed are not in it. `REV=` and `NSHVC_REV=` name others.

## Without a window

```sh
"Chrono Trigger Builder.app/Contents/MacOS/ChronoTriggerBuilder" --cli --target android --file FILE [--file FILE...] --dest DIR
```

The same on every system. `--file` names each of the player's files, in any order. `--target` is one of `mac`, `ios`, `windows`,
`linux`, `linux-x86_64`, `linux-arm64`, `android`, `android-arm64` and `android-x86_64` that the system builds for, itself
when none is named; `linux` is Linux on the processor the Builder runs on, and `android` is Android on ARM. Without `--cli`
the same arguments fill in the pages, and on Windows and Linux `--build` starts the build. `RB_SNAPSHOT=DIR` walks through the
pages and writes a picture of each to DIR: on the Mac and Linux nothing is shown on the screen.
