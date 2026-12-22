// Routines that call others, batch c011 (see calls.cpp): each call is the original's call site, its return address a
// label (TTA_RESUMES) where the routine runs on from the registers and its frame alone.
//
// Skipped: none.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, s0 = 16, s1 = 17,
                  s2 = 18, s3 = 19, s4 = 20, s5 = 21, s6 = 22, s7 = 23, sp = 29, fp = 30, ra = 31;

    inline int64_t c011Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t c011Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t c011Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    inline uint64_t c011Lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }

    // addiu sp, sp, -size / addiu sp, sp, size
    inline void c011Grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c011Shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c011SaveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c011LoadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp)
    inline void c011SaveQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::store128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    inline void c011LoadQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::load128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    // lq vfA, (x); lq vfB, (y); lq vf11, (dst); vsub/vadd.xyz vf11, vfA, vfB; sq vf11, (dst)
    inline void c011VecSub(const Call &call, uint32_t x, uint32_t y, uint32_t dst)
    {
        auto &vf = call.ctx->vu0_vf;
        bozo::load128(call.ram, call.ctx, call.rt, x, &vf[9]);
        bozo::load128(call.ram, call.ctx, call.rt, y, &vf[10]);
        bozo::load128(call.ram, call.ctx, call.rt, dst, &vf[11]);
        bozo::vu0::sub(call.ctx, vf[11], vf[9], vf[10], 14);
        bozo::store128(call.ram, call.ctx, call.rt, dst, &vf[11]);
    }
    inline void c011VecAdd(const Call &call, uint32_t x, uint32_t y, uint32_t dst)
    {
        auto &vf = call.ctx->vu0_vf;
        bozo::load128(call.ram, call.ctx, call.rt, x, &vf[9]);
        bozo::load128(call.ram, call.ctx, call.rt, y, &vf[10]);
        bozo::load128(call.ram, call.ctx, call.rt, dst, &vf[11]);
        bozo::vu0::add(call.ctx, vf[11], vf[9], vf[10], 14);
        bozo::store128(call.ram, call.ctx, call.rt, dst, &vf[11]);
    }
}

// Places a point along a track: looks up two entries with fn_138a20 (keys a1 and a2), samples fn_13f990 under the key
// a1 (written at a0 +0xA for the call), turns its +0x20 value (x 29.97 / 59.97) into a step, then with fn_138b40 and
// fn_138a70 builds three positions on the stack and sets t2's vector xyz to (p2 - p1) + p0, plus p3 when t1 is set.
// 1 when both entries exist, else 0.
TTA_ROUTINE(0x138d98, "fn_138d98", calls, v0)
{
    switch (call.from)
    {
    case 0x138de4: goto L_138de4;
    case 0x138df4: goto L_138df4;
    case 0x138e20: goto L_138e20;
    case 0x138e74: goto L_138e74;
    case 0x138e90: goto L_138e90;
    case 0x138eac: goto L_138eac;
    case 0x138ef8: goto L_138ef8;
    default: break;
    }
    c011Grow(call, 0xF0);
    c011SaveQ(call, s2, 0xC0);
    c011SaveQ(call, s6, 0x80);
    call.r(s2) = call.r(a0);
    c011SaveQ(call, s3, 0xB0);
    call.r(s6) = call.r(a1);
    c011SaveQ(call, s4, 0xA0);
    call.r(s3) = call.r(a2);
    c011SaveQ(call, s7, 0x70);
    call.r(s4) = call.r(t2);
    c011SaveQ(call, fp, 0x60);
    call.r(s7) = call.r(a3);
    c011SaveQ(call, s1, 0xD0);
    call.r(fp) = call.r(t0);
    c011SaveQ(call, s5, 0x90);
    c011SaveQ(call, s0, 0xE0);
    c011SaveD(call, ra, 0x50);
    call.store<uint32_t>(call.sp() + 0x40, call.w(t1));
    if (call.callGuest(8, 0x138a20, 0x138de4))
        return;
L_138de4:
    call.r(s5) = call.r(v0);
    call.r(a0) = call.r(s2);
    call.r(a1) = call.r(s3);
    if (call.callGuest(8, 0x138a20, 0x138df4))
        return;
L_138df4:
    call.r(s1) = call.r(v0);
    {
        const bool c = call.r(s1) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_138f10;
    }
    if (call.r(s5) != 0)
    {
        call.r(s0) = c011Sx16(call.load<uint16_t>(call.w(s2) + 0xA));
        goto L_138e10;
    }
    c011LoadQ(call, s0, 0xE0);
    goto L_138f14;
L_138e10:
    call.r(a0) = call.r(s2);
    call.store<uint16_t>(call.w(s2) + 0xA, static_cast<uint16_t>(call.w(s6)));
    call.r(a1) = call.r(s3);
    if (call.callGuest(8, 0x13f990, 0x138e20))
        return;
L_138e20:
    call.store<uint16_t>(call.w(s2) + 0xA, static_cast<uint16_t>(call.w(s0)));
    call.r(a2) = call.r(v0);
    call.r(at) = 0x41EFC28F; // 29.97
    call.fbits(1) = call.w(at);
    call.r(t1) = call.r(sp);
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x20);
    call.r(a1) = call.r(s1);
    call.r(at) = 0x426FC28F; // 59.97
    call.fbits(2) = call.w(at);
    call.r(a0) = call.r(s5);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.r(a3) = call.r(s7);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::ps2f::toInt(call.fbits(0));
    call.r(s0) = Call::sx(call.fbits(1));
    call.r(t0) = 1;
    if (call.callGuest(8, 0x138b40, 0x138e74))
        return;
