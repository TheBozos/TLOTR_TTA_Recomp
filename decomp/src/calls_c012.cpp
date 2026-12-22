// Routines that call others, batch c012 (decomp/README.md, "Next"). Same rules as calls.cpp: the frame written as the
// original writes it, each call through Call::callGuest at the original's call site, every return address and every
// loop head with a back-edge checkpoint a label (TTA_RESUMES), where the routine runs on from the guest state alone.
// The FPU work goes through the engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped: none.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, s0 = 16, s1 = 17,
                  s2 = 18, s3 = 19, s4 = 20, s5 = 21, sp = 29, ra = 31;

    // addiu sp, sp, -size / +size
    inline void c012_grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c012_shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c012_saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c012_loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits.
    inline void c012_saveQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::store128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    inline void c012_loadQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::load128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    // swc1 f, offset(sp) / lwc1 f, offset(sp)
    inline void c012_saveF(const Call &call, int f, uint32_t offset) { call.store<uint32_t>(call.sp() + offset, call.fbits(f)); }
    inline void c012_loadF(const Call &call, int f, uint32_t offset) { call.fbits(f) = call.load<uint32_t>(call.sp() + offset); }
    // lw: a word, sign-extended. lh: a halfword, sign-extended. lhu: zero-extended.
    inline uint64_t c012_lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
    inline uint64_t c012_lh(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int16_t>(call.load<uint16_t>(address)));
    }
    inline uint64_t c012_lhu(const Call &call, uint32_t address) { return call.load<uint16_t>(address); }
    inline int64_t c012_sgn(uint64_t v) { return static_cast<int64_t>(v); }
}

// Five optional parts of a record a0, each drawn when its count is set: fn_210570, fn_210330, fn_13ae70, fn_13afd0 and
// fn_13b130 over the part's table at the record's index times a1 (the stride per part), with a2, a3, t0, t1, t2.
TTA_ROUTINE(0x13b448, "fn_13b448", calls, v0)
{
    switch (call.from)
    {
    case 0x13b4ac: goto L_13b4ac;
    case 0x13b4dc: goto L_13b4dc;
    case 0x13b508: goto L_13b508;
    case 0x13b538: goto L_13b538;
    case 0x13b560: goto L_13b560;
    default: break;
    }
    c012_grow(call, 0x70);
    c012_saveQ(call, s0, 0x60);
    c012_saveQ(call, s1, 0x50);
    call.r(s0) = call.r(a0);
    c012_saveQ(call, s2, 0x40);
    call.r(s1) = call.r(a1);
    c012_saveQ(call, s3, 0x30);
    call.r(a1) = call.r(a2);
    c012_saveQ(call, s4, 0x20);
    call.r(s2) = call.r(a3);
    c012_saveQ(call, s5, 0x10);
    call.r(s3) = call.r(t0);
    c012_saveD(call, ra, 0);
    call.r(s4) = call.r(t1);
    call.r(v0) = c012_lh(call, call.w(s0) + 0x2eu);
    { const bool c = call.r(v0) == 0; call.r(s5) = call.r(t2); if (c) { goto L_13b4ac; } }
    call.r(a0) = c012_lh(call, call.w(s0) + 0x5au);
    call.r(a2) = 1;
    call.r(v0) = c012_lw(call, call.w(s0) + 0xacu);
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(a3) = c012_lw(call, call.w(s0) + 0xccu);
    call.r(t0) = c012_lw(call, call.w(s0) + 0xa8u);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x210570, 0x13b4ac))
        return;
L_13b4ac:;
    call.r(v0) = c012_lh(call, call.w(s0) + 0xau);
    { const bool c = call.r(v0) == 0; call.r(a1) = call.r(s2); if (c) { goto L_13b4dc; } }
    call.r(a0) = c012_lh(call, call.w(s0) + 0x58u);
    call.r(v0) = c012_lw(call, call.w(s0) + 0xa0u);
    call.r(a2) = 1;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(a3) = c012_lw(call, call.w(s0) + 0xd0u);
    call.r(t0) = c012_lw(call, call.w(s0) + 0xa4u);
    call.r(a0) = Call::sx(call.w(a0) << 1);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x210330, 0x13b4dc))
        return;
L_13b4dc:;
    call.r(v0) = c012_lh(call, call.w(s0) + 0x76u);
    { const bool c = call.r(v0) == 0; call.r(a1) = call.r(s3); if (c) { goto L_13b508; } }
    call.r(a0) = c012_lh(call, call.w(s0) + 0x7au);
    call.r(v0) = c012_lw(call, call.w(s0) + 0xc0u);
    call.r(a3) = 1;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(a2) = c012_lw(call, call.w(s0) + 0xc8u);
    call.r(t0) = c012_lw(call, call.w(s0) + 0xd4u);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x13ae70, 0x13b508))
        return;
L_13b508:;
    call.r(v0) = c012_lh(call, call.w(s0) + 0x74u);
    { const bool c = call.r(v0) == 0; call.r(a1) = call.r(s4); if (c) { goto L_13b538; } }
    call.r(a0) = c012_lh(call, call.w(s0) + 0x78u);
    call.r(v0) = c012_lw(call, call.w(s0) + 0xbcu);
    call.r(a3) = 1;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(a2) = c012_lw(call, call.w(s0) + 0xc4u);
    call.r(t0) = c012_lw(call, call.w(s0) + 0xd8u);
    call.r(a0) = Call::sx(call.w(a0) << 1);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x13afd0, 0x13b538))
        return;
L_13b538:;
    call.r(a0) = c012_lh(call, call.w(s0) + 0x72u);
    { const bool c = call.r(a0) == 0; call.r(v0) = 0xc; if (c) { goto L_13b560; } }
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(v1) = c012_lw(call, call.w(s0) + 0xb4u);
    call.r(a1) = call.r(s5);
    call.r(a2) = 1;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v0));
    call.r(a0) = Call::sx(call.w(v1) + call.w(a0));
    if (call.callGuest(8, 0x13b130, 0x13b560))
        return;
