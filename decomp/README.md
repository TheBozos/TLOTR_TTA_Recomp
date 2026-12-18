# TTA decompilation

The Third Age's own routines rewritten as readable C++, one at a time, each replacing the recompiled routine at its
guest address, then its state moved out of the 32 MB of emulated PS2 RAM into native structs. The goal is a full
native port: in the end the recompiled MIPS is no longer what runs. It is not about a bigger guest RAM
(`BOZO_EE_RAM_MB`), and nothing here may rely on the GS (see "GS" below).

This is not a matching decompilation (no attempt to rebuild SLUS_210.27 byte for byte): the code says what the game
does and behaves exactly like the original. The method and its core are Dark Cloud's (DC_Recomp, branch
`claude/decomp-a3a358`, `decomp/README.md`, which describes every rule here in detail), shared with TMB and VP2S.

1. **Routines.** Each routine ported to C++ (`TTA_ROUTINE`), bound by address over the recompiled one, and checked
   against it (below).
2. **Typed views.** C++ structs laid out like the game's data, placed over the guest's bytes while recompiled code
   still reads them there.
3. **Native state.** Once no recompiled code touches a piece of state, its storage leaves guest RAM for a native
   struct, in a save-state section. Never two live copies.

## Layout

| Path | What |
|---|---|
| `include/tta/decomp/guest.h` | Guest memory and pointers (`at`, `Ptr<T>`, `Vec4`, `Mat4`) and the calling convention (`Call`). |
| `include/tta/decomp/routine.h` | `TTA_ROUTINE(address, symbol, kind, result) { ... }` and `TTA_RESUMES`, `TTA_WAITS`, `TTA_REPLACED`, `TTA_PROBE`. |
| `include/tta/decomp/ps2float.h` | PS2 float arithmetic (BozoEngine's bit-exact `bozo::ps2f`): never the host's float unit. |
| `core/install.cpp` | Binds every routine at start-up (`runtime/tta_main.cpp` calls it after the port's own overrides); the modes and the differential check. |
| `src/*.cpp` | The game's routines, one file per subsystem. |
| `tools/ref.sh`, `tools/verify.sh`, `tools/ramhash.py` | The deterministic reference runs and their RAM hashes. |
| `tools/probes.py` | A probe build's list (local `src/probes_local.cpp`, not committed): every small function counted. |
| `tools/audit.py`, `tools/resumes.py` | Static checks against the generated originals (Dark Cloud's, being adapted). |

Every `.cpp` here is built into `tta-headless` and `tta` (CMakeLists.txt, `tta_decomp_sources`). The address in each
`TTA_ROUTINE` line, and its `TTA_RESUMES` labels, are read by `tools/tta_overrides_list.py`, which makes them overrides
of the generated code, so every call to them, direct or indirect, reaches the decompiled routine.

SLUS_210.27 is stripped: about 360 functions are named (`recomp/tta_symbols.txt`, matched against Dark Cloud's and
TMB's SDK code); the game's own routines get names here as they are understood, `fn_ADDRESS` until then.

## Modes

`TTA_DECOMP`:

- `none`: nothing bound: the plain recompiled game, the references' baseline.
- `off`: every routine bound, each calling its recompiled original (the binding alone must change nothing).
- `on` (the default): the decompiled routines run.
- `check`: at sampled calls both run on the same state; every difference in RAM, registers, HI/LO, FCR31, the return,
  the EE time charged, rand's sequence is reported (`[tta:decomp] MISMATCH`), and the run goes on from the original's
  outcome. Rolled back with the rest between the two sides: the engine's libraries' state (rand, heap, memory card, IOP
  heap, the disc's drive) and the port's save-state parts (the sound driver's, the 2D port's texture places).

`TTA_DECOMP_SKIP=a,b` / `TTA_DECOMP_ONLY=a,b` (symbol parts or 0x addresses) keep routines on their original or only
those decompiled, to bisect a difference; `TTA_DECOMP_TRACE`, `TTA_DECOMP_EVERY`, `TTA_DECOMP_OUTER`,
`TTA_DECOMP_REPORTS`, `TTA_DECOMP_CALLS` and `TTA_DECOMP_PROBES=<file>` as in Dark Cloud's README.

## Verifying

A routine counts as done when, on every reference: `none` and `on` end with the same masked RAM hash, and `check`
reports 0 failures. `decomp/tools/verify.sh <build>/tta-headless.exe [tag]` runs them all (`TTA_VERIFY_MODES="none on
check"` adds the baseline). Run it through the bench lock (`scripts/bench_run.sh --alone`): it starts five games at
once.

| Reference | From | Frames | `ram` (baseline) | `masked` |
|---|---|---|---|---|
| f | the forest state, no pad | 15,800 | bc172b0899ac37be | 3247992a98514c1f |
| b1 | the first battle, attacking | 6,800 | f2d11f8d742b4561 | 7d9e2c8628d473ed |
| hd | the forest, warped to Helm's Deep, a battle | 20,400 | c637a8f306c6c788 | afc832d81b29084e |
| p | the forest, the pause menu | 15,300 | d803a811a23e54a7 | b81379fb65a6bcb5 |
| boot | power-on, the logos | 2,400 | fc17e190a612e424 | 857b3f9e2bbc51b4 |

(The states are local, `build/states`, never in the repo.)

A check run's own end hash may differ from `none`: its decompiled side runs a routine's callees too, and where they
reach the 3D port's native draw hooks (`fn_1b2828` -> `fn_1b2858` -> 0x1b1b18, 0x1b24a8), the hooks' host state is
not taken back. What counts there is 0 failures; `on` must still equal `none`.

### Binding must not move time

Every call to a bound routine is an override call. On BozoEngine 0.7.63, `FreeHost::libraryCall` runs the host's
watchdog on each one, and TTA sets `advanceLibrariesWhileStalled` (its sound driver must answer before the first frame
ends). While no frame ends (a load), the watchdog advances the sound libraries from whichever call comes first, at
quarter-field spacing. Binding a routine that a load calls therefore moves when the sound advances, and with it the
run. On `hd`, `off` (the original run through the override) already differed from `none` by 20 bytes, and binding just
`fn_139f98` (`v0 = a0`) was enough.

The fix is in the engine: `port::Registry::registerRoutine`, an override that stands for the game's own code, which the
host calls without the watchdog. `install.cpp` uses it whenever the engine has it (a `requires` check), else
`registerFunction`. With it, `none`, `off` and `on` end identical on `hd`. Until TTA pins an engine that has it,
`TTA_DECOMP_UNBIND=a,b,...` leaves routines unbound, to find a binding that moves a run by itself.

## GS

BozoEngine has no GS, VU1, VIF, GIF or DMA model: the port draws natively. What in TTA still leans on GS-era data, to
be replaced as the routines around it are decompiled:

- `runtime/tta_2d.cpp`: textures are found by where the game put them in GS memory (`g_placed`, keyed by the TBP and
  PSM the game's texture group records and its upload calls carry). No GS memory exists; the keys are the game's own
  GS addresses, used as identities.
- `runtime/tta_3d.cpp` reads GS register values the game writes into its draw-state buffer (FRAME_1's FBP at DS+0x150,
  ZBUF_1, SCISSOR_1, XYOFFSET_1) to tell the frame from its render targets and set the native draw state.
- `runtime/tta_3d.cpp` `dmaTag` (the override at 0x2163c8, where the game appends to its frame's DMA chain): during
  the glow pass it reads the GS register writes in the appended blocks (ZBUF_1, ALPHA_1, TEST_1, TEX0_1, as A+D
  pairs) to set the native glow's state.

## Next

The probe build counts calls; the hottest small leaves go first, then whole subsystems top-down.

Done: 176 routines (167 leaves in `src/leaves*.cpp`, 9 that call others in `src/calls.cpp`), from the probe counts (1,924 routines reached by `f`, `b1` and `p`; 599 of them
leaves). Among them, the game's random-number generator (`fn_1ba9c8`, a lagged Fibonacci over 20 words) and the VU1
packet head `fn_21d898` (VIF codes in guest memory; nothing reaches a GS register).
