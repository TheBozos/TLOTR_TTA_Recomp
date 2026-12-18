// Small leaf routines, batch l05 (decomp/README.md, "Next"). Same rules as leaves.cpp: each does exactly what the
// original does to memory and to every register it writes, temporaries included. Written close to the original's
// instruction order (its branches as gotos) so that every register, flag and memory access matches; the FPU and VU0
// work goes through the engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped: none.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12,
                  t5 = 13, t6 = 14, t7 = 15, sp = 29;
    inline int64_t l05_sgn(uint64_t v) { return static_cast<int64_t>(v); }
}

// Rotates a body's second-order terms by the 3x3 matrix whose rows are at a1: the three products of the row
// quadwords at a0 + 0x10..0x30 against the rows, the cross terms at a0 + 0x40..0x60, and the three vectors at
// a0 + 0x70..0x90 (an inertia-like tensor carried into a new frame).
TTA_ROUTINE(0x225a18, "fn_225a18", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &vf[1]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a1) + 0x10u), &vf[2]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a1) + 0x20u), &vf[3]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x10u), &vf[4]);
    bozo::vu0::mul(call.ctx, vf[10], vf[1], vf[1], 15);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x20u), &vf[5]);
    bozo::vu0::mul(call.ctx, vf[11], vf[2], vf[2], 15);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x30u), &vf[6]);
    bozo::vu0::mul(call.ctx, vf[12], vf[3], vf[3], 15);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x40u), &vf[7]);
    bozo::vu0::mul(call.ctx, vf[13], vf[1], bozo::vu0::bc(vf[1], 0), 15);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x50u), &vf[8]);
    bozo::vu0::mul(call.ctx, vf[14], vf[1], bozo::vu0::bc(vf[1], 1), 15);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x60u), &vf[9]);
    bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[10], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[10], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[10], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[13], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[13], 2), 15);
    bozo::vu0::madd(call.ctx, vf[31], acc, vf[9], bozo::vu0::bc(vf[14], 2), 15);
    bozo::vu0::mul(call.ctx, vf[13], vf[2], bozo::vu0::bc(vf[2], 0), 15);
    bozo::vu0::mul(call.ctx, vf[14], vf[2], bozo::vu0::bc(vf[2], 1), 15);
    bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[11], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[11], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[11], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[13], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[13], 2), 15);
    bozo::vu0::madd(call.ctx, vf[30], acc, vf[9], bozo::vu0::bc(vf[14], 2), 15);
    bozo::vu0::mul(call.ctx, vf[13], vf[3], bozo::vu0::bc(vf[3], 0), 15);
    bozo::vu0::mul(call.ctx, vf[14], vf[3], bozo::vu0::bc(vf[3], 1), 15);
    bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[12], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[12], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[12], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[13], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[13], 2), 15);
    bozo::vu0::madd(call.ctx, vf[29], acc, vf[9], bozo::vu0::bc(vf[14], 2), 15);
    bozo::vu0::add(call.ctx, vf[4], vf[4], vf[4], 15);
    bozo::vu0::add(call.ctx, vf[5], vf[5], vf[5], 15);
    bozo::vu0::add(call.ctx, vf[6], vf[6], vf[6], 15);
    bozo::vu0::mul(call.ctx, vf[13], vf[2], bozo::vu0::bc(vf[1], 0), 15);
    bozo::vu0::mul(call.ctx, vf[14], vf[2], bozo::vu0::bc(vf[1], 1), 15);
    bozo::vu0::mul(call.ctx, vf[15], vf[2], bozo::vu0::bc(vf[1], 2), 15);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x10u), &vf[31]);
    bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[13], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[14], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[15], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[13], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[14], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[13], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[15], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[9], bozo::vu0::bc(vf[14], 2), 15);
    bozo::vu0::madd(call.ctx, vf[28], acc, vf[9], bozo::vu0::bc(vf[15], 1), 15);
    bozo::vu0::mul(call.ctx, vf[13], vf[3], bozo::vu0::bc(vf[1], 0), 15);
    bozo::vu0::mul(call.ctx, vf[14], vf[3], bozo::vu0::bc(vf[1], 1), 15);
    bozo::vu0::mul(call.ctx, vf[15], vf[3], bozo::vu0::bc(vf[1], 2), 15);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x20u), &vf[30]);
    bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[13], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[14], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[15], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[13], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[14], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[13], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[15], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[9], bozo::vu0::bc(vf[14], 2), 15);
    bozo::vu0::madd(call.ctx, vf[27], acc, vf[9], bozo::vu0::bc(vf[15], 1), 15);
    bozo::vu0::mul(call.ctx, vf[13], vf[3], bozo::vu0::bc(vf[2], 0), 15);
    bozo::vu0::mul(call.ctx, vf[14], vf[3], bozo::vu0::bc(vf[2], 1), 15);
    bozo::vu0::mul(call.ctx, vf[15], vf[3], bozo::vu0::bc(vf[2], 2), 15);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x30u), &vf[29]);
    bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[13], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[14], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[15], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[13], 1), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[14], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[13], 2), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[15], 0), 15);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x70u), &vf[7]);
    bozo::vu0::madd(call.ctx, acc, acc, vf[9], bozo::vu0::bc(vf[14], 2), 15);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x80u), &vf[8]);
    bozo::vu0::madd(call.ctx, vf[26], acc, vf[9], bozo::vu0::bc(vf[15], 1), 15);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x90u), &vf[9]);
    bozo::vu0::mul(call.ctx, acc, vf[7], bozo::vu0::bc(vf[1], 0), 15);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x40u), &vf[28]);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[1], 1), 15);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x50u), &vf[27]);
    bozo::vu0::madd(call.ctx, vf[4], acc, vf[9], bozo::vu0::bc(vf[1], 2), 15);
    bozo::vu0::mul(call.ctx, acc, vf[7], bozo::vu0::bc(vf[2], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[2], 1), 15);
    bozo::vu0::madd(call.ctx, vf[5], acc, vf[9], bozo::vu0::bc(vf[2], 2), 15);
    bozo::vu0::mul(call.ctx, acc, vf[7], bozo::vu0::bc(vf[3], 0), 15);
    bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[3], 1), 15);
    bozo::vu0::madd(call.ctx, vf[6], acc, vf[9], bozo::vu0::bc(vf[3], 2), 15);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x60u), &vf[26]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x70u), &vf[4]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x80u), &vf[5]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x90u), &vf[6]);
    return;
}