L_13b560:;
    c012_loadQ(call, s0, 0x60);
    call.r(v0) = 1;
    c012_loadQ(call, s1, 0x50);
    c012_loadQ(call, s2, 0x40);
    c012_loadQ(call, s3, 0x30);
    c012_loadQ(call, s4, 0x20);
    c012_loadQ(call, s5, 0x10);
    c012_loadD(call, ra, 0);
    c012_shrink(call, 0x70);
}
TTA_RESUMES(0x13b448, 0x13b4ac, 0x13b4dc, 0x13b508, 0x13b538, 0x13b560);

// For a2 triples of 16-bit angles at a0 (6 bytes each), fn_21a568(a1 + 16 * i) with each angle as -(n * 2 pi / 65536)
// in f12-f14: rotation matrices from packed angles.
TTA_ROUTINE(0x13b588, "fn_13b588", calls, none)
{
    switch (call.from)
    {
    case 0x13b5d0: goto L_13b5d0;
    case 0x13b634: goto L_13b634;
    default: break;
    }
    c012_grow(call, 0x50);
    c012_saveQ(call, s0, 0x30);
    c012_saveQ(call, s2, 0x10);
    call.r(s0) = call.r(a0);
    c012_saveQ(call, s1, 0x20);
    call.r(s2) = call.r(a1);
    c012_saveD(call, ra, 0);
    c012_saveF(call, 21, 0x48);
    { const bool c = c012_sgn(call.r(a2)) <= 0; c012_saveF(call, 20, 0x40); if (c) { goto L_13b63c; } }
    call.r(at) = 0x40c90000ull;
    call.r(at) = call.r(at) | 0xfdbull; // 2 pi
    call.fbits(21) = call.w(at);
    call.r(s1) = call.r(a2);
    call.r(at) = 0x37800000ull; // 1 / 65536
    call.fbits(20) = call.w(at);
    call.r(a1) = c012_lhu(call, call.w(s0) + 0x2u);
L_13b5d0:;
    call.r(a0) = call.r(s2);
    call.r(v0) = c012_lhu(call, call.w(s0) + 0x4u);
    call.r(s2) = Call::sx(call.w(s2) + 0x10u);
    call.r(v1) = c012_lhu(call, call.w(s0));
    call.fbits(12) = call.w(a1);
    call.fbits(12) = bozo::ps2f::fromInt(call.fbits(12));
    call.fbits(13) = call.w(v0);
    call.fbits(13) = bozo::ps2f::fromInt(call.fbits(13));
    call.r(s0) = Call::sx(call.w(s0) + 0x6u);
    call.fbits(14) = call.w(v1);
    call.fbits(14) = bozo::ps2f::fromInt(call.fbits(14));
    call.r(s1) = Call::sx(call.w(s1) + 0xffffffffu);
    call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(21));
    call.fbits(13) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(21));
    call.fbits(14) = bozo::fmul(call.ctx, call.fbits(14), call.fbits(21));
    call.fbits(12) = call.fbits(12) ^ 0x80000000u;
    call.fbits(13) = call.fbits(13) ^ 0x80000000u;
    call.fbits(14) = call.fbits(14) ^ 0x80000000u;
    call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(20));
    call.fbits(13) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(20));
    call.fbits(14) = bozo::fmul(call.ctx, call.fbits(14), call.fbits(20));
    if (call.callGuest(8, 0x21a568, 0x13b634))
        return;
L_13b634:;
    if (call.r(s1) != 0)
    {
        call.r(a1) = c012_lhu(call, call.w(s0) + 0x2u);
        if (call.checkpoint(32, 0x13b5d0))
            return;
        goto L_13b5d0;
    }
L_13b63c:;
    c012_loadQ(call, s0, 0x30);
    c012_loadQ(call, s1, 0x20);
    c012_loadQ(call, s2, 0x10);
    c012_loadD(call, ra, 0);
    c012_loadF(call, 21, 0x48);
    c012_loadF(call, 20, 0x40);
    c012_shrink(call, 0x50);
}
TTA_RESUMES(0x13b588, 0x13b5d0, 0x13b634);

// fn_21a568(a1) with the three 16-bit angles at a0 as -(n * 2 pi / 65536) in f14, f12, f13: one packed rotation.
TTA_ROUTINE(0x13b660, "fn_13b660", calls, none)
{
    if (call.from == 0)
    {
        c012_grow(call, 0x10);
        call.r(v0) = call.r(a0);
        c012_saveD(call, ra, 0);
        call.r(a0) = call.r(a1);
        call.r(at) = 0x40c90000ull;
        call.r(at) = call.r(at) | 0xfdbull; // 2 pi
        call.fbits(1) = call.w(at);
        call.r(a2) = c012_lhu(call, call.w(v0));
        call.r(v1) = c012_lhu(call, call.w(v0) + 0x2u);
        call.r(a1) = c012_lhu(call, call.w(v0) + 0x4u);
        call.fbits(14) = call.w(a2);
        call.fbits(14) = bozo::ps2f::fromInt(call.fbits(14));
        call.fbits(12) = call.w(v1);
        call.fbits(12) = bozo::ps2f::fromInt(call.fbits(12));
        call.r(at) = 0x37800000ull; // 1 / 65536
        call.fbits(0) = call.w(at);
        call.fbits(13) = call.w(a1);
        call.fbits(13) = bozo::ps2f::fromInt(call.fbits(13));
        call.fbits(14) = bozo::fmul(call.ctx, call.fbits(14), call.fbits(1));
        call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(1));
        call.fbits(13) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(1));
        call.fbits(14) = call.fbits(14) ^ 0x80000000u;
        call.fbits(12) = call.fbits(12) ^ 0x80000000u;
        call.fbits(13) = call.fbits(13) ^ 0x80000000u;
        call.fbits(14) = bozo::fmul(call.ctx, call.fbits(14), call.fbits(0));
        call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(0));
        call.fbits(13) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(0));
        if (call.callGuest(8, 0x21a568, 0x13b6dc))
            return;
    }
    c012_loadD(call, ra, 0);
    c012_shrink(call, 0x10);
}
TTA_RESUMES(0x13b660, 0x13b6dc);