L_138e74:
    call.r(s1) = Call::sx(call.w(sp) + 0x10);
    call.r(a0) = call.r(s2);
    call.r(a3) = Call::sx(call.w(s0) - 1);
    call.r(a1) = call.r(s3);
    call.r(a2) = call.r(s1);
    call.r(t0) = 1;
    if (call.callGuest(8, 0x138a70, 0x138e90))
        return;
L_138e90:
    call.r(s0) = Call::sx(call.w(sp) + 0x20);
    call.r(a1) = call.r(s3);
    call.r(a3) = call.r(fp);
    call.r(a0) = call.r(s2);
    call.r(a2) = call.r(s0);
    call.r(t0) = 1;
    if (call.callGuest(8, 0x138a70, 0x138eac))
        return;
L_138eac:
    c011VecSub(call, call.w(s0), call.w(s1), call.w(s4));
    c011VecAdd(call, call.w(sp), call.w(s4), call.w(s4));
    call.r(v0) = c011Lw(call, call.w(sp) + 0x40);
    {
        const bool c = call.r(v0) == 0;
        call.r(s0) = Call::sx(call.w(sp) + 0x30);
        if (c)
            goto L_138f0c;
    }
    call.r(a0) = call.r(s2);
    call.r(a1) = call.r(s6);
    call.r(a3) = call.r(s7);
    call.r(a2) = call.r(s0);
    call.r(t0) = 0;
    if (call.callGuest(8, 0x138a70, 0x138ef8))
        return;
L_138ef8:
    c011VecAdd(call, call.w(s0), call.w(s4), call.w(s4));
L_138f0c:
    call.r(v0) = 1;
L_138f10:
    c011LoadQ(call, s0, 0xE0);
L_138f14:
    c011LoadQ(call, s1, 0xD0);
    c011LoadQ(call, s2, 0xC0);
    c011LoadQ(call, s3, 0xB0);
    c011LoadQ(call, s4, 0xA0);
    c011LoadQ(call, s5, 0x90);
    c011LoadQ(call, s6, 0x80);
    c011LoadQ(call, s7, 0x70);
    c011LoadQ(call, fp, 0x60);
    c011LoadD(call, ra, 0x50);
    c011Shrink(call, 0xF0);
}
TTA_RESUMES(0x138d98, 0x138de4, 0x138df4, 0x138e20, 0x138e74, 0x138e90, 0x138eac, 0x138ef8);

// Interpolates a track key: *a1 = key +0x34, *a2 = +0x34 + (+0x40 x 59.97) x (+0x4C - +0x30) / +0x3C; then f0 =
// fn_139f80(key's owner); when the owner has a +0xC handler, *a2 = fn_13b6e8(f12 = *a2, f13 = f0), else *a2 is clamped
// below f0 - 1.
TTA_ROUTINE(0x139350, "fn_139350", calls, none)
{
    switch (call.from)
    {
    case 0x1393b0: goto L_1393b0;
    case 0x1393c8: goto L_1393c8;
    default: break;
    }
    c011Grow(call, 0x30);
    call.r(at) = 0x426FC28F; // 59.97
    call.fbits(1) = call.w(at);
    c011SaveQ(call, s0, 0x20);
    c011SaveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c011SaveD(call, ra, 0);
    call.r(s1) = call.r(a2);
    call.fbits(0) = call.load<uint32_t>(call.w(s0) + 0x40);
    call.fbits(2) = call.load<uint32_t>(call.w(s0) + 0x4C);
    call.fbits(3) = call.load<uint32_t>(call.w(s0) + 0x30);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(4) = call.load<uint32_t>(call.w(s0) + 0x3C);
    call.fbits(2) = bozo::fsub(call.ctx, call.fbits(2), call.fbits(3));
    call.fbits(1) = call.load<uint32_t>(call.w(s0) + 0x34);
    call.store<uint32_t>(call.w(a1), call.fbits(1));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(4));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(call.w(s1), call.fbits(1));
    call.r(a0) = c011Lw(call, call.w(s0));
    if (call.callGuest(8, 0x139f80, 0x1393b0))
        return;
L_1393b0:
    call.r(v0) = c011Lw(call, call.w(s0));
    call.r(v1) = c011Lw(call, call.w(v0) + 0xC);
    {
        const bool c = call.r(v1) == 0;
        call.fbits(13) = call.fbits(0);
        if (c)
            goto L_1393d0;
    }
    call.fbits(12) = call.load<uint32_t>(call.w(s1));
    if (call.callGuest(8, 0x13b6e8, 0x1393c8))
        return;
L_1393c8:
    call.store<uint32_t>(call.w(s1), call.fbits(0));
    goto L_1393f0;
L_1393d0:
    call.r(at) = 0x3F800000; // 1.0
    call.fbits(0) = call.w(at);
    call.fbits(1) = call.load<uint32_t>(call.w(s1));
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(13), call.fbits(0));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (bozo::fcond(call.ctx))
        call.store<uint32_t>(call.w(s1), call.fbits(0));
