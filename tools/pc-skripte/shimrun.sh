cd /root/w/xbox360-nx/ra3_host/out; pkill -9 -x ra3; sleep 1; rm -rf /tmp/p; mkdir -p /tmp/p; rm -f logs/*
M=/root/w/mesa-shim/b/src/nouveau
export DISPLAY=:9 XDG_RUNTIME_DIR=/tmp/xdg LD_LIBRARY_PATH=/root/w/rexglue-sdk-nx/out/linux-amd64
export NOUVEAU_CHIPSET=12b VK_ICD_FILENAMES=$M/vulkan/nouveau_devenv_icd.x86_64.json NVK_I_WANT_A_BROKEN_VULKAN_DRIVER=1 NAK_DEBUG=print MESA_SHADER_CACHE_DISABLE=1
exec setsid nohup timeout -s KILL 300 env LD_PRELOAD=$M/drm-shim/libnouveau_noop_drm_shim.so ./ra3 --gpu_plugin=xenos --mnk_mode=true --game_data_root=/root/w/game --user_data_root=/tmp/p >/tmp/p/out.txt 2>&1
