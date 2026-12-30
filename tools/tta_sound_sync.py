#!/usr/bin/env python3
"""How far a run's sound is from its picture, against another run (TTA_SOUND_SYNC=<prefix> writes both).

    tta_sound_sync.py <reference prefix> <run prefix> [window seconds] [--movies]

The reference is a TTA_DETERMINISTIC run (the console's own timing: nothing skipped, nothing shortened). Its sound is
searched for in the run's, window by window, and its camera cuts in the run's camera
(--movies: the movies' pictures by number instead). Where both are found, the
difference is how much the voices moved against the picture: positive, the sound is ahead of the picture.
"""
import sys
import numpy as np


def load(prefix):
    pcm = np.fromfile(prefix + ".pcm", np.int16).reshape(-1, 2).astype(np.float32).mean(1)
    lines = np.loadtxt(prefix + ".txt")
    # One line a game frame: its last (a stall gives its sound out in several).
    last = np.append(lines[1:, 0] != lines[:-1, 0], True)
    return pcm, lines[last]


def main():
    movie = "--movies" in sys.argv
    if movie:
        sys.argv.remove("--movies")
    ref, a = load(sys.argv[1])
    run, b = load(sys.argv[2])
    size = int(float(sys.argv[3]) * 48000) if len(sys.argv) > 3 else 48000
    n = 1 << int(np.ceil(np.log2(len(run) + size)))
    spectrum = np.fft.rfft(run, n)
    power = np.concatenate([[0], np.cumsum(run.astype(np.float64) ** 2)])
    cam_a, cam_b = a[:, 3:19], b[:, 3:19]
    scale = np.abs(cam_a).mean(0) + 1e-6
    moves = np.abs((cam_a[1:] - cam_a[:-1]) / scale).mean(1)
    cuts = [i + 1 for i in np.nonzero(moves > 0.3)[0]]
    if movie:  # every 90th picture of the movies, in place of the cuts (a movie's count starts again from 0)
        cuts = [i for i in range(1, len(a)) if a[i, 19] // 90 > a[i - 1, 19] // 90]
        reel_a, reel_b = (np.cumsum(np.append(False, m[1:, 19] < m[:-1, 19])) for m in (a, b))
    for i in cuts:
        s = int(a[i, 1])  # the reference's sound when the new shot is on the screen
        if movie:
            distance = np.where((reel_b == reel_a[i]) & (b[:, 19] >= a[i, 19]), 0.0, 1.0)
            distance[np.argmax(distance == 0.0) + 1:] = 1.0
        else:
            distance = np.abs((cam_b - cam_a[i]) / scale).mean(1)
        near = np.nonzero(distance < 0.02)[0]
        if not len(near):
            print(f"frame {int(a[i, 0])}: cut at {s / 48000:6.2f} s, not in the run")
            continue
        j = near[0] if len(near) == 1 else near[np.abs(b[near, 0] - a[i, 0]).argmin()]
        while j and distance[j - 1] < 0.02:
            j -= 1
        best = None
        for start in range(s - size, s + size // 2, size // 4):  # the sound around the cut
            if start < 0 or start + size > len(ref):
                continue
            piece = ref[start:start + size]
            energy = float((piece.astype(np.float64) ** 2).sum())
            if energy < size * 400:
                continue
            c = np.fft.irfft(spectrum * np.conj(np.fft.rfft(piece, n)), n)[:len(run) - size]
            score = c / np.sqrt(np.maximum(power[size:size + len(c)] - power[:len(c)], 1.0) * energy)
            r = int(score.argmax())
            if best is None or score[r] > best[0]:
                best = (score[r], r - start)
        if best is None or best[0] < 0.6:
            print(f"frame {int(a[i, 0])}: cut at {s / 48000:6.2f} s, its sound not found")
            continue
        ahead = b[j, 1] - (s + best[1])
        print(f"frame {int(a[i, 0])}: cut at {s / 48000:6.2f} s, in the run's frame {int(b[j, 0])}; the sound is "
              f"{ahead / 48:+7.1f} ms ahead ({best[0]:.2f})")


if __name__ == "__main__":
    main()
