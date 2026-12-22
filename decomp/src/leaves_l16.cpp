// Small leaf routines, batch l16. Not named yet where the subsystem is not understood: fn_ADDRESS. Same rules as
// leaves.cpp: each does exactly what the original does to memory and to every register it writes, temporaries
// included. Written close to the original's instruction order (its branches as gotos) so that every register, flag and
// memory access matches; the FPU, VU0, MMI and unaligned work goes through the engine's helpers (bozo/recomp.h), as
// the recompiled code does.
//
// Skipped:
//   0x1bb248  reads the COP0 Count register (bozo_cop0_read).
//   0x1bb420  runs VU0 microprograms (bozo_vu0_callms).
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12, t5 = 13, sp = 29;
    inline int64_t l16Sgn(uint64_t v) { return static_cast<int64_t>(v); }
}

// strcmp(a0, a1): the byte difference at the first mismatch, 8 or 16 bytes at a time (ldl/ldr or ld, and pceqb for the
// terminator) where it can.
TTA_ROUTINE(0x2717f0, "fn_2717f0", leaf, v0)
{
    switch (call.from)
    {
    case 0x271844: goto L_271844;
    case 0x2718c4: goto L_2718c4;
    case 0x27187c: goto L_27187c;
    case 0x2718f8: goto L_2718f8;
    case 0x271880: goto L_271880;
    default: break;
    }
    call.r(a2) = call.r(a0) | call.r(a1);
    call.r(a2) = call.r(a2) & 0x7ull;
    { const bool c = 0ull == call.r(a2); call.r(v0) = call.load<uint8_t>(call.w(a0)); if (c) { goto L_2718f0; } }
    { const bool c = call.r(v0) == 0ull; call.r(v1) = call.load<uint8_t>(call.w(a1)); if (c) { goto L_2718e0; } }
    { const bool c = call.r(v0) != call.r(v1); call.r(t0) = call.load<uint8_t>((call.w(a0) + 0x1u)); if (c) { goto L_2718e0; } }
    { const bool c = call.r(t0) == 0ull; call.r(t1) = call.load<uint8_t>((call.w(a1) + 0x1u)); if (c) { goto L_2718e8; } }
    { const bool c = call.r(t0) != call.r(t1); call.r(v0) = call.load<uint8_t>((call.w(a0) + 0x2u)); if (c) { goto L_2718e8; } }
    { const bool c = call.r(v0) == 0ull; call.r(v1) = call.load<uint8_t>((call.w(a1) + 0x2u)); if (c) { goto L_2718e0; } }
    { const bool c = call.r(v0) != call.r(v1); call.r(t0) = call.load<uint8_t>((call.w(a0) + 0x3u)); if (c) { goto L_2718e0; } }
    { const bool c = call.r(t0) == 0ull; call.r(t1) = call.load<uint8_t>((call.w(a1) + 0x3u)); if (c) { goto L_2718e8; } }
    { const bool c = call.r(t0) != call.r(t1); call.r(a0) = Call::sx(call.w(a0) + 0x4u); if (c) { goto L_2718e8; } }
    call.r(a1) = Call::sx(call.w(a1) + 0x4u);
L_271844:;
    call.r(t0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a0), call.r(t0));
    call.r(t0) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x7u), call.r(t0));
    call.r(t1) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1), call.r(t1));
    call.ctx->r[t2] = bozo::mmi::pceqb(call.ctx->r[t0], call.ctx->r[0]);
    call.r(t1) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x7u), call.r(t1));
    { const bool c = call.r(t2) != 0ull; if (c) { goto L_27187c; } }
    call.r(a0) = Call::sx(call.w(a0) + 0x8u);
    { const bool c = call.r(t0) == call.r(t1); call.r(a1) = Call::sx(call.w(a1) + 0x8u); if (c) { if (call.checkpoint(32, 0x271844u)) return; goto L_271844; } }
    call.r(v0) = call.load<uint8_t>((call.w(a0) + 0xfffffff8u));
    call.r(a0) = Call::sx(call.w(a0) + 0xfffffff8u);
    call.r(a1) = Call::sx(call.w(a1) + 0xfffffff8u); goto L_271880;
L_27187c:;
    call.r(v0) = call.load<uint8_t>(call.w(a0));
L_271880:;
    { const bool c = call.r(v0) == 0ull; call.r(v1) = call.load<uint8_t>(call.w(a1)); if (c) { goto L_2718e0; } }
    { const bool c = call.r(v0) != call.r(v1); call.r(t0) = call.load<uint8_t>((call.w(a0) + 0x1u)); if (c) { goto L_2718e0; } }
    { const bool c = call.r(t0) == 0ull; call.r(t1) = call.load<uint8_t>((call.w(a1) + 0x1u)); if (c) { goto L_2718e8; } }
    { const bool c = call.r(t0) != call.r(t1); call.r(v0) = call.load<uint8_t>((call.w(a0) + 0x2u)); if (c) { goto L_2718e8; } }
    { const bool c = call.r(v0) == 0ull; call.r(v1) = call.load<uint8_t>((call.w(a1) + 0x2u)); if (c) { goto L_2718e0; } }
    { const bool c = call.r(v0) != call.r(v1); call.r(t0) = call.load<uint8_t>((call.w(a0) + 0x3u)); if (c) { goto L_2718e0; } }
    { const bool c = call.r(t0) == 0ull; call.r(t1) = call.load<uint8_t>((call.w(a1) + 0x3u)); if (c) { goto L_2718e8; } }
    { const bool c = call.r(t0) != call.r(t1); call.r(v0) = call.load<uint8_t>((call.w(a0) + 0x4u)); if (c) { goto L_2718e8; } }
