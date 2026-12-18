"""RAM hashes of a tta-headless --dump-ram file (decomp/README.md, "Verifying").

ramhash.py ram.bin              -> "ram <16 hex> masked <16 hex>"
ramhash.py a.bin b.bin          -> the byte ranges where the two dumps differ, the stack's marked

ram: sha256 of the 32 MB of EE RAM. masked: the same with the main thread's stack (STACK, below) zeroed: what a
decompiled routine leaves different there is dead data under sp (the recompiled original's frames). Once state moves
out of RAM, its old guest homes are zeroed too (MOVED).
"""
import hashlib, pathlib, re, sys

RAM = 32 * 1024 * 1024
# The main thread's stack: TTA's crt0 gives it the top of RAM (SetupThread with the default stack: sp 0x1FFFxxx).
STACK = (0x1F80000, 0x2000000)
# The old guest homes of state that lives natively (none yet).
MOVED = []

def load(path):
    with open(path, 'rb') as f:
        return f.read(RAM)

def masked(ram):
    m = bytearray(ram)
    m[STACK[0]:STACK[1]] = bytes(STACK[1] - STACK[0])
    for at, size in MOVED:
        m[at:at + size] = bytes(size)
    return bytes(m)

def h(b):
    return hashlib.sha256(b).hexdigest()[:16]

def ranges(a, b):
    out, start = [], None
    for i in range(0, RAM, 4):
        same = a[i:i + 4] == b[i:i + 4]
        if not same and start is None:
            start = i
        elif same and start is not None:
            out.append((start, i)); start = None
    if start is not None:
        out.append((start, RAM))
    return out

if len(sys.argv) == 2:
    ram = load(sys.argv[1])
    print(f'ram {h(ram)} masked {h(masked(ram))}')
else:
    a, b = load(sys.argv[1]), load(sys.argv[2])
    if a == b:
        print('identical'); sys.exit(0)
    rs = ranges(a, b)
    print(f'{len(rs)} ranges, {sum(e - s for s, e in rs)} bytes')
    for s, e in rs[:60]:
        where = ' (main stack)' if STACK[0] <= s < STACK[1] else ''
        print(f'  0x{s:07x}-0x{e:07x} {e - s:6d}{where}')
