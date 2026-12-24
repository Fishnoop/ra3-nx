set -e
cd /root/w/mesa-switch; D=/opt/devkitpro
mkdir -p /usr/local/libexec
cp bindgen-switch-wrapper.sh /usr/local/libexec/bindgen; cp rustc-switch-wrapper.sh /usr/local/libexec/rustc; cp bindgen-atomic-shim.h /usr/local/libexec/; chmod +x /usr/local/libexec/{bindgen,rustc}
cp src/gallium/winsys/nouveau/drm/nouveau.h src/nouveau/headers/nv_device_info.h $D/portlibs/switch/include/
if [ ! -f $D/portlibs/switch/lib/libdl.a ]; then echo "void __mesa_switch_stub_lib(void) {}" > /tmp/sp.c; $D/devkitA64/bin/aarch64-none-elf-gcc -c /tmp/sp.c -o /tmp/sp.o; for L in dl rt util; do $D/devkitA64/bin/aarch64-none-elf-ar rcs $D/portlibs/switch/lib/lib$L.a /tmp/sp.o; done; fi
export DEVKITPRO=$D MESA_SWITCH_RUST_TARGET=aarch64-unknown-linux-gnu
[ -f builddir-native/build.ninja ] || meson setup builddir-native --native-file /tmp/nat.ini -Dvulkan-drivers= -Dgallium-drivers= -Dshader-cache=enabled -Dplatforms= -Dglx=disabled -Degl=disabled -Dopengl=false -Dgles1=disabled -Dgles2=disabled -Dtools=[] -Dllvm=enabled -Dmesa-clc=enabled -Dprecomp-compiler=enabled -Dinstall-mesa-clc=true
ninja -C builddir-native src/compiler/clc/mesa_clc src/compiler/spirv/vtn_bindgen2
echo NATIVE OK
export PATH=/usr/local/libexec:$PWD/builddir-native/src/compiler/clc:$PWD/builddir-native/src/compiler/spirv:$PATH
meson setup builddir-switch --native-file /tmp/nat2.ini --cross-file switch_cross_file.txt --default-library=static --prefix=/opt/devkitpro/portlibs/switch --libdir=lib --buildtype=release -Doptimization=2 -Db_lto=false -Db_ndebug=true -Dvulkan-drivers=nouveau -Dgallium-drivers= -Dshader-cache=enabled -Dgallium-rusticl=false -Dplatforms=switch -Dglx=disabled -Degl=disabled -Dopengl=false -Dgles1=disabled -Dgles2=disabled -Dllvm=disabled -Dshared-llvm=disabled -Dmesa-clc=system -Dprecomp-compiler=system -Dcpp_rtti=false -Dbuild-tests=false -Dvideo-codecs=
ninja -C builddir-switch
echo CROSS OK
DESTDIR=/root/w/mesa-sdk meson install -C builddir-switch
