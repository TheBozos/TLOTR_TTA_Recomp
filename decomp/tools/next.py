"""The next routines to decompile: the probe ranking minus the bound ones, with each routine's kind and its generated body.

    python decomp/tools/next.py RANK GEN [--leaves] [--int] [--max-bytes N] [--count N] [--bodies OUT] [ADDR...]

RANK is the probe's call ranking ("calls 0xADDR symbol" per line), GEN the build's generated code folder (tta_gen).
Routines already bound (TTA_ROUTINE in decomp/src) are left out. --leaves keeps routines that call nothing, --int those
using neither the FPU nor VU0. --bodies writes the chosen routines' bodies, shortened, to OUT. Addresses given pick
those routines instead.
"""
import argparse
import glob
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'src')


def bound():
    out = set()
    for f in glob.glob(os.path.join(SRC, '*.cpp')):
        for m in re.finditer(r'TTA_ROUTINE\(\s*(0x[0-9a-fA-F]+)', open(f, encoding='utf-8').read()):
            out.add(int(m.group(1), 16))
    return out


def bodies(gen):
    out = {}
    for f in sorted(glob.glob(os.path.join(gen, 'tta_*.cpp'))):
        text = open(f, encoding='utf-8').read()
        for m in re.finditer(r'^// .*?\[0x([0-9a-f]+), 0x([0-9a-f]+)\)\nstatic void body_0x[0-9a-f]+\(.*?^}', text, re.S | re.M):
            out[int(m.group(1), 16)] = (int(m.group(2), 16) - int(m.group(1), 16), m.group(0))
    return out


def shorten(body):
    body = re.sub(r'    ctx->pc = entry.*?default: bozo_resume_failed\(rdram, ctx, rt, entry\); return;\n        }\n    }\n', '',
                  body, flags=re.S)
    for a, b in (('bozo::load<uint32_t>(rdram, ctx, rt, ', 'LW('), ('bozo::store<uint32_t>(rdram, ctx, rt, ', 'SW('),
                 ('bozo::load<uint8_t>(rdram, ctx, rt, ', 'LBU('), ('bozo::store<uint8_t>(rdram, ctx, rt, ', 'SB('),
                 ('bozo::load<uint16_t>(rdram, ctx, rt, ', 'LHU('), ('bozo::store<uint16_t>(rdram, ctx, rt, ', 'SH('),
                 ('bozo::load<uint64_t>(rdram, ctx, rt, ', 'LD('), ('bozo::store<uint64_t>(rdram, ctx, rt, ', 'SD('),
                 ('bozo::checkpoint(rdram, ctx, rt, ', 'CP('), ('bozo_call_indirect(rdram, ctx, rt, ', 'CALL('),
                 ('const uint32_t target = BZ_W(31); ', ''), (' ctx->pc = target; return;', ' RET;')):
        body = body.replace(a, b)
    return body


def kind(body):
    k = []
    calls = re.search(r'bozo_call_indirect|bozo_tail_call|bozo_jump|checkpoint\(rdram, ctx, rt, 8,', body)
    k.append('calls' if calls else 'leaf')
    if re.search(r'BZ_F\(|bozo::f[a-z]+\(', body):
        k.append('fpu')
    if re.search(r'BZ_VF|vu0|BZ_VI|bozo::v[a-z]', body):
        k.append('vu0')
    if 'bozo_syscall' in body or 'bozo_cop0' in body:
        k.append('sys')
    return k


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('rank')
    ap.add_argument('gen')
    ap.add_argument('addr', nargs='*')
    ap.add_argument('--leaves', action='store_true')
    ap.add_argument('--int', action='store_true')
    ap.add_argument('--max-bytes', type=int, default=1 << 30)
    ap.add_argument('--count', type=int, default=40)
    ap.add_argument('--bodies')
    a = ap.parse_args()
    done = bound()
    code = bodies(a.gen)
    rank = []
    for line in open(a.rank, encoding='utf-8'):
        calls, addr, sym = line.split()[:3]
        rank.append((int(calls), int(addr, 16), sym))
    if a.addr:
        want = {int(x, 16) for x in a.addr}
        rank = [r for r in rank if r[1] in want] + [(0, x, '?') for x in want - {r[1] for r in rank}]
    picked = []
    for calls, addr, sym in rank:
        if addr in done or addr not in code:
            continue
        size, body = code[addr]
        k = kind(body)
        if not a.addr:
            if a.leaves and k[0] != 'leaf':
                continue
            if a.int and ('fpu' in k or 'vu0' in k or 'sys' in k):
                continue
            if size > a.max_bytes:
                continue
        picked.append((calls, addr, size, k, body))
        if len(picked) >= a.count:
            break
    left = sum(1 for _, addr, _ in rank if addr not in done and addr in code)
    print(f'{len(done)} bound; {left} reached and not bound')
    for calls, addr, size, k, _ in picked:
        print(f'{calls:>12} 0x{addr:06x} {size:5} {" ".join(k)}')
    if a.bodies:
        with open(a.bodies, 'w', encoding='utf-8') as out:
            for *_, body in picked:
                out.write(shorten(body) + '\n')


if __name__ == '__main__':
    main()