L_1393f0:
    c011LoadQ(call, s0, 0x20);
    c011LoadQ(call, s1, 0x10);
    c011LoadD(call, ra, 0);
    c011Shrink(call, 0x30);
}
TTA_RESUMES(0x139350, 0x1393b0, 0x1393c8);

// Binary search over a1's 20-byte entries [0, a2) with the comparison fn_139d60(entry, a0): the index of the match,
// else -1.
TTA_ROUTINE(0x139de8, "fn_139de8", calls, v0)
{
    switch (call.from)
    {
    case 0x139e30: goto L_139e30;
    case 0x139e34: goto L_139e34;
    case 0x139e38: goto L_139e38;
    case 0x139e50: goto L_139e50;
    default: break;
    }
    c011Grow(call, 0x90);
    c011SaveQ(call, s1, 0x70);
    c011SaveQ(call, s2, 0x60);
    call.r(s1) = Call::sx(call.w(a2) - 1);
    c011SaveQ(call, s3, 0x50);
    call.r(s2) = 0;
    c011SaveQ(call, s4, 0x40);
    call.r(s3) = call.r(a1);
    c011SaveQ(call, s5, 0x30);
    call.r(s4) = call.r(a0);
    c011SaveQ(call, s6, 0x20);
    call.r(s5) = 1;
    c011SaveQ(call, s7, 0x10);
    call.r(s6) = Call::sx(0xFFFFFFFFu);
    c011SaveQ(call, s0, 0x80);
    call.r(s7) = 0x14;
    c011SaveD(call, ra, 0);
L_139e30:
    call.r(v0) = Call::sx(call.w(s2) + call.w(s1));
L_139e34:
    call.r(a1) = call.r(s4);
L_139e38:
    call.r(v1) = Call::sx(call.w(v0) >> 31);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(s0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 1));
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(s0), call.w(s7));
    call.r(a0) = Call::sx(call.w(v0) + call.w(s3));
    if (call.callGuest(8, 0x139d60, 0x139e50))
        return;
L_139e50:
    if (call.r(v0) == 0)
    {
        call.r(v0) = call.r(s0);
        goto L_139ea0;
    }
    if (c011Sgn(call.r(v0)) > 0)
        goto L_139e70;
    {
        const bool c = call.r(v0) == call.r(s6);
        call.r(v0) = Call::sx(call.w(s2) + call.w(s1));
        if (c)
            goto L_139e90;
    }
    call.r(a1) = call.r(s4);
    if (call.checkpoint(32, 0x139e38))
        return;
    goto L_139e38;
L_139e70:
    if (call.r(v0) != call.r(s5))
    {
        call.r(v0) = Call::sx(call.w(s2) + call.w(s1));
        if (call.checkpoint(32, 0x139e34))
            return;
        goto L_139e34;
    }
    {
        const bool c = call.r(s2) == call.r(s1);
        call.r(v0) = Call::sx(0xFFFFFFFFu);
        if (c)
            goto L_139ea0;
    }
    {
        const bool c = call.r(s0) == call.r(s2);
        call.r(s1) = Call::sx(call.w(s0) - 1);
        if (c)
            goto L_139ea0;
    }
    call.r(v0) = Call::sx(call.w(s2) + call.w(s1));
    if (call.checkpoint(32, 0x139e34))
        return;
    goto L_139e34;
L_139e90:
    {
        const bool c = call.r(s2) == call.r(s1);
        call.r(v0) = Call::sx(0xFFFFFFFFu);
        if (c)
            goto L_139ea0;
    }
    {
        const bool c = call.r(s0) != call.r(s1);
        call.r(s2) = Call::sx(call.w(s0) + 1);
        if (c)
        {
            if (call.checkpoint(32, 0x139e30))
                return;
            goto L_139e30;
        }
    }
L_139ea0:
    c011LoadQ(call, s0, 0x80);
    c011LoadQ(call, s1, 0x70);
    c011LoadQ(call, s2, 0x60);
    c011LoadQ(call, s3, 0x50);
    c011LoadQ(call, s4, 0x40);
    c011LoadQ(call, s5, 0x30);
    c011LoadQ(call, s6, 0x20);
    c011LoadQ(call, s7, 0x10);
    c011LoadD(call, ra, 0);
    c011Shrink(call, 0x90);
}
TTA_RESUMES(0x139de8, 0x139e30, 0x139e34, 0x139e38, 0x139e50);

// Looks up the name a0 in a1's table of a2 20-byte entries: fn_1a0860 turns it into a key on the stack, fn_139de8
// searches; the found entry's +0x10 word, else -1.
TTA_ROUTINE(0x139ed0, "fn_139ed0", calls, v0)
{
    switch (call.from)
    {
    case 0x139ef4: goto L_139ef4;
    case 0x139f04: goto L_139f04;
    default: break;
    }
    c011Grow(call, 0x40);
    c011SaveQ(call, s1, 0x20);
    call.r(s1) = call.r(a1);
    c011SaveQ(call, s0, 0x30);
    call.r(a1) = call.r(a0);
    c011SaveD(call, ra, 0x10);
    call.r(a0) = call.r(sp);
    call.r(s0) = call.r(a2);
    if (call.callGuest(8, 0x1a0860, 0x139ef4))
        return;
L_139ef4:
    call.r(a0) = call.r(sp);
    call.r(a2) = call.r(s0);
    call.r(a1) = call.r(s1);
    if (call.callGuest(8, 0x139de8, 0x139f04))
        return;
L_139f04:
    call.r(a0) = call.r(v0);
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    {
        const bool c = call.r(a0) == call.r(v0);
        call.r(v1) = 0x14;
        if (c)
            goto L_139f20;
    }
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v1));
    call.r(v1) = Call::sx(call.w(v0) + call.w(s1));
    call.r(v0) = c011Lw(call, call.w(v1) + 0x10);
