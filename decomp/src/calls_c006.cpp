// Routines that call others, batch c006 (see calls.cpp): each call is the original's call site, its return address a
// label (TTA_RESUMES) where the routine runs on from the registers and its frame alone.
//
// Skipped:
// - 0x1243b8: dispatches through a jump table (a jump through a register).
// - 0x124e80: dispatches through a jump table (a jump through a register).
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, s0 = 16, s1 = 17,
                  s2 = 18, sp = 29, ra = 31;

    inline int64_t c006Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t c006Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t c006Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    inline uint64_t c006Lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }

    // addiu sp, sp, -size / addiu sp, sp, size
    inline void c006Grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c006Shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c006SaveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c006LoadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp)
    inline void c006SaveQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(tta::decomp::at(call.ram, call.sp() + offset, 16), &call.ctx->r[reg], 16);
    }
    inline void c006LoadQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(&call.ctx->r[reg], tta::decomp::at(call.ram, call.sp() + offset, 16), 16);
    }
}

// Sets an object's fade rate from the duration f12: a0's +0x74 record of kind 1 holds the target (its +4 word); with
// a1 set, fn_1232f0(object, 0, 0.0) first. A duration <= 0 makes it opaque at once (alpha 0x80, flag 0x2000 cleared,
// fn_123128(object, 1)); else the rate is 128 / duration and the flag 0x2000 set.
TTA_ROUTINE(0x1233b0, "fn_1233b0", calls, none)
{
    switch (call.from)
    {
    case 0x123408: goto L_123408;
    case 0x123454: goto L_123454;
    default: break;
    }
    c006Grow(call, 0x40);
    c006SaveQ(call, s0, 0x20);
    call.store<uint32_t>(call.sp() + 0x30, call.fbits(20));
    call.r(s0) = call.r(a0);
    c006SaveQ(call, s1, 0x10);
    call.fbits(20) = call.fbits(12);
    c006SaveD(call, ra, 0);
    if (call.r(s0) == 0)
        goto L_12347c;
    call.r(a0) = c006Lw(call, call.w(s0) + 0x74);
    call.r(s1) = 0;
    if (call.r(a0) != 0)
    {
        call.r(v1) = c006Sx8(call.load<uint8_t>(call.w(a0)));
        call.r(v0) = 1;
        if (call.r(v1) == call.r(v0))
            call.r(s1) = c006Lw(call, call.w(a0) + 4);
    }
    if (call.r(s1) == 0)
    {
        c006LoadQ(call, s0, 0x20);
        goto L_123480;
    }
    {
        const bool c = call.r(a1) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_123408;
    }
    call.fbits(12) = 0;
    call.r(a1) = 0;
    if (call.callGuest(8, 0x1232f0, 0x123408))
        return;
L_123408:
    call.fbits(1) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(20), call.fbits(1)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(a0) = 0x80;
        if (c)
            goto L_12345c;
    }
    call.r(v1) = c006Lw(call, call.w(s1) + 0x480);
    call.r(v0) = 0xFFFFFFFFFFFFDFFFull;
    call.r(v1) = call.r(v1) & call.r(v0);
    call.r(at) = 0x43000000;
    call.fbits(0) = call.w(at);
    call.store<uint8_t>(call.w(s1) + 0x48c, static_cast<uint8_t>(call.w(a0)));
    call.r(a1) = 1;
    call.store<uint32_t>(call.w(s1) + 0x480, call.w(v1));
    call.r(a0) = call.r(s0);
    call.store<uint32_t>(call.w(s0) + 0xca4, call.fbits(1));
    call.store<uint32_t>(call.w(s0) + 0xca8, call.fbits(0));
    if (call.callGuest(8, 0x123128, 0x123454))
        return;
L_123454:
    c006LoadQ(call, s0, 0x20);
    goto L_123480;
L_12345c:
    call.r(at) = 0x43000000;
    call.fbits(0) = call.w(at);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(20));
    call.store<uint32_t>(call.w(s0) + 0xca4, call.fbits(0));
    call.r(v0) = c006Lw(call, call.w(s1) + 0x480);
    call.r(v0) = call.r(v0) | 0x2000;
    call.store<uint32_t>(call.w(s1) + 0x480, call.w(v0));
