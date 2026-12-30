#!/bin/bash
# roam.sh HEX [FRAMES] [SEED]: random player on map HEX, from the state that map.sh left
m=$1; n=${2:-4000}; s=${3:-$((0x$m+1))}; d=/tmp/roam/$m; rm -rf $d; mkdir -p $d
${LUFIA:-/tmp/lufia} ${ROM:-/tmp/lufia1.sfc} $n -load /tmp/w/map$m.st -auto $s -check4 -shot $((n/4)) $d -prof $d.prof > $d.log 2>&1
