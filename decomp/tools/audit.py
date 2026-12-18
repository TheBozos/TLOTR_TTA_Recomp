"""Static checks of the decompiled routines against the recompiled originals (decomp/README.md, "Verifying"): what
the check cannot see in a routine no scenario reaches.

  python decomp/tools/audit.py <decomp/src> <the build's dc_gen directory>

- constants: each address-like constant of a routine's code (0x100000..0x20000000 but the hardware's registers,
  comments left out) that its original never forms: not a literal or a callee of its generated body, nor a lui's value
  plus (or ori) an immediate of the body, nor gp (0x2A97F0) plus one, nor such an address plus one more offset. A
  mistyped table address (0x1DEFFEE0 for 0x1DEFEE0) shows here (and a value the original would build some other way).
- gp: a gp offset (gpRelative, gpWord and the like) the original never takes from gp.
- frame: an address taken from sp before the routine's call.open, at its top level: on a call that is the caller's
  frame (only a resume, the frame already open, gets its own).

One line a finding; none: no line.
"""
import os
import re
import sys

GP = 0x2A97F0  # the game's gp (main's mode, gp - 0x72BC, is 0x2A2534)
# The hardware's register windows (the EE's, VU's, GS's): constants there are no addresses of RAM.
HARDWARE = ((0x10000000, 0x10010000), (0x11000000, 0x11010000), (0x12000000, 0x12002000))


def generated(gen_dir):
    """(overlay, address) -> the generated body's text, for dc_NNN.cpp (the main program: "dc") and the overlays."""
    bodies = {}
    for name in sorted(os.listdir(gen_dir)):
        m = re.match(r'([a-z]+)_(\d+)\.cpp$', name)
        if not m:
            continue
        text = open(os.path.join(gen_dir, name), encoding='utf-8', errors='replace').read()
        for b in re.finditer(r'^static void body_0x([0-9a-f]+)\(.*?\n\{\n(.*?)\n\}\n', text, re.S | re.M):
            bodies[(m.group(1), int(b.group(1), 16))] = b.group(2)
    return bodies


def formed(body):
    """The addresses a generated body forms (see the module's text)."""
    literals = {int(x, 16) for x in re.findall(r'0x([0-9a-f]+)u', body)}
    literals.update(int(x, 16) for x in re.findall(r'\b[a-z]+_\w*_0x([0-9a-f]+)\(', body))  # direct and tail calls
    his = [v for v in literals if (v & 0xFFFF) == 0 and v < 0x20000000]
    offsets = set()
    for x in re.findall(r'\+ 0x([0-9a-f]+)u\)', body):
        v = int(x, 16)
        if v < 0x10000:
            offsets.add(v)
        elif v >= 0xFFFF0000:
            offsets.add(v - 0x100000000)
    ors = {int(x, 16) for x in re.findall(r'\| 0x([0-9a-f]+)u', body)}
    out = set(literals)
    for h in his:
        out.update(h + o for o in offsets)
        out.update(h | o for o in ors if o < 0x10000)
    for x in re.findall(r'BZ_W\(28\) \+ 0x([0-9a-f]+)u', body):
        v = int(x, 16)
        out.add(GP + (v - 0x100000000 if v >= 0x80000000 else v))
    for t in [t for t in out if 0x100000 <= t < 0x20000000]:
        out.update(t + o for o in offsets if 0 <= o < 0x1000)
    return out


def routines(text):
    """Each DC_ROUTINE / DC_OVERLAY_ROUTINE: (where it starts, overlay or not, its arguments, its body), the macro's
    parentheses and the body's braces matched (one-line bodies and arguments over two lines too)."""
    for d in re.finditer(r'\bDC_(OVERLAY_)?ROUTINE\(', text):
        if text[d.start() - 8:d.start()] == '#define ':
            continue
        i, depth = d.end(), 1
        while depth:
            depth += {'(': 1, ')': -1}.get(text[i], 0)
            i += 1
        args = ' '.join(text[d.end():i - 1].split())
        j = text.index('{', i)
        k, depth = j + 1, 1
        while depth:
            depth += {'{': 1, '}': -1}.get(text[k], 0)
            k += 1
        yield d.start(), d.group(1), args, text[j + 1:k - 1]