L_139f20:
    c011LoadQ(call, s0, 0x30);
    c011LoadQ(call, s1, 0x20);
    c011LoadD(call, ra, 0x10);
    c011Shrink(call, 0x40);
}
TTA_RESUMES(0x139ed0, 0x139ef4, 0x139f04);

// fn_1ba968's low 16 bits as a float over 65535 (a random fraction in [0, 1]).
TTA_ROUTINE(0x13a1f8, "fn_13a1f8", calls, f0)
{
    if (call.from == 0)
    {
        c011Grow(call, 0x10);
        c011SaveD(call, ra, 0);
        if (call.callGuest(8, 0x1ba968, 0x13a208))
            return;
    }
    call.r(v1) = call.r(v0) & 0xFFFFull;
    {
        const bool c = c011Sgn(call.r(v1)) < 0;
        call.r(v0) = call.r(v0) & 0x1ull;
        if (c)
            goto L_13a228;
    }
    call.fbits(1) = call.w(v1);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    goto L_13a240;
L_13a228:
    call.r(v1) = Call::sx(call.w(v1) >> 1);
    call.r(v0) = call.r(v0) | call.r(v1);
    call.fbits(1) = call.w(v0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(1));
L_13a240:
    call.r(at) = 0x477FFF00; // 65535.0
    call.fbits(0) = call.w(at);
    c011LoadD(call, ra, 0);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(1), call.fbits(0));
    c011Shrink(call, 0x10);
}
TTA_RESUMES(0x13a1f8, 0x13a208);

// A percentage of the object's +0xB0 record as a fraction: 0 without the record, 1 when fn_17ac18(0x3A4F98, 0) says
// no, else fn_17ebf0(record) / 100.
TTA_ROUTINE(0x13a2c8, "fn_13a2c8", calls, f0)
{
    switch (call.from)
    {
    case 0x13a2fc: goto L_13a2fc;
    case 0x13a31c: goto L_13a31c;
    default: break;
    }
    c011Grow(call, 0x20);
    c011SaveQ(call, s0, 0x10);
    c011SaveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    call.r(v0) = c011Lw(call, call.w(s0) + 0xB0);
    {
        const bool c = call.r(v0) != 0;
        call.r(a0) = 0x3A0000;
        if (c)
            goto L_13a2f0;
    }
    call.fbits(0) = 0;
    c011LoadQ(call, s0, 0x10);
    goto L_13a330;
L_13a2f0:
    call.r(a1) = 0;
    call.r(a0) = Call::sx(call.w(a0) + 0x4F98);
    if (call.callGuest(8, 0x17ac18, 0x13a2fc))
        return;
L_13a2fc:
    if (call.r(v0) != 0)
        goto L_13a314;
    call.r(at) = 0x3F800000; // 1.0
    call.fbits(0) = call.w(at);
    c011LoadQ(call, s0, 0x10);
    goto L_13a330;
L_13a314:
    call.r(a0) = c011Lw(call, call.w(s0) + 0xB0);
    if (call.callGuest(8, 0x17ebf0, 0x13a31c))
        return;
L_13a31c:
    call.r(at) = 0x42C80000; // 100.0
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(1));
    c011LoadQ(call, s0, 0x10);
L_13a330:
    c011LoadD(call, ra, 0);
    c011Shrink(call, 0x20);
}
TTA_RESUMES(0x13a2c8, 0x13a2fc, 0x13a31c);

// Steps the object's +0xB0 record's wandering level: when its timer (+0xA8C) has passed +0xA88, picks a new target
// (+0xA92 = random % 100) and a next time (+0xA88 + 3 + random % 30000 / 10000); the level (+0xA93) moves one toward
// the target. The level / 100; 0 without the record.
TTA_ROUTINE(0x13a3b8, "fn_13a3b8", calls, f0)
{
    switch (call.from)
    {
    case 0x13a3fc: goto L_13a3fc;
    case 0x13a410: goto L_13a410;
    default: break;
    }
    c011Grow(call, 0x30);
    c011SaveQ(call, s0, 0x20);
    c011SaveD(call, ra, 0);
    c011SaveQ(call, s1, 0x10);
    call.r(s1) = c011Lw(call, call.w(a0) + 0xB0);
    if (call.r(s1) != 0)
    {
        call.fbits(1) = call.load<uint32_t>(call.w(s1) + 0xA8C);
        goto L_13a3e0;
    }
    call.fbits(0) = 0;
    c011LoadQ(call, s0, 0x20);
    goto L_13a4bc;
L_13a3e0:
    call.fbits(0) = call.load<uint32_t>(call.w(s1) + 0xA88);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(1), call.fbits(0)));
    if (!bozo::fcond(call.ctx))
    {
        call.r(a0) = c011Sx8(call.load<uint8_t>(call.w(s1) + 0xA93));
        goto L_13a474;
    }
    call.r(s0) = 0x7530;
    if (call.callGuest(8, 0x1ba9c8, 0x13a3fc))
        return;
