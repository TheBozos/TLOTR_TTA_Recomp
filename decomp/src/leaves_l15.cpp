// Small leaf routines, batch l15 (decomp/README.md, "Next"). Same rules as leaves.cpp: each does exactly what the
// original does to memory and to every register it writes, temporaries included. Written close to the original's
// instruction order (its branches as gotos) so that every register, flag and memory access matches; the FPU, VU0 and
// unaligned work goes through the engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped:
//   0x1bb488: two bozo_vu0_callms (VU0 microprogram calls) around its MMI work.
//   0x1bb238: reads COP0 register 9 (the Count register, bozo_cop0_read).
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, sp = 29;
    inline int64_t l15_sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t l15_sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
}

// Classifies a box (a0: x, y, z, half-size at +0xC) against a set of planes kept in a1 (+0x538..+0x574), the plane
// set chosen by a2's low byte: 2 when outside the depth range, else 2 (out), 4 (straddling) or 8 (in, beyond the far
// limit) from the side tests. A frustum-style visibility test.
TTA_ROUTINE(0x1bd8c8, "fn_1bd8c8", leaf, v0)
{
    switch (call.from)
    {
    case 0x1bd8e8: goto L_1bd8e8;
    default: break;
    }
    call.fbits(3) = call.load<uint32_t>(call.w(a0) + 0x8u);
    call.fbits(2) = call.load<uint32_t>(call.w(a0) + 0xcu);
    call.fbits(1) = call.load<uint32_t>(call.w(a1) + 0x53cu);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(3), call.fbits(2));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); call.r(a2) = call.r(a2) & 0xffull; if (c) { goto L_1bd8f0; } }
L_1bd8e8:;
    { call.r(v0) = 2; return; }
L_1bd8f0:;
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(3), call.fbits(2));
    call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0x538u);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); call.fbits(9) = call.fbits(0); if (c) { if (call.checkpoint(32, 0x1bd8e8)) return; goto L_1bd8e8; } }
    call.r(v1) = 1;
    { const bool c = call.r(a2) == call.r(v1); call.r(v0) = l15_sgn(call.r(a2)) < 2 ? 1u : 0u; if (c) { goto L_1bd94c; } }
    { const bool c = call.r(v0) == 0; call.r(v0) = 2; if (c) { goto L_1bd92c; } }
    { const bool c = call.r(a2) == 0; if (c) { call.fbits(7) = call.load<uint32_t>(call.w(a1) + 0x554u); goto L_1bd93c; } }
    if (call.checkpoint(32, 0x1bd8e8)) return;
    goto L_1bd8e8;
L_1bd92c:;
    { const bool c = call.r(a2) == call.r(v0); if (c) { call.fbits(7) = call.load<uint32_t>(call.w(a1) + 0x574u); goto L_1bd960; } }
    if (call.checkpoint(32, 0x1bd8e8)) return;
    goto L_1bd8e8;
L_1bd93c:;
    call.fbits(3) = call.load<uint32_t>(call.w(a1) + 0x548u);
    call.fbits(4) = call.load<uint32_t>(call.w(a1) + 0x550u);
    call.fbits(6) = call.load<uint32_t>(call.w(a1) + 0x54cu);
    goto L_1bd96c;
L_1bd94c:;
    call.fbits(7) = call.load<uint32_t>(call.w(a1) + 0x564u);
    call.fbits(3) = call.load<uint32_t>(call.w(a1) + 0x558u);
    call.fbits(4) = call.load<uint32_t>(call.w(a1) + 0x55cu);
    call.fbits(6) = call.load<uint32_t>(call.w(a1) + 0x560u);
    goto L_1bd96c;
L_1bd960:;
    call.fbits(3) = call.load<uint32_t>(call.w(a1) + 0x568u);
    call.fbits(4) = call.load<uint32_t>(call.w(a1) + 0x56cu);
    call.fbits(6) = call.load<uint32_t>(call.w(a1) + 0x570u);
L_1bd96c:;
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x8u);
    call.fbits(3) = call.fbits(3) ^ 0x80000000u;
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    call.fbits(8) = call.fbits(1);
    call.fbits(2) = call.load<uint32_t>(call.w(a0) + 0xcu);
    call.fbits(5) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(4));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(3));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(5), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(2), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); call.fbits(4) = call.fbits(2); if (c) { goto L_1bda2c; } }
    call.fbits(0) = call.fbits(0) ^ 0x80000000u;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(4)));
    if (bozo::fcond(call.ctx))
        call.r(v1) = 4;
    call.fbits(0) = call.fbits(5) ^ 0x80000000u;
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(4), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); if (c) { call.r(v1) = 2; goto L_1bda44; } }
    call.fbits(0) = call.fbits(0) ^ 0x80000000u;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(4)));
    if (bozo::fcond(call.ctx))
        call.r(v1) = 4;
    call.fbits(1) = call.fbits(6) ^ 0x80000000u;
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x4u);
    call.fbits(5) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(7));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(8), call.fbits(1));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(5), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(4), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); if (c) { call.r(v1) = 2; goto L_1bda44; } }
    call.fbits(0) = call.fbits(0) ^ 0x80000000u;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(4)));
    if (bozo::fcond(call.ctx))
        call.r(v1) = 4;
    call.fbits(0) = call.fbits(5) ^ 0x80000000u;
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(4), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { call.fbits(0) = call.fbits(0) ^ 0x80000000u; goto L_1bda34; } }
L_1bda2c:;
    call.r(v1) = 2;
    goto L_1bda44;
