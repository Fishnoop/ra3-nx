# Changelog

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