// Walks the a1 list's entries (+0x18, count +4), summing their values from a0's table (+0x1C8) until the sum passes
// f12; then fn_13da98 on that entry with f12/f13 made relative to the sum before it. 0 when the list is empty or never
// passes f12.
TTA_ROUTINE(0x13ba68, "fn_13ba68", calls, v0)
{
    switch (call.from)
    {
    case 0x13ba88: goto L_13ba88;
    case 0x13ba98: goto L_13ba98;
    case 0x13bab0: goto L_13bab0;
    default: break;
    }
    c012_grow(call, 0x10);
    call.fbits(1) = 0;
    c012_saveD(call, ra, 0);
    call.r(t0) = c012_lw(call, call.w(a1) + 0x4u);
    { const bool c = call.r(t0) != 0; call.r(v0) = 0; if (c) { goto L_13baa0; } }
    c012_loadD(call, ra, 0);
    goto L_13baf0;
L_13ba88:;
    call.fbits(13) = bozo::fsub(call.ctx, call.fbits(13), call.fbits(1));
    call.r(a1) = call.r(v1);
    call.fbits(12) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(1));
    if (call.callGuest(8, 0x13da98, 0x13ba98))
        return;
L_13ba98:;
    c012_loadD(call, ra, 0);
    goto L_13baf0;
L_13baa0:;
    { const bool c = c012_sgn(call.r(t0)) <= 0; call.r(a3) = 0; if (c) { goto L_13bae8; } }
    call.r(t1) = c012_lw(call, call.w(a0) + 0x1c8u);
    call.r(a1) = Call::sx(call.w(a1) + 0x18u);
L_13bab0:;
    call.r(v1) = c012_lw(call, call.w(a1));
    call.r(v0) = c012_lw(call, call.w(v1) + 0x8u);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(t1));
    call.fbits(0) = call.load<uint32_t>(call.w(v0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(0)));
    {
        const bool c = bozo::fcond(call.ctx);
        call.r(a3) = Call::sx(call.w(a3) + 0x1u);
        if (c)
        {
            if (call.checkpoint(32, 0x13ba88))
                return;
            goto L_13ba88;
        }
    }
    call.fbits(1) = call.fbits(0);
    call.r(v0) = c012_sgn(call.r(a3)) < c012_sgn(call.r(t0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a1) = Call::sx(call.w(a1) + 0x4u);
        if (c)
        {
            if (call.checkpoint(32, 0x13bab0))
                return;
            goto L_13bab0;
        }
    }
L_13bae8:;
    call.r(v0) = 0;
    c012_loadD(call, ra, 0);
L_13baf0:;
    c012_shrink(call, 0x10);
}
TTA_RESUMES(0x13ba68, 0x13ba88, 0x13ba98, 0x13bab0);

// Weighted pick over the a1 list's entries (+0x18, count +4), leaving out the one its +0xC record's value names (when
// set): the total weight times fn_13a1f8's random float, then the index of the entry where the running sum reaches it.
TTA_ROUTINE(0x13baf8, "fn_13baf8", calls, v0)
{
    switch (call.from)
    {
    case 0x13bb58: goto L_13bb58;
    case 0x13bb84: goto L_13bb84;
    case 0x13bba0: goto L_13bba0;
    default: break;
    }
    c012_grow(call, 0x40);
    call.r(a2) = 0;
    c012_saveQ(call, s0, 0x20);
    c012_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a1);
    c012_saveF(call, 20, 0x30);
    call.r(s1) = Call::sx(0xffffffffu);
    c012_saveD(call, ra, 0);
    call.fbits(20) = 0;
    call.r(v1) = c012_lw(call, call.w(s0) + 0xcu);
    call.r(a1) = c012_lw(call, call.w(a0) + 0x1c8u);
    call.r(v0) = c012_lw(call, call.w(v1));
    call.r(a0) = c012_lw(call, call.w(v1) + 0x4u);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(a3) = c012_lw(call, call.w(s0) + 0x4u);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
    call.fbits(0) = call.load<uint32_t>(call.w(v0));
    call.fbits(1) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v1) = Call::sx(call.fbits(1));
    {
        const bool c = c012_sgn(call.r(a3)) <= 0;
        if (call.r(a0) != 0) // movn s1, v1, a0
            call.r(s1) = call.r(v1);
        if (c) { goto L_13bb7c; }
    }
    call.r(a1) = call.r(a3);
    call.r(a0) = Call::sx(call.w(s0) + 0x18u);
L_13bb58:;
    { const bool c = call.r(a2) == call.r(s1); call.r(a2) = Call::sx(call.w(a2) + 0x1u); if (c) { goto L_13bb70; } }
    call.r(v0) = c012_lw(call, call.w(a0));
    call.r(v1) = c012_lw(call, call.w(v0) + 0x10u);
    call.fbits(0) = call.load<uint32_t>(call.w(v1));
    call.fbits(20) = bozo::fadd(call.ctx, call.fbits(20), call.fbits(0));
L_13bb70:;
    call.r(v0) = c012_sgn(call.r(a2)) < c012_sgn(call.r(a1)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a0) = Call::sx(call.w(a0) + 0x4u);
        if (c)
        {
            if (call.checkpoint(32, 0x13bb58))
                return;
            goto L_13bb58;
        }
    }
