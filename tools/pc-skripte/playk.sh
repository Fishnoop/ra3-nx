cd /root/w/xbox360-nx/ra3_host/out; pkill -9 -x ra3; sleep 1; rm -rf /tmp/p; mkdir -p /tmp/p; rm -f logs/*
export VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json DISPLAY=:9 XDG_RUNTIME_DIR=/tmp/xdg LD_LIBRARY_PATH=/root/w/rexglue-sdk-nx/out/linux-amd64

mkdir -p /tmp/dd; export CVHD_DK_DUMP_DIR=/tmp/dd LB_CONSTS=1 LB_FRAME_LOG=${FL:-1380} CVHD_DK_GL_DUMP=/tmp/fr:60; mkdir -p /tmp/fr; rm -f /tmp/fr/*
exec setsid nohup timeout -s KILL 1500 ./ra3 --gpu_plugin=xenos --anisotropic_override=0 --gamma_render_target_as_unorm16=false --mnk_mode=true --ra3_grafik=deko3d --deko3d_shader_dir=/root/w/ra3sh/host/ --keybind_dpad_up=U --keybind_dpad_down=J --keybind_dpad_left=H --keybind_dpad_right=K --game_data_root=/root/w/game --user_data_root=/tmp/p >/tmp/p/out.txt 2>&1
