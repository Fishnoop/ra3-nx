powerpc64-linux-gnu-objdump -D -b binary -m powerpc:common64 -EB --adjust-vma=0x82000000 --start-address=$1 --stop-address=$2 /root/w/out/ra3_image.bin | tail -n +8 | cut -f1,3
