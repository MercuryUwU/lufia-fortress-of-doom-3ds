#!/bin/bash
# map.sh HEX [ENTRANCE]: from /tmp/w/m3.st (Fortress of Doom, before the stairs) walk into map HEX
m=$1; e=${2:-0}; d=/tmp/map/$m; FORCE=; for i in 0 1 2 3 4 5 6 7 8 9 10 11 12; do a=$((0x115eb+12*i)); FORCE="$FORCE $(printf -- '-poke %x %s -poke %x %s' $a $e $((a+2)) $m)"; done; rm -rf $d; mkdir -p $d
echo "10 130 UP" > /tmp/map/up.txt
[ -n "$PADX" ] && cp $PADX /tmp/map/up.txt
${LUFIA:-/tmp/lufia} ${ROM:-/tmp/lufia1.sfc} ${F:-420} -load /tmp/w/${ST:-m3}.st $FORCE $X -pad /tmp/map/up.txt -check -shots ${SH:-400} $d -prof $d.prof -save ${SV:-400} /tmp/w/map$m.st > $d.log 2>&1