L_13bb7c:;
    if (call.callGuest(8, 0x13a1f8, 0x13bb84))
        return;
L_13bb84:;
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(20));
    call.r(v0) = c012_lw(call, call.w(s0) + 0x4u);
    call.fbits(20) = 0;
    { const bool c = c012_sgn(call.r(v0)) <= 0; call.r(a2) = 0; if (c) { goto L_13bbd8; } }
    call.r(a0) = call.r(v0);
    call.r(a1) = Call::sx(call.w(s0) + 0x18u);
L_13bba0:;
    if (call.r(a2) == call.r(s1))
    {
        call.r(a2) = Call::sx(call.w(a2) + 0x1u);
        goto L_13bbcc;
    }
    call.r(v0) = c012_lw(call, call.w(a1));
    call.r(v1) = c012_lw(call, call.w(v0) + 0x10u);
    call.fbits(0) = call.load<uint32_t>(call.w(v1));
    call.fbits(20) = bozo::fadd(call.ctx, call.fbits(20), call.fbits(0));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(1), call.fbits(20)));
    { const bool c = bozo::fcond(call.ctx); call.r(v0) = call.r(a2); if (c) { goto L_13bbdc; } }
    call.r(a2) = Call::sx(call.w(a2) + 0x1u);
L_13bbcc:;
    call.r(v0) = c012_sgn(call.r(a2)) < c012_sgn(call.r(a0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a1) = Call::sx(call.w(a1) + 0x4u);
        if (c)
        {
            if (call.checkpoint(32, 0x13bba0))
                return;
            goto L_13bba0;
        }
    }
L_13bbd8:;
    call.r(v0) = 0;
L_13bbdc:;
    c012_loadQ(call, s0, 0x20);
    c012_loadQ(call, s1, 0x10);
    c012_loadD(call, ra, 0);
    c012_loadF(call, 20, 0x30);
    c012_shrink(call, 0x40);
}
TTA_RESUMES(0x13baf8, 0x13bb58, 0x13bb84, 0x13bba0);

// 0 when a0 has bit 0x10; else fn_13b798 with f12 and f13 swapped.
TTA_ROUTINE(0x13bbf8, "fn_13bbf8", calls, v0)
{
    switch (call.from)
    {
    case 0x13bc18: goto L_13bc18;
    default: break;
    }
    c012_grow(call, 0x10);
    call.fbits(0) = call.fbits(12);
    c012_saveD(call, ra, 0);
    call.r(v0) = call.r(a0) & 0x10ull;
    { const bool c = call.r(v0) != 0; call.fbits(12) = call.fbits(13); if (c) { goto L_13bc20; } }
    call.fbits(13) = call.fbits(0);
    if (call.callGuest(8, 0x13b798, 0x13bc18))
        return;
L_13bc18:;
    c012_loadD(call, ra, 0);
    goto L_13bc28;
L_13bc20:;
    call.r(v0) = 0;
    c012_loadD(call, ra, 0);
L_13bc28:;
    c012_shrink(call, 0x10);
}
TTA_RESUMES(0x13bbf8, 0x13bc18);

// Steps the a1 list's current index (its +0xC record's slot in a0's table +0x1C8) when the slot is below the count:
// unless t0 is set or a0's +0x10 and +0x14 floats match, fn_13bbf8 decides whether to; the choice comes from the a3
// routine, the blend from fn_13e848, and the new index is stored back (as a float). Then fn_13da98 on the current entry.
TTA_ROUTINE(0x13bc30, "fn_13bc30", calls, v0)
{
    switch (call.from)
    {
    case 0x13bce8: goto L_13bce8;
    case 0x13bd04: goto L_13bd04;
    case 0x13bd4c: goto L_13bd4c;
    case 0x13bdb0: goto L_13bdb0;
    default: break;
    }
    c012_grow(call, 0x90);
    c012_saveQ(call, s0, 0x60);
    c012_saveQ(call, s1, 0x50);
    call.r(s0) = call.r(a3);
    c012_saveQ(call, s2, 0x40);
    call.r(s1) = call.r(a1);
    c012_saveQ(call, s3, 0x30);
    call.r(s2) = call.r(a0);
    c012_saveF(call, 22, 0x80);
    call.r(s3) = call.r(a2);
    c012_saveF(call, 21, 0x78);
    call.fbits(22) = call.fbits(14);
    c012_saveF(call, 20, 0x70);
    call.fbits(21) = call.fbits(13);
    c012_saveQ(call, s5, 0x10);
    call.fbits(20) = call.fbits(12);
    c012_saveD(call, ra, 0);
    c012_saveQ(call, s4, 0x20);
    call.r(s4) = c012_lw(call, call.w(s1) + 0xcu);
    call.r(v1) = c012_lw(call, call.w(s2) + 0x1c8u);
    call.fbits(0) = call.load<uint32_t>(call.w(s1) + 0x4u);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.r(v0) = c012_lw(call, call.w(s4));
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.fbits(1) = call.load<uint32_t>(call.w(v0));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); call.r(v0) = 0; if (c) { goto L_13bdb0; } }
    call.fbits(1) = call.load<uint32_t>(call.w(s2) + 0x10u);
    call.fbits(0) = call.load<uint32_t>(call.w(s2) + 0x14u);
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
    if (bozo::fcond(call.ctx))
        goto L_13bce8;
    { const bool c = call.r(t0) != 0; call.r(v0) = 1; if (c) { goto L_13bce8; } }
    call.r(v0) = c012_lw(call, call.w(s1) + 0x8u);
    call.fbits(12) = call.fbits(21);
    call.fbits(13) = call.fbits(20);
    call.r(a0) = call.r(s3);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.fbits(14) = call.load<uint32_t>(call.w(v0));
    if (call.callGuest(8, 0x13bbf8, 0x13bce8))
        return;
