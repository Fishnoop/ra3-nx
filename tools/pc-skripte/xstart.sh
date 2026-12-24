pgrep -x Xvfb >/dev/null || { rm -f /tmp/.X9-lock; setsid nohup Xvfb :9 -screen 0 1280x720x24 >/dev/null 2>&1 & }
mkdir -p /tmp/xdg; chmod 700 /tmp/xdg
pgrep -x pulseaudio >/dev/null || XDG_RUNTIME_DIR=/tmp/xdg pulseaudio --exit-idle-time=-1 -D --load="module-null-sink sink_name=n" 2>/dev/null
sleep 2
