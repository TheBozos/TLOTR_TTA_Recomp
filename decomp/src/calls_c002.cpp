// Routines that call others, batch c002: the object list walkers around 0x117808 (the active objects' list) and the
// per-object update/notify they run. Not named yet where the subsystem is not understood: fn_ADDRESS. Each writes its
// frame as the original does (sq for the saved s registers, sd for ra) and leaves every register as the original
// leaves it; every call's return address is a label the routine runs on from (TTA_RESUMES).
//
// Skipped:
// - 0x118240: dispatches through a jump table (a register jump, jr) inside its loop.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, s0 = 16, s1 = 17,
                  s2 = 18, s3 = 19, s4 = 20, s5 = 21, s6 = 22, sp = 29, ra = 31;
    inline int64_t c002Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t c002Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t c002Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    inline uint64_t c002Lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }

    // addiu sp, sp, -size / +size
    inline void c002Grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c002Shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c002SaveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c002LoadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits.
    inline void c002SaveQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(tta::decomp::at(call.ram, call.sp() + offset, 16), &call.ctx->r[reg], 16);
    }
    inline void c002LoadQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(&call.ctx->r[reg], tta::decomp::at(call.ram, call.sp() + offset, 16), 16);
    }
}

// Whether object a0 is to be updated now (v0 = 1) or not (0): its type 0xB and objects out of range (squared distance
// from the point a2, or fn_15c030's +0x40, over the range at 0x3BAD40..0x3BAD4C picked by flag bits 1-3 of +0xA0, or
// fn_117828's answer) are notified (fn_1af1f0 on +0x74, fn_119bc0, fn_134038) when a1 asks for it.
TTA_ROUTINE(0x117910, "fn_117910", calls, v0)
{
    auto &vf = call.ctx->vu0_vf;
    switch (call.from)
    {
    case 0x11796c: goto L_11796c;
    case 0x117a10: goto L_117a10;
    case 0x117a50: goto L_117a50;
    case 0x117aac: goto L_117aac;
    case 0x117ac4: goto L_117ac4;
    default: break;
    }
    c002Grow(call, 0x30);
    call.r(v0) = 0xB;
    c002SaveQ(call, s0, 0x20);
    c002SaveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c002SaveD(call, ra, 0);
    call.r(v1) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(s1) = call.r(a1);
        if (c)
            goto L_117ab4;
    }
    call.r(v1) = c002Lw(call, call.w(s0) + 0x98);
    call.r(v0) = Call::sx(call.w(v1) >> 28);
    call.r(v0) = call.r(v0) & 1;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = Call::sx(call.w(v1) >> 4);
        if (c)
            goto L_117a58;
    }
    call.r(a0) = c002Lw(call, call.w(s0) + 0xA0);
    {
        const bool c = call.r(a0) == 0;
        call.r(v0) = call.r(a0) & 0xF;
        if (c)
            goto L_117ab4;
    }
    if (call.r(v0) == 0)
        goto L_117a08;
    if (call.r(a2) != 0)
    {
        call.r(v1) = c002Lw(call, call.w(s0) + 0xA0);
        goto L_117984;
    }
    if (call.callGuest(8, 0x15c030, 0x11796c))
        return;
L_11796c:
    call.r(v1) = Call::sx(call.w(v0) + 0x40);
    call.r(a2) = 0;
    if (call.r(v0) != 0)
        call.r(a2) = call.r(v1);
    if (call.r(a2) == 0)
    {
        call.r(v1) = c002Lw(call, call.w(s0) + 0x98);
        goto L_117a1c;
    }
    call.r(v1) = c002Lw(call, call.w(s0) + 0xA0);
L_117984:
    call.r(v0) = call.r(v1) & 8;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0x3C0000;
        if (c)
            goto L_117998;
    }
    call.fbits(1) = call.load<uint32_t>(0x3BAD4C);
    goto L_1179c8;
L_117998:
    call.r(v0) = call.r(v1) & 4;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0x3C0000;
        if (c)
            goto L_1179ac;
    }
    call.fbits(1) = call.load<uint32_t>(0x3BAD48);
    goto L_1179c8;
L_1179ac:
    call.r(v0) = call.r(v1) & 2;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0x3C0000;
        if (c)
            goto L_1179c0;
    }
    call.fbits(1) = call.load<uint32_t>(0x3BAD44);
    goto L_1179c8;