// Unpacks a3 points of three floats from a2 to a1, offsetting each component by a 16-bit count (from a0, times
// 1/1024) when its 2-bit mode (the bit field at t0) says the component is coded.
TTA_ROUTINE(0x13afd0, "fn_13afd0", leaf, none)
{
    switch (call.from)
    {
    case 0x13aff0: goto L_13aff0;
    default: break;
    }
    call.r(t1) = call.r(a0);
    { const bool c = l05_sgn(call.r(a3)) <= 0; call.r(t2) = 0; if (c) { goto L_13b124; } }
    call.r(at) = 0x3a800000ull;
    call.fbits(2) = call.w(at);
    call.r(t5) = 0x3;
    call.r(t4) = 0x1;
    call.r(t3) = 0x2;
L_13aff0:;
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(t2)) >> 5));
    call.r(a0) = call.r(t2) & 0x1full;
    call.r(v0) = Call::sx(call.w(v0) << 3);
    call.r(a0) = Call::sx(call.w(a0) << 1);
    call.r(v0) = Call::sx(call.w(v0) + call.w(t0));
    call.r(v1) = call.load<uint64_t>(call.w(v0));
    call.r(v1) = call.r(v1) >> (call.w(a0) & 63u);
    call.r(v1) = call.r(v1) & 0x3ull;
    { const bool c = call.r(v1) == call.r(t4); if (c) { call.r(v0) = call.load<uint16_t>(call.w(t1)); goto L_13b038; } }
    { const bool c = call.r(v1) == 0; if (c) { call.r(v0) = call.load<uint16_t>(call.w(t1)); goto L_13b0a8; } }
    { const bool c = call.r(v1) == call.r(t3); if (c) { call.fbits(0) = call.load<uint32_t>(call.w(a2)); goto L_13b068; } }
    { const bool c = call.r(v1) == call.r(t5); if (c) { call.fbits(0) = call.load<uint32_t>(call.w(a2)); goto L_13b09c; } }
    call.r(v0) = call.load<uint16_t>(call.w(t1)); goto L_13b0a8;
L_13b038:;
    call.fbits(1) = call.load<uint32_t>(call.w(a2));
    call.r(t1) = Call::sx(call.w(t1) + 0x2u);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(call.w(a1), call.fbits(1));
    call.fbits(0) = call.load<uint32_t>((call.w(a2) + 0x4u));
    call.store<uint32_t>((call.w(a1) + 0x4u), call.fbits(0));
    call.fbits(1) = call.load<uint32_t>((call.w(a2) + 0x8u)); goto L_13b10c;
L_13b068:;
    call.store<uint32_t>(call.w(a1), call.fbits(0));
    call.r(v0) = call.load<uint16_t>(call.w(t1));
    call.fbits(1) = call.load<uint32_t>((call.w(a2) + 0x4u));
    call.r(t1) = Call::sx(call.w(t1) + 0x2u);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>((call.w(a1) + 0x4u), call.fbits(1));
    call.fbits(0) = call.load<uint32_t>((call.w(a2) + 0x8u));
    call.store<uint32_t>((call.w(a1) + 0x8u), call.fbits(0)); goto L_13b110;
L_13b09c:;
    call.store<uint32_t>(call.w(a1), call.fbits(0));
    call.fbits(1) = call.load<uint32_t>((call.w(a2) + 0x4u)); goto L_13b0e8;
L_13b0a8:;
    call.fbits(1) = call.load<uint32_t>(call.w(a2));
    call.r(t1) = Call::sx(call.w(t1) + 0x2u);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(call.w(a1), call.fbits(1));
    call.r(v0) = call.load<uint16_t>(call.w(t1));
    call.fbits(1) = call.load<uint32_t>((call.w(a2) + 0x4u));
    call.r(t1) = Call::sx(call.w(t1) + 0x2u);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
L_13b0e8:;
    call.store<uint32_t>((call.w(a1) + 0x4u), call.fbits(1));
    call.r(v0) = call.load<uint16_t>(call.w(t1));
    call.fbits(1) = call.load<uint32_t>((call.w(a2) + 0x8u));
    call.r(t1) = Call::sx(call.w(t1) + 0x2u);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
L_13b10c:;
    call.store<uint32_t>((call.w(a1) + 0x8u), call.fbits(1));
L_13b110:;
    call.r(t2) = Call::sx(call.w(t2) + 0x1u);
    call.r(a2) = Call::sx(call.w(a2) + 0xcu);
    call.r(v0) = l05_sgn(call.r(t2)) < l05_sgn(call.r(a3)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0; call.r(a1) = Call::sx(call.w(a1) + 0xcu); if (c) { if (call.checkpoint(32, 0x13aff0)) return; goto L_13aff0; } }
