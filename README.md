# Command & Conquer: Red Alert 3 for Nintendo Switch (ra3-nx)

A static recompilation of the **Xbox 360 version** of Red Alert 3 that runs as homebrew on the Nintendo Switch.
The game's PowerPC code is translated ahead of time to native ARM64 code with ReXGlue, and the picture is drawn with
deko3D.

> **This port is based on the German Xbox 360 version of the game.** It has only been built from the German
> `default.xex` and tested with the German disc files. Other regions or languages may not work, because
> the code addresses in this project match that executable.

**This repository contains no game data and no NRO.** Everyone needs their own German Xbox 360 copy of the game, both to build
the NRO and to play.

## Status

Current release: 1.0.1, 24 December 2026. It matches test build 18 (0.18.0 in the source). See [CHANGELOG.md](CHANGELOG.md).

| | |
|---|---|
| Tutorial and skirmish | Playable |
| Frame rate | 720p: 30 FPS without overclocking (test build 16). 1080p: about 27 FPS (test build 17). Both measured on a Switch. The game itself caps battles at 30 FPS |
| Resolution | 1280x720, or 1920x1080 when docked |
| Not yet confirmed on a real Switch | The crash fix in 1.0.1 over a long session, profile names, on-screen keyboard for save names |

Known issues:

- The picture runs slower than the sound in the intro videos.
- Units were sometimes pink in earlier builds. This has not been reported since test build 13.

## What you need

- A Nintendo Switch that can run custom firmware (Atmosphère) and the Homebrew Menu.
- An SD card with at least 7 GB of free space.
- Your own German Xbox 360 copy of Red Alert 3, extracted to a folder (about 6.4 GB).
- `ra3-nx.nro`, built from your own copy (see below).

Custom firmware is against Nintendo's terms, and a console that uses it can be banned from online services.

## Getting the NRO

The NRO is not part of this repository, because it contains code and shaders translated from the game. You have to build it from your own German Xbox 360 copy (see [Building from source](#building-from-source)).

## Installation

1. Create the folder `/switch/ra3-nx/` on the SD card.
2. Copy `ra3-nx.nro` into it.
3. Create a folder named `game` next to it, and copy the **contents** of your extracted game into that folder.
   `default.xex` must be directly inside `game`, not in another subfolder.
4. Put the SD card back and start Atmosphère.
5. Open the Homebrew Menu with **full memory access**: hold **R** while starting an installed game. Opening it through the
   Album does not give the game enough memory.
6. Start **Red Alert 3**.

The SD card should look like this:

```
/switch/ra3-nx/
    ra3-nx.nro
    game/
        default.xex
        *.cfg
        Data/
```

To update, replace only `ra3-nx.nro`. The build creates it as `ra3.nro`; rename it.

## Options menu

Hold **Minus + Plus** for about half a second. The D-pad selects and changes options, **B** closes the menu and saves.
The menu is in German:

| Menu entry | Meaning |
|---|---|
| AUFLOESUNG | Resolution: 720p, or 1080p (docked only). Applies immediately. 1080p costs frame rate |
| FPS ANZEIGEN | Show the frame rate |
| MESSWERTE (DEBUG) | Also show CPU and GPU time per frame |
| BILDRATE | Frame rate limit of the output: up to 60 or up to 30 |
| NAME BEIM SPEICHERN | Save names: ask with the on-screen keyboard (ABFRAGEN) or automatic (AUTOMATISCH) |
| GRAFIKTREIBER | Graphics driver: deko3D or NVK (old). Applies after a restart |

Settings are stored in `/switch/ra3-nx/ra3.toml`. The game shows the name of your Switch profile. All profiles share the
same saved games.

## Troubleshooting

| Problem | What to do |
|---|---|
| A message says there is not enough memory, or the game closes at the start | Open the Homebrew Menu by holding R while starting an installed game, not through the Album |
| The game crashes after 20 to 45 minutes | Fixed in 1.0.1 (test build 18), see [CHANGELOG.md](CHANGELOG.md) |
| Game files are not found | Check that `default.xex` is at `/switch/ra3-nx/game/default.xex` |
| The game no longer starts after a change of settings | Set `ra3_grafik = "any"` in `ra3.toml`, or delete `ra3.toml` to go back to the defaults |
| Wrong picture in battle | Create an empty file named `resolvecopy` (no extension) in `/switch/ra3-nx/` |
| Wrong colours or effects | Create an empty file named `longshaders` (no extension) in `/switch/ra3-nx/` |

Logs are written to `/switch/ra3-nx/logs/`.

## Building from source

**This repository is not complete enough to build on its own.** The deko3D graphics backend, the options menu that goes with
it and the shader translator are based on other people's projects that have no licence file, so they are not published here.
[THIRD_PARTY.md](THIRD_PARTY.md) lists the missing files and links to the original projects. The original versions do not
contain the changes made for Red Alert 3, so expect to do some porting work yourself.

The detailed build notes are in [BAUEN.txt](BAUEN.txt) (German). The scripts expect the work folder `/root/w` on Linux.
In short:

1. Install devkitPro with devkitA64. The packages used are listed in `devkitpro-pakete.txt` and `linux-pakete.txt`.
2. Get the upstream sources at the commits named in `BAUEN.txt`: `nx-mod/xbox360-nx`, `nx-mod/rexglue-sdk-nx` and
   `danfromtico/mesa-switch`.
3. Apply `aenderungen.patch`, `sdk-nvk.patch` and `mesa-switch.patch`, then build Mesa with `mesabuild.sh`.
4. Copy `ra3`, `ra3_nvk` and `ra3_host` into the `xbox360-nx` tree, and add the missing files from `THIRD_PARTY.md`.
5. Put the files of your extracted German game into `ra3/assets/game_root`, and add your own 256x256 icon as
   `ra3_nvk/assets/icon.jpg`.
6. Run `rexglue codegen` to create `ra3/generated` from your `default.xex`, then the follow-up steps in `BAUEN.txt`.
7. Extract and translate the shaders from your game with `tools/shader/alltr.sh`.
8. Configure with `nvk.sh` and build with Ninja.

| Folder | Contents |
|---|---|
| `ra3_nvk` | The current Switch version, without the deko3D backend |
| `ra3` | Code generation settings and the early version without graphics |
| `ra3_host` | Linux test build |
| `tools` | Tools for the generated code and the shaders |
| `tools/pc-skripte` | Small helper scripts for testing on a PC, with fixed paths |

Not included on purpose: game files, the NRO, code generated from `default.xex`, the game's shaders, and the icon.

## Credits and licences

See [THIRD_PARTY.md](THIRD_PARTY.md). Command & Conquer and Red Alert are trademarks of Electronic Arts. This is an
unofficial project with no connection to EA, Microsoft or Nintendo.