L_1179c0:
    call.r(v0) = 0x3C0000;
    call.fbits(1) = call.load<uint32_t>(0x3BAD40);
L_1179c8:
    // The squared distance (x, y, z) from the object's position (+0x40) to the point at a2, against the range f1.
    call.r(v0) = Call::sx(call.w(s0) + 0x40);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &vf[10]);
    bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::sub(call.ctx, vf[10], vf[10], vf[9], 14);
    bozo::vu0::mul(call.ctx, vf[10], vf[10], vf[10], 14);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], call.ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[10], 2), 8);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(0) = call.w(t0);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (bozo::fcond(call.ctx))
        goto L_117ab4;
    call.r(v1) = c002Lw(call, call.w(s0) + 0x98);
    goto L_117a1c;
L_117a08:
    if (call.callGuest(8, 0x117828, 0x117a10))
        return;
L_117a10:
    if (call.r(v0) != 0)
        goto L_117ab4;
    call.r(v1) = c002Lw(call, call.w(s0) + 0x98);
L_117a1c:
    call.r(v0) = Call::sx(call.w(v1) >> 5);
    call.r(v0) = call.r(v0) & 1;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(v1) >> 4);
        if (c)
            goto L_117a58;
    }
    {
        const bool c = call.r(s1) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_117ac8;
    }
    call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
    {
        const bool c = c002Sgn(call.r(v0)) <= 0;
        call.r(v0) = 0x800000;
        if (c)
            goto L_117a48;
    }
    call.r(v0) = call.r(v1) | call.r(v0);
    call.store<uint32_t>(call.w(s0) + 0x98, call.w(v0));
L_117a48:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x119bc0, 0x117a50))
        return;
L_117a50:
    call.r(v0) = 0;
    goto L_117ac8;
L_117a58:
    call.r(v0) = call.r(v0) & 1;
    call.r(v0) = call.r(v0) ^ 1;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_117ac8;
    }
    if (call.r(s1) == 0)
    {
        c002LoadQ(call, s0, 0x20);
        goto L_117acc;
    }
    call.r(a0) = c002Lw(call, call.w(s0) + 0x74);
    {
        const bool c = call.r(a0) == 0;
        call.r(v0) = 1;
        if (c)
            goto L_117aac;
    }
    call.r(v1) = c002Sx8(call.load<uint8_t>(call.w(a0)));
    {
        const bool c = call.r(v1) != call.r(v0);
        call.r(v0) = 0;
        if (c)
            goto L_117ac8;
    }
    call.r(a0) = c002Lw(call, call.w(a0) + 4);
    {
        const bool c = call.r(a0) == 0;
        c002LoadQ(call, s0, 0x20);
        if (c)
            goto L_117acc;
    }
    call.r(v0) = c002Lw(call, call.w(a0));
    call.r(v0) = call.r(v0) & 0x1000;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0;
        if (c)
            goto L_117acc;
    }
    if (call.callGuest(8, 0x134038, 0x117aac))
        return;
L_117aac:
    call.r(v0) = 0;
    goto L_117ac8;
L_117ab4:
    {
        const bool c = call.r(s1) == 0;
        call.r(v0) = 1;
        if (c)
            goto L_117ac8;
    }
    call.r(a0) = c002Lw(call, call.w(s0) + 0x74);
    if (call.callGuest(8, 0x1af1f0, 0x117ac4))
        return;
L_117ac4:
    call.r(v0) = 1;
L_117ac8:
    c002LoadQ(call, s0, 0x20);
L_117acc:
    c002LoadQ(call, s1, 0x10);
    c002LoadD(call, ra, 0);
    c002Shrink(call, 0x30);
}
TTA_RESUMES(0x117910, 0x11796c, 0x117a10, 0x117a50, 0x117aac, 0x117ac4);