L_13b124:;
    return;
}
TTA_RESUMES(0x13afd0, 0x13aff0);

// The sum of the floats of a grid window (rows +0xA8 for +0xB0, columns +0xA4 for +0xAC, the table at 0x397C78)
// whose 24-bit key (the object's word at row * 0x20 + column * 4) is below (int)(+0xD0) + 16, times the float
// *(0x36B228). The object is a1.
TTA_ROUTINE(0x228040, "fn_228040", leaf, f0)
{
    switch (call.from)
    {
    case 0x228088: goto L_228088;
    case 0x2280c8: goto L_2280c8;
    default: break;
    }
    call.r(t0) = call.r(a1);
    call.fbits(0) = call.load<uint32_t>((call.w(t0) + 0xd0u));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(t6) = Call::sx(call.fbits(8));
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(t0) + 0xa8u)));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(t0) + 0xb0u)));
    call.fbits(1) = 0u;
    call.r(v1) = Call::sx(call.w(a0) + call.w(v1));
    call.r(v0) = l05_sgn(call.r(a0)) < l05_sgn(call.r(v1)) ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.r(v0) = 0x390000ull; if (c) { goto L_228104; } }
    call.r(t2) = Call::sx(call.load<uint32_t>((call.w(t0) + 0xacu)));
    call.r(t5) = Call::sx(call.load<uint32_t>((call.w(t0) + 0xa4u)));
    call.r(t7) = Call::sx(call.w(v0) + 0x7c78u);
    call.r(t4) = call.r(t2);
    call.r(t3) = call.r(v1);
    call.r(a2) = Call::sx(call.load<uint32_t>((call.w(t0) + 0xa4u)));
L_228088:;
    call.r(v0) = Call::sx(call.w(a2) + call.w(t2));
    call.r(v0) = l05_sgn(call.r(a2)) < l05_sgn(call.r(v0)) ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.r(t1) = Call::sx(call.w(a0) + 0x1u); if (c) { goto L_2280f4; } }
    call.r(v0) = Call::sx(call.w(a0) << 5);
    call.r(v1) = Call::sx(call.w(a2) << 2);
    call.r(a0) = Call::sx(call.w(v0) + call.w(t0));
    call.r(a1) = Call::sx(call.w(t5) + call.w(t4));
    call.r(a3) = 0xff0000ull;
    call.r(v0) = Call::sx(call.w(v0) + call.w(t7));
    call.r(a0) = Call::sx(call.w(v1) + call.w(a0));
    call.r(a2) = Call::sx(call.w(a1) - call.w(a2));
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(a3) = call.r(a3) | 0xffffull;
    call.r(a1) = Call::sx(call.w(t6) + 0x10u);
L_2280c8:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = call.r(v0) & call.r(a3);
    call.r(v0) = call.r(v0) < call.r(a1) ? 1u : 0u;
    { const bool c = call.r(v0) == 0; if (c) { call.r(v1) = Call::sx(call.w(v1) + 0x4u); goto L_2280e8; } }
    call.fbits(0) = call.load<uint32_t>(call.w(v1));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.r(v1) = Call::sx(call.w(v1) + 0x4u);
L_2280e8:;
    call.r(a2) = Call::sx(call.w(a2) + 0xffffffffu);
    { const bool c = call.r(a2) != 0; call.r(a0) = Call::sx(call.w(a0) + 0x4u); if (c) { if (call.checkpoint(32, 0x2280c8)) return; goto L_2280c8; } }
L_2280f4:;
    call.r(a0) = call.r(t1);
    call.r(v0) = l05_sgn(call.r(a0)) < l05_sgn(call.r(t3)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0; if (c) { call.r(a2) = Call::sx(call.load<uint32_t>((call.w(t0) + 0xa4u))); if (call.checkpoint(32, 0x228088)) return; goto L_228088; } }
L_228104:;
    call.r(v0) = 0x370000ull;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xffffb228u)));
    call.fbits(0) = call.load<uint32_t>(call.w(v1));
    { call.fbits(0) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(0)); return; }
}
TTA_RESUMES(0x228040, 0x228088, 0x2280c8);

// A fade step: sets bit 0 of +0x84 when the timer (+0xA4) passes the limit (a1 +0x30), else steps the level
// (+0xA8) by f12 times the rate (a1 +0x2C) or clamps it to [0, 1] and advances the timer by f12.
TTA_ROUTINE(0x2443a0, "fn_2443a0", leaf, none)
{
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0xa0u)));
    call.fbits(0) = 0u;
    call.fbits(1) = call.load<uint32_t>((call.w(a1) + 0x30u));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x4u))); goto L_2443e0; } }
    call.fbits(0) = call.load<uint32_t>((call.w(a0) + 0xa4u));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x4u))); goto L_2443e0; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x84u)));
    call.r(v0) = call.r(v0) | 0x1ull;
    call.store<uint32_t>((call.w(a0) + 0x84u), call.w(v0));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x4u)));
L_2443e0:;
    call.r(v1) = 0x10000ull;
    call.r(v0) = call.r(v0) & call.r(v1);
    { const bool c = call.r(v0) == 0; if (c) { call.fbits(0) = call.load<uint32_t>((call.w(a1) + 0x2cu)); goto L_244418; } }
    call.fbits(1) = call.load<uint32_t>((call.w(a0) + 0xa4u));
    call.fbits(0) = 0u;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x84u))); if (c) { goto L_244424; } }
    call.r(v0) = call.r(v0) | 0x1ull;
    call.store<uint32_t>((call.w(a0) + 0x84u), call.w(v0)); goto L_244420;
