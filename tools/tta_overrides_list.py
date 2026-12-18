"""tta_overrides_list.py <runtime dir> <out.txt> [<decomp src dir>]: every guest address the port overrides.

Scans runtime/*.cpp for registerFunction(0x...), and the decompiled routines (decomp/src: TTA_ROUTINE(0x...) and their
TTA_RESUMES labels), and writes one "override 0xADDR" line per address, the --overrides list bozo-externals reads
(BozoEngine tools/externals): every call to such an address, direct or indirect, reaches what is bound there. An address the port registers must be an override in the generated code, or a
direct call would skip the port's function.
"""
import pathlib
import re
import sys


def main() -> int:
    if len(sys.argv) not in (3, 4):
        print(__doc__, file=sys.stderr)
        return 2
    runtime, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
    pattern = re.compile(r"registerFunction\(\s*(0x[0-9A-Fa-f]+)")
    addresses = set()
    for source in sorted(runtime.glob("*.cpp")):
        addresses.update(int(a, 16) for a in pattern.findall(source.read_text(encoding="utf-8")))
    if len(sys.argv) == 4:
        routine = re.compile(r"TTA_(?:ROUTINE|PROBE)\(\s*(0x[0-9A-Fa-f]+)")
        resumes = re.compile(r"TTA_RESUMES\(([^)]*)\)")
        for source in sorted(pathlib.Path(sys.argv[3]).glob("*.cpp")):
            text = source.read_text(encoding="utf-8")
            addresses.update(int(a, 16) for a in routine.findall(text))
            for labels in resumes.findall(text):
                addresses.update(int(a, 16) for a in re.findall(r"0x[0-9A-Fa-f]+", labels)[1:])
    out.write_text("".join(f"override 0x{a:x}\n" for a in sorted(addresses)), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