L_2718c4:;
    { const bool c = call.r(v0) == 0ull; call.r(v1) = call.load<uint8_t>((call.w(a1) + 0x4u)); if (c) { goto L_2718e0; } }
    call.r(a0) = Call::sx(call.w(a0) + 0x1u);
    call.r(a1) = Call::sx(call.w(a1) + 0x1u);
    { const bool c = call.r(v0) == call.r(v1); if (c) { call.r(v0) = call.load<uint8_t>((call.w(a0) + 0x4u)); if (call.checkpoint(32, 0x2718c4u)) return; goto L_2718c4; } }
L_2718e0:;
    { call.r(v0) = Call::sx(call.w(v0) - call.w(v1)); return; }
L_2718e8:;
    { call.r(v0) = Call::sx(call.w(t0) - call.w(t1)); return; }
L_2718f0:;
    call.r(t0) = call.load<uint64_t>(call.w(a0));
    call.r(t1) = call.load<uint64_t>(call.w(a1));
L_2718f8:;
    call.r(t2) = call.load<uint64_t>((call.w(a0) + 0x8u));
    call.r(t3) = call.load<uint64_t>((call.w(a1) + 0x8u));
    call.ctx->r[t4] = bozo::mmi::pceqb(call.ctx->r[t0], call.ctx->r[0]);
    call.ctx->r[t5] = bozo::mmi::pceqb(call.ctx->r[t2], call.ctx->r[0]);
    { const bool c = call.r(t4) != 0ull; if (c) { if (call.checkpoint(32, 0x27187cu)) return; goto L_27187c; } }
    { const bool c = call.r(t0) != call.r(t1); call.r(t0) = call.load<uint64_t>((call.w(a0) + 0x10u)); if (c) { if (call.checkpoint(32, 0x27187cu)) return; goto L_27187c; } }
    { const bool c = call.r(t5) != 0ull; call.r(t1) = call.load<uint64_t>((call.w(a1) + 0x10u)); if (c) { goto L_27193c; } }
    call.r(a0) = Call::sx(call.w(a0) + 0x10u);
    { const bool c = call.r(t2) == call.r(t3); call.r(a1) = Call::sx(call.w(a1) + 0x10u); if (c) { if (call.checkpoint(32, 0x2718f8u)) return; goto L_2718f8; } }
    call.r(v0) = call.load<uint8_t>((call.w(a0) + 0xfffffff8u));
    call.r(a0) = Call::sx(call.w(a0) + 0xfffffff8u);
    call.r(a1) = Call::sx(call.w(a1) + 0xfffffff8u); if (call.checkpoint(32, 0x271880u)) return; goto L_271880;
L_27193c:;
    call.r(v0) = call.load<uint8_t>((call.w(a0) + 0x8u));
    call.r(a0) = Call::sx(call.w(a0) + 0x8u);
    call.r(a1) = Call::sx(call.w(a1) + 0x8u); if (call.checkpoint(32, 0x271880u)) return; goto L_271880;
}
TTA_RESUMES(0x2717f0, 0x271844, 0x2718c4, 0x27187c, 0x2718f8, 0x271880);

// Whether the point at a1 is inside a volume a0 by its kind (+0x10): 0 a sphere (centre +0x20, squared radius +0x30), 2
// a box (centre +0x70, axes +0x40..+0x60, half extents +0x20..+0x28); 0 for the other kinds.
TTA_ROUTINE(0x1b5760, "fn_1b5760", leaf, v0)
{
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x10u)));
    call.r(v0) = Call::sx(0x1u);
    { const bool c = call.r(v1) == call.r(v0); call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u); if (c) { goto L_1b58a8; } }
    call.r(v0) = l16Sgn(call.r(v1)) < 2ll ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; call.r(v0) = Call::sx(0x2u); if (c) { goto L_1b578c; } }
    { const bool c = call.r(v1) == 0ull; call.r(v0) = 0ull; if (c) { goto L_1b579c; } }
    goto L_1b58ac;
L_1b578c:;
    { const bool c = call.r(v1) == call.r(v0); call.r(v0) = 0ull; if (c) { goto L_1b57e0; } }
    goto L_1b58ac;
L_1b579c:;
    call.r(v0) = Call::sx(call.w(a0) + 0x20u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->vu0_vf[10]);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[31], call.ctx->vu0_vf[0], bozo::vu0::bc(call.ctx->vu0_vf[0], 3), 8);
    bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_vf[10], call.ctx->vu0_vf[9], 14);
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_vf[10], call.ctx->vu0_vf[10], 14);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, call.ctx->vu0_vf[10], bozo::vu0::bc(call.ctx->vu0_vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_acc, call.ctx->vu0_vf[31], bozo::vu0::bc(call.ctx->vu0_vf[10], 2), 8);
    std::memcpy(&call.ctx->r[t0], &call.ctx->vu0_vf[10], 16);
    call.fbits(1) = call.w(t0);
    call.fbits(0) = call.load<uint32_t>((call.w(v0) + 0x10u));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); call.r(v0) = Call::sx(0x1u); if (c) { goto L_1b58a8; } }
    goto L_1b58ac;