L_244418:;
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>((call.w(a0) + 0xa8u), call.fbits(0));
L_244420:;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x84u)));
L_244424:;
    call.r(v0) = call.r(v0) & 0x1ull;
    { const bool c = call.r(v0) != 0; if (c) { goto L_24447c; } }
    call.fbits(1) = call.load<uint32_t>((call.w(a0) + 0xa8u));
    call.fbits(0) = 0u;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); call.fbits(2) = call.fbits(0); if (c) { goto L_24446c; } }
    call.r(at) = 0x3f800000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); call.fbits(2) = call.fbits(0); if (c) { goto L_24446c; } }
    call.fbits(2) = call.fbits(1);
L_24446c:;
    call.fbits(0) = call.load<uint32_t>((call.w(a0) + 0xa4u));
    call.store<uint32_t>((call.w(a0) + 0xa8u), call.fbits(2));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>((call.w(a0) + 0xa4u), call.fbits(0));
L_24447c:;
    return;
}

// Fills a projection-like block at a0 (five words and five more at +0x10) from f13..f19 and three floats on the
// stack.
TTA_ROUTINE(0x1b9c08, "fn_1b9c08", leaf, none)
{
    call.fbits(6) = 0u;
    call.r(v0) = Call::sx(call.w(a0) + 0x10u);
    call.fbits(4) = bozo::fsub(call.ctx, call.fbits(18), call.fbits(17));
    call.fbits(0) = call.load<uint32_t>(call.w(sp));
    call.fbits(7) = bozo::fadd(call.ctx, call.fbits(18), call.fbits(6));
    call.r(at) = 0xffffffffc0000000ull;
    call.fbits(1) = call.w(at);
    call.r(at) = 0x3f800000ull;
    call.fbits(2) = call.w(at);
    call.fbits(5) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(19));
    call.fbits(8) = call.load<uint32_t>((call.w(sp) + 0x8u));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(3) = bozo::fadd(call.ctx, call.fbits(7), call.fbits(17));
    call.fbits(9) = call.load<uint32_t>((call.w(sp) + 0x10u));
    call.fbits(4) = bozo::fmul(call.ctx, call.fbits(19), call.fbits(4));
    call.store<uint32_t>((call.w(a0) + 0xcu), call.fbits(2));
    call.fbits(18) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(18));
    call.fbits(3) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(3));
    call.fbits(17) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(17));
    call.fbits(2) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(0));
    call.fbits(4) = bozo::fadd(call.ctx, call.fbits(4), call.fbits(3));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(19));
    call.fbits(2) = bozo::fmul(call.ctx, call.fbits(2), call.fbits(5));
    call.fbits(18) = bozo::fsub(call.ctx, call.fbits(18), call.fbits(17));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(4));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(7));
    call.fbits(5) = bozo::fmul(call.ctx, call.fbits(5), call.fbits(18));
    call.fbits(3) = call.fbits(2) ^ 0x80000000u;
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.fbits(13) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(8));
    call.fbits(5) = bozo::fdiv(call.ctx, call.fbits(5), call.fbits(3));
    call.fbits(1) = bozo::fdiv(call.ctx, call.fbits(1), call.fbits(2));
    call.fbits(14) = bozo::fmul(call.ctx, call.fbits(14), call.fbits(9));
    call.store<uint32_t>(call.w(a0), call.fbits(13));
    call.fbits(15) = bozo::fadd(call.ctx, call.fbits(15), call.fbits(6));
    call.fbits(16) = bozo::fadd(call.ctx, call.fbits(16), call.fbits(6));
    call.store<uint32_t>((call.w(a0) + 0x4u), call.fbits(14));
    call.store<uint32_t>((call.w(a0) + 0x10u), call.fbits(15));
    call.store<uint32_t>((call.w(a0) + 0x8u), call.fbits(5));
    call.store<uint32_t>((call.w(v0) + 0xcu), call.fbits(6));
    call.store<uint32_t>((call.w(v0) + 0x4u), call.fbits(16));
    { call.store<uint32_t>((call.w(v0) + 0x8u), call.fbits(1)); return; }
}

// Sets the 2-bit field a1 of the halfword at +6 of slot a0 (0x30-byte slots at 0x3D12B0) to 3 and the bytes
// +8 + a1 = a2 and +0x10 + a1 = a3; only when the flag at 0x3D42C4 has bit 0 and a0 is not 0xFF.
TTA_ROUTINE(0x142398, "fn_142398", leaf, none)
{
    call.r(t2) = call.r(a0) & 0xffull;
    call.r(t0) = 0x30;
    call.r(t0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(t2), call.w(t0));
    call.r(v0) = 0x3d0000ull;
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x42c4u)));
    call.r(v1) = 0x3d0000ull;
    call.r(v1) = Call::sx(call.w(v1) + 0x12b0u);
    call.r(t1) = call.r(a1) & 0xffull;
    call.r(a2) = call.r(a2) & 0xffull;
    call.r(a3) = call.r(a3) & 0xffull;
    call.r(a0) = call.r(a0) & 0x1ull;
    { const bool c = call.r(a0) != 0; call.r(v1) = Call::sx(call.w(t0) + call.w(v1)); if (c) { goto L_1423d4; } }
    call.r(t0) = 0; goto L_1423e0;
L_1423d4:;
    call.r(v0) = call.r(t2) ^ 0xffull;
    call.r(t0) = 0;
    if (call.r(v0) != 0) call.r(t0) = call.r(v1);