// Walks the object list at 0x3BAD18 (linked by +0x70): the objects marked dead (+0x80 negative, unless their +0x74
// record forbids it) are unlinked and torn down (fn_196ce8 for type 0xC, fn_1ae198, fn_26bfd0, the type's handler from
// the table at 0x35953C, fn_117ae0); the others with no +0x94 get +0x80 = -1. The list's tail goes to 0x3BAD1C.
TTA_ROUTINE(0x117b50, "fn_117b50", calls, none)
{
    switch (call.from)
    {
    case 0x117b90: goto L_117b90;
    case 0x117bf4: goto L_117bf4;
    case 0x117c38: goto L_117c38;
    case 0x117c74: goto L_117c74;
    case 0x117c98: goto L_117c98;
    case 0x117ca0: goto L_117ca0;
    default: break;
    }
    c002Grow(call, 0x60);
    call.r(v0) = 0x3C0000;
    c002SaveQ(call, s1, 0x40);
    c002SaveQ(call, s2, 0x30);
    c002SaveQ(call, s4, 0x10);
    call.r(s2) = 0;
    call.r(s1) = c002Lw(call, 0x3BAD18);
    call.r(s4) = call.r(v0);
    c002SaveQ(call, s0, 0x50);
    c002SaveQ(call, s3, 0x20);
    {
        const bool c = call.r(s1) == 0;
        c002SaveD(call, ra, 0);
        if (c)
            goto L_117ccc;
    }
    call.r(v0) = 0x360000;
    call.r(s3) = 0x35953C;
    call.r(s0) = call.r(s1);
L_117b90:
    call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
    {
        const bool c = c002Sgn(call.r(v0)) >= 0;
        call.r(s1) = c002Lw(call, call.w(s1) + 0x70);
        if (c)
            goto L_117ca8;
    }
    call.r(a0) = c002Lw(call, call.w(s0) + 0x74);
    {
        const bool c = call.r(a0) == 0;
        call.r(a1) = 0;
        if (c)
            goto L_117bb8;
    }
    call.r(v1) = c002Sx8(call.load<uint8_t>(call.w(a0)));
    call.r(v0) = 1;
    if (call.r(v1) == call.r(v0))
        call.r(a1) = c002Lw(call, call.w(a0) + 4);
L_117bb8:
    if (call.r(a1) == 0)
    {
        call.r(v1) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
        goto L_117bd4;
    }
    call.r(v0) = c002Lw(call, call.w(a1));
    call.r(v0) = call.r(v0) & 0x8000;
    if (call.r(v0) != 0)
    {
        call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
        goto L_117ca8;
    }
    call.r(v1) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
L_117bd4:
    call.r(v0) = 0xC;
    if (call.r(v1) != call.r(v0))
        goto L_117bf4;
    call.r(v0) = c002Lw(call, call.w(s0) + 0xC0);
    if (call.r(v0) == 0)
        goto L_117bf4;
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x196ce8, 0x117bf4))
        return;
L_117bf4:
    if (call.r(s2) == 0)
    {
        call.store<uint32_t>(call.w(s4) + 0xFFFFAD18u, call.w(s1));
        goto L_117c00;
    }
    call.store<uint32_t>(call.w(s2) + 0x70, call.w(s1));
L_117c00:
    if (call.r(s1) != 0)
    {
        call.r(a2) = c002Lw(call, call.w(s0) + 0x98);
        goto L_117c14;
    }
    call.r(v0) = 0x3C0000;
    call.store<uint32_t>(0x3BAD1C, call.w(s2));
    call.r(a2) = c002Lw(call, call.w(s0) + 0x98);
L_117c14:
    call.r(v0) = Call::sx(call.w(a2) >> 30);
    call.r(v0) = call.r(v0) & 1;
    {
        const bool c = call.r(v0) == 0;
        call.store<uint32_t>(call.w(s0) + 0x70, 0u);
        if (c)
            goto L_117c38;
    }
    call.r(a2) = Call::sx(call.w(a2) >> 23);
    call.r(a0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
    call.r(a1) = c002Lw(call, call.w(s0) + 0x84);
    call.r(a2) = call.r(a2) & 1;
    if (call.callGuest(8, 0x1ae198, 0x117c38))
        return;
L_117c38:
    call.r(v0) = call.load<uint8_t>(call.w(s0) + 0x9A);
    call.r(v0) = call.r(v0) >> 7;
    if (call.r(v0) == 0)
    {
        call.r(v0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
        goto L_117c78;
    }
    call.r(a0) = c002Lw(call, call.w(s0) + 0xC0);
    if (call.r(a0) == 0)
    {
        call.r(v0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
        goto L_117c78;
    }
    {
        const bool c = call.r(s0) == 0;
        call.r(a2) = Call::sx(0xFFFFFFFFu);
        if (c)
            goto L_117c60;
    }
    call.r(a2) = c002Lw(call, call.w(s0) + 0x84);
L_117c60:
    call.r(at) = 0x461C0000;
    call.r(at) = call.r(at) | 0x3C00;
    call.fbits(12) = call.w(at); // 10000.0f
    call.r(a1) = 0xC;
    if (call.callGuest(8, 0x26bfd0, 0x117c74))
        return;
L_117c74:
    call.r(v0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
L_117c78:
    call.r(v1) = 0x38;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(v0) = Call::sx(call.w(a0) + call.w(s3));
    call.r(v0) = c002Lw(call, call.w(v0));
    if (call.r(v0) == 0)
        goto L_117c98;
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, call.w(v0), 0x117c98))
        return;
L_117c98:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x117ae0, 0x117ca0))
        return;
