# Command & Conquer: Red Alert 3 for Nintendo Switch (ra3-nx)

A static recompilation of the **Xbox 360 version** of Red Alert 3 that runs as homebrew on the Nintendo Switch.
The game's PowerPC code is translated ahead of time to native ARM64 code with ReXGlue, and the picture is drawn with
deko3D.

> **This port is based on the German Xbox 360 version of the game.** The code addresses in this project match its
> `default.xex`. The English/Spanish version contains the same program and ran in a PC test. French, Italian and Russian data
> have not been tested. The game checks the program and reports a version that does not match.

**This repository contains no game data and no NRO.** Everyone needs their own Xbox 360 copy of the game, both to build
the NRO and to play.

## Status

Current version: 1.1.0, 25 December 2026. It matches test build 22 (0.22.0 in the source). See [CHANGELOG.md](CHANGELOG.md).

| | |
|---|---|
| Tutorial and skirmish | Playable |
| Frame rate | 720p: 30 FPS without overclocking (test build 16). 1080p: about 27 FPS (test build 17). Both measured on a Switch before the new menu was added. The game itself caps battles at 30 FPS |
| Resolution | 1280x720 or 960x540 in handheld mode, 1280x720 or 1920x1080 when docked |
| Languages | Settings menu in English, German, Spanish, French, Italian and Russian. The game language can be switched if you have the data |
| Not yet confirmed on a real Switch | Test build 22 (menu translations), the message for missing game data, the crash fix from 1.0.1 over a long session |

Known issues:

- The picture runs slower than the sound in the intro videos.
- Some units are shown in pink at times.
- In the first Soviet mission, the edge of the water at the quay looked wrong in the PC test build. Not checked on a Switch.
- It has not been tested whether a game saved in one language loads in another.

## What you need

- A Nintendo Switch that can run custom firmware (Atmosphère) and the Homebrew Menu.
- An SD card with at least 7 GB of free space for one language (5 to 6.4 GB each).
- Your own Xbox 360 copy of Red Alert 3, German or English/Spanish, extracted to a folder.
- `ra3-nx.nro`, built from your own copy (see below).

Custom firmware is against Nintendo's terms, and a console that uses it can be banned from online services.

## Getting the NRO

The NRO is not part of this repository, because it contains code and shaders translated from the game. You have to build it from your own Xbox 360 copy (see [Building from source](#building-from-source)).

## Installation

1. Create the folder `/switch/ra3-nx/` on the SD card.
2. Copy `ra3-nx.nro` into it.
3. Create a folder for your language, for example `/switch/games/de/`, and copy the **contents** of your extracted game into
   it. `default.xex`, the `.cfg` files and `Data` go directly inside. The old folder `/switch/ra3-nx/game/` still works.
4. Put the SD card back and start Atmosphère.
5. Open the Homebrew Menu with **full memory access**: hold **R** while starting an installed game. Opening it through the
   Album does not give the game enough memory.
6. Start **Red Alert 3**.

The SD card should look like this:

```
/switch/
    ra3-nx/
        ra3-nx.nro
    games/
        de/             German
            default.xex
            *.cfg
            Data/
        en-es/          English and Spanish (optional)
            ...
```

To update, replace only `ra3-nx.nro`. The build creates it as `ra3.nro`; rename it.

### Several languages

Each language version needs its own complete folder in `/switch/games/`. Suggested names are `de`, `en-es`, `fra-can`, `ita`
and `rus`, but the name is up to you: the game recognises the language by the files. Choose the language in the menu under
**Language** and restart the game. Without a choice it starts in English if that data is present, otherwise in the first
complete language it finds. The Spanish version has Spanish text and English voices.

## Settings menu

Hold **Minus + Plus** for about half a second. **L** and **R** change the tab, the D-pad or left stick selects and changes
options, **B** closes the menu and saves. The menu starts in English. Entries marked with `*` apply after a restart.

| Tab | Contents |
|---|---|
| Settings | Handheld and TV resolution, anti-aliasing (FXAA), vibration, Xbox button layout, and the buttons, colour, font and opacity of the menu |
| Language | Menu language (applies at once) and game language (applies after a restart), with the state of the data for each language |
| Extras | Frame rate and measurements, maximum frame rate, name when saving, short shaders, fewer screen copies, priority for the game, log files, graphics driver |
| Achievements | The game's achievements and their state |
| Controls | Free button assignment and swapped sticks |

Settings are stored in `/switch/ra3-nx/ra3.toml`. The game shows the name of your Switch profile. All profiles share the
same saved games.

## Troubleshooting

| Problem | What to do |
|---|---|
| A message says there is not enough memory, or the game closes at the start | Open the Homebrew Menu by holding R while starting an installed game, not through the Album |
| The game crashes after 20 to 45 minutes | Fixed in 1.0.1 (test build 18), see [CHANGELOG.md](CHANGELOG.md) |
| Game files are not found | A message at the start names the missing file. Check that `default.xex` is directly inside the language folder, for example `/switch/games/de/default.xex` |
| The game no longer starts after a change of settings | Set `ra3_grafik = "any"` in `ra3.toml`, or delete `ra3.toml` to go back to the defaults |
| Wrong picture in battle | Turn off **Fewer screen copies** under Extras and restart, or create an empty file named `resolvecopy` (no extension) in `/switch/ra3-nx/` |
| Wrong colours or effects | Turn off **Short shaders** under Extras, or create an empty file named `longshaders` (no extension) in `/switch/ra3-nx/` |

Logs are written to `/switch/ra3-nx/logs/`. Each start overwrites them, and only the previous start is kept as `..._vorher.log`.
After a crash, copy them before you start the game twice.

## Building from source

**This repository is not complete enough to build on its own.** The deko3D graphics backend, the code of the settings menu
and the shader translator are based on other people's projects that have no licence file, so they are not published here.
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
| `ra3_nvk` | The current Switch version, without the deko3D backend and the menu code |
| `ra3` | Code generation settings and the early version without graphics |
| `ra3_host` | Linux test build |
| `tools` | Tools for the generated code and the shaders |
| `tools/pc-skripte` | Small helper scripts for testing on a PC, with fixed paths |

Not included on purpose: game files, the NRO, code generated from `default.xex`, the game's shaders, and the icon.

## Credits and licences

See [THIRD_PARTY.md](THIRD_PARTY.md). Command & Conquer and Red Alert are trademarks of Electronic Arts. This is an
unofficial project with no connection to EA, Microsoft or Nintendo.
