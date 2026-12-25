# Changelog

## 1.1.0 (25 December 2026, test builds 19 to 22)

### New

- **Settings menu** with five tabs: Settings, Language, Extras, Achievements and Controls.
- **Menu in six languages:** English (default), German, Spanish, French, Italian and Russian. The translations have not been
  checked by native speakers.
- **Game language can be switched.** Each language version has its own folder, for example `/switch/games/de/` or
  `/switch/games/en-es/`. The menu shows whether the data is complete, incomplete or from a different game version.
- **Picture:** optional anti-aliasing (FXAA) and 960x540 in handheld mode.
- **Controls:** free button assignment, swapped sticks, Xbox button layout and vibration on or off.
- **List of the game's achievements** with their state.
- The buttons, colour, font and background opacity of the menu can be changed.

### Changed

- If game data is missing, a message at the start names the missing file and the folder it belongs in.
- Without a chosen game language, the game starts in English if that data is present, otherwise in the first complete one.
- Logs no longer pile up. Each start overwrites them and keeps only the previous one as `..._vorher.log`. Numbered logs from
  earlier versions (`ra3_001.log` and so on) are deleted. Logging can be turned off in the menu.

### Where the changes are

| Change | File | In this repository |
|---|---|---|
| Finding language folders, checking the data, message for missing data | `ra3_nvk/switch/host/include/rex/ra3_sprache.h`, `ra3_nvk/src/ra3_app.h` | Yes |
| Translations | `ra3_nvk/switch/host/include/rex/ra3_texte.h` | Yes |
| Logs, hook for the button assignment | `sdk-nvk.patch` | Yes |
| Shader that puts the menu over the picture | `ra3_nvk/src/gpu/shaders/menu.frag` | Yes |
| Menu drawing and input, applying the button assignment | `ra3_nvk/switch/host/ra3_menue.cpp` | No |
| Showing the menu, FXAA, 960x540 | `ra3_nvk/src/gpu/deko3d_backend.cpp`, `shaders/present.frag` | No |

The last two rows are left out because those files are based on a project without a licence file, see
[THIRD_PARTY.md](THIRD_PARTY.md).

### Tested

On a PC: the menu in all six languages, German, English and Spanish game data, missing and incomplete data, and the logs.
Test build 21 was also started successfully on a Switch. Test build 22 has not been confirmed on a Switch yet.

## 1.0.1 (24 December 2026, test build 18)

- Fixed a crash after about 20 to 45 minutes of play. Test builds 16 and 17 ran out of memory.
- `deko3d.log` now reports the memory in use once a minute.

**The changed graphics code is not in this repository.** Both changes are in `ra3_nvk/src/gpu/deko3d_backend.cpp`, which is
left out because it is based on a project without a licence file (see [THIRD_PARTY.md](THIRD_PARTY.md)). In this repository
only the version number, the build notes and the guide changed.

If you work with your own copy of that backend, this is the fix:

- Cause: `LoadShader()` kept a map from guest address to shader, with a copy of the microcode in every entry. Red Alert 3
  sends its shaders inside the command buffers (`IM_LOAD_IMMEDIATE`), so nearly every frame brings new addresses. The map
  grew by about 8 KB per frame in battle until memory ran out (`std::bad_alloc`).
- Fix: use a table of fixed size (8192 entries), indexed by a hash of the address. Each entry holds only the address and a
  pointer to the shader. Keep one copy of the microcode in the shader itself, and compare against it before using an entry.

Tested on a PC: memory use stayed practically level in a battle over about 3,000 frames. A long session on a real Switch has
not been confirmed yet.

## 1.0.0 (24 December 2026, test build 17)

First public source release.
