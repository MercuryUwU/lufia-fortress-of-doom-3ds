#!/bin/bash
# walk.sh IN OUT "MOVES": play the PC build by hand from state /tmp/w/IN.st, save /tmp/w/OUT.st, pictures in /tmp/w/OUT.png
# MOVES: U3 = hold up for 3 tiles, A5 = press A 5 times, T/X/Y/B/E likewise (T=START E=SELECT), W60 = wait 60 frames
# env: N pictures, C columns, TAIL frames at the end, X = more options for the test build. IN "-" starts from power on.
in=$1; out=$2; t=10; s=/tmp/w/$out.txt; : > $s; T=${TILE:-16}
for m in $3; do k=${m:0:1}; n=${m:1}; r=0
case $k in U) b=UP;; D) b=DOWN;; L) b=LEFT;; R) b=RIGHT;; A) b=A; r=1;; X) b=X; r=1;; Y) b=Y; r=1;; B) b=B; r=1;; T) b=START; r=1;; E) b=SELECT; r=1;; W) t=$((t+n)); continue;; esac
if [ $r = 1 ]; then for i in $(seq $n); do echo "$t 6 $b" >> $s; t=$((t+${GAP:-30})); done; else echo "$t $((n*T-T/2)) $b" >> $s; t=$((t+n*T+4)); fi; done
t=$((t+${TAIL:-40})); N=${N:-9}; d=/tmp/w/$out.d; rm -rf $d; mkdir -p $d
[ "$in" = - ] && L= || L="-load /tmp/w/$in.st"
${LUFIA:-/tmp/lufia} ${ROM:-/tmp/lufia1.sfc} $((t+2)) $L -pad $s -check -shot $((t/N)) $d -prof /tmp/w/$out.prof -save $t /tmp/w/$out.st $X | tail -1
montage $d/*.ppm -tile ${C:-3}x -geometry ${G:-384x336}+4+4 -filter point /tmp/w/$out.png