L_1423e0:;
    { const bool c = call.r(t0) == 0; call.r(a0) = Call::sx(call.w(t1) << 1); if (c) { goto L_142418; } }
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(t0)));
    call.r(v0) = 0x3;
    call.r(v1) = call.load<uint16_t>((call.w(a1) + 0x6u));
    call.r(v0) = Call::sx(call.w(v0) << (call.w(a0) & 31u));
    call.r(v1) = call.r(v1) | call.r(v0);
    call.store<uint16_t>((call.w(a1) + 0x6u), static_cast<uint16_t>(call.w(v1)));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t0)));
    call.r(v0) = Call::sx(call.w(v0) + call.w(t1));
    call.store<uint8_t>((call.w(v0) + 0x8u), static_cast<uint8_t>(call.w(a2)));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(t0)));
    call.r(v1) = Call::sx(call.w(v1) + call.w(t1));
    call.store<uint8_t>((call.w(v1) + 0x10u), static_cast<uint8_t>(call.w(a3)));
L_142418:;
    return;
}

// Wraps f12 into [0, f13) (an fmod for periods): unchanged when f13 is 0.
TTA_ROUTINE(0x13b6e8, "fn_13b6e8", leaf, f0)
{
    call.fbits(1) = 0u;
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(13), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); call.fbits(0) = call.fbits(12); if (c) { goto L_13b790; } }
    call.r(at) = 0x3f800000ull;
    call.fbits(0) = call.w(at);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(13), call.fbits(0));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(12)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_13b74c; } }
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(12), call.fbits(13));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v0) = Call::sx(call.fbits(8));
    call.fbits(1) = call.w(v0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(1));
    call.fbits(12) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(1)); goto L_13b788;
L_13b74c:;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_13b788; } }
    call.fbits(0) = call.fbits(12) ^ 0x80000000u;
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(13));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v0) = Call::sx(call.fbits(8));
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(0));
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(0));
L_13b788:;
    { call.fbits(0) = call.fbits(12); return; }
L_13b790:;
    return;
}

// Sets bit a1 (all bits for 0xFF) of the byte at +5 of slot a0 (0x30-byte slots at 0x3D12B0); only when the
// flag at 0x3D42C4 has bit 0 and a0 is not 0xFF.
TTA_ROUTINE(0x142420, "fn_142420", leaf, none)
{
    call.r(a3) = call.r(a0) & 0xffull;
    call.r(a2) = 0x30;
    call.r(a2) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a3), call.w(a2));
    call.r(v0) = 0x3d0000ull;
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x42c4u)));
    call.r(v1) = 0x3d0000ull;
    call.r(v1) = Call::sx(call.w(v1) + 0x12b0u);
    call.r(a1) = call.r(a1) & 0xffull;
    call.r(a0) = call.r(a0) & 0x1ull;
    { const bool c = call.r(a0) != 0; call.r(v1) = Call::sx(call.w(a2) + call.w(v1)); if (c) { goto L_142454; } }
    call.r(v1) = 0; goto L_14245c;
L_142454:;
    call.r(v0) = call.r(a3) ^ 0xffull;
    if (call.r(v0) == 0) call.r(v1) = 0;
L_14245c:;
    { const bool c = call.r(v1) == 0; call.r(v0) = 0xff; if (c) { goto L_14248c; } }
    { const bool c = call.r(a1) != call.r(v0); call.r(v0) = 0x1; if (c) { goto L_142474; } }
    call.r(a1) = 0xff; goto L_14247c;
L_142474:;
    call.r(v0) = Call::sx(call.w(v0) << (call.w(a1) & 31u));
    call.r(a1) = call.r(v0) & 0xffull;
L_14247c:;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1)));
    call.r(v0) = call.load<uint8_t>((call.w(v1) + 0x5u));
    call.r(v0) = call.r(a1) | call.r(v0);
    call.store<uint8_t>((call.w(v1) + 0x5u), static_cast<uint8_t>(call.w(v0)));
L_14248c:;
    return;
}

// Sets the float at +0xE80 from the float at a2: 0 inside the dead zone *(0x36DEC0), else
// (|x| - deadzone) * 0.09 + 0.03, signed as x.
TTA_ROUTINE(0x1fae58, "fn_1fae58", leaf, none)
{
    call.fbits(4) = call.load<uint32_t>(call.w(a2));
    call.r(v0) = 0x370000ull;
    call.fbits(1) = call.load<uint32_t>((call.w(v0) + 0xffffdec0u));
    call.fbits(0) = call.fbits(4) & 0x7FFFFFFFu;
    call.fbits(3) = 0u;
    call.fbits(2) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(3), call.fbits(2)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { call.store<uint32_t>((call.w(a0) + 0xe80u), call.fbits(3)); goto L_1faea4; } }
    call.r(at) = 0x3db80000ull;
    call.r(at) = call.r(at) | 0x51ecull;
    call.fbits(0) = call.w(at);
    call.r(at) = 0x3cf50000ull;
    call.r(at) = call.r(at) | 0xc28full;
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(2), call.fbits(0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    call.store<uint32_t>((call.w(a0) + 0xe80u), call.fbits(0));
L_1faea4:;
    call.fbits(0) = 0u;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(4), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_1faec8; } }
    call.fbits(0) = call.load<uint32_t>((call.w(a0) + 0xe80u));
    call.fbits(0) = call.fbits(0) ^ 0x80000000u;
    call.store<uint32_t>((call.w(a0) + 0xe80u), call.fbits(0));
