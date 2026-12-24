# usage: run.sh secs outdir [args]; screenshots every 15 s
S=$1;O=$2;shift 2
export VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json DISPLAY=:9 XDG_RUNTIME_DIR=/tmp/xdg LD_LIBRARY_PATH=/root/w/rexglue-sdk-nx/out/linux-amd64
cd /root/w/xbox360-nx/ra3_host/out; rm -rf $O; mkdir -p $O
(timeout -s KILL $S ./ra3 --gpu_plugin=xenos --log_max_file_size_mb=100 --game_data_root=/root/w/game --user_data_root=$O "$@" > $O/out.txt 2>&1; echo "exit $?" >> $O/out.txt) &
W=$!; n=0; while kill -0 $W 2>/dev/null; do sleep 15; n=$((n+15)); import -window root $O/s$n.png 2>/dev/null; done
cp $(ls -t logs/ra3_*.log | head -1) $O/ra3.log