L_13a3fc:
    call.r(v1) = 0x64;
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(a0) = call.ctx->hi;
    call.store<uint8_t>(call.w(s1) + 0xA92, static_cast<uint8_t>(call.w(a0)));
    if (call.callGuest(8, 0x1ba9c8, 0x13a410))
        return;
L_13a410:
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(s0));
    call.fbits(1) = call.load<uint32_t>(call.w(s1) + 0xA88);
    call.r(v0) = 0x2710;
    call.r(at) = 0x40400000; // 3.0
    call.fbits(0) = call.w(at);
    call.r(v1) = call.ctx->hi;
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(v0));
    call.r(v0) = call.ctx->lo;
    {
        const bool c = c011Sgn(call.r(v0)) < 0;
        call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
        if (c)
            goto L_13a44c;
    }
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    goto L_13a46c;
L_13a44c:
    call.r(v1) = Call::sx(call.w(v0) >> 1);
    call.r(v0) = call.r(v0) & 0x1ull;
    call.r(v0) = call.r(v0) | call.r(v1);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
L_13a46c:
    call.store<uint32_t>(call.w(s1) + 0xA8C, call.fbits(0));
    call.r(a0) = c011Sx8(call.load<uint8_t>(call.w(s1) + 0xA93));
L_13a474:
    call.r(v1) = c011Sx8(call.load<uint8_t>(call.w(s1) + 0xA92));
    call.r(v0) = c011Sgn(call.r(a0)) < c011Sgn(call.r(v1)) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(a1) = call.load<uint8_t>(call.w(s1) + 0xA93);
        if (c)
            goto L_13a48c;
    }
    call.r(v0) = Call::sx(call.w(a1) + 1);
    goto L_13a498;
L_13a48c:
    call.r(v0) = c011Sgn(call.r(v1)) < c011Sgn(call.r(a0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(a1) - 1);
        if (c)
            goto L_13a49c;
    }
L_13a498:
    call.store<uint8_t>(call.w(s1) + 0xA93, static_cast<uint8_t>(call.w(v0)));
L_13a49c:
    call.r(v0) = c011Sx8(call.load<uint8_t>(call.w(s1) + 0xA93));
    call.r(at) = 0x42C80000; // 100.0
    call.fbits(1) = call.w(at);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(1));
    c011LoadQ(call, s0, 0x20);
L_13a4bc:
    c011LoadQ(call, s1, 0x10);
    c011LoadD(call, ra, 0);
    c011Shrink(call, 0x30);
}
TTA_RESUMES(0x13a3b8, 0x13a3fc, 0x13a410);

// Builds an object's pose sample into a2 (a quad, then a 3-float vector at +0x10, both cleared first): fills the
// channel tables at 0x3CF060 (fn_13b660 for the +0xB0 record) and samples them with fn_13b448(a0, a1, ...); then,
// by the +0x9C flags, copies the matching channel's quad and vector (or the +0xB8 vector).
TTA_ROUTINE(0x13ac88, "fn_13ac88", calls, none)
{
    switch (call.from)
    {
    case 0x13ace8: goto L_13ace8;
    case 0x13ad50: goto L_13ad50;
    default: break;
    }
    c011Grow(call, 0x90);
    c011SaveQ(call, s1, 0x70);
    call.r(s1) = call.r(a2);
    c011SaveQ(call, s0, 0x80);
    c011SaveQ(call, s2, 0x60);
    call.r(v0) = Call::sx(call.w(s1) + 0x10);
    c011SaveQ(call, s3, 0x50);
    call.r(s0) = call.r(a0);
    c011SaveQ(call, s4, 0x40);
    call.r(s2) = call.r(a1);
    c011SaveQ(call, s5, 0x30);
    c011SaveQ(call, s6, 0x20);
    c011SaveQ(call, s7, 0x10);
    c011SaveD(call, ra, 0);
    call.store<uint32_t>(call.w(v0) + 4, 0);
    call.store<uint32_t>(call.w(v0) + 8, 0);
    call.store<uint32_t>(call.w(s1) + 0x10, 0);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(s1), &call.ctx->vu0_vf[0]);
    call.r(v0) = 0x3D0000;
    call.r(a0) = c011Lw(call, call.w(s0) + 0xB0);
    {
        const bool c = call.r(a0) == 0;
        call.r(s7) = Call::sx(call.w(v0) + 0xFFFFF060u);
        if (c)
            goto L_13acf8;
    }
    call.r(a1) = call.r(s7);
    if (call.callGuest(8, 0x13b660, 0x13ace8))
        return;
L_13ace8:
    call.r(v0) = c011Lw(call, call.w(s0) + 0x54);
    call.r(v0) = Call::sx(call.w(v0) << 4);
    call.r(s6) = Call::sx(call.w(v0) + call.w(s7));
    goto L_13acfc;
L_13acf8:
    call.r(s6) = call.r(s7);