L_1bda34:;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(4)));
    if (bozo::fcond(call.ctx))
        call.r(v1) = 4;
L_1bda44:;
    call.r(v0) = 2;
    if (call.r(v1) != call.r(v0))
    {
        call.fbits(0) = bozo::fadd(call.ctx, call.fbits(8), call.fbits(4));
        bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(9)));
        if (bozo::fcond(call.ctx))
            call.r(v1) = 8;
    }
    call.r(v0) = call.r(v1);
}
TTA_RESUMES(0x1bd8c8, 0x1bd8e8);

// Appends to a ring of 0x130-byte records (a0: index +0x14 below the count +0x168, base +0x164): copies the indexed
// record's first 0x130 bytes to a0 + 0x18 (aligned or not), then refreshes +0x1C..+0x28 from the 0x2C-byte entry
// (table at +0) the record's first word names, unless either is -1; clears +0x10 when the ring is full. Steps +0x14.
TTA_ROUTINE(0x1ef508, "fn_1ef508", leaf, none)
{
    switch (call.from)
    {
    case 0x1ef540: goto L_1ef540;
    case 0x1ef594: goto L_1ef594;
    default: break;
    }
    call.r(a2) = call.r(a0);
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x14u));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x168u));
    call.r(v0) = l15_sgn(call.r(a1)) < l15_sgn(call.r(v0)) ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.r(v1) = 0x130; if (c) { goto L_1ef640; } }
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x164u));
    call.r(v1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a1), call.w(v1));
    call.r(a1) = Call::sx(call.w(a2) + 0x18u);
    call.r(v1) = Call::sx(call.w(a0) + call.w(v1));
    call.r(v0) = call.r(v1) | call.r(a1);
    call.r(v0) = call.r(v0) & 0x7ull;
    { const bool c = call.r(v0) == 0; call.r(v0) = Call::sx(call.w(v1) + 0x120u); if (c) { goto L_1ef594; } }
L_1ef540:;
    call.r(a0) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(v1) + 0x7u, call.r(a0));
    call.r(a0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v1), call.r(a0));
    call.r(a3) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(v1) + 0xfu, call.r(a3));
    call.r(a3) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v1) + 0x8u, call.r(a3));
    call.r(t0) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(v1) + 0x17u, call.r(t0));
    call.r(t0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v1) + 0x10u, call.r(t0));
    call.r(9) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(v1) + 0x1fu, call.r(9));
    call.r(9) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v1) + 0x18u, call.r(9));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(a1) + 0x7u, call.r(a0));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(a1), call.r(a0));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(a1) + 0xfu, call.r(a3));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(a1) + 0x8u, call.r(a3));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(a1) + 0x17u, call.r(t0));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(a1) + 0x10u, call.r(t0));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(a1) + 0x1fu, call.r(9));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(a1) + 0x18u, call.r(9));
    call.r(v1) = Call::sx(call.w(v1) + 0x20u);
    { const bool c = call.r(v1) != call.r(v0); call.r(a1) = Call::sx(call.w(a1) + 0x20u); if (c) { if (call.checkpoint(32, 0x1ef540)) return; goto L_1ef540; } }
    goto L_1ef5c0;
L_1ef594:;
    call.r(a0) = call.load<uint64_t>(call.w(v1));
    call.r(a3) = call.load<uint64_t>(call.w(v1) + 0x8u);
    call.r(t0) = call.load<uint64_t>(call.w(v1) + 0x10u);
    call.r(9) = call.load<uint64_t>(call.w(v1) + 0x18u);
    call.store<uint64_t>(call.w(a1), call.r(a0));
    call.store<uint64_t>(call.w(a1) + 0x8u, call.r(a3));
    call.store<uint64_t>(call.w(a1) + 0x10u, call.r(t0));
    call.store<uint64_t>(call.w(a1) + 0x18u, call.r(9));
    call.r(v1) = Call::sx(call.w(v1) + 0x20u);
    { const bool c = call.r(v1) != call.r(v0); call.r(a1) = Call::sx(call.w(a1) + 0x20u); if (c) { if (call.checkpoint(32, 0x1ef594)) return; goto L_1ef594; } }