L_12347c:
    c006LoadQ(call, s0, 0x20);
L_123480:
    c006LoadQ(call, s1, 0x10);
    c006LoadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x30);
    c006Shrink(call, 0x40);
}
TTA_RESUMES(0x1233b0, 0x123408, 0x123454);

// Steps an object's fade by rate * f12 (+0xCA4 times f12 added to the alpha at +0xCA8): at 128 or more it ends opaque
// (fn_123128(object, 1)), at 0 or less it ends transparent (fn_123128(object, 0)); otherwise the alpha (as an integer)
// goes to the target (+0x74's kind-1 record) and to every object of type 0x13 in the object's list at +0x460..+0x484.
TTA_ROUTINE(0x123498, "fn_123498", calls, none)
{
    switch (call.from)
    {
    case 0x12353c: goto L_12353c;
    case 0x12357c: goto L_12357c;
    case 0x1235b0: goto L_1235b0;
    case 0x1235cc: goto L_1235cc;
    case 0x123600: goto L_123600;
    default: break;
    }
    c006Grow(call, 0x30);
    call.fbits(0) = 0;
    c006SaveQ(call, s0, 0x20);
    c006SaveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c006SaveD(call, ra, 0);
    call.fbits(1) = call.load<uint32_t>(call.w(s0) + 0xca4);
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
    if (bozo::fcond(call.ctx))
    {
        c006LoadQ(call, s0, 0x20);
        goto L_123654;
    }
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(12));
    call.fbits(0) = call.load<uint32_t>(call.w(s0) + 0xca8);
    call.r(a0) = c006Lw(call, call.w(s0) + 0x74);
    call.r(s1) = 0;
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    call.store<uint32_t>(call.w(s0) + 0xca8, call.fbits(0));
    if (call.r(a0) != 0)
    {
        call.r(v1) = c006Sx8(call.load<uint8_t>(call.w(a0)));
        call.r(v0) = 1;
        if (call.r(v1) == call.r(v0))
            call.r(s1) = c006Lw(call, call.w(a0) + 4);
    }
    call.fbits(1) = call.load<uint32_t>(call.w(s0) + 0xca8);
    call.r(at) = 0x43000000;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(1)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(a2) = 0x80;
        if (c)
            goto L_123544;
    }
    call.store<uint32_t>(call.w(s0) + 0xca8, call.fbits(0));
    call.r(v0) = 0xFFFFFFFFFFFF0000ull;
    call.store<uint32_t>(call.w(s0) + 0xca4, 0);
    call.r(v0) = call.r(v0) | 0xdfff;
    call.r(a0) = call.r(s0);
    call.r(v1) = c006Lw(call, call.w(s1) + 0x480);
    call.r(a1) = 1;
    call.store<uint8_t>(call.w(s1) + 0x48c, static_cast<uint8_t>(call.w(a2)));
    call.r(v1) = call.r(v1) & call.r(v0);
    call.store<uint32_t>(call.w(s1) + 0x480, call.w(v1));
    if (call.callGuest(8, 0x123128, 0x12353c))
        return;
L_12353c:
    c006LoadQ(call, s0, 0x20);
    goto L_123654;
L_123544:
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(1), call.fbits(0)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_123584;
    }
    call.store<uint32_t>(call.w(s0) + 0xca4, call.fbits(0));
    call.store<uint32_t>(call.w(s0) + 0xca8, call.fbits(0));
    call.r(a1) = 0;
    call.store<uint8_t>(call.w(s1) + 0x48c, 0);
    call.r(v0) = c006Lw(call, call.w(s1) + 0x480);
    call.r(v0) = call.r(v0) | 0x2000;
    call.store<uint32_t>(call.w(s1) + 0x480, call.w(v0));
    if (call.callGuest(8, 0x123128, 0x12357c))
        return;