L_117ca0:
    goto L_117cc4;
L_117ca8:
    {
        const bool c = call.r(v0) != 0;
        call.r(s2) = call.r(s0);
        if (c)
            goto L_117cc4;
    }
    call.r(v0) = c002Lw(call, call.w(s0) + 0x94);
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = Call::sx(0xFFFFFFFFu);
        if (c)
            goto L_117cc4;
    }
    call.store<uint32_t>(call.w(s0) + 0x80, call.w(v0));
    call.r(s2) = call.r(s0);
L_117cc4:
    {
        const bool c = call.r(s1) != 0;
        call.r(s0) = call.r(s1);
        if (c)
        {
            if (call.checkpoint(32, 0x117b90))
                return;
            goto L_117b90;
        }
    }
L_117ccc:
    c002LoadQ(call, s0, 0x50);
    c002LoadQ(call, s1, 0x40);
    c002LoadQ(call, s2, 0x30);
    c002LoadQ(call, s3, 0x20);
    c002LoadQ(call, s4, 0x10);
    c002LoadD(call, ra, 0);
    c002Shrink(call, 0x60);
}
TTA_RESUMES(0x117b50, 0x117b90, 0x117bf4, 0x117c38, 0x117c74, 0x117c98, 0x117ca0);

// Runs the type handlers (table at 0x359544, by +0x88 * 0x38) over the live objects of fn_117808's list that
// fn_117910 says are in range (around fn_15c030's +0x40 when there is one), with f12 = fn_1dd4f8(1)'s f0. While
// 0x359510 is 1, only type 8 runs.
TTA_ROUTINE(0x118f88, "fn_118f88", calls, none)
{
    switch (call.from)
    {
    case 0x118fbc: goto L_118fbc;
    case 0x118fc4: goto L_118fc4;
    case 0x118fd8: goto L_118fd8;
    case 0x119008: goto L_119008;
    case 0x119050: goto L_119050;
    case 0x119060: goto L_119060;
    default: break;
    }
    c002Grow(call, 0xA0);
    call.r(a0) = 1;
    c002SaveQ(call, s0, 0x80);
    c002SaveQ(call, s2, 0x60);
    call.store<uint32_t>(call.sp() + 0x90, call.fbits(20));
    c002SaveQ(call, s1, 0x70);
    c002SaveQ(call, s3, 0x50);
    c002SaveQ(call, s4, 0x40);
    c002SaveQ(call, s5, 0x30);
    c002SaveQ(call, s6, 0x20);
    c002SaveD(call, ra, 0x10);
    call.r(s2) = 0;
    if (call.callGuest(8, 0x1dd4f8, 0x118fbc))
        return;
L_118fbc:
    call.fbits(20) = call.fbits(0);
    if (call.callGuest(8, 0x117808, 0x118fc4))
        return;
L_118fc4:
    call.r(s0) = call.r(v0);
    if (call.r(s0) == 0)
    {
        c002LoadQ(call, s0, 0x80);
        goto L_119070;
    }
    if (call.callGuest(8, 0x15c030, 0x118fd8))
        return;
L_118fd8:
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(v0) + 0x40);
        if (c)
            goto L_118fec;
    }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->r[t0]);
    call.r(s2) = call.r(sp);
L_118fec:
    call.r(v0) = 0x360000;
    call.r(s6) = 0x360000;
    call.r(s5) = 0x359544;
    call.r(s4) = 1;
    call.r(s3) = 0x38;
    call.r(v0) = c002Lw(call, call.w(s6) + 0xFFFF9510u);