L_1faec8:;
    return;
}

// Scales the floats at a0, a1, a2, a3 and t0 (each when not null) by f12.
TTA_ROUTINE(0x1461f0, "fn_1461f0", leaf, none)
{
    { const bool c = call.r(a0) == 0; if (c) { goto L_146204; } }
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a0), call.fbits(0));
L_146204:;
    { const bool c = call.r(a1) == 0; if (c) { goto L_146218; } }
    call.fbits(0) = call.load<uint32_t>(call.w(a1));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a1), call.fbits(0));
L_146218:;
    { const bool c = call.r(a2) == 0; if (c) { goto L_14622c; } }
    call.fbits(0) = call.load<uint32_t>(call.w(a2));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a2), call.fbits(0));
L_14622c:;
    { const bool c = call.r(a3) == 0; if (c) { goto L_146240; } }
    call.fbits(0) = call.load<uint32_t>(call.w(a3));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a3), call.fbits(0));
L_146240:;
    { const bool c = call.r(t0) == 0; if (c) { goto L_146254; } }
    call.fbits(0) = call.load<uint32_t>(call.w(t0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(t0), call.fbits(0));
L_146254:;
    return;
}

// The entry (12 bytes, from the list at (a0 +4) +0x60, ended by a negative id) whose id is a1; null when none,
// or when the record's kind (+4) is below 21.
TTA_ROUTINE(0x138a20, "fn_138a20", leaf, v0)
{
    switch (call.from)
    {
    case 0x138a40: goto L_138a40;
    default: break;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x4u)));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x4u)));
    call.r(v0) = l05_sgn(call.r(v0)) < 21ll ? 1u : 0u;
    { const bool c = call.r(v0) == 0; if (c) { call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x60u))); goto L_138a3c; } }
    { call.r(v0) = 0; return; }
L_138a3c:;
    call.r(a0) = 0;
L_138a40:;
    { const bool c = call.r(v1) == 0; call.r(v0) = 0; if (c) { goto L_138a64; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    { const bool c = l05_sgn(call.r(v0)) < 0; if (c) { call.r(v0) = 0; goto L_138a64; } }
    { const bool c = call.r(v0) != call.r(a1); if (c) { call.r(v1) = Call::sx(call.w(v1) + 0xcu); if (call.checkpoint(32, 0x138a40)) return; goto L_138a40; } }
    call.r(a0) = 0x1;
    call.r(v0) = 0;
L_138a64:;
    { if (call.r(a0) != 0) call.r(v0) = call.r(v1); return; }
}
TTA_RESUMES(0x138a20, 0x138a40);

// The 0x20-byte entry of the table at 0x3E89B0 (count at 0x3E95B0) whose word at +0x10 is a0; null if none.
TTA_ROUTINE(0x1b5528, "fn_1b5528", leaf, v0)
{
    switch (call.from)
    {
    case 0x1b5548: goto L_1b5548;
    default: break;
    }
    call.r(v0) = 0x3f0000ull;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xffff95b0u)));
    { const bool c = call.r(v1) == 0; call.r(a1) = 0; if (c) { goto L_1b5568; } }
    call.r(v0) = 0x3f0000ull;
    call.r(a2) = call.r(v1);
    call.r(v1) = Call::sx(call.w(v0) + 0xffff89b0u);
L_1b5548:;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x10u)));
    { const bool c = call.r(v0) != call.r(a0); call.r(a1) = Call::sx(call.w(a1) + 0x1u); if (c) { goto L_1b555c; } }
    { call.r(v0) = call.r(v1); return; }
L_1b555c:;
    call.r(v0) = call.r(a1) < call.r(a2) ? 1u : 0u;
    { const bool c = call.r(v0) != 0; call.r(v1) = Call::sx(call.w(v1) + 0x20u); if (c) { if (call.checkpoint(32, 0x1b5548)) return; goto L_1b5548; } }
L_1b5568:;
    { call.r(v0) = 0; return; }
}
TTA_RESUMES(0x1b5528, 0x1b5548);

// Compares two records: by their word at +0, then +4, then (when both have +0xC) +0x84; the difference.
TTA_ROUTINE(0x17fb20, "fn_17fb20", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    { const bool c = call.r(v0) != call.r(v1); if (c) { goto L_17fb5c; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x4u)));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x4u)));
    { const bool c = call.r(v0) != call.r(v1); if (c) { goto L_17fb5c; } }
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0xcu)));
    { const bool c = call.r(a0) == 0; call.r(a1) = Call::sx(call.load<uint32_t>((call.w(a1) + 0xcu))); if (c) { goto L_17fb5c; } }
    { const bool c = call.r(a1) == 0; if (c) { goto L_17fb5c; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x84u)));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x84u)));
L_17fb5c:;
    { call.r(v0) = Call::sx(call.w(v0) - call.w(v1)); return; }
}

// Stores at +0x2F20 the distance between the point at a0 and the one at a0 + 0x2ED0.
TTA_ROUTINE(0x154610, "fn_154610", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    call.r(v0) = Call::sx(call.w(a0) + 0x2ed0u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[10]);
    bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::sub(call.ctx, vf[10], vf[10], vf[9], 14);
    bozo::vu0::mul(call.ctx, vf[10], vf[10], vf[10], 14);
    bozo::vu0::add(call.ctx, acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[31], bozo::vu0::bc(vf[10], 2), 8);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(0) = call.w(t0);
    call.fbits(0) = bozo::fsqrt(call.ctx, call.fbits(0));
    { call.store<uint32_t>((call.w(a0) + 0x2f20u), call.fbits(0)); return; }
}