L_12357c:
    c006LoadQ(call, s0, 0x20);
    goto L_123654;
L_123584:
    call.r(at) = 0x42800000;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(1), call.fbits(0)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(v0) = c006Lw(call, call.w(s0) + 0xaa4);
        if (c)
            goto L_1235b8;
    }
    {
        const bool c = c006Sgn(call.r(v0)) < 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_1235cc;
    }
    call.r(a1) = 0;
    if (call.callGuest(8, 0x123128, 0x1235b0))
        return;
L_1235b0:
    call.r(v0) = c006Lw(call, call.w(s1) + 0x480);
    goto L_1235d0;
L_1235b8:
    if (c006Sgn(call.r(v0)) >= 0)
    {
        call.r(v0) = c006Lw(call, call.w(s1) + 0x480);
        goto L_1235d0;
    }
    call.r(a0) = call.r(s0);
    call.r(a1) = 1;
    if (call.callGuest(8, 0x123128, 0x1235cc))
        return;
L_1235cc:
    call.r(v0) = c006Lw(call, call.w(s1) + 0x480);
L_1235d0:
    call.r(a2) = Call::sx(call.w(s0) + 0x484);
    call.r(t0) = 0x13;
    call.r(a3) = 1;
    call.r(v0) = call.r(v0) | 0x2000;
    call.r(a1) = Call::sx(call.w(s0) + 0x460);
    call.store<uint32_t>(call.w(s1) + 0x480, call.w(v0));
    call.fbits(0) = call.load<uint32_t>(call.w(s0) + 0xca8);
    call.fbits(1) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v0) = Call::sx(call.fbits(1));
    call.store<uint8_t>(call.w(s1) + 0x48c, static_cast<uint8_t>(call.w(v0)));
    call.r(v1) = c006Lw(call, call.w(a1));
L_123600:
    if (call.r(v1) == 0)
    {
        call.r(a1) = Call::sx(call.w(a1) + 0xc);
        goto L_123644;
    }
    call.r(v0) = c006Sx16(call.load<uint16_t>(call.w(v1) + 0x88));
    if (call.r(v0) != call.r(t0))
    {
        call.r(a1) = Call::sx(call.w(a1) + 0xc);
        goto L_123644;
    }
    call.r(v1) = c006Lw(call, call.w(v1) + 0x74);
    call.r(a0) = 0;
    if (call.r(v1) != 0)
    {
        call.r(v0) = c006Sx8(call.load<uint8_t>(call.w(v1)));
        if (call.r(v0) == call.r(a3))
            call.r(a0) = c006Lw(call, call.w(v1) + 4);
    }
    call.r(v0) = c006Lw(call, call.w(a0) + 0x480);
    call.r(v0) = call.r(v0) | 0x2000;
    call.store<uint32_t>(call.w(a0) + 0x480, call.w(v0));
    call.r(v1) = call.load<uint8_t>(call.w(s1) + 0x48c);
    call.store<uint8_t>(call.w(a0) + 0x48c, static_cast<uint8_t>(call.w(v1)));
    call.r(a1) = Call::sx(call.w(a1) + 0xc);
L_123644:
    call.r(v0) = c006Sgn(call.r(a1)) < c006Sgn(call.r(a2)) ? 1u : 0u;
    if (call.r(v0) != 0)
    {
        call.r(v1) = c006Lw(call, call.w(a1));
        if (call.checkpoint(32, 0x123600))
            return;
        goto L_123600;
    }
    c006LoadQ(call, s0, 0x20);
L_123654:
    c006LoadQ(call, s1, 0x10);
    c006LoadD(call, ra, 0);
    c006Shrink(call, 0x30);
}
TTA_RESUMES(0x123498, 0x12353c, 0x12357c, 0x1235b0, 0x1235cc, 0x123600);