def main(src_dir, gen_dir):
    bodies = generated(gen_dir)
    # every code address the generated code knows (bodies and resume labels): a routine may pass another's
    labels = {int(x, 16) for body in bodies.values() for x in re.findall(r'case 0x([0-9a-f]+)u:', body)}
    labels |= {address for _, address in bodies}
    findings = []
    for name in sorted(os.listdir(src_dir)):
        if not name.endswith('.cpp'):
            continue
        text = open(os.path.join(src_dir, name), encoding='utf-8').read()
        named = [(d.start(), d.group(1), int(d.group(2), 16))
                 for d in re.finditer(r'\b(k[A-Z]\w*) = (0x[0-9a-fA-F]+)\b', text)]
        for start, overlaid, args, code in routines(text):
            if overlaid:
                a = re.match(r'(\w+), 0x([0-9a-fA-F]+), "([^"]+)"', args)
                overlay = 'dun' if a.group(1) == 'dungeon' else a.group(1)
                address, symbol = int(a.group(2), 16), a.group(3)
            else:
                a = re.match(r'0x([0-9a-fA-F]+), "([^"]+)"', args)
                overlay, address, symbol = 'dc', int(a.group(1), 16), a.group(2)
            where = f'{name} {symbol}@{address:#x}'
            if 'call.open(' in code:
                opened = code.index('call.open(')
                for line in code[:opened].split('\n'):
                    d = re.match(r'^        (?:static )?(?:const )?(?:uint32_t|auto|int|int32_t|uint64_t) (\w+) = (.*)',
                                 line)
                    if d and 'call.sp()' in d.group(2) and not d.group(2).startswith('['):
                        # taken again once the frame is open: right on a call too
                        if not re.search(r'\n        ' + d.group(1) + r' = call\.sp\(\)', code[opened:]):
                            findings.append(f'frame {where}: {line.strip()}')
            body = bodies.get((overlay, address))
            if body is None:
                findings.append(f'nobody {where}: no generated body')
                continue
            known = formed(body)
            gp = {int(x, 16) for x in re.findall(r'BZ_W\(28\) \+ 0x([0-9a-f]+)u', body)}
            gp = {v - 0x100000000 if v >= 0x80000000 else v for v in gp}
            for sign, x in re.findall(r'gp(?:Relative\(|[A-Z]\w*\(call, )(-?)0x([0-9a-fA-F]+)\)', code):
                v = -int(x, 16) if sign else int(x, 16)
                if v not in gp:
                    findings.append(f'gp {where}: {"-" if v < 0 else ""}{abs(v):#x}')
            code = '\n'.join(line.split('//')[0] for line in code.split('\n'))
            values = {int(x, 16) for x in re.findall(r'0x([0-9a-fA-F]+)', code)}
            # the file's named constants (k... = 0x...) the routine uses: a mistyped kTown hides from the literals
            # (a name the routine declares itself is in its literals; else the nearest declaration before it). A
            # named base passes when the original forms it or an address up to 0x1000 past it (kItem + 0x2).
            for k in {k for _, k, _ in named if re.search(r'\b' + k + r'\b', code)}:
                before = [v for at, n, v in named if n == k and at < start]
                if before and not re.search(r'\b' + k + r' = ', code):
                    v = before[-1]
                    if 0x100000 <= v < 0x20000000 and not any(v <= x < v + 0x1000 for x in known):
                        findings.append(f'constant {where}: {k} {v:#x}')
            for x in sorted(values):
                if (0x100000 <= x < 0x20000000 and x not in known and x not in labels
                        and not any(lo <= x < hi for lo, hi in HARDWARE)):
                    findings.append(f'constant {where}: {x:#x}')
    if findings:
        print('\n'.join(findings))


if __name__ == '__main__':
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