L_13bce8:;
    { const bool c = call.r(v0) == 0; call.r(s5) = Call::sx(call.w(s1) + 0x18u); if (c) { goto L_13bd70; } }
    call.fbits(12) = call.fbits(20);
    call.r(a0) = call.r(s2);
    call.r(a1) = call.r(s1);
    {
        const uint32_t target = call.w(s0);
        call.r(a2) = call.r(s3);
        if (call.callGuest(8, target, 0x13bd04))
            return;
    }
L_13bd04:;
    call.r(s0) = call.r(v0);
    call.r(v1) = c012_lw(call, call.w(s1) + 0x8u);
    call.r(v0) = Call::sx(call.w(s0) << 2);
    call.r(a3) = c012_lw(call, call.w(s2) + 0x1c8u);
    call.r(v0) = Call::sx(call.w(s5) + call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) << 2);
    call.r(a0) = c012_lw(call, call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) + call.w(a3));
    call.fbits(13) = call.load<uint32_t>(call.w(v1));
    call.fbits(14) = call.fbits(20);
    call.r(v0) = c012_lw(call, call.w(a0) + 0x8u);
    call.r(a1) = call.r(s1);
    call.r(a0) = call.r(s2);
    call.r(a2) = call.r(s3);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a3));
    call.fbits(12) = call.load<uint32_t>(call.w(v0));
    if (call.callGuest(8, 0x13e848, 0x13bd4c))
        return;
L_13bd4c:;
    call.r(v0) = c012_lw(call, call.w(s4));
    call.fbits(1) = call.w(s0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.r(v1) = c012_lw(call, call.w(s2) + 0x1c8u);
    call.fbits(20) = call.fbits(0);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.store<uint32_t>(call.w(v0), call.fbits(1));
L_13bd70:;
    call.r(v0) = c012_lw(call, call.w(s4));
    call.r(v1) = c012_lw(call, call.w(s2) + 0x1c8u);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.fbits(0) = call.load<uint32_t>(call.w(v0));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v1) = Call::sx(call.fbits(8));
    call.r(v1) = Call::sx(call.w(v1) << 2);
    call.r(a0) = call.r(s2);
    call.r(v1) = Call::sx(call.w(s5) + call.w(v1));
    call.fbits(12) = call.fbits(20);
    call.r(a1) = c012_lw(call, call.w(v1));
    call.fbits(13) = call.fbits(21);
    call.r(a2) = call.r(s3);
    call.fbits(14) = call.fbits(22);
    if (call.callGuest(8, 0x13da98, 0x13bdb0))
        return;
L_13bdb0:;
    c012_loadQ(call, s0, 0x60);
    c012_loadQ(call, s1, 0x50);
    c012_loadQ(call, s2, 0x40);
    c012_loadQ(call, s3, 0x30);
    c012_loadQ(call, s4, 0x20);
    c012_loadQ(call, s5, 0x10);
    c012_loadD(call, ra, 0);
    c012_loadF(call, 22, 0x80);
    c012_loadF(call, 21, 0x78);
    c012_loadF(call, 20, 0x70);
    c012_shrink(call, 0x90);
}
TTA_RESUMES(0x13bc30, 0x13bce8, 0x13bd04, 0x13bd4c, 0x13bdb0);

// fn_13bc30 with fn_13baf8 (the weighted pick) as the chooser and t0 = 0.
TTA_ROUTINE(0x13bde0, "fn_13bde0", calls, v0)
{
    if (call.from == 0)
    {
        c012_grow(call, 0x10);
        call.r(a3) = 0x140000ull;
        c012_saveD(call, ra, 0);
        call.r(a3) = Call::sx(call.w(a3) + 0xffffbaf8u); // 0x13BAF8
        call.r(t0) = 0;
        if (call.callGuest(8, 0x13bc30, 0x13bdf8))
            return;
    }
    c012_loadD(call, ra, 0);
    c012_shrink(call, 0x10);
}
TTA_RESUMES(0x13bde0, 0x13bdf8);

// f14 when a2 has any of 0x68; else f13 * (f14 / f12), and with a3 set fn_13e830 runs first with f12 = (that - f14) /
// f15.
TTA_ROUTINE(0x13be88, "fn_13be88", calls, f0)
{
    switch (call.from)
    {
    case 0x13bec8: goto L_13bec8;
    default: break;
    }
    c012_grow(call, 0x20);
    call.r(a2) = call.r(a2) & 0x68ull;
    c012_saveD(call, ra, 0);
    { const bool c = call.r(a2) != 0; c012_saveF(call, 20, 0x10); if (c) { goto L_13bed0; } }
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(14), call.fbits(12));
    call.fbits(20) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(0));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(20), call.fbits(14));
    call.fbits(12) = bozo::fdiv(call.ctx, call.fbits(1), call.fbits(15));
    { const bool c = call.r(a3) == 0; call.fbits(0) = call.fbits(20); if (c) { goto L_13bed8; } }
    if (call.callGuest(8, 0x13e830, 0x13bec8))
        return;
L_13bec8:;
    call.fbits(0) = call.fbits(20);
    goto L_13bed8;
L_13bed0:;
    call.fbits(20) = call.fbits(14);
    call.fbits(0) = call.fbits(20);
L_13bed8:;
    c012_loadD(call, ra, 0);
    c012_loadF(call, 20, 0x10);
    c012_shrink(call, 0x20);
}
TTA_RESUMES(0x13be88, 0x13bec8);