// Appends a0 to the list at 0x3BADA4 (next at +0x80) unless it is already there.
TTA_ROUTINE(0x24ccd0, "fn_24ccd0", leaf, none)
{
    switch (call.from)
    {
    case 0x24cce0: goto L_24cce0;
    default: break;
    }
    call.r(v0) = 0x3c0000ull;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xffffada4u)));
    { const bool c = call.r(v1) == 0; call.r(a1) = Call::sx(call.w(v0) + 0xffffada4u); if (c) { goto L_24ccf8; } }
L_24cce0:;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    { const bool c = call.r(v1) == call.r(a0); if (c) { goto L_24cd00; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x80u)));
    { const bool c = call.r(v0) != 0; call.r(a1) = Call::sx(call.w(v1) + 0x80u); if (c) { if (call.checkpoint(32, 0x24cce0)) return; goto L_24cce0; } }
L_24ccf8:;
    call.store<uint32_t>((call.w(a0) + 0x80u), 0u);
    call.store<uint32_t>(call.w(a1), call.w(a0));
L_24cd00:;
    return;
}
TTA_RESUMES(0x24ccd0, 0x24cce0);

// The byte at +0x20 of the node (list at 0x3D42B8, next at +8) whose word at +0x28 is a0; 0xFF if none.
TTA_ROUTINE(0x142a80, "fn_142a80", leaf, v0)
{
    switch (call.from)
    {
    case 0x142a98: goto L_142a98;
    default: break;
    }
    call.r(v0) = 0x3d0000ull;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x42b8u)));
    { const bool c = call.r(v1) == 0; if (c) { goto L_142ab0; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x28u)));
L_142a98:;
    { const bool c = call.r(v0) != call.r(a0); if (c) { call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x8u))); goto L_142aa8; } }
    { call.r(v0) = call.load<uint8_t>((call.w(v1) + 0x20u)); return; }
L_142aa8:;
    { const bool c = call.r(v1) != 0; if (c) { call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x28u))); if (call.checkpoint(32, 0x142a98)) return; goto L_142a98; } }
L_142ab0:;
    { call.r(v0) = 0xff; return; }
}
TTA_RESUMES(0x142a80, 0x142a98);

// Bit a2 of a 32-bit pair: bit a2 of a0 below 16, bit a2 - 16 of a1 below 32, else 0 (arithmetic shifts).
TTA_ROUTINE(0x17f880, "fn_17f880", leaf, v0)
{
    call.r(v0) = call.r(a2) < 0x10ull ? 1u : 0u;
    { const bool c = call.r(v0) == 0; if (c) { call.r(a0) = Call::sx(call.w(a2) + 0xfffffff0u); goto L_17f898; } }
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(a0)) >> (call.w(a2) & 31u)));
    { call.r(v0) = call.r(v0) & 0x1ull; return; }
L_17f898:;
    call.r(v0) = call.r(a0) < 0x10ull ? 1u : 0u;
    { const bool c = call.r(v0) != 0; call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(a1)) >> (call.w(a0) & 31u))); if (c) { goto L_17f8ac; } }
    { call.r(v0) = 0; return; }
L_17f8ac:;
    { call.r(v0) = call.r(v0) & 0x1ull; return; }
}

// The halfword at +0x30 of a1 for the ids 0x515 and 0x516; 0x11 otherwise (or for a null a1).
TTA_ROUTINE(0x152078, "fn_152078", leaf, v0)
{
    { const bool c = call.r(a1) == 0; call.r(v0) = 0x515; if (c) { goto L_152098; } }
    { const bool c = call.r(a0) != call.r(v0); call.r(v0) = 0x516; if (c) { goto L_152090; } }
    { call.r(v0) = call.load<uint16_t>((call.w(a1) + 0x30u)); return; }
L_152090:;
    { const bool c = call.r(a0) == call.r(v0); if (c) { goto L_1520a0; } }
L_152098:;
    { call.r(v0) = 0x11; return; }
L_1520a0:;
    { call.r(v0) = call.load<uint16_t>((call.w(a1) + 0x30u)); return; }
}

// The smallest power of two above a0, at least 4.
TTA_ROUTINE(0x257528, "fn_257528", leaf, v0)
{
    switch (call.from)
    {
    case 0x257538: goto L_257538;
    default: break;
    }
    call.r(v0) = call.r(a0) < 0x4ull ? 1u : 0u;
    { const bool c = call.r(v0) != 0; call.r(v1) = 0x4; if (c) { goto L_257550; } }
    call.r(v1) = Call::sx(call.w(v1) << 1);
L_257538:;
    call.r(v0) = call.r(a0) < call.r(v1) ? 1u : 0u;
    { const bool c = call.r(v0) == 0; if (c) { call.r(v1) = Call::sx(call.w(v1) << 1); if (call.checkpoint(32, 0x257538)) return; goto L_257538; } }
L_257550:;
    { call.r(v0) = call.r(v1); return; }
}
TTA_RESUMES(0x257528, 0x257538);

// Pops the first node of a free list (head at +0xC, next at +0); the count at +0xA goes down. Null if empty.
TTA_ROUTINE(0x1ba6b0, "fn_1ba6b0", leaf, v0)
{
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0xcu)));
    { const bool c = call.r(a1) == 0; if (c) { goto L_1ba6d0; } }
    call.r(v0) = call.load<uint16_t>((call.w(a0) + 0xau));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(v0) = Call::sx(call.w(v0) + 0xffffffffu);
    call.store<uint16_t>((call.w(a0) + 0xau), static_cast<uint16_t>(call.w(v0)));
    call.store<uint32_t>((call.w(a0) + 0xcu), call.w(v1));