L_1b57e0:;
    call.r(a2) = Call::sx(call.w(a0) + 0x20u);
    call.r(v0) = Call::sx(call.w(a0) + 0x70u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->vu0_vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[11]);
    bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[11], call.ctx->vu0_vf[9], call.ctx->vu0_vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[11]);
    call.r(v1) = Call::sx(call.w(a0) + 0x40u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &call.ctx->vu0_vf[10]);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[31], call.ctx->vu0_vf[0], bozo::vu0::bc(call.ctx->vu0_vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_vf[9], call.ctx->vu0_vf[10], 15);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, call.ctx->vu0_vf[10], bozo::vu0::bc(call.ctx->vu0_vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_acc, call.ctx->vu0_vf[31], bozo::vu0::bc(call.ctx->vu0_vf[10], 2), 8);
    std::memcpy(&call.ctx->r[t0], &call.ctx->vu0_vf[10], 16);
    call.fbits(0) = call.w(t0);
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    call.fbits(1) = call.load<uint32_t>((call.w(a0) + 0x20u));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); call.r(v0) = Call::sx(call.w(a0) + 0x50u); if (c) { goto L_1b58a8; } }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->vu0_vf[10]);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[31], call.ctx->vu0_vf[0], bozo::vu0::bc(call.ctx->vu0_vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_vf[9], call.ctx->vu0_vf[10], 15);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, call.ctx->vu0_vf[10], bozo::vu0::bc(call.ctx->vu0_vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_acc, call.ctx->vu0_vf[31], bozo::vu0::bc(call.ctx->vu0_vf[10], 2), 8);
    std::memcpy(&call.ctx->r[t0], &call.ctx->vu0_vf[10], 16);
    call.fbits(0) = call.w(t0);
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    call.fbits(1) = call.load<uint32_t>((call.w(a2) + 0x4u));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); call.r(v0) = Call::sx(call.w(a0) + 0x60u); if (c) { goto L_1b58a8; } }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->vu0_vf[10]);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[31], call.ctx->vu0_vf[0], bozo::vu0::bc(call.ctx->vu0_vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_vf[9], call.ctx->vu0_vf[10], 15);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, call.ctx->vu0_vf[10], bozo::vu0::bc(call.ctx->vu0_vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_acc, call.ctx->vu0_vf[31], bozo::vu0::bc(call.ctx->vu0_vf[10], 2), 8);
    std::memcpy(&call.ctx->r[t0], &call.ctx->vu0_vf[10], 16);
    call.fbits(0) = call.w(t0);
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    call.fbits(1) = call.load<uint32_t>((call.w(a2) + 0x8u));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); call.r(v0) = Call::sx(0x1u); if (c) { goto L_1b58ac; } }
L_1b58a8:;
    call.r(v0) = 0ull;
L_1b58ac:;
    { call.r(sp) = Call::sx(call.w(sp) + 0x10u); return; }
}

// Writes the 4-byte head 03 03 68 00 at a0, then copies 0x64 bytes from a1 to a0 + 4 (unaligned or by doublewords);
// returns 0x68.
TTA_ROUTINE(0x1e1958, "fn_1e1958", leaf, v0)
{
    switch (call.from)
    {
    case 0x1e19a0: goto L_1e19a0;
    case 0x1e19f4: goto L_1e19f4;
    default: break;
    }
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.r(v0) = Call::sx(0x68u);
    call.r(v1) = Call::sx(0x303u);
    call.store<uint16_t>((call.w(sp) + 0x2u), static_cast<uint16_t>(call.w(v0)));
    call.store<uint16_t>(call.w(sp), static_cast<uint16_t>(call.w(v1)));
    call.r(a2) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(sp))));
    call.r(a3) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(sp) + 0x1u))));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(a2)));
    call.r(v1) = Call::sx(call.w(a0) + 0x4u);
    call.r(v0) = call.r(a1) | call.r(v1);
    call.store<uint8_t>((call.w(a0) + 0x1u), static_cast<uint8_t>(call.w(a3)));
    call.r(v0) = call.r(v0) & 0x7ull;
    call.r(a2) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(sp) + 0x2u))));
    call.r(a3) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(sp) + 0x3u))));
    call.store<uint8_t>((call.w(a0) + 0x2u), static_cast<uint8_t>(call.w(a2)));
    call.store<uint8_t>((call.w(a0) + 0x3u), static_cast<uint8_t>(call.w(a3)));
    { const bool c = call.r(v0) == 0ull; call.r(v0) = Call::sx(call.w(a1) + 0x60u); if (c) { goto L_1e19f4; } }
L_1e19a0:;
    call.r(a0) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x7u), call.r(a0));
    call.r(a0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1), call.r(a0));
    call.r(a2) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(a1) + 0xfu), call.r(a2));
    call.r(a2) = bozo::ldr(call.ram, call.ctx, call.rt, (call.w(a1) + 0x8u), call.r(a2));
    call.r(a3) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x17u), call.r(a3));
    call.r(a3) = bozo::ldr(call.ram, call.ctx, call.rt, (call.w(a1) + 0x10u), call.r(a3));
    call.r(t0) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x1fu), call.r(t0));
    call.r(t0) = bozo::ldr(call.ram, call.ctx, call.rt, (call.w(a1) + 0x18u), call.r(t0));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(v1) + 0x7u), call.r(a0));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(v1), call.r(a0));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(v1) + 0xfu), call.r(a2));
    bozo::sdr(call.ram, call.ctx, call.rt, (call.w(v1) + 0x8u), call.r(a2));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(v1) + 0x17u), call.r(a3));
    bozo::sdr(call.ram, call.ctx, call.rt, (call.w(v1) + 0x10u), call.r(a3));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(v1) + 0x1fu), call.r(t0));
    bozo::sdr(call.ram, call.ctx, call.rt, (call.w(v1) + 0x18u), call.r(t0));
    call.r(a1) = Call::sx(call.w(a1) + 0x20u);
    { const bool c = call.r(a1) != call.r(v0); call.r(v1) = Call::sx(call.w(v1) + 0x20u); if (c) { if (call.checkpoint(32, 0x1e19a0u)) return; goto L_1e19a0; } }
    goto L_1e1a20;
L_1e19f4:;
    call.r(t1) = call.load<uint64_t>(call.w(a1));
    call.r(a0) = call.load<uint64_t>((call.w(a1) + 0x8u));
    call.r(a2) = call.load<uint64_t>((call.w(a1) + 0x10u));
    call.r(a3) = call.load<uint64_t>((call.w(a1) + 0x18u));
    call.store<uint64_t>(call.w(v1), call.r(t1));
    call.store<uint64_t>((call.w(v1) + 0x8u), call.r(a0));
    call.store<uint64_t>((call.w(v1) + 0x10u), call.r(a2));
    call.store<uint64_t>((call.w(v1) + 0x18u), call.r(a3));
    call.r(a1) = Call::sx(call.w(a1) + 0x20u);
    { const bool c = call.r(a1) != call.r(v0); call.r(v1) = Call::sx(call.w(v1) + 0x20u); if (c) { if (call.checkpoint(32, 0x1e19f4u)) return; goto L_1e19f4; } }