L_1ef5c0:;
    call.r(v0) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(v1) + 0x7u, call.r(v0));
    call.r(v0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v1), call.r(v0));
    call.r(a0) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(v1) + 0xfu, call.r(a0));
    call.r(a0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v1) + 0x8u, call.r(a0));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(a1) + 0x7u, call.r(v0));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(a1), call.r(v0));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(a1) + 0xfu, call.r(a0));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(a1) + 0x8u, call.r(a0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x14u));
    call.r(a0) = 0x130;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x164u));
    call.r(a1) = 0xFFFFFFFFFFFFFFFFull;
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(a0));
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1)));
    { const bool c = call.r(v1) == call.r(a1); call.r(v0) = 0x2c; if (c) { goto L_1ef644; } }
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2)));
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(v0));
    call.r(a0) = Call::sx(call.w(a0) + call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
    { const bool c = call.r(v1) == call.r(a1); if (c) { call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x14u)); goto L_1ef648; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x20u));
    call.store<uint32_t>(call.w(a2) + 0x28u, call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x14u));
    call.store<uint32_t>(call.w(a2) + 0x1cu, call.w(v1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x18u));
    call.store<uint32_t>(call.w(a2) + 0x20u, call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x1cu));
    call.store<uint32_t>(call.w(a2) + 0x24u, call.w(v1));
    goto L_1ef644;
L_1ef640:;
    call.store<uint32_t>(call.w(a2) + 0x10u, 0u);
L_1ef644:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x14u));
L_1ef648:;
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    call.store<uint32_t>(call.w(a2) + 0x14u, call.w(v0));
}
TTA_RESUMES(0x1ef508, 0x1ef540, 0x1ef594);

// A curve's point at a key (a0: count +6, key index +4, 16-byte keys {t, x, y, z} at *+0xC, time at +0) into a1:
// zero for no keys, the only key's point, the last key's point at the end, else linear interpolation between keys
// index - 1 and index. Returns 1, or 0 when it interpolated.
TTA_ROUTINE(0x1ddd48, "fn_1ddd48", leaf, v0)
{
    call.r(a2) = call.r(a0);
    call.r(v1) = call.load<uint16_t>(call.w(a2) + 0x6u);
    { const bool c = call.r(v1) != 0; call.r(a3) = call.r(a1); if (c) { goto L_1ddd6c; } }
    call.store<uint32_t>(call.w(a3) + 0x8u, 0u);
    call.r(v0) = 1;
    call.store<uint32_t>(call.w(a3), 0u);
    call.store<uint32_t>(call.w(a3) + 0x4u, 0u);
    return;
L_1ddd6c:;
    call.r(v0) = 1;
    { const bool c = call.r(v1) != call.r(v0); if (c) { call.r(v0) = call.load<uint16_t>(call.w(a2) + 0x4u); goto L_1ddd98; } }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a2) + 0xcu));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0xcu);
    call.fbits(1) = call.load<uint32_t>(call.w(v1) + 0x4u);
    call.fbits(2) = call.load<uint32_t>(call.w(v1) + 0x8u);
    call.store<uint32_t>(call.w(a3) + 0x8u, call.fbits(0));
    call.store<uint32_t>(call.w(a3), call.fbits(1));
    call.store<uint32_t>(call.w(a3) + 0x4u, call.fbits(2));
    return;
L_1ddd98:;
    { const bool c = call.r(v0) == call.r(v1); if (c) { call.r(v1) = call.load<uint16_t>(call.w(a2) + 0x6u); goto L_1dde28; } }
    call.r(v1) = call.r(v0);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0xcu));
    call.r(v1) = Call::sx(call.w(v1) << 4);
    call.fbits(3) = call.load<uint32_t>(call.w(a2));
    call.r(a1) = Call::sx(call.w(v1) + 0xfffffff0u);
    call.r(v0) = 0;
    call.r(v1) = Call::sx(call.w(a0) + call.w(v1));
    call.r(a0) = Call::sx(call.w(a0) + call.w(a1));
    call.fbits(1) = call.load<uint32_t>(call.w(v1));
    call.fbits(4) = call.load<uint32_t>(call.w(a0));
    call.fbits(2) = call.load<uint32_t>(call.w(a0) + 0x4u);
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(4));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x4u);
    call.fbits(3) = bozo::fsub(call.ctx, call.fbits(3), call.fbits(4));
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(3) = bozo::fdiv(call.ctx, call.fbits(3), call.fbits(1));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(3));
    call.fbits(2) = bozo::fadd(call.ctx, call.fbits(2), call.fbits(0));
    call.store<uint32_t>(call.w(a3), call.fbits(2));
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x8u);
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x8u);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(3));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(call.w(a3) + 0x4u, call.fbits(1));
    call.fbits(2) = call.load<uint32_t>(call.w(a0) + 0xcu);
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0xcu);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(3));
    call.fbits(2) = bozo::fadd(call.ctx, call.fbits(2), call.fbits(0));
    call.store<uint32_t>(call.w(a3) + 0x8u, call.fbits(2));
    return;
L_1dde28:;
    call.r(v0) = 1;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0xcu));
    call.r(v1) = Call::sx(call.w(v1) << 4);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0xfffffff4u);
    call.store<uint32_t>(call.w(a3), call.fbits(0));
    call.r(v1) = call.load<uint16_t>(call.w(a2) + 0x6u);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0xcu));
    call.r(v1) = Call::sx(call.w(v1) << 4);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0xfffffff8u);
    call.store<uint32_t>(call.w(a3) + 0x4u, call.fbits(0));
    call.r(v1) = call.load<uint16_t>(call.w(a2) + 0x6u);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0xcu));
    call.r(v1) = Call::sx(call.w(v1) << 4);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0xfffffffcu);
    call.store<uint32_t>(call.w(a3) + 0x8u, call.fbits(0));
}

