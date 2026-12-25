#!/bin/bash
# cmp.sh suite tag "bin MODE SEED" ...   runs every config on all tests, 2 at a time
S=$1;shift;mkdir -p res
for t in $(seq -w 1 25); do for c in "$@"; do echo "$S $t $c"; done; done | xargs -P2 -L1 bash -c 'o=res/$0_$2_$3_$4_$1.o; MODE=$3 ./$2 --seed $4 < $0/t$1.txt > $o; ./score $0/t$1.txt $o > ${o%.o}.s'