L_1ba6d0:;
    { call.r(v0) = call.r(a1); return; }
}

// The address of entry a1 (below 4) of the 0x84-byte entries at a0 + 0x1F4; null out of range.
TTA_ROUTINE(0x17ae30, "fn_17ae30", leaf, v0)
{
    call.r(v0) = call.r(a1) < 0x4ull ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.r(v0) = 0x84; if (c) { goto L_17ae4c; } }
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a1), call.w(v0));
    call.r(v0) = Call::sx(call.w(v0) + 0x1f4u);
    { call.r(v0) = Call::sx(call.w(a0) + call.w(v0)); return; }
L_17ae4c:;
    { call.r(v0) = 0; return; }
}

// The words +0x1288 - +0x128C of a0, at least 0.
TTA_ROUTINE(0x194170, "fn_194170", leaf, v0)
{
    call.r(a0) = Call::sx(call.w(a0) + 0x1280u);
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0xcu)));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x8u)));
    call.r(v0) = Call::sx(call.w(v0) - call.w(a1));
    call.r(v1) = l05_sgn(call.r(v0)) < 0ll ? 1u : 0u;
    { if (call.r(v1) != 0) call.r(v0) = 0; return; }
}

// The float at +0x84 of the record at +0xAA0, or the default at 0x35BA64 for a null object.
TTA_ROUTINE(0x1683c0, "fn_1683c0", leaf, f0)
{
    { const bool c = call.r(a0) == 0; call.r(v0) = 0x360000ull; if (c) { goto L_1683d4; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0xaa0u)));
    { call.fbits(0) = call.load<uint32_t>((call.w(v0) + 0x84u)); return; }
L_1683d4:;
    { call.fbits(0) = call.load<uint32_t>((call.w(v0) + 0xffffba64u)); return; }
}

// Clears bit 1 of the halfword flags at +0x22 (none for a null object).
TTA_ROUTINE(0x1d8018, "fn_1d8018", leaf, none)
{
    { const bool c = call.r(a0) == 0; if (c) { goto L_1d802c; } }
    call.r(v0) = call.load<uint16_t>((call.w(a0) + 0x22u));
    call.r(v0) = call.r(v0) & 0xfffdull;
    call.store<uint16_t>((call.w(a0) + 0x22u), static_cast<uint16_t>(call.w(v0)));
L_1d802c:;
    return;
}

// Bit a1 of the word at +0x74 is clear.
TTA_ROUTINE(0x176380, "fn_176380", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x74u)));
    call.r(v0) = Call::sx(call.w(v0) >> (call.w(a1) & 31u));
    call.r(v0) = call.r(v0) ^ 0x1ull;
    { call.r(v0) = call.r(v0) & 0x1ull; return; }
}

// Copies the 12 bytes at a0 + 0x50 (a point) to a1.
TTA_ROUTINE(0x14fab8, "fn_14fab8", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x58u)));
    call.r(v1) = call.load<uint64_t>((call.w(a0) + 0x50u));
    call.store<uint32_t>((call.w(a1) + 0x8u), call.w(v0));
    { call.store<uint64_t>(call.w(a1), call.r(v1)); return; }
}

// Swaps the word at 0x3A9C50 for a0; returns the old one.
TTA_ROUTINE(0x1db3d8, "fn_1db3d8", leaf, v0)
{
    call.r(v1) = 0x3b0000ull;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0xffff9c50u)));
    { call.store<uint32_t>((call.w(v1) + 0xffff9c50u), call.w(a0)); return; }
}

// Sets the byte at +0x530 to 1.
TTA_ROUTINE(0x11dec8, "fn_11dec8", leaf, none)
{
    call.r(v0) = 0x1;
    { call.store<uint8_t>((call.w(a0) + 0x530u), static_cast<uint8_t>(call.w(v0))); return; }
}

// Sets bit 14 of the flags word at a0.
TTA_ROUTINE(0x1354f8, "fn_1354f8", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = call.r(v0) | 0x4000ull;
    { call.store<uint32_t>(call.w(a0), call.w(v0)); return; }
}

// Stores a1 at +8; returns 1.
TTA_ROUTINE(0x117528, "fn_117528", leaf, v0)
{
    call.store<uint32_t>((call.w(a0) + 0x8u), call.w(a1));
    { call.r(v0) = 0x1; return; }
}

// The address 0x3A45B0.
TTA_ROUTINE(0x15d0d0, "fn_15d0d0", leaf, v0)
{
    call.r(v0) = 0x3a0000ull;
    { call.r(v0) = Call::sx(call.w(v0) + 0x45b0u); return; }
}

// Stores a0 in the word at 0x359514.
TTA_ROUTINE(0x118b48, "fn_118b48", leaf, none)
{
    call.r(v0) = 0x360000ull;
    { call.store<uint32_t>((call.w(v0) + 0xffff9514u), call.w(a0)); return; }
}

// Stores a1 at +0x2C.
TTA_ROUTINE(0x1eb0c8, "fn_1eb0c8", leaf, none)
{
    { call.store<uint32_t>((call.w(a0) + 0x2cu), call.w(a1)); return; }
}

// a0 & 0x7F.
TTA_ROUTINE(0x1baba0, "fn_1baba0", leaf, v0)
{
    { call.r(v0) = call.r(a0) & 0x7full; return; }
}