L_119008:
    if (call.r(v0) != call.r(s4))
    {
        call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
        goto L_119024;
    }
    call.r(v0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
    call.r(v0) = call.r(v0) ^ 8;
    if (call.r(v0) != 0)
    {
        call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
        goto L_119064;
    }
    call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
L_119024:
    if (c002Sgn(call.r(v0)) <= 0)
    {
        call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
        goto L_119064;
    }
    call.r(v0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
    call.r(v1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(s3));
    call.r(v0) = Call::sx(call.w(v1) + call.w(s5));
    call.r(s1) = c002Lw(call, call.w(v0));
    {
        const bool c = call.r(s1) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_119060;
    }
    call.r(a1) = 1;
    call.r(a2) = call.r(s2);
    if (call.callGuest(8, 0x117910, 0x119050))
        return;
L_119050:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_119060;
    }
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, call.w(s1), 0x119060))
        return;
L_119060:
    call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
L_119064:
    {
        const bool c = call.r(s0) != 0;
        call.r(v0) = c002Lw(call, call.w(s6) + 0xFFFF9510u);
        if (c)
        {
            if (call.checkpoint(32, 0x119008))
                return;
            goto L_119008;
        }
    }
    c002LoadQ(call, s0, 0x80);
L_119070:
    c002LoadQ(call, s1, 0x70);
    c002LoadQ(call, s2, 0x60);
    c002LoadQ(call, s3, 0x50);
    c002LoadQ(call, s4, 0x40);
    c002LoadQ(call, s5, 0x30);
    c002LoadQ(call, s6, 0x20);
    c002LoadD(call, ra, 0x10);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x90);
    c002Shrink(call, 0xA0);
}
TTA_RESUMES(0x118f88, 0x118fbc, 0x118fc4, 0x118fd8, 0x119008, 0x119050, 0x119060);

// As fn_118f88 with the handler table at 0x359548, the range check (fn_117910) made before the table is read.
TTA_ROUTINE(0x119098, "fn_119098", calls, none)
{
    switch (call.from)
    {
    case 0x1190c8: goto L_1190c8;
    case 0x1190d0: goto L_1190d0;
    case 0x1190e4: goto L_1190e4;
    case 0x119110: goto L_119110;
    case 0x119140: goto L_119140;
    case 0x119168: goto L_119168;
    default: break;
    }
    c002Grow(call, 0x90);
    call.r(a0) = 1;
    c002SaveQ(call, s0, 0x70);
    c002SaveQ(call, s1, 0x60);
    call.store<uint32_t>(call.sp() + 0x80, call.fbits(20));
    c002SaveQ(call, s2, 0x50);
    c002SaveQ(call, s3, 0x40);
    c002SaveQ(call, s4, 0x30);
    c002SaveQ(call, s5, 0x20);
    c002SaveD(call, ra, 0x10);
    call.r(s1) = 0;
    if (call.callGuest(8, 0x1dd4f8, 0x1190c8))
        return;
L_1190c8:
    call.fbits(20) = call.fbits(0);
    if (call.callGuest(8, 0x117808, 0x1190d0))
        return;
L_1190d0:
    call.r(s0) = call.r(v0);
    if (call.r(s0) == 0)
    {
        c002LoadQ(call, s0, 0x70);
        goto L_119178;
    }
    if (call.callGuest(8, 0x15c030, 0x1190e4))
        return;
L_1190e4:
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(v0) + 0x40);
        if (c)
            goto L_1190f8;
    }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->r[t0]);
    call.r(s1) = call.r(sp);
L_1190f8:
    call.r(v0) = 0x360000;
    call.r(s5) = 0x360000;
    call.r(s4) = 0x359548;
    call.r(s3) = 1;
    call.r(s2) = 0x38;
    call.r(v0) = c002Lw(call, call.w(s5) + 0xFFFF9510u);