L_1e1a20:;
    call.r(t0) = bozo::lwl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x3u), call.r(t0));
    call.r(t0) = bozo::lwr(call.ram, call.ctx, call.rt, call.w(a1), call.r(t0));
    bozo::swl(call.ram, call.ctx, call.rt, (call.w(v1) + 0x3u), call.r(t0));
    call.r(v0) = Call::sx(0x68u);
    bozo::swr(call.ram, call.ctx, call.rt, call.w(v1), call.r(t0));
    { call.r(sp) = Call::sx(call.w(sp) + 0x10u); return; }
}
TTA_RESUMES(0x1e1958, 0x1e19a0, 0x1e19f4);

// Normalizes the vector at a1 into a0 + 0x40 (xyz); one shorter than 0.0001 is scaled by 10000 first.
TTA_ROUTINE(0x1a0a40, "fn_1a0a40", leaf, none)
{
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->vu0_vf[3]);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[2], call.ctx->vu0_vf[0], bozo::vu0::bc(call.ctx->vu0_vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[1], call.ctx->vu0_vf[3], call.ctx->vu0_vf[3], 14);
    call.r(at) = 0x38d10000ull;
    call.r(at) = call.r(at) | 0xb717ull;
    call.fbits(1) = call.w(at);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, call.ctx->vu0_vf[1], bozo::vu0::bc(call.ctx->vu0_vf[1], 1), 8);
    bozo::vu0::madd(call.ctx, call.ctx->vu0_vf[1], call.ctx->vu0_acc, call.ctx->vu0_vf[2], bozo::vu0::bc(call.ctx->vu0_vf[1], 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::sqrt(call.ctx, call.ctx->vu0_vf[1].u[0]);
    /* vwaitq: Q is ready at once */
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[1], call.ctx->vu0_vf[0], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 8);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x40u), &call.ctx->vu0_vf[3]);
    std::memcpy(&call.ctx->r[v0], &call.ctx->vu0_vf[1], 16);
    call.fbits(0) = call.w(v0);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x40u), &call.ctx->vu0_vf[1]); goto L_1a0ac8; } }
    call.r(at) = 0x461c0000ull;
    call.r(at) = call.r(at) | 0x4000ull;
    call.fbits(0) = call.w(at);
    call.fbits(1) = call.load<uint32_t>((call.w(a0) + 0x40u));
    call.fbits(2) = call.load<uint32_t>((call.w(a0) + 0x44u));
    call.fbits(3) = call.load<uint32_t>((call.w(a0) + 0x48u));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(0));
    call.fbits(2) = bozo::fmul(call.ctx, call.fbits(2), call.fbits(0));
    call.fbits(3) = bozo::fmul(call.ctx, call.fbits(3), call.fbits(0));
    call.store<uint32_t>((call.w(a0) + 0x40u), call.fbits(1));
    call.store<uint32_t>((call.w(a0) + 0x44u), call.fbits(2));
    call.store<uint32_t>((call.w(a0) + 0x48u), call.fbits(3));
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x40u), &call.ctx->vu0_vf[1]);
L_1a0ac8:;
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[3], call.ctx->vu0_vf[1], call.ctx->vu0_vf[1], 14);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[2], call.ctx->vu0_vf[0], bozo::vu0::bc(call.ctx->vu0_vf[0], 3), 8);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, call.ctx->vu0_vf[3], bozo::vu0::bc(call.ctx->vu0_vf[3], 1), 8);
    bozo::vu0::madd(call.ctx, call.ctx->vu0_vf[3], call.ctx->vu0_acc, call.ctx->vu0_vf[2], bozo::vu0::bc(call.ctx->vu0_vf[3], 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, call.ctx->vu0_vf[0].u[3], call.ctx->vu0_vf[3].u[0]);
    /* vwaitq: Q is ready at once */
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[1], call.ctx->vu0_vf[1], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
    /* vnop */
    /* vnop */
    { bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x40u), &call.ctx->vu0_vf[1]); return; }
}

// When f13 > 0 and the record at +0x60C has its byte +0xC set: normalizes the vector at a1 in place (zeroed when its
// length is below 2^-30), and when it was not zero clears the byte, sets the record's +0x10 to 0 and +0x14 to f12, and
// copies the vector to its +0x30.
TTA_ROUTINE(0x131d88, "fn_131d88", leaf, none)
{
    call.fbits(2) = 0u;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(13), call.fbits(2)));
    { const bool c = bozo::fcond(call.ctx); if (c) { goto L_131e44; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x60cu)));
    call.r(v1) = call.load<uint8_t>((call.w(v0) + 0xcu));
    { const bool c = call.r(v1) == 0ull; if (c) { goto L_131e44; } }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->vu0_vf[11]);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[12], call.ctx->vu0_vf[0], bozo::vu0::bc(call.ctx->vu0_vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_vf[9], call.ctx->vu0_vf[9], 14);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, call.ctx->vu0_vf[10], bozo::vu0::bc(call.ctx->vu0_vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_acc, call.ctx->vu0_vf[12], bozo::vu0::bc(call.ctx->vu0_vf[10], 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, call.ctx->vu0_vf[0].u[3], call.ctx->vu0_vf[10].u[0]);
    std::memcpy(&call.ctx->r[t0], &call.ctx->vu0_vf[10], 16);
    call.fbits(1) = call.w(t0);
    call.fbits(1) = bozo::fsqrt(call.ctx, call.fbits(1));
    /* vwaitq: Q is ready at once */
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[11], call.ctx->vu0_vf[9], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->vu0_vf[11]);
    call.r(at) = 0x30800000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_131e08; } }
    call.store<uint64_t>(call.w(a1), 0ull);
    call.store<uint32_t>((call.w(a1) + 0x8u), 0u);
