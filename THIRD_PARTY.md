# Third-party code

| Source | Used for | Licence |
|---|---|---|
| [nx-mod/xbox360-nx](https://github.com/nx-mod/xbox360-nx) | Project template, `ra3`, build scripts, `aenderungen.patch` | GPL-3.0 |
| [nx-mod/rexglue-sdk-nx](https://github.com/nx-mod/rexglue-sdk-nx) (based on Xenia) | SDK, `sdk-nvk.patch` | See `licenses/rexglue-sdk-nx.txt` |
| [StevensND/nfsmw-nx](https://github.com/StevensND/nfsmw-nx) | Vulkan parts in `sdk-nvk.patch` | GPL-3.0 |
| [barbaruiva25/fc3-nx](https://github.com/barbaruiva25/fc3-nx) | `tools/pointer_fixpoint.py` | GPL-3.0 |
| [KazekiKitten/fh1-nx](https://github.com/KazekiKitten/fh1-nx) | Tools run on the generated code (not included, see `BAUEN.txt`) | GPL-3.0 |
| [danfromtico/mesa-switch](https://github.com/danfromtico/mesa-switch) | `mesa-switch.patch` | MIT, matching Mesa |

The GPL-3.0 text is in `licenses/GPL-3.0.txt`.

## Files left out

These files are needed for the deko3D version. They are based on projects without a licence file, so only links are given.

| Missing files | Original |
|---|---|
| `ra3_nvk/src/gpu/` (except `shaders/menu.frag`), `ra3_nvk/switch/host/` (except `include/rex/ra3_*.h`) | [rashevskyv/cvhd-recomp](https://github.com/rashevskyv/cvhd-recomp), commit c15926f, `src/gpu` and `switch/host`, partly with changes from [surblazer/legobatman-recomp](https://github.com/surblazer/legobatman-recomp) |
| `tools/shader/xenos2glsl.py`, `tools/shader/vs_generic_key.py` | `tools/xenos2glsl.py` in cvhd-recomp, and legobatman-recomp |