// The unit vector from a1 to a2 into a3 (through a stack slot); a0's vector instead when the two are closer than
// 0.001, and zero when the result's squared length is below 2^-30.
TTA_ROUTINE(0x1732d8, "fn_1732d8", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::vu0::sub(call.ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[9]);
    bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[9], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, acc, vf[9], bozo::vu0::bc(vf[9], 1), 8);
    bozo::vu0::madd(call.ctx, vf[9], acc, vf[31], bozo::vu0::bc(vf[9], 2), 8);
    std::memcpy(&call.ctx->r[t0], &vf[9], 16);
    call.fbits(1) = call.w(t0);
    call.fbits(1) = bozo::fsqrt(call.ctx, call.fbits(1));
    call.r(at) = 0x3a830000ull;
    call.r(at) = call.r(at) | 0x126full;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_173340; } }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a3), &call.ctx->r[t0]);
    goto L_173394;
L_173340:;
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a3), &vf[11]);
    bozo::vu0::add(call.ctx, vf[12], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[10], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[12], bozo::vu0::bc(vf[10], 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, vf[0].u[3], vf[10].u[0]);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(1) = call.w(t0);
    bozo::vu0::mul(call.ctx, vf[11], vf[9], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a3), &vf[11]);
    call.r(at) = 0x30800000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_173394; } }
    call.store<uint64_t>(call.w(a3), 0ull);
    call.store<uint32_t>(call.w(a3) + 0x8u, 0u);
L_173394:;
    call.r(sp) = Call::sx(call.w(sp) + 0x10u);
}

// a3 = (a0 x a1) x a2 with VU0's outer products (the cross product twice, through a stack slot): a triple product
// used to build a perpendicular in a plane.
TTA_ROUTINE(0x1b8010, "fn_1b8010", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[1]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &vf[2]);
    bozo::vu0::mul(call.ctx, vf[4], vf[1], vf[2], 15);
    bozo::vu0::sub(call.ctx, acc, vf[4], bozo::vu0::bc(vf[4], 1), 1);
    bozo::vu0::msub(call.ctx, acc, acc, vf[0], bozo::vu0::bc(vf[4], 2), 1);
    bozo::vu0::msub(call.ctx, vf[3], acc, vf[0], bozo::vu0::bc(vf[4], 0), 1);
    bozo::vu0::opmula(call.ctx, acc, vf[1], vf[2]);
    bozo::vu0::opmsub(call.ctx, vf[3], acc, vf[2], vf[1]);
    bozo::vu0::mul(call.ctx, acc, vf[2], bozo::vu0::bc(vf[1], 3), 14);
    bozo::vu0::madd(call.ctx, acc, acc, vf[1], bozo::vu0::bc(vf[2], 3), 14);
    bozo::vu0::madd(call.ctx, vf[3], acc, vf[3], bozo::vu0::bc(vf[0], 3), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &vf[3]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[1]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &vf[2]);
    bozo::vu0::mul(call.ctx, vf[4], vf[1], vf[2], 15);
    bozo::vu0::sub(call.ctx, acc, vf[4], bozo::vu0::bc(vf[4], 1), 1);
    bozo::vu0::msub(call.ctx, acc, acc, vf[0], bozo::vu0::bc(vf[4], 2), 1);
    bozo::vu0::msub(call.ctx, vf[3], acc, vf[0], bozo::vu0::bc(vf[4], 0), 1);
    bozo::vu0::opmula(call.ctx, acc, vf[1], vf[2]);
    bozo::vu0::opmsub(call.ctx, vf[3], acc, vf[2], vf[1]);
    bozo::vu0::mul(call.ctx, acc, vf[2], bozo::vu0::bc(vf[1], 3), 14);
    bozo::vu0::madd(call.ctx, acc, acc, vf[1], bozo::vu0::bc(vf[2], 3), 14);
    bozo::vu0::madd(call.ctx, vf[3], acc, vf[3], bozo::vu0::bc(vf[0], 3), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a3), &vf[3]);
    call.r(sp) = Call::sx(call.w(sp) + 0x10u);
}

// a0 = the point at distance f12 from a2 toward a1 (a2 + (a1 - a2) * f12 / |a1 - a2|); a1's point when the two are
// closer than 2^-23.
TTA_ROUTINE(0x146928, "fn_146928", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.fbits(1) = call.fbits(12);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::vu0::sub(call.ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[9]);
    bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[9], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, acc, vf[9], bozo::vu0::bc(vf[9], 1), 8);
    bozo::vu0::madd(call.ctx, vf[9], acc, vf[31], bozo::vu0::bc(vf[9], 2), 8);
    std::memcpy(&call.ctx->r[t0], &vf[9], 16);
    call.fbits(12) = call.w(t0);
    call.fbits(12) = bozo::fsqrt(call.ctx, call.fbits(12));
    call.r(at) = 0x34000000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_146994; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x8u));
    call.r(v1) = call.load<uint64_t>(call.w(a1));
    call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v0));
    call.store<uint64_t>(call.w(a0), call.r(v1));
    goto L_1469c0;
