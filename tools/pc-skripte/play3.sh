cd /root/w/xbox360-nx/ra3_host/out; pkill -9 -x ra3; sleep 1; rm -rf /tmp/p; mkdir -p /tmp/p; rm -f logs/*
export VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json DISPLAY=:9 XDG_RUNTIME_DIR=/tmp/xdg LD_LIBRARY_PATH=/root/w/rexglue-sdk-nx/out/linux-amd64
export LAYDET=1 VK_LAYER_PATH=/root/w/lay VK_INSTANCE_LAYERS=VK_LAYER_cnt
exec setsid nohup timeout -s KILL 1500 ./ra3 --gpu_plugin=xenos --anisotropic_override=0 --gamma_render_target_as_unorm16=false --mnk_mode=true --keybind_dpad_up=U --keybind_dpad_down=J --keybind_dpad_left=H --keybind_dpad_right=K --game_data_root=/root/w/game --user_data_root=/tmp/p >/tmp/p/out.txt 2>&1