// Copies the name at 0x3855A0 (up to 15 characters) into a zeroed 16-byte buffer on the stack, then, when the
// object's (+0x74's +4's +0x4A0) record has a +0x14 word, passes the buffer, object + 0xD0 and that word to
// fn_1bf858 (a1 set) or fn_1bf918 (a1 zero).
TTA_ROUTINE(0x123920, "fn_123920", calls, none)
{
    switch (call.from)
    {
    case 0x123978: goto L_123978;
    case 0x1239bc: goto L_1239bc;
    case 0x1239dc: goto L_1239dc;
    default: break;
    }
    c006Grow(call, 0x20);
    call.r(t2) = call.r(a1);
    c006SaveD(call, ra, 0x10);
    call.r(t0) = c006Lw(call, call.w(a0) + 0x74);
    call.r(v0) = c006Lw(call, call.w(t0) + 4);
    call.r(v0) = c006Lw(call, call.w(v0) + 0x4a0);
    call.r(v1) = 0;
    if (call.r(v0) != 0)
        call.r(v1) = c006Lw(call, call.w(v0) + 0x14);
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 0x380000;
        if (c)
            goto L_1239dc;
    }
    call.r(a1) = Call::sx(call.w(a0) + 0xd0);
    call.r(a3) = Call::sx(call.w(v0) + 0x55a0);
    call.r(t1) = call.r(sp);
    call.store<uint64_t>(call.sp(), 0);
    call.store<uint64_t>(call.sp() + 8, 0);
    if (call.r(a3) == 0)
        goto L_12399c;
    call.r(v0) = c006Sx8(call.load<uint8_t>(call.w(v0) + 0x55a0));
    call.r(a2) = 0;
    if (call.r(v0) == 0)
        goto L_12399c;
    call.r(a0) = call.load<uint8_t>(call.w(a3));
L_123978:
    call.r(v1) = Call::sx(call.w(t1) + call.w(a2));
    call.r(a3) = Call::sx(call.w(a3) + 1);
    call.r(a2) = Call::sx(call.w(a2) + 1);
    call.r(v0) = c006Sx8(call.load<uint8_t>(call.w(a3)));
    call.store<uint8_t>(call.w(v1), static_cast<uint8_t>(call.w(a0)));
    if (call.r(v0) == 0)
        goto L_12399c;
    call.r(v0) = c006Sgn(call.r(a2)) < 15 ? 1u : 0u;
    if (call.r(v0) != 0)
    {
        call.r(a0) = call.load<uint8_t>(call.w(a3));
        if (call.checkpoint(32, 0x123978))
            return;
        goto L_123978;
    }
L_12399c:
    {
        const bool c = call.r(t2) == 0;
        call.r(v0) = c006Lw(call, call.w(t0) + 4);
        if (c)
            goto L_1239c4;
    }
    call.r(v0) = c006Lw(call, call.w(v0) + 0x4a0);
    call.r(a2) = 0;
    if (call.r(v0) != 0)
        call.r(a2) = c006Lw(call, call.w(v0) + 0x14);
    call.r(a0) = call.r(sp);
    if (call.callGuest(8, 0x1bf858, 0x1239bc))
        return;
L_1239bc:
    c006LoadD(call, ra, 0x10);
    goto L_1239e0;
L_1239c4:
    call.r(v0) = c006Lw(call, call.w(v0) + 0x4a0);
    call.r(a2) = 0;
    if (call.r(v0) != 0)
        call.r(a2) = c006Lw(call, call.w(v0) + 0x14);
    call.r(a0) = call.r(sp);
    if (call.callGuest(8, 0x1bf918, 0x1239dc))
        return;
L_1239dc:
    c006LoadD(call, ra, 0x10);
L_1239e0:
    c006Shrink(call, 0x20);
}
TTA_RESUMES(0x123920, 0x123978, 0x1239bc, 0x1239dc);

