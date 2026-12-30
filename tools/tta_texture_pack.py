#!/usr/bin/env python3
"""A PCSX2 texture pack of The Third Age (USA) made into one this port reads (BozoEngine's texture replacements).

    python tools/tta_texture_pack.py <game dir> <pack dir> <out dir> [--jobs N]

- <game dir>: the extracted disc (game/). <pack dir>: the folder of the pack's files (its "replacements").
- PCSX2 names a replacement <XXH3 of the texels as they lie in the GS's memory>-<XXH3 of the palette>-<TEX0 bits>.
  The disc's texture groups are the same bytes (tta_textures.py models them), so both names are worked out here,
  offline, and the port's own name is the engine's identity: XXH64 of the decoded RGBA, seeded with the size's.
- Written: <identity>.png (RGBA; alpha as the GS has it, 0x80 opaque, as PCSX2's packs hold it too), nothing for the
  pack's textures that are not on the disc (they are listed). DXT5's rounding of the alpha past the original's
  largest value is cut off. A file already there is kept, so a run cut short goes on.
- Use: PS2X_TEXTURE_PACK=<out dir>, texture_pack = <out dir> in video.ini, or the folder "texture_pack" in the port's
  user folder; the F2 window's Video tab turns it on and off.
- Needs pillow and xxhash (pip install pillow xxhash). The pack stays its author's: ask before sharing a converted one.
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


def pack_files(folder):
    """{PCSX2 name: file} of a pack's folder, its subfolders included."""
    files = {}
    for root, _, listed in os.walk(folder):
        for f in listed:
            stem, ext = os.path.splitext(f)
            part = stem.split('-')
            if ext.lower() not in ('.dds', '.png') or len(part) != 3:
                continue  # not a replacement, a mip level or a texture without a palette
            try:
                name = int(part[0], 16), int(part[1], 16), int(part[2], 16) & 0x3fff  # the format and the size
            except ValueError:
                continue
            files[name] = os.path.join(root, f)
    return files


def convert(job):
    """One pack file written under each identity; a message when it cannot be used."""
    from PIL import Image
    source, targets = job
    try:
        with Image.open(source) as opened:
            image = opened.convert('RGBA')
    except Exception as e:  # noqa: BLE001
        return '%s: %s' % (os.path.basename(source), e)
    for path, w, h, alpha in targets:
        factor = image.width // w
        if factor not in (1, 2, 4, 8) or image.size != (w * factor, h * factor):
            return '%s: %dx%d for a %dx%d texture' % (os.path.basename(source), image.width, image.height, w, h)
        out = image
        if image.getchannel('A').getextrema()[1] > alpha:
            out = image.copy()
            out.putalpha(image.getchannel('A').point(lambda v, top=alpha: min(v, top)))
        out.save(path + '.part', 'PNG', compress_level=1)
        os.replace(path + '.part', path)
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('game')
    ap.add_argument('pack')
    ap.add_argument('out')
    ap.add_argument('--jobs', type=int, default=4)
    args = ap.parse_args()
    files = pack_files(args.pack)
    if not files:
        sys.exit('no PCSX2 replacement (<hash>-<hash>-<bits>.dds or .png) in %s' % args.pack)
    start, disc, jobs, messages = time.time(), {}, [], []
    os.makedirs(args.out, exist_ok=True)
    with ProcessPoolExecutor(args.jobs) as pool:
        for path, names, failures in pool.map(scan, textures.find_scps(args.game)):
            for name, found in names.items():
                disc.setdefault(name, set()).update(found)
            print('%-14s %5d textures%s' % (os.path.basename(path), len(names), ', %d unread' % failures if failures else ''), flush=True)
        kept, taken = 0, set()
        for name, source in sorted(files.items()):
            targets = []
            for ident, w, h, alpha in sorted(disc.get(name, ())):
                path = os.path.join(args.out, '%016x.png' % ident)
                if ident in taken:
                    continue
                taken.add(ident)
                if os.path.exists(path):
                    kept += 1
                else:
                    targets.append((path, w, h, alpha))
            if targets:
                jobs.append((source, targets))
        for i, message in enumerate(pool.map(convert, jobs, chunksize=8), 1):
            if message:
                messages.append(message)
            if i % 500 == 0:
                print('%d of %d converted (%.0f s)' % (i, len(jobs), time.time() - start), flush=True)
    absent = [f for n, f in sorted(files.items()) if n not in disc]
    for f in absent:
        print('not on the disc: ' + os.path.basename(f))
    for m in messages:
        print('refused: ' + m)
    print('%d of the pack\'s %d textures on the disc; %d of the disc\'s %d covered; %d written, %d kept, %d refused, %.0f s' % (
        len(files) - len(absent), len(files), sum(n in files for n in disc), len(disc),
        sum(len(t) for _, t in jobs) - len(messages), kept, len(messages), time.time() - start))


if __name__ == '__main__':
    main()