L_13acfc:
    call.r(a3) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x72));
    call.r(a0) = 0xC;
    call.r(v1) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x2E));
    call.r(a1) = call.r(s2);
    call.r(t0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x74));
    call.r(a3) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a3), call.w(a0));
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0xA));
    call.r(v1) = Call::sx(call.w(v1) << 4);
    call.r(t0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(t0), call.w(a0));
    call.r(s4) = Call::sx(call.w(s6) + call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) << 4);
    call.r(a0) = call.r(s0);
    call.r(s2) = Call::sx(call.w(s4) + call.w(v0));
    call.r(a2) = call.r(s6);
    call.r(s3) = Call::sx(call.w(s2) + call.w(a3));
    call.r(t2) = call.r(s2);
    call.r(s5) = Call::sx(call.w(s3) + call.w(t0));
    call.r(a3) = call.r(s4);
    call.r(t1) = call.r(s3);
    call.r(t0) = call.r(s5);
    if (call.callGuest(8, 0x13b448, 0x13ad50))
        return;
L_13ad50:
    if (call.r(v0) == 0)
    {
        c011LoadQ(call, s0, 0x80);
        goto L_13ae44;
    }
    call.r(v1) = c011Lw(call, call.w(s0) + 0x9C);
    call.r(a1) = c011Sx16(call.load<uint16_t>(call.w(v1) + 4));
    call.r(v1) = call.load<uint16_t>(call.w(v1));
    call.r(v0) = call.r(v1) & 0x10ull;
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = c011Lw(call, call.w(s0) + 0xB8);
        if (c)
            goto L_13ad80;
    }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(s7), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(s1), &call.ctx->r[t0]);
    call.r(v0) = call.r(v1) & 0x40ull;
    goto L_13adb8;
L_13ad80:
    call.r(v0) = call.r(v1) & 0x20ull;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = call.r(v1) & 0x40ull;
        if (c)
            goto L_13adb8;
    }
    {
        const bool c = c011Sgn(call.r(a1)) <= 0;
        call.r(v0) = call.r(v1) & 0x200ull;
        if (c)
            goto L_13adb4;
    }
    if (call.r(v0) == 0)
        goto L_13adac;
    bozo::load128(call.ram, call.ctx, call.rt, call.w(s6), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(s1), &call.ctx->r[t0]);
    call.r(v0) = call.r(v1) & 0x40ull;
    goto L_13adb8;
L_13adac:
    bozo::load128(call.ram, call.ctx, call.rt, call.w(s4), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(s1), &call.ctx->r[t0]);
L_13adb4:
    call.r(v0) = call.r(v1) & 0x40ull;
L_13adb8:
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(s1) + 0x10);
        if (c)
            goto L_13add8;
    }
    call.fbits(1) = call.load<uint32_t>(call.w(s2));
    call.store<uint32_t>(call.w(s1) + 0x10, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(s2) + 4);
    call.store<uint32_t>(call.w(v0) + 4, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(s2) + 8);
    goto L_13ae3c;
L_13add8:
    call.r(v0) = call.r(v1) & 0x80ull;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(s1) + 0x10);
        if (c)
            goto L_13adfc;
    }
    call.fbits(1) = call.load<uint32_t>(call.w(s3));
    call.store<uint32_t>(call.w(s1) + 0x10, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(s3) + 4);
    call.store<uint32_t>(call.w(v0) + 4, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(s3) + 8);
    goto L_13ae3c;
L_13adfc:
    call.r(v0) = call.r(v1) & 0x100ull;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(s1) + 0x10);
        if (c)
            goto L_13ae20;
    }
    call.fbits(1) = call.load<uint32_t>(call.w(s5));
    call.store<uint32_t>(call.w(s1) + 0x10, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(s5) + 4);
    call.store<uint32_t>(call.w(v0) + 4, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(s5) + 8);
    goto L_13ae3c;
L_13ae20:
    {
        const bool c = call.r(a0) == 0;
        c011LoadQ(call, s0, 0x80);
        if (c)
            goto L_13ae44;
    }
    call.fbits(1) = call.load<uint32_t>(call.w(a0));
    call.store<uint32_t>(call.w(s1) + 0x10, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 4);
    call.store<uint32_t>(call.w(v0) + 4, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 8);
L_13ae3c:
    call.store<uint32_t>(call.w(v0) + 8, call.fbits(1));
    c011LoadQ(call, s0, 0x80);
L_13ae44:
    c011LoadQ(call, s1, 0x70);
    c011LoadQ(call, s2, 0x60);
    c011LoadQ(call, s3, 0x50);
    c011LoadQ(call, s4, 0x40);
    c011LoadQ(call, s5, 0x30);
    c011LoadQ(call, s6, 0x20);
    c011LoadQ(call, s7, 0x10);
    c011LoadD(call, ra, 0);
    c011Shrink(call, 0x90);
}
TTA_RESUMES(0x13ac88, 0x13ace8, 0x13ad50);