// fn_1403f8 on the a1 list's +0xC record's first word, then its (result - +4) / +8 stored in a0's table (+0x1C8) at the
// record's +0xC slot, then fn_13bee8(a0, a1, a2, 1) with f12-f15 = the f12-f14 given and f14.
TTA_ROUTINE(0x13c3e8, "fn_13c3e8", calls, none)
{
    switch (call.from)
    {
    case 0x13c434: goto L_13c434;
    case 0x13c480: goto L_13c480;
    default: break;
    }
    c012_grow(call, 0x70);
    c012_saveQ(call, s1, 0x30);
    c012_saveQ(call, s2, 0x20);
    call.r(s1) = call.r(a0);
    c012_saveQ(call, s3, 0x10);
    call.r(s2) = call.r(a1);
    c012_saveD(call, ra, 0);
    call.r(s3) = call.r(a2);
    c012_saveF(call, 22, 0x60);
    call.r(a1) = call.r(s1);
    c012_saveF(call, 21, 0x58);
    call.fbits(22) = call.fbits(14);
    c012_saveF(call, 20, 0x50);
    call.fbits(21) = call.fbits(13);
    c012_saveQ(call, s0, 0x40);
    call.fbits(20) = call.fbits(12);
    call.r(s0) = c012_lw(call, call.w(s2) + 0xcu);
    call.r(a0) = c012_lw(call, call.w(s0));
    if (call.callGuest(8, 0x1403f8, 0x13c434))
        return;
L_13c434:;
    call.fbits(1) = call.load<uint32_t>(call.w(s0) + 0x4u);
    call.r(a0) = call.r(s1);
    call.fbits(2) = call.load<uint32_t>(call.w(s0) + 0x8u);
    call.r(a1) = call.r(s2);
    call.fbits(14) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(1));
    call.r(v0) = c012_lw(call, call.w(s0) + 0xcu);
    call.r(v1) = c012_lw(call, call.w(s1) + 0x1c8u);
    call.fbits(12) = call.fbits(20);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.fbits(13) = call.fbits(21);
    call.fbits(14) = bozo::fdiv(call.ctx, call.fbits(14), call.fbits(2));
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(a2) = call.r(s3);
    call.fbits(15) = call.fbits(22);
    call.r(a3) = 1;
    call.store<uint32_t>(call.w(v0), call.fbits(14));
    if (call.callGuest(8, 0x13bee8, 0x13c480))
        return;
L_13c480:;
    c012_loadQ(call, s0, 0x40);
    c012_loadQ(call, s1, 0x30);
    c012_loadQ(call, s2, 0x20);
    c012_loadQ(call, s3, 0x10);
    c012_loadD(call, ra, 0);
    c012_loadF(call, 22, 0x60);
    c012_loadF(call, 21, 0x58);
    c012_loadF(call, 20, 0x50);
    c012_shrink(call, 0x70);
}
TTA_RESUMES(0x13c3e8, 0x13c434, 0x13c480);

// Dispatches the a1 node on its kind (first word, below 24) through the handler table at 0x35B360, counting the nesting
// depth at 0x35B3C0; the a0 object's own node (+0x4B8) is bracketed by fn_134e98(+0x4BC) and fn_134ea8. 0 for a kind
// of 24 or more; else the handler's result.
TTA_ROUTINE(0x13da98, "fn_13da98", calls, v0)
{
    switch (call.from)
    {
    case 0x13db10: goto L_13db10;
    case 0x13db44: goto L_13db44;
    case 0x13db4c: goto L_13db4c;
    case 0x13db80: goto L_13db80;
    default: break;
    }
    c012_grow(call, 0x80);
    call.r(v1) = 0x360000ull;
    c012_saveQ(call, s0, 0x50);
    c012_saveQ(call, s1, 0x40);
    call.r(s0) = call.r(a0);
    c012_saveQ(call, s2, 0x30);
    call.r(s1) = 0;
    c012_saveQ(call, s3, 0x20);
    call.r(s2) = call.r(a1);
    c012_saveQ(call, s4, 0x10);
    call.r(s3) = call.r(a2);
    c012_saveF(call, 22, 0x70);
    call.r(s4) = call.r(v1);
    c012_saveF(call, 21, 0x68);
    call.fbits(22) = call.fbits(14);
    c012_saveF(call, 20, 0x60);
    call.fbits(21) = call.fbits(13);
    call.r(v0) = c012_lw(call, call.w(v1) + 0xffffb3c0u);
    c012_saveD(call, ra, 0);
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    call.r(a1) = c012_lw(call, call.w(s2));
    call.store<uint32_t>(call.w(v1) + 0xffffb3c0u, call.w(v0));
    call.r(v0) = c012_sgn(call.r(a1)) < 24ll ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.fbits(20) = call.fbits(12); if (c) { goto L_13db84; } }
    call.r(v0) = c012_lw(call, call.w(s0) + 0x4b8u);
    { const bool c = call.r(s2) != call.r(v0); call.r(v0) = 0x360000ull; if (c) { goto L_13db54; } }
    call.r(a0) = c012_lw(call, call.w(s0) + 0x4bcu);
    if (call.callGuest(8, 0x134e98, 0x13db10))
        return;
L_13db10:;
    call.r(v1) = c012_lw(call, call.w(s2));
    call.r(v0) = 0x360000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0xffffb360u);
    call.r(a0) = call.r(s0);
    call.r(v1) = Call::sx(call.w(v1) << 2);
    call.r(a1) = call.r(s2);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.fbits(12) = call.fbits(20);
    call.r(v0) = c012_lw(call, call.w(v1));
    call.fbits(13) = call.fbits(21);
    call.r(a2) = call.r(s3);
    {
        const uint32_t target = call.w(v0);
        call.fbits(14) = call.fbits(22);
        if (call.callGuest(8, target, 0x13db44))
            return;
    }
L_13db44:;
    call.r(s1) = call.r(v0);
    if (call.callGuest(8, 0x134ea8, 0x13db4c))
        return;
L_13db4c:;
    call.r(v1) = c012_lw(call, call.w(s4) + 0xffffb3c0u);
    goto L_13db88;