// 1 when fn_11c408(object) says yes (non-zero) for an object with a +0x74 record; 0 for none.
TTA_ROUTINE(0x1239e8, "fn_1239e8", calls, v0)
{
    if (call.from == 0)
    {
        c006Grow(call, 0x10);
        c006SaveD(call, ra, 0);
        call.r(v0) = 0;
        if (call.r(a0) == 0)
            goto out;
        call.r(v0) = c006Lw(call, call.w(a0) + 0x74);
        if (call.r(v0) == 0)
        {
            call.r(v0) = 0;
            goto out;
        }
        if (call.callGuest(8, 0x11c408, 0x123a0c))
            return;
    }
    call.r(v0) = 0 < call.r(v0) ? 1u : 0u;
out:
    c006LoadD(call, ra, 0);
    c006Shrink(call, 0x10);
}
TTA_RESUMES(0x1239e8, 0x123a0c);

// An object's state update for the step f12: the step's record on the stack (+1 byte 0, +4 the step), the timer at
// +0xD80 run down (fn_124030), the next state picked (fn_124128 when bit 27 of +0x98 and bit 1 of +0xAA4 are set,
// else fn_125290); a change of state leaves the old one (fn_124e80), enters the new (fn_124a20, fn_124db0); then
// +0xACC = -1, fn_1243b8 runs the state, and bit 30 of +0xAA4 is cleared.
TTA_ROUTINE(0x123f30, "fn_123f30", calls, none)
{
    switch (call.from)
    {
    case 0x123f58: goto L_123f58;
    case 0x123fa4: goto L_123fa4;
    case 0x123fb4: goto L_123fb4;
    case 0x123fcc: goto L_123fcc;
    case 0x123fdc: goto L_123fdc;
    case 0x123fec: goto L_123fec;
    case 0x124000: goto L_124000;
    default: break;
    }
    c006Grow(call, 0x60);
    c006SaveQ(call, s0, 0x50);
    call.r(a1) = call.r(sp);
    call.r(s0) = call.r(a0);
    c006SaveQ(call, s1, 0x40);
    c006SaveQ(call, s2, 0x30);
    c006SaveD(call, ra, 0x20);
    call.store<uint32_t>(call.sp() + 4, call.fbits(12));
    call.store<uint8_t>(call.sp() + 1, 0);
    if (call.callGuest(8, 0x124030, 0x123f58))
        return;
L_123f58:
    call.r(v0) = c006Lw(call, call.w(s0) + 0x98);
    call.r(v0) = Call::sx(call.w(v0) >> 27);
    call.r(v0) = call.r(v0) & 1;
    if (call.r(v0) == 0)
    {
        call.r(v0) = 0;
        goto L_123f90;
    }
    call.r(v1) = 0;
    if (call.r(s0) != 0)
    {
        if (call.r(v0) != 0)
            call.r(v1) = call.r(s0);
    }
    call.r(v0) = c006Lw(call, call.w(v1) + 0xaa4);
    call.r(v0) = Call::sx(call.w(v0) >> 1);
    call.r(v0) = call.r(v0) & 1;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 1;
        if (c)
            goto L_123f90;
    }
    call.r(v0) = 0;
L_123f90:
    call.r(v0) = call.r(v0) & 0xff;
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_123fac;
    }
    call.r(a1) = call.r(sp);
    if (call.callGuest(8, 0x124128, 0x123fa4))
        return;
L_123fa4:
    call.r(s1) = call.r(v0);
    goto L_123fb8;
L_123fac:
    call.r(a1) = call.r(sp);
    if (call.callGuest(8, 0x125290, 0x123fb4))
        return;
L_123fb4:
    call.r(s1) = call.r(v0);
L_123fb8:
    call.r(s2) = c006Lw(call, call.w(s0) + 0xac4);
    {
        const bool c = call.r(s1) == call.r(s2);
        call.r(a1) = call.r(sp);
        if (c)
            goto L_123fec;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x124e80, 0x123fcc))
        return;
L_123fcc:
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s1);
    call.r(a2) = call.r(sp);
    if (call.callGuest(8, 0x124a20, 0x123fdc))
        return;
L_123fdc:
    call.r(a1) = call.r(s2);
    call.r(a2) = call.r(s1);
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x124db0, 0x123fec))
        return;
L_123fec:
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    call.r(a0) = call.r(s0);
    call.store<uint32_t>(call.w(s0) + 0xacc, call.w(v0));
    call.r(a1) = call.r(sp);
    if (call.callGuest(8, 0x1243b8, 0x124000))
        return;