// Samples every channel of an animation at frame a1 into the outputs a2, a3, t0, t1, t2: fn_210570 (the +0x2E
// channel), fn_210330 (+0xA), fn_13ae70 (+0x76), fn_13afd0 (+0x74) and fn_13b130 (+0x72), each where it has keys.
// Returns 1.
TTA_ROUTINE(0x13b168, "fn_13b168", calls, v0)
{
    switch (call.from)
    {
    case 0x13b1cc: goto L_13b1cc;
    case 0x13b1fc: goto L_13b1fc;
    case 0x13b224: goto L_13b224;
    case 0x13b250: goto L_13b250;
    case 0x13b274: goto L_13b274;
    default: break;
    }
    c011Grow(call, 0x70);
    c011SaveQ(call, s0, 0x60);
    c011SaveQ(call, s1, 0x50);
    call.r(s0) = call.r(a0);
    c011SaveQ(call, s2, 0x40);
    call.r(s1) = call.r(a1);
    c011SaveQ(call, s3, 0x30);
    call.r(a1) = call.r(a2);
    c011SaveQ(call, s4, 0x20);
    call.r(s2) = call.r(a3);
    c011SaveQ(call, s5, 0x10);
    call.r(s3) = call.r(t0);
    c011SaveD(call, ra, 0);
    call.r(s4) = call.r(t1);
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x2E));
    {
        const bool c = call.r(v0) == 0;
        call.r(s5) = call.r(t2);
        if (c)
            goto L_13b1cc;
    }
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x5A));
    call.r(v0) = c011Lw(call, call.w(s0) + 0xAC);
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(a2) = c011Lw(call, call.w(s0) + 0x4C);
    call.r(a3) = c011Lw(call, call.w(s0) + 0xCC);
    call.r(t0) = c011Lw(call, call.w(s0) + 0xA8);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x210570, 0x13b1cc))
        return;
L_13b1cc:
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0xA));
    {
        const bool c = call.r(v0) == 0;
        call.r(a1) = call.r(s2);
        if (c)
            goto L_13b1fc;
    }
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x58));
    call.r(v0) = c011Lw(call, call.w(s0) + 0xA0);
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(a2) = c011Lw(call, call.w(s0) + 0x50);
    call.r(a3) = c011Lw(call, call.w(s0) + 0xD0);
    call.r(t0) = c011Lw(call, call.w(s0) + 0xA4);
    call.r(a0) = Call::sx(call.w(a0) << 1);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x210330, 0x13b1fc))
        return;
L_13b1fc:
    call.r(a3) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x76));
    {
        const bool c = call.r(a3) == 0;
        call.r(a1) = call.r(s3);
        if (c)
            goto L_13b224;
    }
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x7A));
    call.r(v0) = c011Lw(call, call.w(s0) + 0xC0);
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(a2) = c011Lw(call, call.w(s0) + 0xC8);
    call.r(t0) = c011Lw(call, call.w(s0) + 0xD4);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x13ae70, 0x13b224))
        return;
L_13b224:
    call.r(a3) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x74));
    {
        const bool c = call.r(a3) == 0;
        call.r(a1) = call.r(s4);
        if (c)
            goto L_13b250;
    }
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x78));
    call.r(v0) = c011Lw(call, call.w(s0) + 0xBC);
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s1));
    call.r(a2) = c011Lw(call, call.w(s0) + 0xC4);
    call.r(t0) = c011Lw(call, call.w(s0) + 0xD8);
    call.r(a0) = Call::sx(call.w(a0) << 1);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x13afd0, 0x13b250))
        return;
L_13b250:
    call.r(a2) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x72));
    {
        const bool c = call.r(a2) == 0;
        call.r(v0) = 0xC;
        if (c)
            goto L_13b274;
    }
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a2), call.w(s1));
    call.r(v1) = c011Lw(call, call.w(s0) + 0xB4);
    call.r(a1) = call.r(s5);
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v0));
    call.r(a0) = Call::sx(call.w(v1) + call.w(a0));
    if (call.callGuest(8, 0x13b130, 0x13b274))
        return;
L_13b274:
    c011LoadQ(call, s0, 0x60);
    call.r(v0) = 1;
    c011LoadQ(call, s1, 0x50);
    c011LoadQ(call, s2, 0x40);
    c011LoadQ(call, s3, 0x30);
    c011LoadQ(call, s4, 0x20);
    c011LoadQ(call, s5, 0x10);
    c011LoadD(call, ra, 0);
    c011Shrink(call, 0x70);
}
TTA_RESUMES(0x13b168, 0x13b1cc, 0x13b1fc, 0x13b224, 0x13b250, 0x13b274);