L_131e08:;
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(2)));
    { const bool c = bozo::fcond(call.ctx); if (c) { goto L_131e44; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x60cu)));
    call.store<uint8_t>((call.w(v0) + 0xcu), uint8_t(0));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x60cu)));
    call.store<uint32_t>((call.w(v1) + 0x10u), call.fbits(2));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x60cu)));
    call.store<uint32_t>((call.w(v0) + 0x14u), call.fbits(12));
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x60cu)));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x8u)));
    call.r(v1) = call.load<uint64_t>(call.w(a1));
    call.store<uint32_t>((call.w(a0) + 0x38u), call.w(v0));
    call.store<uint64_t>((call.w(a0) + 0x30u), call.r(v1));
L_131e44:;
    { return; }
}

// The ratio of two unsigned counts as a float, entry (a0 & 0xFF) of the 0x28-byte table at 0x36AFF8: +4 over +8, or 1.0
// when +8 is 0.
TTA_ROUTINE(0x1c7608, "fn_1c7608", leaf, f0)
{
    call.r(v0) = Call::sx(0x28u);
    call.r(a0) = call.r(a0) & 0xffull;
    call.r(a1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v0));
    call.r(v1) = 0x370000ull;
    call.r(a2) = Call::sx(call.w(v1) + 0xffffaff8u);
    call.r(a3) = call.r(v1);
    call.r(v0) = Call::sx(call.w(a2) + call.w(a1));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x8u)));
    { const bool c = call.r(v1) == 0ull; if (c) { goto L_1c76c4; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x4u)));
    { const bool c = l16Sgn(call.r(v0)) < 0; call.r(v1) = Call::sx(call.w(v0) >> 1); if (c) { goto L_1c7650; } }
    call.fbits(1) = call.w(v0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.r(v0) = Call::sx(0x28u); goto L_1c766c;
L_1c7650:;
    call.r(v0) = call.r(v0) & 0x1ull;
    call.r(v0) = call.r(v0) | call.r(v1);
    call.fbits(1) = call.w(v0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(1));
    call.r(v0) = Call::sx(0x28u);
L_1c766c:;
    call.r(v1) = Call::sx(call.w(a3) + 0xffffaff8u);
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x8u)));
    { const bool c = l16Sgn(call.r(v0)) < 0; call.r(v1) = Call::sx(call.w(v0) >> 1); if (c) { goto L_1c7698; } }
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    goto L_1c76b0;
L_1c7698:;
    call.r(v0) = call.r(v0) & 0x1ull;
    call.r(v0) = call.r(v0) | call.r(v1);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(0));
L_1c76b0:;
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(1), call.fbits(0));
    { return; }
L_1c76c4:;
    call.r(at) = 0x3f800000ull;
    call.fbits(0) = call.w(at);
    { return; }
}

// The node of the list at *0x3782B4 (next at +0, key at +0x10) whose 128-bit key equals the one at a0; null if none.
TTA_ROUTINE(0x24b8f8, "fn_24b8f8", leaf, v0)
{
    switch (call.from)
    {
    case 0x24b918: goto L_24b918;
    default: break;
    }
    { const bool c = call.r(a0) == 0ull; call.r(v0) = 0x380000ull; if (c) { goto L_24b96c; } }
    call.r(a2) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xffff82b4u)));
    { const bool c = call.r(a2) == 0ull; call.r(t1) = Call::sx(0x1u); if (c) { goto L_24b96c; } }
    call.r(a3) = call.load<uint64_t>(call.w(a0));
    call.r(t0) = Call::sx(0xffffffffu);
    call.r(v1) = call.load<uint64_t>((call.w(a2) + 0x10u));
L_24b918:;
    { const bool c = call.r(a3) != call.r(v1); call.r(v0) = Call::sx(call.w(a2) + 0x10u); if (c) { goto L_24b948; } }
    call.r(a1) = call.load<uint64_t>((call.w(v0) + 0x8u));
    call.r(v1) = call.load<uint64_t>((call.w(a0) + 0x8u));
    call.r(v0) = call.r(v1) < call.r(a1) ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; call.r(v0) = call.r(a1) < call.r(v1) ? 1u : 0u; if (c) { goto L_24b93c; } }
    call.r(v1) = Call::sx(0xffffffffu); goto L_24b954;
L_24b93c:;
    call.r(v1) = call.r(t1);
    if (call.r(v0) == 0) call.r(v1) = 0ull; goto L_24b954;
L_24b948:;
    call.r(v0) = call.r(a3) < call.r(v1) ? 1u : 0u;
    call.r(v1) = Call::sx(0x1u);
    if (call.r(v0) != 0) call.r(v1) = call.r(t0);
L_24b954:;
    { const bool c = call.r(v1) != 0ull; if (c) { call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a2))); goto L_24b964; } }
    { call.r(v0) = call.r(a2); return; }
L_24b964:;
    { const bool c = call.r(a2) != 0ull; if (c) { call.r(v1) = call.load<uint64_t>((call.w(a2) + 0x10u)); if (call.checkpoint(32, 0x24b918u)) return; goto L_24b918; } }
L_24b96c:;
    { call.r(v0) = 0ull; return; }
}
TTA_RESUMES(0x24b8f8, 0x24b918);