L_124000:
    call.r(v1) = c006Lw(call, call.w(s0) + 0xaa4);
    call.r(v0) = 0xFFFFFFFFBFFF0000ull;
    call.r(v0) = call.r(v0) | 0xffff;
    c006LoadQ(call, s1, 0x40);
    call.r(v1) = call.r(v1) & call.r(v0);
    c006LoadQ(call, s2, 0x30);
    call.store<uint32_t>(call.w(s0) + 0xaa4, call.w(v1));
    c006LoadQ(call, s0, 0x50);
    c006LoadD(call, ra, 0x20);
    c006Shrink(call, 0x60);
}
TTA_RESUMES(0x123f30, 0x123f58, 0x123fa4, 0x123fb4, 0x123fcc, 0x123fdc, 0x123fec, 0x124000);

// Runs the timer at +0xD80 down by the step (a1 +4), not below 0, while it is above 0; then fn_12ece0.
TTA_ROUTINE(0x124030, "fn_124030", calls, none)
{
    if (call.from == 0)
    {
        c006Grow(call, 0x10);
        call.fbits(2) = 0;
        c006SaveD(call, ra, 0);
        call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0xd80);
        bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(2), call.fbits(1)));
        if (bozo::fcond(call.ctx))
        {
            call.fbits(0) = call.load<uint32_t>(call.w(a1) + 4);
            call.fbits(0) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(0));
            bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(2)));
            const bool c = bozo::fcond(call.ctx);
            call.store<uint32_t>(call.w(a0) + 0xd80, call.fbits(0));
            if (c)
                call.store<uint32_t>(call.w(a0) + 0xd80, call.fbits(2));
        }
        if (call.callGuest(8, 0x12ece0, 0x124074))
            return;
    }
    c006LoadD(call, ra, 0);
    c006Shrink(call, 0x10);
}
TTA_RESUMES(0x124030, 0x124074);

// On entering state a2 from state a1 (when fn_17ac18(0x3A4F98, 0) is 0 and the object is fn_15c070's): sound 0xAF0
// via fn_1aec98, started (a1 = 0) on entering 13 or 14 from 0x6D, stopped (a1 = 1) on entering 0x6D from 13 or 14.
TTA_ROUTINE(0x124db0, "fn_124db0", calls, none)
{
    switch (call.from)
    {
    case 0x124de0: goto L_124de0;
    case 0x124df0: goto L_124df0;
    case 0x124e2c: goto L_124e2c;
    case 0x124e68: goto L_124e68;
    default: break;
    }
    c006Grow(call, 0x40);
    c006SaveQ(call, s0, 0x30);
    call.r(s0) = call.r(a0);
    c006SaveQ(call, s2, 0x10);
    c006SaveQ(call, s1, 0x20);
    call.r(s2) = call.r(a1);
    call.r(a0) = 0x3A0000;
    c006SaveD(call, ra, 0);
    call.r(s1) = call.r(a2);
    call.r(a0) = Call::sx(call.w(a0) + 0x4f98);
    call.r(a1) = 0;
    if (call.callGuest(8, 0x17ac18, 0x124de0))
        return;
L_124de0:
    if (call.r(v0) != 0)
    {
        c006LoadQ(call, s0, 0x30);
        goto L_124e6c;
    }
    if (call.callGuest(8, 0x15c070, 0x124df0))
        return;
L_124df0:
    if (call.r(s0) != call.r(v0))
    {
        c006LoadQ(call, s0, 0x30);
        goto L_124e6c;
    }
    call.r(v0) = Call::sx(call.w(s2) + 0xFFFFFFF3u);
    call.r(v0) = call.r(v0) < 2 ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0x6d;
        if (c)
            goto L_124e34;
    }
    {
        const bool c = call.r(s1) != call.r(v0);
        call.r(a0) = 0xaf0;
        if (c)
            goto L_124e34;
    }
    call.r(a1) = 0;
    call.r(a2) = 0xd;
    call.r(a3) = 0;
    call.r(t0) = 0;
    call.r(t1) = Call::sx(0xFFFFFFFFu);
    call.r(t2) = Call::sx(0xFFFFFFFFu);
    if (call.callGuest(8, 0x1aec98, 0x124e2c))
        return;