// Samples an animation at frame a1 for one bone, by the bone's flags (+0x9C): the first channel its flags pick
// (+0x2E with flag 0x200 via fn_210570, else +0xA via fn_210330, then +0x76 / 0x100 via fn_13ae70, +0x74 / 0x80 via
// fn_13afd0, +0x72 / 0x40 via fn_13b130), each called with the "one key only" argument 1. Returns 1.
TTA_ROUTINE(0x13b2a0, "fn_13b2a0", calls, v0)
{
    switch (call.from)
    {
    case 0x13b324: goto L_13b324;
    case 0x13b35c: goto L_13b35c;
    case 0x13b398: goto L_13b398;
    case 0x13b3e0: goto L_13b3e0;
    case 0x13b420: goto L_13b420;
    default: break;
    }
    c011Grow(call, 0x70);
    c011SaveQ(call, s0, 0x60);
    c011SaveQ(call, s2, 0x40);
    call.r(s0) = call.r(a0);
    c011SaveQ(call, s3, 0x30);
    call.r(s2) = call.r(a1);
    c011SaveQ(call, s4, 0x20);
    call.r(a1) = call.r(a2);
    c011SaveQ(call, s5, 0x10);
    call.r(s3) = call.r(t0);
    c011SaveD(call, ra, 0);
    call.r(s4) = call.r(t1);
    c011SaveQ(call, s1, 0x50);
    call.r(s1) = c011Lw(call, call.w(s0) + 0x9C);
    call.r(v1) = c011Lw(call, call.w(s1));
    call.r(v0) = call.r(v1) & 0x20ull;
    {
        const bool c = call.r(v0) == 0;
        call.r(s5) = call.r(t2);
        if (c)
            goto L_13b35c;
    }
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s1) + 4));
    if (c011Sgn(call.r(v0)) <= 0)
    {
        call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x76));
        goto L_13b360;
    }
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x2E));
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = call.r(v1) & 0x200ull;
        if (c)
            goto L_13b32c;
    }
    {
        const bool c = call.r(v0) == 0;
        call.r(a2) = 1;
        if (c)
            goto L_13b32c;
    }
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x5A));
    call.r(v0) = c011Lw(call, call.w(s0) + 0xAC);
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s2));
    call.r(a3) = c011Lw(call, call.w(s0) + 0xCC);
    call.r(t0) = c011Lw(call, call.w(s0) + 0xA8);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x210570, 0x13b324))
        return;
L_13b324:
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x76));
    goto L_13b360;
L_13b32c:
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0xA));
    {
        const bool c = call.r(v0) == 0;
        call.r(a1) = call.r(a3);
        if (c)
            goto L_13b35c;
    }
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x58));
    call.r(v0) = c011Lw(call, call.w(s0) + 0xA0);
    call.r(a2) = 1;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s2));
    call.r(a3) = c011Lw(call, call.w(s0) + 0xD0);
    call.r(t0) = c011Lw(call, call.w(s0) + 0xA4);
    call.r(a0) = Call::sx(call.w(a0) << 1);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x210330, 0x13b35c))
        return;
L_13b35c:
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x76));
L_13b360:
    if (call.r(v0) == 0)
    {
        call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x74));
        goto L_13b3a4;
    }
    call.r(v0) = c011Lw(call, call.w(s1));
    call.r(v0) = call.r(v0) & 0x100ull;
    {
        const bool c = call.r(v0) == 0;
        call.r(a1) = call.r(s3);
        if (c)
            goto L_13b3a0;
    }
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x7A));
    call.r(v0) = c011Lw(call, call.w(s0) + 0xC0);
    call.r(a3) = 1;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s2));
    call.r(t0) = c011Lw(call, call.w(s0) + 0xD4);
    call.r(a2) = c011Lw(call, call.w(s0) + 0xC8);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x13ae70, 0x13b398))
        return;
L_13b398:
    c011LoadQ(call, s0, 0x60);
    goto L_13b424;
L_13b3a0:
    call.r(v0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x74));
L_13b3a4:
    if (call.r(v0) == 0)
    {
        call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x72));
        goto L_13b3ec;
    }
    call.r(v0) = c011Lw(call, call.w(s1));
    call.r(v0) = call.r(v0) & 0x80ull;
    {
        const bool c = call.r(v0) == 0;
        call.r(a1) = call.r(s4);
        if (c)
            goto L_13b3e8;
    }
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x78));
    call.r(v0) = c011Lw(call, call.w(s0) + 0xBC);
    call.r(a3) = 1;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s2));
    call.r(t0) = c011Lw(call, call.w(s0) + 0xD8);
    call.r(a2) = c011Lw(call, call.w(s0) + 0xC4);
    call.r(a0) = Call::sx(call.w(a0) << 1);
    call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    if (call.callGuest(8, 0x13afd0, 0x13b3e0))
        return;
L_13b3e0:
    c011LoadQ(call, s0, 0x60);
    goto L_13b424;
L_13b3e8:
    call.r(a0) = c011Sx16(call.load<uint16_t>(call.w(s0) + 0x72));
L_13b3ec:
    if (call.r(a0) == 0)
    {
        c011LoadQ(call, s0, 0x60);
        goto L_13b424;
    }
    call.r(v0) = c011Lw(call, call.w(s1));
    call.r(v0) = call.r(v0) & 0x40ull;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0xC;
        if (c)
            goto L_13b420;
    }
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(s2));
    call.r(v1) = c011Lw(call, call.w(s0) + 0xB4);
    call.r(a1) = call.r(s5);
    call.r(a2) = 1;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v0));
    call.r(a0) = Call::sx(call.w(v1) + call.w(a0));
    if (call.callGuest(8, 0x13b130, 0x13b420))
        return;
L_13b420:
    c011LoadQ(call, s0, 0x60);
L_13b424:
    call.r(v0) = 1;
    c011LoadQ(call, s1, 0x50);
    c011LoadQ(call, s2, 0x40);
    c011LoadQ(call, s3, 0x30);
    c011LoadQ(call, s4, 0x20);
    c011LoadQ(call, s5, 0x10);
    c011LoadD(call, ra, 0);
    c011Shrink(call, 0x70);
}
TTA_RESUMES(0x13b2a0, 0x13b324, 0x13b35c, 0x13b398, 0x13b3e0, 0x13b420);