L_146994:;
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(1), call.fbits(12));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[12]);
    call.r(t0) = Call::sx(call.fbits(0));
    std::memcpy(&vf[11], &call.ctx->r[t0], 16);
    bozo::vu0::add(call.ctx, acc, vf[9], bozo::vu0::bc(vf[0], 0), 14);
    bozo::vu0::madd(call.ctx, vf[12], acc, vf[10], bozo::vu0::bc(vf[11], 0), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a0), &vf[12]);
L_1469c0:;
    call.r(sp) = Call::sx(call.w(sp) + 0x10u);
}

// Moves the value at 0x3F658C toward its target at 0x3F6590 by f12: rising, clamped to [0, target]; falling,
// clamped to [target, 1.0]. A fade level stepping toward its goal.
TTA_ROUTINE(0x20f358, "fn_20f358", leaf, none)
{
    call.r(v0) = 0x3f0000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0x4a10u);
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x1b7cu);
    call.fbits(1) = call.load<uint32_t>(call.w(v0) + 0x1b80u);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_20f3b4; } }
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(12));
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { goto L_20f39c; } }
    call.fbits(12) = call.fbits(0);
    goto L_20f3ac;
L_20f39c:;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(12)));
    if (bozo::fcond(call.ctx))
        call.fbits(12) = call.fbits(1);
L_20f3ac:;
    call.store<uint32_t>(call.w(v0) + 0x1b7cu, call.fbits(12));
    return;
L_20f3b4:;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { return; } }
    call.fbits(12) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(12));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); call.fbits(0) = call.fbits(1); if (c) { goto L_20f3f8; } }
    call.r(at) = 0x3f800000ull;
    call.fbits(1) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(12)));
    { const bool c = !bozo::fcond(call.ctx); call.fbits(0) = call.fbits(12); if (c) { goto L_20f3f8; } }
    call.fbits(0) = call.fbits(1);
L_20f3f8:;
    call.store<uint32_t>(call.w(v0) + 0x1b7cu, call.fbits(0));
}

// A cached sum over a list (a0: head +0, dirty byte +0x14): the total of the sizes (+0xC) of the nodes (next +4)
// whose flag bit 0 (+8) is clear, cached at +0xC, the largest at +0x10 (also into *a1 when a1 is set).
TTA_ROUTINE(0x1b9148, "fn_1b9148", leaf, v0)
{
    switch (call.from)
    {
    case 0x1b9168: goto L_1b9168;
    default: break;
    }
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 0x14u);
    call.r(t0) = 0;
    { const bool c = call.r(v0) == 0; call.r(a3) = 0; if (c) { goto L_1b919c; } }
    call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a0)));
    { const bool c = call.r(a2) == 0; if (c) { call.store<uint32_t>(call.w(a0) + 0x10u, call.w(a3)); goto L_1b9194; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x8u));
L_1b9168:;
    call.r(v0) = call.r(v0) & 0x1ull;
    { const bool c = call.r(v0) != 0; if (c) { call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x4u)); goto L_1b9188; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0xcu));
    call.r(v1) = call.r(a3) < call.r(v0) ? 1u : 0u;
    call.r(t0) = Call::sx(call.w(t0) + call.w(v0));
    if (call.r(v1) != 0)
        call.r(a3) = call.r(v0);
    call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x4u));
L_1b9188:;
    { const bool c = call.r(a2) != 0; if (c) { call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x8u)); if (call.checkpoint(32, 0x1b9168)) return; goto L_1b9168; } }
    call.store<uint32_t>(call.w(a0) + 0x10u, call.w(a3));
L_1b9194:;
    call.store<uint32_t>(call.w(a0) + 0xcu, call.w(t0));
    call.store<uint8_t>(call.w(a0) + 0x14u, 0);
L_1b919c:;
    if (call.r(a1) != 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x10u));
        call.store<uint32_t>(call.w(a1), call.w(v0));
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xcu));
}
TTA_RESUMES(0x1b9148, 0x1b9168);

// The index (0..3) of the first of an object's four 0x80-byte slots (from +0x4D0) that is in use, not flagged
// (+0x44) and whose float at +0x30 equals the object's +0x6D4; -1 if none.
TTA_ROUTINE(0x139188, "fn_139188", leaf, v0)
{
    switch (call.from)
    {
    case 0x1391a0: goto L_1391a0;
    default: break;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x4d0u));
    call.r(a2) = 0;
    call.r(v1) = Call::sx(call.w(a0) + 0x4d0u);
    call.r(a1) = 0;
    goto L_1391b0;
L_1391a0:;
    call.r(v0) = l15_sgn(call.r(a1)) < 4 ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.r(v1) = Call::sx(call.w(v1) + 0x80u); if (c) { goto L_1391e0; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
L_1391b0:;
    { const bool c = call.r(v0) == 0; if (c) { call.r(a1) = Call::sx(call.w(a1) + 0x1u); if (call.checkpoint(32, 0x1391a0)) return; goto L_1391a0; } }
    call.r(v0) = call.load<uint8_t>(call.w(v1) + 0x44u);
    { const bool c = call.r(v0) != 0; if (c) { call.r(a1) = Call::sx(call.w(a1) + 0x1u); if (call.checkpoint(32, 0x1391a0)) return; goto L_1391a0; } }
    call.fbits(1) = call.load<uint32_t>(call.w(v1) + 0x30u);
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x6d4u);
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { call.r(a1) = Call::sx(call.w(a1) + 0x1u); if (call.checkpoint(32, 0x1391a0)) return; goto L_1391a0; } }
    call.r(a2) = 1;