L_13db54:;
    call.r(v1) = Call::sx(call.w(a1) << 2);
    call.r(v0) = Call::sx(call.w(v0) + 0xffffb360u);
    call.r(a0) = call.r(s0);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(a1) = call.r(s2);
    call.r(v0) = c012_lw(call, call.w(v1));
    call.fbits(12) = call.fbits(20);
    call.fbits(13) = call.fbits(21);
    call.r(a2) = call.r(s3);
    {
        const uint32_t target = call.w(v0);
        call.fbits(14) = call.fbits(22);
        if (call.callGuest(8, target, 0x13db80))
            return;
    }
L_13db80:;
    call.r(s1) = call.r(v0);
L_13db84:;
    call.r(v1) = c012_lw(call, call.w(s4) + 0xffffb3c0u);
L_13db88:;
    call.r(v0) = call.r(s1);
    c012_loadQ(call, s0, 0x50);
    call.r(v1) = Call::sx(call.w(v1) + 0xffffffffu);
    c012_loadQ(call, s1, 0x40);
    call.store<uint32_t>(call.w(s4) + 0xffffb3c0u, call.w(v1));
    c012_loadQ(call, s2, 0x30);
    c012_loadQ(call, s3, 0x20);
    c012_loadQ(call, s4, 0x10);
    c012_loadD(call, ra, 0);
    c012_loadF(call, 22, 0x70);
    c012_loadF(call, 21, 0x68);
    c012_loadF(call, 20, 0x60);
    c012_shrink(call, 0x80);
}
TTA_RESUMES(0x13da98, 0x13db10, 0x13db44, 0x13db4c, 0x13db80);

// The sum of fn_13e4e8(a0, entry) over the a1 list's entries (+0x18, count +4); 1.0 for an empty list.
TTA_ROUTINE(0x13dc80, "fn_13dc80", calls, f0)
{
    switch (call.from)
    {
    case 0x13dcc8: goto L_13dcc8;
    case 0x13dcdc: goto L_13dcdc;
    default: break;
    }
    c012_grow(call, 0x50);
    c012_saveQ(call, s2, 0x10);
    c012_saveF(call, 20, 0x40);
    c012_saveQ(call, s0, 0x30);
    c012_saveQ(call, s1, 0x20);
    c012_saveD(call, ra, 0);
    call.fbits(20) = 0;
    call.r(v0) = c012_lw(call, call.w(a1) + 0x4u);
    { const bool c = call.r(v0) != 0; call.r(s2) = call.r(a0); if (c) { goto L_13dcb8; } }
    call.r(at) = 0x3f800000ull; // 1.0f
    call.fbits(0) = call.w(at);
    c012_loadQ(call, s0, 0x30);
    goto L_13dcec;
L_13dcb8:;
    { const bool c = c012_sgn(call.r(v0)) <= 0; call.r(s1) = Call::sx(call.w(a1) + 0x18u); if (c) { goto L_13dce4; } }
    call.r(s0) = call.r(v0);
L_13dcc8:;
    call.r(a1) = c012_lw(call, call.w(s1));
    call.r(a0) = call.r(s2);
    call.r(s1) = Call::sx(call.w(s1) + 0x4u);
    call.r(s0) = Call::sx(call.w(s0) + 0xffffffffu);
    if (call.callGuest(8, 0x13e4e8, 0x13dcdc))
        return;
L_13dcdc:;
    {
        const bool c = call.r(s0) != 0;
        call.fbits(20) = bozo::fadd(call.ctx, call.fbits(20), call.fbits(0));
        if (c)
        {
            if (call.checkpoint(32, 0x13dcc8))
                return;
            goto L_13dcc8;
        }
    }
L_13dce4:;
    call.fbits(0) = call.fbits(20);
    c012_loadQ(call, s0, 0x30);
L_13dcec:;
    c012_loadQ(call, s1, 0x20);
    c012_loadQ(call, s2, 0x10);
    c012_loadD(call, ra, 0);
    c012_loadF(call, 20, 0x40);
    c012_shrink(call, 0x50);
}
TTA_RESUMES(0x13dc80, 0x13dcc8, 0x13dcdc);

// fn_13e4e8(a0, entry) over the a1 list's entries (+0x18, count +4), then the value (a0's table +0x1C8) of the current
// entry's +8 slot, the entry the list's +0xC record's slot names; 1.0 for an empty list.
TTA_ROUTINE(0x13dd08, "fn_13dd08", calls, f0)
{
    switch (call.from)
    {
    case 0x13dd58: goto L_13dd58;
    case 0x13dd68: goto L_13dd68;
    default: break;
    }
    c012_grow(call, 0x60);
    c012_saveQ(call, s2, 0x30);
    c012_saveQ(call, s0, 0x50);
    call.r(s2) = call.r(a0);
    c012_saveQ(call, s1, 0x40);
    c012_saveQ(call, s3, 0x20);
    c012_saveQ(call, s4, 0x10);
    c012_saveD(call, ra, 0);
    call.r(v1) = c012_lw(call, call.w(a1) + 0x4u);
    { const bool c = call.r(v1) != 0; call.r(s4) = c012_lw(call, call.w(a1) + 0xcu); if (c) { goto L_13dd44; } }
    call.r(at) = 0x3f800000ull; // 1.0f
    call.fbits(0) = call.w(at);
    c012_loadQ(call, s0, 0x50);
    goto L_13ddac;
L_13dd44:;
    { const bool c = c012_sgn(call.r(v1)) <= 0; call.r(s3) = Call::sx(call.w(a1) + 0x18u); if (c) { goto L_13dd70; } }
    call.r(s1) = call.r(v1);
    call.r(s0) = call.r(s3);
    call.r(a1) = c012_lw(call, call.w(s0));
L_13dd58:;
    call.r(a0) = call.r(s2);
    call.r(s0) = Call::sx(call.w(s0) + 0x4u);
    call.r(s1) = Call::sx(call.w(s1) + 0xffffffffu);
    if (call.callGuest(8, 0x13e4e8, 0x13dd68))
        return;
L_13dd68:;
    if (call.r(s1) != 0)
    {
        call.r(a1) = c012_lw(call, call.w(s0));
        if (call.checkpoint(32, 0x13dd58))
            return;
        goto L_13dd58;
    }
L_13dd70:;
    call.r(v1) = c012_lw(call, call.w(s4));
    call.r(a1) = c012_lw(call, call.w(s2) + 0x1c8u);
    call.r(v1) = Call::sx(call.w(v1) << 2);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.fbits(0) = call.load<uint32_t>(call.w(v1));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v0) = Call::sx(call.fbits(8));
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(s3) + call.w(v0));
    call.r(a0) = c012_lw(call, call.w(v0));
    call.r(v1) = c012_lw(call, call.w(a0) + 0x8u);
    call.r(v1) = Call::sx(call.w(v1) << 2);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.fbits(0) = call.load<uint32_t>(call.w(v1));
    c012_loadQ(call, s0, 0x50);