L_119110:
    if (call.r(v0) != call.r(s3))
    {
        call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
        goto L_11912c;
    }
    call.r(v0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
    call.r(v0) = call.r(v0) ^ 8;
    if (call.r(v0) != 0)
    {
        call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
        goto L_11916c;
    }
    call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
L_11912c:
    {
        const bool c = c002Sgn(call.r(v0)) <= 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_119168;
    }
    call.r(a1) = 1;
    call.r(a2) = call.r(s1);
    if (call.callGuest(8, 0x117910, 0x119140))
        return;
L_119140:
    if (call.r(v0) == 0)
    {
        call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
        goto L_11916c;
    }
    call.r(v0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
    call.r(v1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(s2));
    call.r(v0) = Call::sx(call.w(v1) + call.w(s4));
    call.r(v0) = c002Lw(call, call.w(v0));
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_119168;
    }
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, call.w(v0), 0x119168))
        return;
L_119168:
    call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
L_11916c:
    {
        const bool c = call.r(s0) != 0;
        call.r(v0) = c002Lw(call, call.w(s5) + 0xFFFF9510u);
        if (c)
        {
            if (call.checkpoint(32, 0x119110))
                return;
            goto L_119110;
        }
    }
    c002LoadQ(call, s0, 0x70);
L_119178:
    c002LoadQ(call, s1, 0x60);
    c002LoadQ(call, s2, 0x50);
    c002LoadQ(call, s3, 0x40);
    c002LoadQ(call, s4, 0x30);
    c002LoadQ(call, s5, 0x20);
    c002LoadD(call, ra, 0x10);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x80);
    c002Shrink(call, 0x90);
}
TTA_RESUMES(0x119098, 0x1190c8, 0x1190d0, 0x1190e4, 0x119110, 0x119140, 0x119168);

// The first object of fn_117808's list whose +0x80 is a0; null when there is none.
TTA_ROUTINE(0x1191a0, "fn_1191a0", calls, v0)
{
    switch (call.from)
    {
    case 0x1191b4: goto L_1191b4;
    case 0x1191c8: goto L_1191c8;
    default: break;
    }
    c002Grow(call, 0x20);
    c002SaveQ(call, s0, 0x10);
    c002SaveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    if (call.callGuest(8, 0x117808, 0x1191b4))
        return;
L_1191b4:
    call.r(v1) = call.r(v0);
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_1191e4;
    }
    call.r(v0) = c002Lw(call, call.w(v1) + 0x80);
L_1191c8:
    if (call.r(v0) != call.r(s0))
    {
        call.r(v1) = c002Lw(call, call.w(v1) + 0x70);
        goto L_1191d8;
    }
    call.r(v0) = call.r(v1);
    goto L_1191e4;
L_1191d8:
    if (call.r(v1) != 0)
    {
        call.r(v0) = c002Lw(call, call.w(v1) + 0x80);
        if (call.checkpoint(32, 0x1191c8))
            return;
        goto L_1191c8;
    }
    call.r(v0) = 0;
L_1191e4:
    c002LoadQ(call, s0, 0x10);
    c002LoadD(call, ra, 0);
    c002Shrink(call, 0x20);
}
TTA_RESUMES(0x1191a0, 0x1191b4, 0x1191c8);

// The first object of fn_117808's list whose +0x84 is a0 (with a1 set, only the live ones: +0x80 > 0); null when there
// is none or a0 is -1.
TTA_ROUTINE(0x1191f8, "fn_1191f8", calls, v0)
{
    switch (call.from)
    {
    case 0x119228: goto L_119228;
    case 0x119238: goto L_119238;
    default: break;
    }
    c002Grow(call, 0x30);
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    c002SaveQ(call, s0, 0x20);
    c002SaveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c002SaveD(call, ra, 0);
    {
        const bool c = call.r(s0) != call.r(v0);
        call.r(s1) = call.r(a1);
        if (c)
            goto L_119220;
    }
    call.r(v0) = 0;
    goto L_119264;
L_119220:
    if (call.callGuest(8, 0x117808, 0x119228))
        return;
L_119228:
    call.r(v1) = call.r(v0);
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_119264;
    }
L_119238:
    if (call.r(s1) == 0)
    {
        call.r(v0) = c002Lw(call, call.w(v1) + 0x84);
        goto L_119250;
    }
    call.r(v0) = c002Lw(call, call.w(v1) + 0x80);
    if (c002Sgn(call.r(v0)) <= 0)
    {
        call.r(v1) = c002Lw(call, call.w(v1) + 0x70);
        goto L_11925c;
    }
    call.r(v0) = c002Lw(call, call.w(v1) + 0x84);
L_119250:
    {
        const bool c = call.r(v0) == call.r(s0);
        call.r(v0) = call.r(v1);
        if (c)
            goto L_119264;
    }
    call.r(v1) = c002Lw(call, call.w(v1) + 0x70);