L_1391e0:;
    call.r(v0) = 0xFFFFFFFFFFFFFFFFull;
    if (call.r(a2) != 0)
        call.r(v0) = call.r(a1);
}
TTA_RESUMES(0x139188, 0x1391a0);

// a0 is one of 7, 8, 11, 25 or 107 (a set of ids).
TTA_ROUTINE(0x130028, "fn_130028", leaf, v0)
{
    call.r(v0) = 0xb;
    { const bool c = call.r(a0) == call.r(v0); call.r(v1) = 0; if (c) { goto L_13006c; } }
    call.r(v0) = l15_sgn(call.r(a0)) < 12 ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.r(v0) = l15_sgn(call.r(a0)) < 9 ? 1u : 0u; if (c) { goto L_130058; } }
    { const bool c = call.r(v0) == 0; call.r(v0) = l15_sgn(call.r(a0)) < 7 ? 1u : 0u; if (c) { goto L_130070; } }
    { const bool c = call.r(v0) != 0; if (c) { goto L_130070; } }
    call.r(v1) = 1;
    goto L_130070;
L_130058:;
    call.r(v0) = 0x19;
    { const bool c = call.r(a0) == call.r(v0); call.r(v0) = 0x6b; if (c) { goto L_13006c; } }
    { const bool c = call.r(a0) != call.r(v0); if (c) { goto L_130070; } }
L_13006c:;
    call.r(v1) = 1;
L_130070:;
    call.r(v0) = call.r(v1);
}

// The point at a0 + 0x10 pulled toward the one at a0: p = p0 + (p - p0) * k, k the float at +0x28 (xyz only); the
// float at +0x20 scaled by k too.
TTA_ROUTINE(0x1445f0, "fn_1445f0", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    call.r(v0) = Call::sx(call.w(a0) + 0x10u);
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x28u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[10]);
    call.r(t0) = Call::sx(call.fbits(1));
    bozo::vu0::sub(call.ctx, vf[10], vf[10], vf[9], 15);
    std::memcpy(&vf[11], &call.ctx->r[t0], 16);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[12]);
    bozo::vu0::add(call.ctx, acc, vf[9], bozo::vu0::bc(vf[0], 0), 14);
    bozo::vu0::madd(call.ctx, vf[12], acc, vf[10], bozo::vu0::bc(vf[11], 0), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &vf[12]);
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x20u);
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x28u);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.store<uint32_t>(call.w(a0) + 0x20u, call.fbits(0));
}

// Copies the object's words from +0xC into a1, as many as its signed byte count at +0x7E; returns the count.
TTA_ROUTINE(0x1175d8, "fn_1175d8", leaf, v0)
{
    switch (call.from)
    {
    case 0x1175e8: goto L_1175e8;
    default: break;
    }
    call.r(v0) = l15_sx8(call.load<uint8_t>(call.w(a0) + 0x7eu));
    { const bool c = l15_sgn(call.r(v0)) <= 0; call.r(a2) = 0; if (c) { return; } }
    call.r(v1) = Call::sx(call.w(a0) + 0xcu);
L_1175e8:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    call.r(a2) = Call::sx(call.w(a2) + 0x1u);
    call.r(v1) = Call::sx(call.w(v1) + 0x4u);
    call.store<uint32_t>(call.w(a1), call.w(v0));
    call.r(v0) = l15_sx8(call.load<uint8_t>(call.w(a0) + 0x7eu));
    call.r(v0) = l15_sgn(call.r(a2)) < l15_sgn(call.r(v0)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0; call.r(a1) = Call::sx(call.w(a1) + 0x4u); if (c) { if (call.checkpoint(32, 0x1175e8)) return; goto L_1175e8; } }
    call.r(v0) = l15_sx8(call.load<uint8_t>(call.w(a0) + 0x7eu));
}
TTA_RESUMES(0x1175d8, 0x1175e8);

// 1 when word a1 of the array at a0 + 0x210 is unique among the words before it, else 0.
TTA_ROUTINE(0x110df8, "fn_110df8", leaf, v0)
{
    switch (call.from)
    {
    case 0x110e10: goto L_110e10;
    default: break;
    }
    call.r(a0) = Call::sx(call.w(a0) + 0x210u);
    call.r(v0) = Call::sx(call.w(a1) << 2);
    call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
    call.r(v1) = 0;
    { const bool c = l15_sgn(call.r(a1)) <= 0; call.r(a2) = Call::sx(call.load<uint32_t>(call.w(v0))); if (c) { goto L_110e30; } }
L_110e10:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    { const bool c = call.r(v0) != call.r(a2); call.r(v1) = Call::sx(call.w(v1) + 0x1u); if (c) { goto L_110e24; } }
    call.r(v0) = 0;
    return;
L_110e24:;
    call.r(v0) = l15_sgn(call.r(v1)) < l15_sgn(call.r(a1)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0; call.r(a0) = Call::sx(call.w(a0) + 0x4u); if (c) { if (call.checkpoint(32, 0x110e10)) return; goto L_110e10; } }
L_110e30:;
    call.r(v0) = 1;
}
TTA_RESUMES(0x110df8, 0x110e10);