L_124e2c:
    c006LoadQ(call, s0, 0x30);
    goto L_124e6c;
L_124e34:
    {
        const bool c = call.r(s2) != call.r(v0);
        c006LoadQ(call, s0, 0x30);
        if (c)
            goto L_124e6c;
    }
    call.r(v0) = Call::sx(call.w(s1) + 0xFFFFFFF3u);
    call.r(v0) = call.r(v0) < 2 ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = 0xaf0;
        if (c)
            goto L_124e6c;
    }
    call.r(a1) = 1;
    call.r(a2) = 0xd;
    call.r(a3) = 0;
    call.r(t0) = 0;
    call.r(t1) = Call::sx(0xFFFFFFFFu);
    call.r(t2) = Call::sx(0xFFFFFFFFu);
    if (call.callGuest(8, 0x1aec98, 0x124e68))
        return;
L_124e68:
    c006LoadQ(call, s0, 0x30);
L_124e6c:
    c006LoadQ(call, s1, 0x20);
    c006LoadQ(call, s2, 0x10);
    c006LoadD(call, ra, 0);
    c006Shrink(call, 0x40);
}
TTA_RESUMES(0x124db0, 0x124de0, 0x124df0, 0x124e2c, 0x124e68);

// 1 when the angle fn_130608(object + 0x40, object + 0x30, target + 0x40) is at most pi/2, the target being the
// object at +0x154 when its +0x80 matches the +0x158 word (else 0); 0 otherwise.
TTA_ROUTINE(0x124f48, "fn_124f48", calls, v0)
{
    if (call.from == 0)
    {
        c006Grow(call, 0x10);
        call.r(a2) = 0;
        c006SaveD(call, ra, 0);
        call.r(a3) = Call::sx(call.w(a0) + 0x40);
        call.r(v0) = Call::sx(call.w(a0) + 0x154);
        call.r(a1) = Call::sx(call.w(a0) + 0x30);
        if (call.r(v0) != 0)
        {
            call.r(a0) = c006Lw(call, call.w(a0) + 0x154);
            if (call.r(a0) != 0)
            {
                call.r(v1) = c006Lw(call, call.w(v0) + 4);
                call.r(v0) = c006Lw(call, call.w(a0) + 0x80);
                call.r(v0) = call.r(v0) ^ call.r(v1);
                if (call.r(v0) == 0)
                    call.r(a2) = call.r(a0);
            }
        }
        call.r(a0) = call.r(a3);
        call.r(a2) = Call::sx(call.w(a2) + 0x40);
        if (call.callGuest(8, 0x130608, 0x124f8c))
            return;
    }
    call.r(at) = 0x3FC90000;
    call.r(at) = call.r(at) | 0xfdb;
    call.fbits(1) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    call.r(v0) = 0;
    if (!bozo::fcond(call.ctx))
        call.r(v0) = 1;
    c006LoadD(call, ra, 0);
    c006Shrink(call, 0x10);
}
TTA_RESUMES(0x124f48, 0x124f8c);

// The object's next state: fn_12edb8's when it names one, else 13 for an object of type 12, else fn_1307e0's.
TTA_ROUTINE(0x125290, "fn_125290", calls, v0)
{
    switch (call.from)
    {
    case 0x1252a4: goto L_1252a4;
    case 0x1252c4: goto L_1252c4;
    default: break;
    }
    c006Grow(call, 0x20);
    c006SaveQ(call, s0, 0x10);
    c006SaveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    if (call.callGuest(8, 0x12edb8, 0x1252a4))
        return;
L_1252a4:
    if (call.r(v0) != 0)
    {
        c006LoadQ(call, s0, 0x10);
        goto L_1252c8;
    }
    call.r(v0) = c006Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
    call.r(v0) = call.r(v0) ^ 0xc;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0xd;
        if (c)
            goto L_1252c4;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x1307e0, 0x1252c4))
        return;