L_11925c:
    {
        const bool c = call.r(v1) != 0;
        call.r(v0) = 0;
        if (c)
        {
            if (call.checkpoint(32, 0x119238))
                return;
            goto L_119238;
        }
    }
L_119264:
    c002LoadQ(call, s0, 0x20);
    c002LoadQ(call, s1, 0x10);
    c002LoadD(call, ra, 0);
    c002Shrink(call, 0x30);
}
TTA_RESUMES(0x1191f8, 0x119228, 0x119238);

// fn_133f60(a0..), its result passed on.
TTA_ROUTINE(0x119520, "fn_119520", calls, v0)
{
    if (call.from == 0)
    {
        c002Grow(call, 0x10);
        c002SaveD(call, ra, 0);
        if (call.callGuest(8, 0x133f60, 0x119530))
            return;
    }
    c002LoadD(call, ra, 0);
    c002Shrink(call, 0x10);
}
TTA_RESUMES(0x119520, 0x119530);

// Unless 0x359510 is 1: runs the handlers of the table at 0x359534 (by +0x88 * 0x38) over the live objects of
// fn_117808's list, those without flag bit 4 of +0x98 only when fn_117910 says they are in range, and none with flag
// bit 29 set.
TTA_ROUTINE(0x119540, "fn_119540", calls, none)
{
    switch (call.from)
    {
    case 0x119574: goto L_119574;
    case 0x119588: goto L_119588;
    case 0x1195b0: goto L_1195b0;
    case 0x1195f4: goto L_1195f4;
    case 0x11961c: goto L_11961c;
    default: break;
    }
    call.r(v0) = 0x360000;
    c002Grow(call, 0x70);
    call.r(v1) = c002Lw(call, 0x359510);
    call.r(a0) = 1;
    c002SaveQ(call, s0, 0x60);
    c002SaveQ(call, s1, 0x50);
    c002SaveQ(call, s2, 0x40);
    c002SaveQ(call, s3, 0x30);
    c002SaveQ(call, s4, 0x20);
    {
        const bool c = call.r(v1) == call.r(a0);
        c002SaveD(call, ra, 0x10);
        if (c)
            goto L_119628;
    }
    call.r(s2) = 0;
    if (call.callGuest(8, 0x117808, 0x119574))
        return;
L_119574:
    call.r(s0) = call.r(v0);
    if (call.r(s0) == 0)
    {
        c002LoadQ(call, s0, 0x60);
        goto L_11962c;
    }
    if (call.callGuest(8, 0x15c030, 0x119588))
        return;
L_119588:
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(v0) + 0x40);
        if (c)
            goto L_11959c;
    }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->r[t0]);
    call.r(s2) = call.r(sp);
L_11959c:
    call.r(v0) = 0x360000;
    call.r(s4) = 0x38;
    call.r(s3) = 0x359534;
    call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
L_1195b0:
    if (c002Sgn(call.r(v0)) <= 0)
    {
        call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
        goto L_119620;
    }
    call.r(v0) = c002Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
    call.r(v1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(s4));
    call.r(v0) = Call::sx(call.w(v1) + call.w(s3));
    call.r(v1) = c002Lw(call, call.w(v0));
    {
        const bool c = call.r(v1) == 0;
        call.r(s1) = call.r(v1);
        if (c)
            goto L_11961c;
    }
    call.r(v0) = c002Lw(call, call.w(s0) + 0x98);
    call.r(v0) = Call::sx(call.w(v0) >> 4);
    call.r(v0) = call.r(v0) & 1;
    if (call.r(v0) != 0)
    {
        call.r(v0) = c002Lw(call, call.w(s0) + 0x98);
        goto L_119600;
    }
    call.r(a0) = call.r(s0);
    call.r(a1) = 1;
    call.r(a2) = call.r(s2);
    if (call.callGuest(8, 0x117910, 0x1195f4))
        return;
L_1195f4:
    if (call.r(v0) == 0)
    {
        call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
        goto L_119620;
    }
    call.r(v0) = c002Lw(call, call.w(s0) + 0x98);
