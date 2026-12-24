# k.sh out key|sNN ...   (key press / sleep), then screenshot
export DISPLAY=:9; O=$1; shift
W=$(xdotool search --name . 2>/dev/null | tail -1); xdotool windowfocus $W 2>/dev/null
for k in "$@"; do case $k in s[0-9]*) sleep ${k#s};; *) xdotool keydown $k; sleep 0.25; xdotool keyup $k; sleep 0.6;; esac; done
import -window root /tmp/p/$O.png; pgrep -x ra3 >/dev/null && echo läuft || echo TOT
