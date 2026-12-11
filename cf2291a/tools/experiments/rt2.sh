#!/bin/bash
# usage: rt2.sh LOGTAG BIN SET TL "SEEDS" "tag:ENV=VAL ENV=VAL" ...   all configs interleaved (same machine load), CPU clock
# results: res/LOGTAG_tag.txt lines "instance seed score"
D=/tmp/claude-0/-workspace/ccdc08d0-1aed-474e-9ee6-0ee111326bf6/scratchpad/cf; cd $D
log=$1; bin=$2; set_=$3; tl=$4; seeds=$5; shift 5
mkdir -p out/$log
one() { tag=$1; f=$2; s=$3; shift 3; b=$(basename $f .txt); o=$OUT/$tag.$b.$s.out
  env "$@" TL=$TLV SEED=$s $BIN < $f > $o 2>/dev/null; echo "$b $s $($D/scorer $f $o | cut -d' ' -f1)" >> $D/res/${LOGV}_$tag.txt; rm -f $o; }
export -f one; export BIN=$D/$bin OUT=$D/out/$log D TLV=$tl LOGV=$log
for cfg in "$@"; do : > res/${log}_${cfg%%:*}.txt; done
for s in $seeds; do for f in $D/$set_/*.txt; do for cfg in "$@"; do tag=${cfg%%:*}; e=${cfg#*:}; [ -z "$e" ] && e="NOP=1"; echo "$tag $f $s $e"; done; done; done | xargs -P ${PAR:-12} -L1 bash -c 'one "$@"' _
