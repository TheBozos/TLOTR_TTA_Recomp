#!/usr/bin/env python3
"""The names PCSX2 gives The Third Age's textures (USA disc), beside the names this port's texture packs use.

    python tools/tta_texture_names.py <game dir> [launcher/src/texture_names.inc]

- For the launcher's HD textures tab (launcher/src/texture_pack.cpp), which turns a pack made for PCSX2 into one this
  game reads. Every USA disc is the same, so the table is made once, here, and holds checksums only.
- PCSX2 names a replacement <XXH3 of the texels as they lie in the GS's memory>-<XXH3 of the palette>-<TEX0 bits>.
  The disc's texture groups are the same bytes (tta_textures.py models them), so both are worked out offline. The
  port's name is the engine's identity: XXH64 of the decoded RGBA, seeded with the size's.
- A line: texels, palette, TEX0's low 14 bits (format, log2 of the size), the largest alpha, identity.
- Needs xxhash (pip install xxhash).
"""
import argparse
import os
import struct
import sys
import time
from concurrent.futures import ProcessPoolExecutor

import xxhash

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tta_textures as textures  # noqa: E402

BLOCKS = {'t4': (32, 16, 512), 't8': (16, 16, 256)}  # a 256-byte block's width, height and units


def identity(width, height, rgba):
    """BozoEngine's textureIdentity (bozo/render/texture_replace.h)."""
    return xxhash.xxh64_intdigest(rgba, seed=xxhash.xxh64_intdigest(struct.pack('<II', width, height)))


def pcsx2_name(mem, rec, cluts):
    """(texel hash, palette hash, format and size bits) of a texture record, or None for a format packs do not use."""
    w, h, psm = 1 << rec['lw'], 1 << rec['lh'], rec['psm']
    if psm not in textures.PSM_INFO:
        return None
    page_w, page_h, unit, kind = textures.PSM_INFO[psm]
    if kind not in BLOCKS:
        return None
    block_w, block_h, units = BLOCKS[kind]
    digest = xxhash.xxh3_64()
    if w < block_w or h < block_h:  # smaller than a block: the texels themselves, a byte each
        digest.update(bytes(mem.read_units(psm, rec['tbp'], rec['tbw'], w, h)[0]))
    else:
        data = mem.bytes()
        pages = max(1, rec['tbw'] * 64 // page_w)
        for y in range(0, h, block_h):
            for x in range(0, w, block_w):
                block = rec['tbp'] + (y // page_h * pages + x // page_w) * 32 + unit(x % page_w, y % page_h) // units
                digest.update(data[block * 256:block * 256 + 256])
    clut = cluts[rec['clut']]
    palette = b''.join(textures.read_clut(mem, clut['cbp'], 256 if kind == 't8' else 16, clut['csa']))
    return digest.intdigest(), xxhash.xxh3_64_intdigest(palette), psm | rec['lw'] << 6 | rec['lh'] << 10


def scan(path):
    """One disc file: {PCSX2 name: {(identity, width, height, largest alpha)}}."""
    with open(path, 'rb') as f:
        data = f.read()
    if path.upper().endswith('.SCP'):
        resources = textures.scp_resources(data)
    else:
        resources = [dict(type='elf', idx=0, usz=len(data), parts=[('S', data)])]
    names, seen, failures = {}, set(), 0
    for resource in resources:
        try:
            payload = textures.resource_payload(resource)
        except Exception:  # noqa: BLE001 (tta_textures.py lists these)
            failures += 1
            continue
        for _, group in textures.find_groups(payload):
            key = xxhash.xxh3_128_digest(group)
            if key in seen:
                continue
            seen.add(key)
            try:
                g = textures.parse_group(group)
                mem = textures.GSMem(g['pixels'], g['w'], g['h'])
            except Exception:  # noqa: BLE001
                failures += 1
                continue
            for rec in g['recs']:
                try:
                    name = pcsx2_name(mem, rec, g['cluts'])
                    if name is None:
                        continue
                    w, h, rgba, _ = textures.decode_texture(mem, rec, g['cluts'])
                except Exception:  # noqa: BLE001
                    failures += 1
                    continue
                names.setdefault(name, set()).add((identity(w, h, rgba), w, h, max(rgba[3::4])))
    return path, names, failures


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('game')
    ap.add_argument('out', nargs='?', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'launcher',
                                                           'src', 'texture_names.inc'))
    ap.add_argument('--jobs', type=int, default=4)
    args = ap.parse_args()
    start, rows, unread = time.time(), set(), 0
    with ProcessPoolExecutor(args.jobs) as pool:
        for path, names, failures in pool.map(scan, textures.find_scps(args.game)):
            unread += failures
            for (texels, palette, bits), found in names.items():
                rows.update((texels, palette, bits, alpha, ident) for ident, _, _, alpha in found)
            print('%-14s %5d textures' % (os.path.basename(path), len(names)), flush=True)
    with open(args.out, 'w', newline='\n') as f:
        f.write('// Made by tools/tta_texture_names.py from the USA disc: checksums only.\n')
        for row in sorted(rows):
            f.write('{0x%016xull, 0x%016xull, 0x%04x, %d, 0x%016xull},\n' % row)
    print('%d names, %d unread, %.0f s' % (len(rows), unread, time.time() - start))


if __name__ == '__main__':
    main()
