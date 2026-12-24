# usage: dbg.sh wait outdir
cd /root/w/xbox360-nx/ra3_host/out; O=$2; rm -rf $O; mkdir -p $O; rm -f logs/*
export VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json DISPLAY=:9 XDG_RUNTIME_DIR=/tmp/xdg LD_LIBRARY_PATH=/root/w/rexglue-sdk-nx/out/linux-amd64
timeout -s KILL $(($1+25)) ./ra3 --gpu_plugin=xenos --log_max_file_size_mb=2000 --game_data_root=/root/w/game --user_data_root=$O >$O/out.txt 2>&1 &
sleep $1; import -window root $O/s.png; P=$(pgrep -x ra3)
[ -n "$P" ] && gdb -p $P -batch -ex "handle SIGSEGV nostop noprint pass" -ex "thread apply all bt 40" > $O/bt.txt 2>/dev/null
kill -9 $P; wait 2>/dev/null
grep -vE "Vulkan Info|\] \* |access violation|\[io\]" logs/*.log | cut -c12-230 | sed -n '/shader storage/,$p' > $O/log.txt
echo "== faults"; grep -h "access violation" logs/*.log | sed 's/.*Unhandled//;s/on thread.*//' | sort | uniq -c | sort -rn | head -5; grep -hn -m1 "access violation" logs/*.log | cut -c1-60
python3 - $O/bt.txt ${3:-fault} <<'P'
import re,sys
t=open(sys.argv[1]).read()
for b in re.split(r'\n(?=Thread )',t):
    h=b.split('\n')[0]
    if (sys.argv[2]=='fault' and 'signal handler' in b) or sys.argv[2]=='all':
        g=[re.sub(r' at .*/(ra3_recomp)',r' \1',re.sub(r'0x0000[0-9a-f]+ in ','',l))[:110] for l in b.split('\n') if 'sub_8' in l or 'xstart' in l or '_entry' in l]
        if g: print(h[:80]);print('\n'.join('  '+x for x in g))
P