// Follows a ring of 12-byte entries (key +0xC, next index +0x14) from the index at +4 for key a1; its index, or -1
// (also for an empty table, count at +0).
TTA_ROUTINE(0x17d4f0, "fn_17d4f0", leaf, v0)
{
    switch (call.from)
    {
    case 0x17d510: goto L_17d510;
    default: break;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    { const bool c = l16Sgn(call.r(v0)) <= 0; call.r(a3) = Call::sx(call.w(a0) + 0x14u); if (c) { goto L_17d548; } }
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x4u)));
    call.r(t1) = Call::sx(call.w(a0) + 0xcu);
    call.r(a2) = Call::sx(0xcu);
    call.r(a0) = call.r(v1);
    call.r(v0) = call.r(v1) < 0x10ull ? 1u : 0u;
L_17d510:;
    { const bool c = call.r(v0) != 0ull; call.r(t0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(a2)); if (c) { goto L_17d520; } }
    call.r(v0) = 0ull; goto L_17d528;
L_17d520:;
    call.r(v0) = Call::sx(call.w(t0) + call.w(t1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v0)));
L_17d528:;
    { const bool c = call.r(v0) != call.r(a1); call.r(t0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(a2)); if (c) { goto L_17d538; } }
    { call.r(v0) = call.r(v1); return; }
L_17d538:;
    call.r(v0) = Call::sx(call.w(t0) + call.w(a3));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0)));
    { const bool c = call.r(v1) != call.r(a0); call.r(v0) = call.r(v1) < 0x10ull ? 1u : 0u; if (c) { if (call.checkpoint(32, 0x17d510u)) return; goto L_17d510; } }
L_17d548:;
    { call.r(v0) = Call::sx(0xffffffffu); return; }
}
TTA_RESUMES(0x17d4f0, 0x17d510);

// Sets up a record at a0: the vector at a1 to +0, the vector at a2 to +0x20, their sum (xyz) to +0x10, a3 to +0x30, and
// clears +0x34, +0x38, +0x40 and the byte +0x3C.
TTA_ROUTINE(0x155120, "fn_155120", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x8u)));
    call.r(t0) = Call::sx(call.w(a0) + 0x20u);
    call.r(v1) = call.load<uint64_t>(call.w(a1));
    call.store<uint32_t>((call.w(a0) + 0x8u), call.w(v0));
    call.r(a1) = Call::sx(call.w(a0) + 0x10u);
    call.store<uint64_t>(call.w(a0), call.r(v1));
    call.r(v0) = call.load<uint64_t>(call.w(a2));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a2) + 0x8u)));
    call.store<uint64_t>((call.w(a0) + 0x20u), call.r(v0));
    call.store<uint32_t>((call.w(t0) + 0x8u), call.w(v1));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(t0), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &call.ctx->vu0_vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->vu0_vf[11]);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[11], call.ctx->vu0_vf[9], call.ctx->vu0_vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->vu0_vf[11]);
    call.store<uint32_t>((call.w(a0) + 0x30u), call.w(a3));
    call.store<uint8_t>((call.w(a0) + 0x3cu), uint8_t(0));
    call.store<uint32_t>((call.w(a0) + 0x34u), 0u);
    call.store<uint32_t>((call.w(a0) + 0x38u), 0u);
    { call.store<uint32_t>((call.w(a0) + 0x40u), 0u); return; }
}

// The float at a0 + 0x2DF4 over the float at a1 + 0xA0, clamped to [0, 1]; 0 when the divisor is not above 2^-23.
TTA_ROUTINE(0x153918, "fn_153918", leaf, f0)
{
    call.fbits(1) = call.load<uint32_t>((call.w(a1) + 0xa0u));
    call.r(at) = 0x34000000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_15394c; } }
    call.fbits(0) = call.load<uint32_t>((call.w(a0) + 0x2df4u));
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(1));
    goto L_153950;
L_15394c:;
    call.fbits(0) = 0u;
L_153950:;
    call.fbits(1) = 0u;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); if (c) { goto L_153988; } }
    call.r(at) = 0x3f800000ull;
    call.fbits(2) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(2), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); call.fbits(1) = call.fbits(0); if (c) { goto L_153988; } }
    call.fbits(1) = call.fbits(2);
L_153988:;
    { call.fbits(0) = call.fbits(1); return; }
}

// Copies the 4x4 matrix at a1 to a0 and the quadword at a2 to a0 + 0x40, and clears the word +0x50 and the byte +0x54.
TTA_ROUTINE(0x15dc20, "fn_15dc20", leaf, none)
{
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[t0]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a1) + 0x10u), &call.ctx->r[t1]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a0), &call.ctx->r[t0]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a1) + 0x20u), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x10u), &call.ctx->r[t1]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a1) + 0x30u), &call.ctx->r[t1]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x20u), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x30u), &call.ctx->r[t1]);
    call.r(v0) = Call::sx(call.w(a0) + 0x40u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    call.store<uint8_t>((call.w(a0) + 0x54u), uint8_t(0));
    { call.store<uint32_t>((call.w(a0) + 0x50u), 0u); return; }
}

// Whether a0 is one of the 80 words of entry a1 of the 0x140-byte table at 0x3D4A7C.
TTA_ROUTINE(0x18bc90, "fn_18bc90", leaf, v0)
{
    switch (call.from)
    {
    case 0x18bcb0: goto L_18bcb0;
    default: break;
    }
    call.r(v1) = Call::sx(0x140u);
    call.r(v0) = 0x3d0000ull;
    call.r(a1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a1), call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + 0x4a38u);
    call.r(v0) = Call::sx(call.w(v0) + 0x44u);
    call.r(v1) = 0ull;
    call.r(a1) = Call::sx(call.w(a1) + call.w(v0));
L_18bcb0:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1)));
    { const bool c = call.r(v0) != call.r(a0); call.r(v1) = Call::sx(call.w(v1) + 0x1u); if (c) { goto L_18bcc4; } }
    { call.r(v0) = Call::sx(0x1u); return; }