L_119600:
    call.r(v0) = Call::sx(call.w(v0) >> 29);
    call.r(v0) = call.r(v0) & 1;
    call.r(v0) = call.r(v0) ^ 1;
    if (call.r(v0) == 0)
    {
        call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
        goto L_119620;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, call.w(s1), 0x11961c))
        return;
L_11961c:
    call.r(s0) = c002Lw(call, call.w(s0) + 0x70);
L_119620:
    if (call.r(s0) != 0)
    {
        call.r(v0) = c002Lw(call, call.w(s0) + 0x80);
        if (call.checkpoint(32, 0x1195b0))
            return;
        goto L_1195b0;
    }
L_119628:
    c002LoadQ(call, s0, 0x60);
L_11962c:
    c002LoadQ(call, s1, 0x50);
    c002LoadQ(call, s2, 0x40);
    c002LoadQ(call, s3, 0x30);
    c002LoadQ(call, s4, 0x20);
    c002LoadD(call, ra, 0x10);
    c002Shrink(call, 0x70);
}
TTA_RESUMES(0x119540, 0x119574, 0x119588, 0x1195b0, 0x1195f4, 0x11961c);

// Sends a message to object a0 through its type's handler (table at 0x359550, by +0x88 * 0x38): a record on the stack
// of { 0, a0's +0x84, a1, a2, a3, 0xC, t0's +0x84 (or -1), the counter at 0x3BAB24 as an unsigned float }; v0 the
// handler's answer, 0 when there is no object or no handler.
TTA_ROUTINE(0x11a460, "fn_11a460", calls, v0)
{
    if (call.from == 0x11a50c)
        goto L_11a50c;
    c002Grow(call, 0x30);
    call.r(t1) = call.r(a0);
    {
        const bool c = call.r(t1) == 0;
        c002SaveD(call, ra, 0x20);
        if (c)
            goto L_11a514;
    }
    call.r(v1) = c002Sx16(call.load<uint16_t>(call.w(t1) + 0x88));
    call.r(a0) = 0x38;
    call.r(v0) = 0x360000;
    call.r(v1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(a0));
    call.r(v0) = 0x359520;
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(t2) = c002Lw(call, call.w(v0) + 0x30);
    {
        const bool c = call.r(t2) == 0;
        call.r(v1) = 0xC;
        if (c)
            goto L_11a514;
    }
    call.r(v0) = c002Lw(call, call.w(t1) + 0x84);
    call.store<uint32_t>(call.sp() + 0x8, call.w(a1));
    call.r(a0) = Call::sx(0xFFFFFFFFu);
    call.store<uint32_t>(call.sp() + 0x4, call.w(v0));
    call.store<uint32_t>(call.sp() + 0xC, call.w(a2));
    call.store<uint32_t>(call.sp() + 0x10, call.w(a3));
    call.store<uint32_t>(call.sp() + 0x14, call.w(v1));
    {
        const bool c = call.r(t0) == 0;
        call.store<uint32_t>(call.sp(), 0u);
        if (c)
            goto L_11a4bc;
    }
    call.r(a0) = c002Lw(call, call.w(t0) + 0x84);
L_11a4bc:
    call.r(v0) = 0x3C0000;
    call.store<uint32_t>(call.sp() + 0x18, call.w(a0));
    call.r(v0) = c002Lw(call, 0x3BAB24);
    {
        const bool c = c002Sgn(call.r(v0)) < 0;
        call.r(v1) = Call::sx(call.w(v0) >> 1);
        if (c)
            goto L_11a4e4;
    }
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.store<uint32_t>(call.sp() + 0x1C, call.fbits(0));
    goto L_11a500;
L_11a4e4:
    // An unsigned value past 2^31: half of it (its low bit kept) converted, then doubled.
    call.r(v0) = call.r(v0) & 1;
    call.r(v0) = call.r(v0) | call.r(v1);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(0));
    call.store<uint32_t>(call.sp() + 0x1C, call.fbits(0));
L_11a500:
    call.r(a0) = call.r(t1);
    call.r(a1) = call.r(sp);
    if (call.callGuest(8, call.w(t2), 0x11a50c))
        return;
L_11a50c:
    c002LoadD(call, ra, 0x20);
    goto L_11a51c;
L_11a514:
    call.r(v0) = 0;
    c002LoadD(call, ra, 0x20);
L_11a51c:
    c002Shrink(call, 0x30);
}
TTA_RESUMES(0x11a460, 0x11a50c);