L_1252c4:
    c006LoadQ(call, s0, 0x10);
L_1252c8:
    c006LoadD(call, ra, 0);
    c006Shrink(call, 0x20);
}
TTA_RESUMES(0x125290, 0x1252a4, 0x1252c4);

// For an object in mode 1 (+0x150): with +0x174 = 1, fn_137220 on its kind-1 +0x74 record's word (if any) decides
// whether fn_125340(object, 0) and fn_245f38(object, 0) run; otherwise fn_11b1e8(object, f12).
TTA_ROUTINE(0x1253b0, "fn_1253b0", calls, none)
{
    switch (call.from)
    {
    case 0x125404: goto L_125404;
    case 0x125420: goto L_125420;
    case 0x12542c: goto L_12542c;
    case 0x12543c: goto L_12543c;
    default: break;
    }
    c006Grow(call, 0x30);
    c006SaveQ(call, s0, 0x10);
    call.store<uint32_t>(call.sp() + 0x20, call.fbits(20));
    call.r(s0) = call.r(a0);
    c006SaveD(call, ra, 0);
    call.r(v0) = c006Lw(call, call.w(s0) + 0x150);
    call.r(v0) = call.r(v0) ^ 1;
    {
        const bool c = call.r(v0) != 0;
        call.fbits(20) = call.fbits(12);
        if (c)
            goto L_12543c;
    }
    call.r(a0) = c006Lw(call, call.w(s0) + 0x174);
    call.r(v0) = 1;
    if (call.r(a0) != call.r(v0))
    {
        call.r(a0) = call.r(s0);
        goto L_125434;
    }
    call.r(v1) = c006Lw(call, call.w(s0) + 0x74);
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = call.r(v0) & 0xff;
        if (c)
            goto L_125410;
    }
    call.r(v0) = c006Sx8(call.load<uint8_t>(call.w(v1)));
    {
        const bool c = call.r(v0) != call.r(a0);
        call.r(v0) = 1;
        if (c)
            goto L_12540c;
    }
    call.r(a0) = c006Lw(call, call.w(v1) + 4);
    if (call.callGuest(8, 0x137220, 0x125404))
        return;
L_125404:
    call.r(v0) = call.r(v0) & 0xff;
    goto L_125410;
L_12540c:
    call.r(v0) = call.r(v0) & 0xff;
L_125410:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_125434;
    }
    call.r(a1) = 0;
    if (call.callGuest(8, 0x125340, 0x125420))
        return;
L_125420:
    call.r(a0) = call.r(s0);
    call.r(a1) = 0;
    if (call.callGuest(8, 0x245f38, 0x12542c))
        return;
L_12542c:
    c006LoadQ(call, s0, 0x10);
    goto L_125440;
L_125434:
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x11b1e8, 0x12543c))
        return;
L_12543c:
    c006LoadQ(call, s0, 0x10);
L_125440:
    c006LoadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x20);
    c006Shrink(call, 0x30);
}
TTA_RESUMES(0x1253b0, 0x125404, 0x125420, 0x12542c, 0x12543c);

// fn_11aab8(object) for an object in mode 1 or 2 (+0x150).
TTA_ROUTINE(0x125e80, "fn_125e80", calls, none)
{
    if (call.from == 0)
    {
        c006Grow(call, 0x10);
        c006SaveD(call, ra, 0);
        call.r(v0) = c006Lw(call, call.w(a0) + 0x150);
        call.r(v0) = Call::sx(call.w(v0) + 0xFFFFFFFFu);
        call.r(v0) = call.r(v0) < 2 ? 1u : 0u;
        c006LoadD(call, ra, 0);
        if (call.r(v0) == 0)
            goto out;
        if (call.callGuest(8, 0x11aab8, 0x125ea4))
            return;
    }
    c006LoadD(call, ra, 0);
out:
    c006Shrink(call, 0x10);
}
TTA_RESUMES(0x125e80, 0x125ea4);