L_13ddac:;
    c012_loadQ(call, s1, 0x40);
    c012_loadQ(call, s2, 0x30);
    c012_loadQ(call, s3, 0x20);
    c012_loadQ(call, s4, 0x10);
    c012_loadD(call, ra, 0);
    c012_shrink(call, 0x60);
}
TTA_RESUMES(0x13dd08, 0x13dd58, 0x13dd68);

// A blend of the a1 list's first two entries (fn_13e4e8 on each): with a2 set, lerp(first, second, f12) (clamped to
// the ends for f12 <= 0 or >= 1); without, the smaller one. 1.0 for fewer than two entries.
TTA_ROUTINE(0x13e158, "fn_13e158", calls, f0)
{
    switch (call.from)
    {
    case 0x13e1ac: goto L_13e1ac;
    case 0x13e1bc: goto L_13e1bc;
    default: break;
    }
    c012_grow(call, 0x50);
    c012_saveQ(call, s0, 0x30);
    c012_saveQ(call, s1, 0x20);
    call.r(s0) = call.r(a1);
    c012_saveQ(call, s2, 0x10);
    call.r(s1) = call.r(a0);
    c012_saveF(call, 21, 0x48);
    call.r(s2) = call.r(a2);
    c012_saveD(call, ra, 0);
    c012_saveF(call, 20, 0x40);
    call.r(v0) = c012_lw(call, call.w(s0) + 0x4u);
    call.r(v0) = c012_sgn(call.r(v0)) < 2ll ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.fbits(21) = call.fbits(12); if (c) { goto L_13e1a0; } }
    call.r(at) = 0x3f800000ull; // 1.0f
    call.fbits(0) = call.w(at);
    c012_loadQ(call, s0, 0x30);
    goto L_13e230;
L_13e1a0:;
    call.r(a1) = c012_lw(call, call.w(s0) + 0x18u);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e4e8, 0x13e1ac))
        return;
L_13e1ac:;
    call.r(a1) = c012_lw(call, call.w(s0) + 0x1cu);
    call.fbits(20) = call.fbits(0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e4e8, 0x13e1bc))
        return;
L_13e1bc:;
    { const bool c = call.r(s2) == 0; call.fbits(12) = call.fbits(0); if (c) { goto L_13e218; } }
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(21), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); call.fbits(0) = call.fbits(20); if (c) { goto L_13e22c; } }
    call.r(at) = 0x3f800000ull; // 1.0f
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(21)));
    { const bool c = bozo::fcond(call.ctx); call.fbits(0) = call.fbits(12); if (c) { goto L_13e22c; } }
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(20), call.fbits(12)));
    if (bozo::fcond(call.ctx))
    {
        call.fbits(0) = call.fbits(20);
        goto L_13e22c;
    }
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(20));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(21));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(20), call.fbits(0));
    goto L_13e22c;
L_13e218:;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(20)));
    { const bool c = !bozo::fcond(call.ctx); call.fbits(0) = call.fbits(12); if (c) { goto L_13e22c; } }
    call.fbits(0) = call.fbits(20);
L_13e22c:;
    c012_loadQ(call, s0, 0x30);
L_13e230:;
    c012_loadQ(call, s1, 0x20);
    c012_loadQ(call, s2, 0x10);
    c012_loadD(call, ra, 0);
    c012_loadF(call, 21, 0x48);
    c012_loadF(call, 20, 0x40);
    c012_shrink(call, 0x50);
}
TTA_RESUMES(0x13e158, 0x13e1ac, 0x13e1bc);

// fn_13e158(a0, a1, 1) with f12 the value (a0's table +0x1C8) of the slot the a1 list's +0xC record names at its +0xC.
TTA_ROUTINE(0x13e250, "fn_13e250", calls, f0)
{
    if (call.from == 0)
    {
        c012_grow(call, 0x10);
        call.r(v0) = call.r(a0);
        c012_saveD(call, ra, 0);
        call.r(a2) = 1;
        call.r(v1) = c012_lw(call, call.w(a1) + 0xcu);
        call.r(a3) = c012_lw(call, call.w(v0) + 0x1c8u);
        call.r(v0) = c012_lw(call, call.w(v1) + 0xcu);
        call.r(v0) = Call::sx(call.w(v0) << 2);
        call.r(v0) = Call::sx(call.w(v0) + call.w(a3));
        call.fbits(12) = call.load<uint32_t>(call.w(v0));
        if (call.callGuest(8, 0x13e158, 0x13e27c))
            return;
    }
    c012_loadD(call, ra, 0);
    c012_shrink(call, 0x10);
}
TTA_RESUMES(0x13e250, 0x13e27c);
