"""Each decompiled routine's resume labels against the generated code's (decomp/README.md, "Writing a routine").

The dispatcher runs a function on from a pc inside it after a stop there: its calls' return addresses (ra set before
each call, `BZ_D(31) = 0x...ull;`), the heads its loops' checkpoints name (`checkpoint(..., 0xLABEL)`, a label
inside it) and a jump table's targets (its checkpoint is at the target). A routine whose original has any must declare them all with
DC_RESUMES, or the thread runs on in the original after a stop there (which then reads guest RAM the native world
left). Prints the routines that miss some (and labels declared that are not the original's), exits 1 if any.

    resumes.py <build>/dc_gen
"""
import pathlib, re, sys

gen = pathlib.Path(sys.argv[1])
root = pathlib.Path(__file__).resolve().parent.parent
labels = {}
for f in gen.glob('*.cpp'):
    image = f.name.split('_')[0] # dc, or an overlay's module (title, dun): they share addresses
    text = f.read_text(errors='replace')
    head = r'^(?:// .*?\[0x[0-9a-f]+, 0x([0-9a-f]+)\)\n)?'  # the function's range, when the line before gives it
    for m in re.finditer(head + r'static void body_0x([0-9a-f]+)\(.*?\n\{\n(.*?)\n\}\n', text, re.S | re.M):
        end, start, body = int(m.group(1) or 'f' * 8, 16), int(m.group(2), 16), m.group(3)
        here = set(int(x, 16) for x in re.findall(r'^L_([0-9a-f]+):;', body, re.M))
        sites = set(int(x, 16) for x in re.findall(r'BZ_D\(31\) = 0x([0-9a-f]+)ull;', body))
        heads = set(int(x, 16) for x in re.findall(r'bozo::checkpoint\(rdram, ctx, rt, \d+, 0x([0-9a-f]+)u\)', body))
        # A jump table's targets (jr through a table: its checkpoint before the jump, at the target).
        for line in body.splitlines():
            if 'bozo_jump(' in line and 'switch (target)' in line:
                heads.update(int(x, 16) for x in re.findall(r'case 0x([0-9a-f]+)u: goto L_', line))
        # A call's return past the end (a callee that does not return, then the next routine): a stop there resumes
        # in that routine, so it is no label of this one.
        labels.setdefault((image, start), set()).update(x for x in (sites | (heads & here)) - {start} if x < end)
declared, routines = {}, {}
for p in (root / 'src').glob('*.cpp'):
    t = re.sub(r'"\s*\n\s*"', '', p.read_text())  # a long name split over adjacent literals
    for a, args in re.findall(r'DC_RESUMES\(\s*0x([0-9a-f]+),([^)]*)\)', t):
        declared[('dc', int(a, 16))] = set(int(x, 16) for x in re.findall(r'0x([0-9a-f]+)', args))
    for a, sym in re.findall(r'DC_ROUTINE\(\s*0x([0-9a-f]+),\s*"([^"]+)"', t):
        routines[('dc', int(a, 16))] = sym
    for m, a, args in re.findall(r'DC_OVERLAY_RESUMES\(\s*(\w+),\s*0x([0-9a-f]+),([^)]*)\)', t):
        declared[(m, int(a, 16))] = set(int(x, 16) for x in re.findall(r'0x([0-9a-f]+)', args))
    for m, a, sym in re.findall(r'DC_OVERLAY_ROUTINE\(\s*(\w+),\s*0x([0-9a-f]+),\s*"([^"]+)"', t):
        routines[(m, int(a, 16))] = sym
bad = 0
for (m, a), sym in sorted(routines.items()):
    want, have = labels.get((m, a), set()), declared.get((m, a), set())
    if want != have:
        bad += 1
        print(f'{"" if m == "dc" else m + " "}0x{a:06x} {sym}: missing {sorted(hex(x) for x in want - have)} extra {sorted(hex(x) for x in have - want)}')
print(f'{len(routines)} routines, {sum(1 for a in routines if labels.get(a))} with labels, {bad} not matching')
sys.exit(1 if bad else 0)
