#!/usr/bin/env bash
# One deterministic reference run (decomp/README.md, "Verifying"): tta-headless, TTA_DETERMINISTIC=1, the RAM dumped
# after <frames> frames. Prints the RAM hash and the same with the main thread's stack masked.
#   decomp/tools/ref.sh <tta-headless.exe> <tag> <frames> [tta-headless args: --load-state, --pad-script, --warp...]
# Output in $TTA_REF_OUT (default D:/TLOTR_TTA_Recomp/build/scratch/decomp)/<tag> (ram.bin, the log); a run's folder
# is replaced by the next run of the same tag. The game thread takes no bench slot of its own here: verify.sh holds one.
set -u
exe=$1 tag=$2 frames=$3; shift 3
O=${TTA_REF_OUT:-D:/TLOTR_TTA_Recomp/build/scratch/decomp}/$tag
rm -rf "$O" "$O-cards"; mkdir -p "$O" "$O-cards"
export TMP=D:/TLOTR_TTA_Recomp/build/scratch/tmp TEMP=D:/TLOTR_TTA_Recomp/build/scratch/tmp TTA_DETERMINISTIC=1
"$exe" --frames "$frames" --card-dir "$O-cards" --dump-ram "$O/ram.bin" "$@" > "$O.log" 2>&1
code=$?
rm -rf "$O-cards"
py=${TTA_PYTHON:-python}
echo "$tag exit $code $("$py" -I "$(dirname "$0")/ramhash.py" "$O/ram.bin")"