L_18bcc4:;
    call.r(v0) = l16Sgn(call.r(v1)) < 80ll ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.r(a1) = Call::sx(call.w(a1) + 0x4u); if (c) { if (call.checkpoint(32, 0x18bcb0u)) return; goto L_18bcb0; } }
    { call.r(v0) = 0ull; return; }
}
TTA_RESUMES(0x18bc90, 0x18bcb0);

// The address of element (a1 + the halfword at +0x16) of the object +0x1C's index table (+0x28: a halfword index, times
// 16 from its base +0x14); null without the object.
TTA_ROUTINE(0x174878, "fn_174878", leaf, v0)
{
    call.r(a2) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x1cu)));
    { const bool c = call.r(a2) == 0ull; if (c) { goto L_1748ac; } }
    call.r(v1) = static_cast<uint64_t>(static_cast<int16_t>(call.load<uint16_t>((call.w(a0) + 0x16u))));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a2) + 0x28u)));
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(a2) + 0x14u)));
    call.r(v1) = Call::sx(call.w(v1) << 1);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = static_cast<uint64_t>(static_cast<int16_t>(call.load<uint16_t>(call.w(v1))));
    call.r(v0) = Call::sx(call.w(v0) << 4);
    { call.r(v0) = Call::sx(call.w(a0) + call.w(v0)); return; }
L_1748ac:;
    { call.r(v0) = 0ull; return; }
}

// Whether slot a1 (0x20-byte slots, count at +8) is in range and its byte at +0xBA0 is 2.
TTA_ROUTINE(0x192e30, "fn_192e30", leaf, v0)
{
    { const bool c = l16Sgn(call.r(a1)) < 0; call.r(v0) = 0ull; if (c) { goto L_192e40; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x8u)));
    call.r(v0) = l16Sgn(call.r(a1)) < l16Sgn(call.r(v0)) ? 1u : 0u;
L_192e40:;
    call.r(v0) = call.r(v0) & 0xffull;
    { const bool c = call.r(v0) == 0ull; call.r(v1) = Call::sx(call.w(a1) << 5); if (c) { goto L_192e60; } }
    call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
    call.r(a1) = Call::sx(0x2u);
    call.r(a0) = call.load<uint8_t>((call.w(v1) + 0xba0u));
    { const bool c = call.r(a0) == call.r(a1); call.r(v0) = Call::sx(0x1u); if (c) { goto L_192e64; } }
L_192e60:;
    call.r(v0) = 0ull;
L_192e64:;
    { return; }
}

// The static object at 0x3A2180, set up on first use (+0 = 0x37F4C0, +4 = 0x380208, its flag 0x3A2188 set).
TTA_ROUTINE(0x1645c8, "fn_1645c8", leaf, v0)
{
    call.r(a3) = 0x3a0000ull;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a3) + 0x2188u)));
    { const bool c = call.r(v0) != 0ull; call.r(a2) = 0x3a0000ull; if (c) { goto L_1645fc; } }
    call.r(v0) = 0x380000ull;
    call.r(v1) = 0x380000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0x208u);
    call.r(a0) = Call::sx(call.w(a2) + 0x2180u);
    call.store<uint32_t>((call.w(a0) + 0x4u), call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) + 0xfffff4c0u);
    call.r(a1) = Call::sx(0x1u);
    call.store<uint32_t>((call.w(a2) + 0x2180u), call.w(v1));
    call.store<uint32_t>((call.w(a3) + 0x2188u), call.w(a1));
L_1645fc:;
    { call.r(v0) = Call::sx(call.w(a2) + 0x2180u); return; }
}

// Gives the object at +0x40 of entry (a0 & 0xFF) of the 0x50-byte table at 0x3D4330 the owner a1 (+4), and sets bit 1
// of a1's halfword at +8.
TTA_ROUTINE(0x143bc8, "fn_143bc8", leaf, none)
{
    call.r(v1) = Call::sx(0x50u);
    call.r(a0) = call.r(a0) & 0xffull;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v1));
    call.r(v0) = 0x3d0000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0x4330u);
    call.r(a0) = Call::sx(call.w(a0) + call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x40u)));
    call.store<uint32_t>((call.w(v1) + 0x4u), call.w(a1));
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x40u)));
    call.r(v0) = call.load<uint16_t>((call.w(a1) + 0x8u));
    call.r(v0) = call.r(v0) | 0x2ull;
    { call.store<uint16_t>((call.w(a1) + 0x8u), static_cast<uint16_t>(call.w(v0))); return; }
}

// Appends a0 to the list at 0x3E2F84 (head) / 0x3E2F88 (tail), linked through +0x24.
TTA_ROUTINE(0x1aea98, "fn_1aea98", leaf, none)
{
    { const bool c = call.r(a0) == 0ull; call.r(v1) = 0x3e0000ull; if (c) { goto L_1aeac4; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x2f88u)));
    { const bool c = call.r(v0) == 0ull; if (c) { call.r(v0) = 0x3e0000ull; goto L_1aeab8; } }
    call.store<uint32_t>((call.w(v0) + 0x24u), call.w(a0));
    call.store<uint32_t>((call.w(v1) + 0x2f88u), call.w(a0)); goto L_1aeac0;
L_1aeab8:;
    call.store<uint32_t>((call.w(v1) + 0x2f88u), call.w(a0));
    call.store<uint32_t>((call.w(v0) + 0x2f84u), call.w(a0));
L_1aeac0:;
    call.store<uint32_t>((call.w(a0) + 0x24u), 0u);
L_1aeac4:;
    { return; }
}

// Entry a1 (below 0x200) of the 8-byte table at a0: its second word into *a2, its first word returned; 0 out of range.
TTA_ROUTINE(0x1947d0, "fn_1947d0", leaf, v0)
{
    call.r(v0) = call.r(a1) < 0x200ull ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; call.r(a3) = call.r(a0); if (c) { goto L_1947f8; } }
    call.r(v1) = Call::sx(call.w(a1) << 3);
    call.r(a0) = Call::sx(call.w(a3) + call.w(v1));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x4u)));
    call.r(v1) = call.r(a0);
    call.store<uint32_t>(call.w(a2), call.w(v0));
    { call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1))); return; }
