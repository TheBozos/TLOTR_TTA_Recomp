"""probes.py <tta_report.txt> <tta_symbols.txt> <out.cpp> [max size] [lo] [hi]: a probe build's list.

Writes one TTA_PROBE per function of the recompiler's report of at most `max size` bytes (default 0x200) between lo and
hi (default the game's own code, 0x100000..0x271a78, below the SDK's libraries), named from the symbol map where it
has one. A probe binds no C++: it counts the function's calls in a check run (TTA_DECOMP=check
TTA_DECOMP_PROBES=<file>), to choose what to decompile first. The file is local (decomp/src/probes_local.cpp, not
committed); delete it for a normal build. Functions the port or the engine answers are left out by the install.
"""
import pathlib
import sys


def main() -> int:
    if len(sys.argv) < 4:
        print(__doc__, file=sys.stderr)
        return 2
    report, symbols, out = (pathlib.Path(a) for a in sys.argv[1:4])
    limit = int(sys.argv[4], 0) if len(sys.argv) > 4 else 0x200
    lo = int(sys.argv[5], 0) if len(sys.argv) > 5 else 0x100000
    hi = int(sys.argv[6], 0) if len(sys.argv) > 6 else 0x271A78
    names = {}
    for line in symbols.read_text(encoding="utf-8").splitlines():
        parts = line.split()
        if len(parts) == 2 and not line.startswith("#"):
            names[int(parts[1], 16)] = parts[0]
    lines = ['// Local probe list (decomp/tools/probes.py): not committed.\n#include "tta/decomp/routine.h"\n\n']
    count = 0
    for line in report.read_text(encoding="utf-8").splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[0] == "function":
            start, end = int(parts[1], 16), int(parts[2], 16)
            if lo <= start < hi and end - start <= limit:
                name = names.get(start, f"fn_{start:06x}")
                lines.append(f'TTA_PROBE(0x{start:x}, "{name}");\n')
                count += 1
    out.write_text("".join(lines), encoding="utf-8")
    print(f"{count} probes", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
