#!/bin/bash
# battle.sh HEX [FRAMES]: start enemy group HEX (01-FF) from /tmp/w/d.st and fight it by pressing A
n=$1; F=${2:-2400}; d=/tmp/bat/$n; rm -rf $d; mkdir -p $d
echo "R 60 $F 24 5 A" > $d/pad.txt
${LUFIA:-/tmp/lufia} ${ROM:-/tmp/lufia1.sfc} $F -load /tmp/w/${ST:-d}.st -poke 142d $n $X -pad ${PADF:-$d/pad.txt} -check4 -shots ${SH:-420,$((F-10))} $d -prof $d.prof > $d.log 2>&1