L_1947f8:;
    { call.r(v0) = 0ull; return; }
}

// Sets the byte +0x2EC and copies the quadwords at a1 and a2 to +0x2F0 and +0x300.
TTA_ROUTINE(0x173fa0, "fn_173fa0", leaf, none)
{
    call.r(v1) = Call::sx(0x1u);
    call.r(v0) = Call::sx(call.w(a0) + 0x2f0u);
    call.store<uint8_t>((call.w(a0) + 0x2ecu), static_cast<uint8_t>(call.w(v1)));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    call.r(a0) = Call::sx(call.w(a0) + 0x300u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a0), &call.ctx->r[t0]);
    { return; }
}

// Whether a1 is 2 or 2002.
TTA_ROUTINE(0x178280, "fn_178280", leaf, v0)
{
    call.r(v0) = Call::sx(0x2u);
    { const bool c = call.r(a1) == call.r(v0); call.r(v0) = Call::sx(0x7d2u); if (c) { goto L_178294; } }
    { const bool c = call.r(a1) != call.r(v0); if (c) { goto L_17829c; } }
L_178294:;
    { call.r(v0) = Call::sx(0x1u); return; }
L_17829c:;
    { call.r(v0) = 0ull; return; }
}

// Pushes a new value: the word +0x14 moves to +0x18 and takes a1, the halfword +0xC moves to +0xE and takes a2.
TTA_ROUTINE(0x1d7b20, "fn_1d7b20", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x14u)));
    call.r(v1) = call.load<uint16_t>((call.w(a0) + 0xcu));
    call.store<uint16_t>((call.w(a0) + 0xcu), static_cast<uint16_t>(call.w(a2)));
    call.store<uint32_t>((call.w(a0) + 0x18u), call.w(v0));
    call.store<uint16_t>((call.w(a0) + 0xeu), static_cast<uint16_t>(call.w(v1)));
    { call.store<uint32_t>((call.w(a0) + 0x14u), call.w(a1)); return; }
}

// The word at a0 plus (a1 mod 50) * 128.
TTA_ROUTINE(0x117250, "fn_117250", leaf, v0)
{
    call.r(v1) = Call::sx(0x32u);
    call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a0)));
    bozo::div(call.ctx->hi, call.ctx->lo, call.w(a1), call.w(v1));
    call.r(v0) = call.ctx->hi;
    call.r(v0) = Call::sx(call.w(v0) << 7);
    { call.r(v0) = Call::sx(call.w(a2) + call.w(v0)); return; }
}

// The word +8 of the object at +0x1D8, or 0 without one.
TTA_ROUTINE(0x17a978, "fn_17a978", leaf, v0)
{
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x1d8u)));
    { const bool c = call.r(v1) == 0ull; call.r(v0) = 0ull; if (c) { goto L_17a988; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x8u)));
L_17a988:;
    { return; }
}

// The word +0x28 divided by the word +0x40 (signed).
TTA_ROUTINE(0x1f1dd8, "fn_1f1dd8", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x28u)));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x40u)));
    bozo::div(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(v0) = call.ctx->lo;
    { return; }
}

// Sets the byte +0x35 to 1; returns 2.
TTA_ROUTINE(0x1eda68, "fn_1eda68", leaf, v0)
{
    call.r(v1) = Call::sx(0x1u);
    call.r(v0) = Call::sx(0x2u);
    { call.store<uint8_t>((call.w(a0) + 0x35u), static_cast<uint8_t>(call.w(v1))); return; }
}

// Sets the word +0x10 to 1 and clears +0x14.
TTA_ROUTINE(0x1ef4f8, "fn_1ef4f8", leaf, none)
{
    call.r(v0) = Call::sx(0x1u);
    call.store<uint32_t>((call.w(a0) + 0x14u), 0u);
    { call.store<uint32_t>((call.w(a0) + 0x10u), call.w(v0)); return; }
}

// Stores 0x10 at a1; returns 0xB0.
TTA_ROUTINE(0x242b40, "fn_242b40", leaf, v0)
{
    call.r(v1) = Call::sx(0x10u);
    call.r(v0) = Call::sx(0xb0u);
    { call.store<uint32_t>(call.w(a1), call.w(v1)); return; }
}

// Stores a0 in the byte at 0x3EF7D0.
TTA_ROUTINE(0x1c6058, "fn_1c6058", leaf, none)
{
    call.r(v0) = 0x3f0000ull;
    { call.store<uint8_t>((call.w(v0) + 0xfffff7d0u), static_cast<uint8_t>(call.w(a0))); return; }
}

// 0x70 when a0 is 0, else 0.
TTA_ROUTINE(0x233ec8, "fn_233ec8", leaf, v0)
{
    call.r(v0) = Call::sx(0x70u);
    { if (call.r(a0) != 0) call.r(v0) = 0ull; return; }
}

// The byte at 0x35BD60.
TTA_ROUTINE(0x191208, "fn_191208", leaf, v0)
{
    call.r(v1) = 0x360000ull;
    { call.r(v0) = call.load<uint8_t>((call.w(v1) + 0xffffbd60u)); return; }
}

// Clears the byte +0x70.
TTA_ROUTINE(0x15e4e8, "fn_15e4e8", leaf, none)
{
    { call.store<uint8_t>((call.w(a0) + 0x70u), uint8_t(0)); return; }
}

// The word at a0.
TTA_ROUTINE(0x15d158, "fn_15d158", leaf, v0)
{
    { call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0))); return; }
}

// Returns 0.
TTA_ROUTINE(0x15e0a0, "fn_15e0a0", leaf, v0)
{
    { call.r(v0) = 0ull; return; }
}
