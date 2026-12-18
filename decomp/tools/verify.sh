#!/usr/bin/env bash
# All the references at once (decomp/README.md, "Verifying"), each in every mode of TTA_VERIFY_MODES (default
# "on check"; "none on check" adds the baseline). Prints each run's hash line, then each check's summary and its first
# mismatches. The expected hashes are in the README.
#   decomp/tools/verify.sh <tta-headless.exe> [tag prefix]
# Local inputs (not in the repo): the save states in $TTA_STATES (default D:/TLOTR_TTA_Recomp/build/states) and the
# pad scripts in tools/pads.
set -u
exe=$1 p=${2:-v}
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
S=${TTA_STATES:-D:/TLOTR_TTA_Recomp/build/states}
P=$root/tools/pads
O=${TTA_REF_OUT:-D:/TLOTR_TTA_Recomp/build/scratch/decomp}
mkdir -p "$O"
# name | frames | arguments
refs=(
    "f|15800|--load-state $S/forest_14900.state --pad-script $P/pad_none.txt"
    "b1|6800|--load-state $S/battle1_5800.state --pad-script $P/pad_attack.txt"
    "hd|20400|--load-state $S/forest_14900.state --warp HelmsDeep@15000 --encounter 1126@16200 --pad-script $P/pad_warp_battle.txt"
    "p|15300|--load-state $S/forest_14900.state --pad-script $P/pad_pause.txt"
    "boot|2400|--pad-script $P/pad_none.txt"
)
modes=${TTA_VERIFY_MODES:-on check}
for v in $modes; do
    for r in "${refs[@]}"; do
        IFS='|' read -r name frames args <<< "$r"
        TTA_DECOMP=$v bash "$here/ref.sh" "$exe" "$p-$v-$name" "$frames" $args > "$O/$p-$v-$name.line" &
    done
    wait
done
for v in $modes; do for r in "${refs[@]}"; do cat "$O/$p-$v-${r%%|*}.line"; done; done
case " $modes " in *" check "*) ;; *) exit 0;; esac
for r in "${refs[@]}"; do
    n=${r%%|*}
    grep -h "\] check:" "$O/$p-check-$n.log" | sed "s/^/$n /"
    grep -h MISMATCH "$O/$p-check-$n.log" | head -5
done