// Whether the float at a0 is at its rest value: 1.0 when the flag byte at 0x3EF7F0 is clear, 0.0 when it is set.
TTA_ROUTINE(0x1c6310, "fn_1c6310", leaf, v0)
{
    call.r(v1) = 0x3f0000ull;
    call.r(v0) = call.load<uint8_t>(call.w(v1) + 0xfffff7f0u);
    { const bool c = call.r(v0) == 0; call.fbits(1) = call.load<uint32_t>(call.w(a0)); if (c) { goto L_1c6340; } }
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); call.r(v0) = 0; if (c) { goto L_1c635c; } }
    return;
L_1c6340:;
    call.r(at) = 0x3f800000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); call.r(v0) = 0; if (c) { return; } }
L_1c635c:;
    call.r(v0) = 1;
}

// Splits a free block (a0: next +4, size +0xC) at a1 bytes: a new block at a0 + a1 + 0x10 takes the rest (size less
// a1 and its 0x10-byte header), linked after a0 (prev +0 = a0, next's prev = it), its flags (+8) copied.
TTA_ROUTINE(0x1b8ea8, "fn_1b8ea8", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xcu));
    call.r(v1) = Call::sx(call.w(a1) + 0x10u);
    call.r(a2) = Call::sx(call.w(a0) + call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + 0xfffffff0u);
    call.store<uint32_t>(call.w(a2), call.w(a0));
    call.r(v0) = Call::sx(call.w(v0) - call.w(a1));
    call.store<uint32_t>(call.w(a2) + 0xcu, call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x4u));
    call.store<uint32_t>(call.w(a2) + 0x4u, call.w(v1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x8u));
    call.store<uint32_t>(call.w(a2) + 0x8u, call.w(v0));
    if (call.r(v1) != 0)
        call.store<uint32_t>(call.w(v1), call.w(a2));
    call.store<uint32_t>(call.w(a0) + 0x4u, call.w(a2));
    call.store<uint32_t>(call.w(a0) + 0xcu, call.w(a1));
}

// The record at 0x3A2140, set up once (its words +0 = 0x37F920, +4 = 0x380208; the flag at 0x3A2148 set).
TTA_ROUTINE(0x1644c8, "fn_1644c8", leaf, v0)
{
    call.r(a3) = 0x3a0000ull;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x2148u));
    { const bool c = call.r(v0) != 0; call.r(a2) = 0x3a0000ull; if (c) { goto L_1644fc; } }
    call.r(v0) = 0x380000ull;
    call.r(v1) = 0x380000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0x208u);
    call.r(a0) = Call::sx(call.w(a2) + 0x2140u);
    call.store<uint32_t>(call.w(a0) + 0x4u, call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) + 0xfffff920u);
    call.r(a1) = 1;
    call.store<uint32_t>(call.w(a2) + 0x2140u, call.w(v1));
    call.store<uint32_t>(call.w(a3) + 0x2148u, call.w(a1));
L_1644fc:;
    call.r(v0) = Call::sx(call.w(a2) + 0x2140u);
}

// Whether the object has +4 set, a nonzero signed byte at +0x7E and +8 set.
TTA_ROUTINE(0x1174d8, "fn_1174d8", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x4u));
    if (call.r(v0) == 0)
        goto L_1174fc;
    call.r(v0) = l15_sx8(call.load<uint8_t>(call.w(a0) + 0x7eu));
    if (call.r(v0) == 0)
        goto L_1174fc;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x8u));
    if (call.r(v0) != 0)
    {
        call.r(v0) = 1;
        return;
    }
L_1174fc:;
    call.r(v0) = 0;
}

// An index against the object's count at +0x304: -1 for no count, 0 when a1 >= count, a1 when 0 <= a1 < count,
// count - 1 when a1 is negative.
TTA_ROUTINE(0x180758, "fn_180758", leaf, v0)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x304u));
    { const bool c = l15_sgn(call.r(v1)) > 0; call.r(v0) = l15_sgn(call.r(a1)) < l15_sgn(call.r(v1)) ? 1u : 0u; if (c) { goto L_18076c; } }
    call.r(v0) = 0xFFFFFFFFFFFFFFFFull;
    return;
L_18076c:;
    { const bool c = call.r(v0) == 0; call.r(v0) = 0; if (c) { return; } }
    { const bool c = l15_sgn(call.r(a1)) >= 0; call.r(v0) = call.r(a1); if (c) { return; } }
    call.r(v0) = Call::sx(call.w(v1) + 0xffffffffu);
}

// Sets bit 6 of slot a1's flags (a0 + 0x310 + a1 * 4) and its float at +0x350 to *a2 * f13 + f12.
TTA_ROUTINE(0x1744d0, "fn_1744d0", leaf, none)
{
    call.r(a1) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a0) + 0x310u);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.r(a0) = Call::sx(call.w(a0) + call.w(a1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    call.r(v0) = call.r(v0) | 0x40ull;
    call.store<uint32_t>(call.w(v1), call.w(v0));
    call.fbits(0) = call.load<uint32_t>(call.w(a2));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(13));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0x350u, call.fbits(0));
}

