#!/bin/bash
# random_players.sh STATE FRAMES SEED... : several random players at once from /tmp/w/STATE.st; pictures in /tmp/w/au.png
st=$1; n=$2; shift 2; l=
for s in $*; do (d=/tmp/w/au$s.d; rm -rf $d; mkdir -p $d
 ${LUFIA:-/tmp/lufia} ${ROM:-/tmp/lufia1.sfc} $n -load /tmp/w/$st.st -auto $s -check -shot $((n/8)) $d -prof /tmp/w/au$s.prof -save $((n-10)) /tmp/w/au$s.st $X 2>&1 | tail -1
 montage $d/*.ppm -tile 8x -geometry 192x168+3+3 /tmp/w/au$s.png) & l="$l /tmp/w/au$s.png"; done; wait
convert $l -append /tmp/w/au.png