// Sets bit 2 of slot a1's flags (a0 + 0x310 + a1 * 4) and its float at +0x3B0 to the word at (*(a2 + 0xC)) + 4.
TTA_ROUTINE(0x174530, "fn_174530", leaf, none)
{
    call.r(a1) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a0) + 0x310u);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.r(a0) = Call::sx(call.w(a0) + call.w(a1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    call.r(v0) = call.r(v0) | 0x4ull;
    call.store<uint32_t>(call.w(v1), call.w(v0));
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a2) + 0xcu));
    call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0x4u);
    call.store<uint32_t>(call.w(a0) + 0x3b0u, call.fbits(0));
}

// Resets a curve header (a0): words +0 and +0xC cleared, halves +4, +6, +0xA cleared, +8 = 3.
TTA_ROUTINE(0x1dd908, "fn_1dd908", leaf, none)
{
    call.r(v0) = 3;
    call.store<uint16_t>(call.w(a0) + 0xau, 0);
    call.store<uint16_t>(call.w(a0) + 0x8u, static_cast<uint16_t>(call.w(v0)));
    call.store<uint32_t>(call.w(a0), 0u);
    call.store<uint16_t>(call.w(a0) + 0x4u, 0);
    call.store<uint16_t>(call.w(a0) + 0x6u, 0);
    call.store<uint32_t>(call.w(a0) + 0xcu, 0u);
}

// Whether the float at 0x3EF7CC is 0.
TTA_ROUTINE(0x1c60b0, "fn_1c60b0", leaf, v0)
{
    call.r(v0) = 0x3f0000ull;
    call.fbits(1) = 0;
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0xfffff7ccu);
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(0), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); call.r(v0) = 1; if (c) { return; } }
    call.r(v0) = 0;
}

// The float of entry (a0 & 0xFF) of the table at 0x35B56C (0x35B4E8 + 0x84).
TTA_ROUTINE(0x143578, "fn_143578", leaf, f0)
{
    call.r(a0) = call.r(a0) & 0xffull;
    call.r(v0) = 0x360000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0xffffb4e8u);
    call.r(a0) = Call::sx(call.w(a0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x84u);
}

// Initialises a small record: +0 = a1, byte +4 = a2, +8 = -1; returns it.
TTA_ROUTINE(0x17e198, "fn_17e198", leaf, v0)
{
    call.r(v1) = 0xFFFFFFFFFFFFFFFFull;
    call.store<uint32_t>(call.w(a0), call.w(a1));
    call.r(v0) = call.r(a0);
    call.store<uint8_t>(call.w(a0) + 0x4u, static_cast<uint8_t>(call.w(a2)));
    call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v1));
}

// a0 = the point at a1 (three words) with w = a2.
TTA_ROUTINE(0x247c68, "fn_247c68", leaf, none)
{
    call.r(v0) = call.load<uint64_t>(call.w(a1));
    call.store<uint64_t>(call.w(a0), call.r(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x8u));
    call.store<uint32_t>(call.w(a0) + 0xcu, call.w(a2));
    call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v1));
}

// Whether the word at a0 is 300.
TTA_ROUTINE(0x14af48, "fn_14af48", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = call.r(v0) ^ 0x12cull;
    call.r(v0) = call.r(v0) < 0x1ull ? 1u : 0u;
}

// *a1 = 0x10; returns 0xD0.
TTA_ROUTINE(0x232e60, "fn_232e60", leaf, v0)
{
    call.r(v1) = 0x10;
    call.r(v0) = 0xd0;
    call.store<uint32_t>(call.w(a1), call.w(v1));
}

// Sets the byte at 0x35D4D8 to a0.
TTA_ROUTINE(0x1a9350, "fn_1a9350", leaf, none)
{
    call.r(v0) = 0x360000ull;
    call.store<uint8_t>(call.w(v0) + 0xffffd4d8u, static_cast<uint8_t>(call.w(a0)));
}

// The word at 0x3D498C.
TTA_ROUTINE(0x169818, "fn_169818", leaf, v0)
{
    call.r(v1) = 0x3d0000ull;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x498cu));
}

// The address 0x35BD3C (a global record).
TTA_ROUTINE(0x1908f0, "fn_1908f0", leaf, v0)
{
    call.r(v0) = 0x360000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0xffffbd3cu);
}

// Clears the byte at +0x530 of the object.
TTA_ROUTINE(0x11ded8, "fn_11ded8", leaf, none)
{
    call.store<uint8_t>(call.w(a0) + 0x530u, 0);
}

// Clears the word at +0x26C of the object.
TTA_ROUTINE(0x15f3a8, "fn_15f3a8", leaf, none)
{
    call.store<uint32_t>(call.w(a0) + 0x26cu, 0u);
}

// Returns 0.
TTA_ROUTINE(0x15e0a8, "fn_15e0a8", leaf, v0)
{
    call.r(v0) = 0;
}
