// Routines that call others, batch c004 (see calls.cpp: every return address is a label the routine runs on from).
// Not named yet where the subsystem is not understood: fn_ADDRESS. Each does exactly what the original does to memory
// and to every register it writes, its frame written as the original writes it.
//
// Skipped: 0x11d260 (a jump table: a jump through a register).
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, s0 = 16, s1 = 17, s2 = 18, s3 = 19,
                  s4 = 20, s5 = 21, s6 = 22, s7 = 23, sp = 29, ra = 31;
    inline int64_t c004Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t c004Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t c004Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    inline uint64_t c004Lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
    // addiu sp, sp, -size / +size
    inline void c004Grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c004Shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd / ld at sp + offset
    inline void c004SaveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c004LoadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq / lq at sp + offset: all 128 bits of the register.
    inline void c004SaveQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::store128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    inline void c004LoadQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::load128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    // lq t0, from / sq t0, to: a quadword copied through t0.
    inline void c004CopyQ(const Call &call, uint32_t from, uint32_t to)
    {
        bozo::load128(call.ram, call.ctx, call.rt, from, &call.ctx->r[t0]);
        bozo::store128(call.ram, call.ctx, call.rt, to, &call.ctx->r[t0]);
    }
    // The object's +0x74 record's +4 word when the record is of kind 1, else 0 (into a0, the record in a1).
    inline void c004KindOne(const Call &call, uint32_t object)
    {
        call.r(a1) = c004Lw(call, object + 0x74);
        call.r(a0) = 0;
        if (call.r(a1) != 0)
        {
            call.r(v1) = c004Sx8(call.load<uint8_t>(call.w(a1)));
            call.r(v0) = 1;
            if (call.r(v1) == call.r(v0))
                call.r(a0) = c004Lw(call, call.w(a1) + 4);
        }
    }
}

// For each of an object's six slots (+0x160, 0x80 bytes apart) that is in use (+0x75): fn_11d100 builds two vectors
// on the stack, then, when the slot's +0x76 flag is set, fn_157e68 runs on a block describing it; the slot's two
// vectors at +0x160/+0x180 move to +0x170/+0x190 and the new ones take their place. Clears bit 2 of the object's
// +0x150 record's +0x10 word first.
TTA_ROUTINE(0x11ce18, "fn_11ce18", calls, none)
{
    switch (call.from)
    {
    case 0x11ce68: goto slot;
    case 0x11ce8c: goto built;
    case 0x11cef0: goto copyFirst;
    case 0x11cf18: goto copySecond;
    case 0x11cf38: goto shift;
    default: break;
    }
    c004Grow(call, 0x110);
    c004SaveQ(call, s0, 0x100);
    c004SaveQ(call, s2, 0xE0);
    call.r(s0) = call.r(a0);
    c004SaveQ(call, s3, 0xD0);
    call.r(a0) = Call::sx(0xFFFFFFFBu);
    c004SaveQ(call, s7, 0x90);
    call.r(s3) = Call::sx(call.w(s0) + 0x160);
    c004SaveQ(call, s1, 0xF0);
    call.r(s2) = 0;
    c004SaveQ(call, s4, 0xC0);
    call.r(s7) = Call::sx(call.sp() + 0x20);
    c004SaveQ(call, s5, 0xB0);
    c004SaveQ(call, s6, 0xA0);
    c004SaveD(call, ra, 0x80);
    call.r(v1) = c004Lw(call, call.w(s0) + 0x150);
    call.r(v0) = c004Lw(call, call.w(v1) + 0x10);
    call.r(v0) = call.r(v0) & call.r(a0);
    call.store<uint32_t>(call.w(v1) + 0x10, call.w(v0));
slot:
    call.r(v0) = call.load<uint8_t>(call.w(s3) + 0x75);
    call.r(s5) = Call::sx(call.w(s3) + 0x80);
    call.r(s4) = Call::sx(call.w(s2) + 1);
    if (call.r(v0) == 0)
        goto next;
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s2);
    call.r(a2) = call.r(sp);
    call.r(a3) = Call::sx(call.sp() + 0x10);
    if (call.callGuest(8, 0x11d100, 0x11ce8c))
        return;
built:
    call.r(s1) = Call::sx(call.w(s2) << 7);
    call.r(v0) = call.load<uint8_t>(call.w(s3) + 0x76);
    call.r(s6) = Call::sx(call.sp() + 0x10);
    if (call.r(v0) == 0)
        goto shift;
    call.r(v1) = c004Lw(call, call.w(s0) + 0x98);
    call.r(v0) = Call::sx(call.w(s0) + call.w(s1));
    call.r(a1) = c004Lw(call, call.w(v0) + 0x1B8);
    call.r(a0) = c004Lw(call, call.w(v0) + 0x1BC);
    call.r(v1) = Call::sx(call.w(v1) >> 27);
    call.store<uint32_t>(call.sp() + 0x30, call.w(s2));
    call.r(v1) = call.r(v1) & 1;
    call.store<uint32_t>(call.sp() + 0x24, call.w(a0));
    call.store<uint32_t>(call.sp() + 0x28, call.w(a1));
    call.store<uint32_t>(call.sp() + 0x20, call.w(s0));
    call.store<uint32_t>(call.sp() + 0x34, 0);
    if (call.r(v1) != 0)
        call.store<uint32_t>(call.sp() + 0x28, 0);
    call.store<uint32_t>(call.sp() + 0x40, call.w(s0));
    call.r(a1) = Call::sx(call.sp() + 0x50);
    call.store<uint32_t>(call.sp() + 0x44, call.w(s7));
    call.r(v1) = 3;
    call.r(v0) = call.r(sp);
    call.r(a2) = Call::sx(call.sp() + 0x60);
    call.r(a0) = Call::sx(call.sp() + 0x40);
    call.r(a3) = Call::sx(0xFFFFFFFFu);
copyFirst:
    for (;;)
    {
        call.fbits(0) = call.load<uint32_t>(call.w(v0));
        call.r(v1) = Call::sx(call.w(v1) - 1);
        call.r(v0) = Call::sx(call.w(v0) + 4);
        call.store<uint32_t>(call.w(a1), call.fbits(0));
        const bool more = call.r(v1) != call.r(a3);
        call.r(a1) = Call::sx(call.w(a1) + 4);
        if (!more)
            break;
        if (call.checkpoint(32, 0x11cef0))
            return;
    }
    call.r(a1) = call.r(a2);
    call.r(v1) = 3;
    call.r(v0) = call.r(s6);
    call.r(a2) = Call::sx(0xFFFFFFFFu);
copySecond:
    for (;;)
    {
        call.fbits(0) = call.load<uint32_t>(call.w(v0));
        call.r(v1) = Call::sx(call.w(v1) - 1);
        call.r(v0) = Call::sx(call.w(v0) + 4);
        call.store<uint32_t>(call.w(a1), call.fbits(0));
        const bool more = call.r(v1) != call.r(a2);
        call.r(a1) = Call::sx(call.w(a1) + 4);
        if (!more)
            break;
        if (call.checkpoint(32, 0x11cf18))
            return;
    }
    call.store<uint32_t>(call.sp() + 0x70, call.w(s3));
    if (call.callGuest(8, 0x157e68, 0x11cf38))
        return;
shift:
    call.r(v1) = Call::sx(call.w(s1) + call.w(s0));
    call.r(v0) = call.r(v1);
    call.r(v1) = Call::sx(call.w(v1) + 0x160);
    call.r(v0) = Call::sx(call.w(v0) + 0x170);
    c004CopyQ(call, call.w(v1), call.w(v0));
    call.r(a0) = Call::sx(call.w(s1) + call.w(s0));
    call.r(v1) = call.r(a0);
    call.r(a0) = Call::sx(call.w(a0) + 0x180);
    call.r(v1) = Call::sx(call.w(v1) + 0x190);
    c004CopyQ(call, call.w(a0), call.w(v1));
    call.r(v0) = Call::sx(call.w(s1) + call.w(s0));
    call.r(v0) = Call::sx(call.w(v0) + 0x160);
    c004CopyQ(call, call.sp(), call.w(v0));
    call.r(v1) = Call::sx(call.w(s1) + call.w(s0));
    call.r(v1) = Call::sx(call.w(v1) + 0x180);
    c004CopyQ(call, call.w(s6), call.w(v1));
next:
    call.r(s2) = call.r(s4);
    call.r(v0) = c004Sgn(call.r(s2)) < 6 ? 1 : 0;
    call.r(s3) = call.r(s5);
    if (call.r(v0) != 0)
    {
        if (call.checkpoint(32, 0x11ce68))
            return;
        goto slot;
    }
    c004LoadQ(call, s0, 0x100);
    c004LoadQ(call, s1, 0xF0);
    c004LoadQ(call, s2, 0xE0);
    c004LoadQ(call, s3, 0xD0);
    c004LoadQ(call, s4, 0xC0);
    c004LoadQ(call, s5, 0xB0);
    c004LoadQ(call, s6, 0xA0);
    c004LoadQ(call, s7, 0x90);
    c004LoadD(call, ra, 0x80);
    c004Shrink(call, 0x110);
}
TTA_RESUMES(0x11ce18, 0x11ce68, 0x11ce8c, 0x11cef0, 0x11cf18, 0x11cf38);

// fn_11aab8(a0), then fn_1c1200(0x11D0E0, a0, 0x17, 0, 1).
TTA_ROUTINE(0x11d0a0, "fn_11d0a0", calls, none)
{
    switch (call.from)
    {
    case 0x11d0b4: goto first;
    case 0x11d0d0: goto second;
    default: break;
    }
    c004Grow(call, 0x20);
    c004SaveQ(call, s0, 0x10);
    c004SaveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    if (call.callGuest(8, 0x11aab8, 0x11d0b4))
        return;
first:
    call.r(a1) = call.r(s0);
    call.r(a0) = 0x11D0E0; // lui 0x12 + addiu -0x2F20
    call.r(a2) = 0x17;
    call.r(a3) = 0;
    call.r(t0) = 1;
    if (call.callGuest(8, 0x1c1200, 0x11d0d0))
        return;
second:
    c004LoadQ(call, s0, 0x10);
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x20);
}
TTA_RESUMES(0x11d0a0, 0x11d0b4, 0x11d0d0);

// Builds the two points of an object's slot a1 (0x80 bytes from +0x160) into a2 and a3: fn_133828 and fn_138778 fill
// two frames on the stack, each point is the frame's base plus its axis times the slot's +0x1A0 / +0x1A4 factor (slot
// 4 reads its factors at +0x200), then both go through the object's matrix at +0x10.
TTA_ROUTINE(0x11d100, "fn_11d100", calls, none)
{
    R5900Context *const ctx = call.ctx;
    uint8_t *const ram = call.ram;
    Runtime *const rt = call.rt;
    auto &vf = ctx->vu0_vf;
    switch (call.from)
    {
    case 0x11d160: goto first;
    case 0x11d188: goto second;
    default: break;
    }
    c004Grow(call, 0xE0);
    c004SaveQ(call, s0, 0xD0);
    c004SaveQ(call, s1, 0xC0);
    call.r(s0) = call.r(a0);
    c004SaveQ(call, s2, 0xB0);
    call.r(s1) = call.r(a2);
    c004SaveQ(call, s4, 0x90);
    call.r(s2) = call.r(a3);
    c004SaveQ(call, s3, 0xA0);
    call.r(s4) = call.r(a1);
    c004SaveD(call, ra, 0x80);
    c004KindOne(call, call.w(s0));
    call.r(v0) = Call::sx(call.w(s4) << 7);
    call.r(a2) = call.r(sp);
    call.r(s3) = call.r(v0);
    call.r(v0) = Call::sx(call.w(s0) + call.w(v0));
    call.r(a1) = c004Lw(call, call.w(v0) + 0x1B4);
    if (call.callGuest(8, 0x133828, 0x11d160))
        return;
first:
    c004KindOne(call, call.w(s0));
    call.r(a1) = call.r(sp);
    call.r(a2) = Call::sx(call.sp() + 0x40);
    if (call.callGuest(8, 0x138778, 0x11d188))
        return;
second:
    call.r(v0) = 4;
    call.r(v1) = Call::sx(call.w(s0) + call.w(s3));
    if (call.r(s4) != call.r(v0))
    {
        call.r(a0) = Call::sx(call.sp() + 0x70);
        call.r(v0) = Call::sx(call.sp() + 0x50);
    }
    else
    {
        call.r(v1) = Call::sx(call.w(s0) + 0x200);
        call.r(a0) = Call::sx(call.sp() + 0x70);
        call.r(v0) = Call::sx(call.sp() + 0x60);
    }
    // The two points: base (a0) + axis (v0) times the factor.
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x1A0);
    bozo::load128(ram, ctx, rt, call.w(a0), &vf[9]);
    bozo::load128(ram, ctx, rt, call.w(v0), &vf[10]);
    call.r(t0) = Call::sx(call.fbits(0));
    std::memcpy(&vf[11], &ctx->r[t0], 16);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[9], bozo::vu0::bc(vf[0], 0), 15);
    bozo::vu0::madd(ctx, vf[12], ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[11], 0), 15);
    bozo::store128(ram, ctx, rt, call.w(s1), &vf[12]);
    call.fbits(1) = call.load<uint32_t>(call.w(v1) + 0x1A4);
    bozo::load128(ram, ctx, rt, call.w(a0), &vf[9]);
    bozo::load128(ram, ctx, rt, call.w(v0), &vf[10]);
    call.r(t0) = Call::sx(call.fbits(1));
    std::memcpy(&vf[11], &ctx->r[t0], 16);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[9], bozo::vu0::bc(vf[0], 0), 15);
    bozo::vu0::madd(ctx, vf[12], ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[11], 0), 15);
    bozo::store128(ram, ctx, rt, call.w(s2), &vf[12]);
    // Both through the object's matrix at +0x10.
    call.r(v0) = Call::sx(call.w(s0) + 0x10);
    for (const int point : {s1, s2})
    {
        bozo::load128(ram, ctx, rt, call.w(v0), &vf[1]);
        bozo::load128(ram, ctx, rt, call.w(v0) + 0x10u, &vf[2]);
        bozo::load128(ram, ctx, rt, call.w(v0) + 0x20u, &vf[3]);
        bozo::load128(ram, ctx, rt, call.w(v0) + 0x30u, &vf[4]);
        bozo::load128(ram, ctx, rt, call.w(point), &vf[9]);
        bozo::vu0::mul(ctx, ctx->vu0_acc, vf[1], bozo::vu0::bc(vf[9], 0), 15);
        bozo::vu0::madd(ctx, ctx->vu0_acc, ctx->vu0_acc, vf[2], bozo::vu0::bc(vf[9], 1), 15);
        bozo::vu0::madd(ctx, ctx->vu0_acc, ctx->vu0_acc, vf[3], bozo::vu0::bc(vf[9], 2), 15);
        bozo::vu0::madd(ctx, vf[10], ctx->vu0_acc, vf[4], bozo::vu0::bc(vf[9], 3), 15);
        bozo::store128(ram, ctx, rt, call.w(point), &vf[10]);
    }
    c004LoadQ(call, s0, 0xD0);
    c004LoadQ(call, s1, 0xC0);
    c004LoadQ(call, s2, 0xB0);
    c004LoadQ(call, s3, 0xA0);
    c004LoadQ(call, s4, 0x90);
    c004LoadD(call, ra, 0x80);
    c004Shrink(call, 0xE0);
}
TTA_RESUMES(0x11d100, 0x11d160, 0x11d188);

// fn_1b8010(o + 0x540, o + 0x4A0, o + 0x510, o + 0x580), then copies +0x4B0 to +0x5A0 and stores the quaternion
// product of +0x4C0 and +0x500 at +0x5C0.
TTA_ROUTINE(0x11d778, "fn_11d778", calls, none)
{
    R5900Context *const ctx = call.ctx;
    uint8_t *const ram = call.ram;
    Runtime *const rt = call.rt;
    auto &vf = ctx->vu0_vf;
    auto &acc = ctx->vu0_acc;
    if (call.from == 0)
    {
        c004Grow(call, 0x20);
        c004SaveQ(call, s0, 0x10);
        call.r(s0) = call.r(a0);
        c004SaveD(call, ra, 0);
        call.r(a0) = Call::sx(call.w(s0) + 0x540);
        call.r(a1) = Call::sx(call.w(s0) + 0x4A0);
        call.r(a2) = Call::sx(call.w(s0) + 0x510);
        call.r(a3) = Call::sx(call.w(s0) + 0x580);
        if (call.callGuest(8, 0x1b8010, 0x11d79c))
            return;
    }
    call.r(v1) = Call::sx(call.w(s0) + 0x4B0);
    call.r(v0) = Call::sx(call.w(s0) + 0x5A0);
    c004CopyQ(call, call.w(v1), call.w(v0));
    call.r(a0) = Call::sx(call.w(s0) + 0x5C0);
    call.r(v0) = Call::sx(call.w(s0) + 0x4C0);
    call.r(s0) = Call::sx(call.w(s0) + 0x500);
    bozo::load128(ram, ctx, rt, call.w(v0), &vf[1]);
    bozo::load128(ram, ctx, rt, call.w(s0), &vf[2]);
    bozo::vu0::mul(ctx, vf[4], vf[1], vf[2], 15);
    bozo::vu0::sub(ctx, acc, vf[4], bozo::vu0::bc(vf[4], 1), 1);
    bozo::vu0::msub(ctx, acc, acc, vf[0], bozo::vu0::bc(vf[4], 2), 1);
    bozo::vu0::msub(ctx, vf[3], acc, vf[0], bozo::vu0::bc(vf[4], 0), 1);
    bozo::vu0::opmula(ctx, acc, vf[1], vf[2]);
    bozo::vu0::opmsub(ctx, vf[3], acc, vf[2], vf[1]);
    bozo::vu0::mul(ctx, acc, vf[2], bozo::vu0::bc(vf[1], 3), 14);
    bozo::vu0::madd(ctx, acc, acc, vf[1], bozo::vu0::bc(vf[2], 3), 14);
    bozo::vu0::madd(ctx, vf[3], acc, vf[3], bozo::vu0::bc(vf[0], 3), 14);
    bozo::store128(ram, ctx, rt, call.w(a0), &vf[3]);
    c004LoadQ(call, s0, 0x10);
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x20);
}
TTA_RESUMES(0x11d778, 0x11d79c);

// An object's update by the time step f12: fn_11d898, fn_11dd50, fn_11df00 and fn_11e430 with (a0, f12), then
// fn_11d778.
TTA_ROUTINE(0x11d7f8, "fn_11d7f8", calls, none)
{
    switch (call.from)
    {
    case 0x11d814: goto step1;
    case 0x11d820: goto step2;
    case 0x11d82c: goto step3;
    case 0x11d838: goto step4;
    case 0x11d840: goto done;
    default: break;
    }
    c004Grow(call, 0x30);
    c004SaveQ(call, s0, 0x10);
    call.store<uint32_t>(call.sp() + 0x20, call.fbits(20));
    call.r(s0) = call.r(a0);
    c004SaveD(call, ra, 0);
    call.fbits(20) = call.fbits(12);
    if (call.callGuest(8, 0x11d898, 0x11d814))
        return;
step1:
    call.r(a0) = call.r(s0);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x11dd50, 0x11d820))
        return;
step2:
    call.r(a0) = call.r(s0);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x11df00, 0x11d82c))
        return;
step3:
    call.fbits(12) = call.fbits(20);
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11e430, 0x11d838))
        return;
step4:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11d778, 0x11d840))
        return;
done:
    c004LoadQ(call, s0, 0x10);
    c004LoadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x20);
    c004Shrink(call, 0x30);
}
TTA_RESUMES(0x11d7f8, 0x11d814, 0x11d820, 0x11d82c, 0x11d838, 0x11d840);

// Advances an object's timer (+0x4D0) by f12 toward its length (+0x4D8); while it runs, an envelope of its progress
// (rising to 0.3, then falling) scales the amplitude at +0x4D4, and three rotations built by fn_1b8080 / fn_1b80b0 /
// fn_1b8010 (angles from +0x4DC) are stored at +0x4A0, +0x4B0 and +0x4C0; when it is over, those three are zeroed.
TTA_ROUTINE(0x11dd50, "fn_11dd50", calls, none)
{
    R5900Context *const ctx = call.ctx;
    uint32_t *const f = &call.fbits(0);
    switch (call.from)
    {
    case 0x11de00: goto r1;
    case 0x11de10: goto r2;
    case 0x11de28: goto r3;
    case 0x11de3c: goto r4;
    case 0x11de54: goto r5;
    case 0x11de68: goto r6;
    case 0x11de74: goto r7;
    case 0x11de88: goto r8;
    default: break;
    }
    c004Grow(call, 0x80);
    c004SaveQ(call, s2, 0x40);
    c004SaveQ(call, s0, 0x60);
    call.r(s2) = call.r(a0);
    c004SaveQ(call, s1, 0x50);
    c004SaveD(call, ra, 0x30);
    call.store<uint32_t>(call.sp() + 0x70, f[20]);
    f[0] = call.load<uint32_t>(call.w(s2) + 0x4D0);
    f[2] = call.load<uint32_t>(call.w(s2) + 0x4D8);
    f[0] = bozo::fadd(ctx, f[0], f[12]);
    bozo::fcompare(ctx, bozo::ps2f::lt(f[0], f[2]));
    {
        const bool over = !bozo::fcond(ctx);
        call.store<uint32_t>(call.w(s2) + 0x4D0, f[0]);
        if (over)
        {
            call.r(v0) = Call::sx(call.w(s2) + 0x4A0);
            bozo::store128(call.ram, ctx, call.rt, call.w(v0), &ctx->vu0_vf[0]);
            call.r(v1) = Call::sx(call.w(s2) + 0x4B0);
            bozo::store128(call.ram, ctx, call.rt, call.w(v1), &ctx->vu0_vf[0]);
            call.r(v0) = Call::sx(call.w(s2) + 0x4C0);
            bozo::store128(call.ram, ctx, call.rt, call.w(v0), &ctx->vu0_vf[0]);
            c004LoadQ(call, s0, 0x60);
            goto out;
        }
    }
    f[0] = bozo::fdiv(ctx, f[0], f[2]);
    call.r(at) = 0x3E99999A; // 0.3
    f[2] = 0x3E99999A;
    bozo::fcompare(ctx, bozo::ps2f::lt(f[0], f[2]));
    if (!bozo::fcond(ctx))
    {
        f[0] = bozo::fsub(ctx, f[0], f[2]);
        call.r(at) = 0x3F333333; // 0.7
        f[1] = 0x3F333333;
        call.r(at) = 0x3F800000;
        f[2] = 0x3F800000;
        f[0] = bozo::fdiv(ctx, f[0], f[1]);
        f[0] = bozo::fsub(ctx, f[2], f[0]);
        f[12] = call.load<uint32_t>(call.w(s2) + 0x4DC);
    }
    else
    {
        f[0] = bozo::fdiv(ctx, f[0], f[2]);
        f[12] = call.load<uint32_t>(call.w(s2) + 0x4DC);
    }
    f[0] = bozo::fmul(ctx, f[0], f[0]);
    f[20] = call.load<uint32_t>(call.w(s2) + 0x4D4);
    call.r(a0) = call.r(sp);
    f[12] = f[12] ^ 0x80000000u;
    f[20] = bozo::fmul(ctx, f[0], f[20]);
    if (call.callGuest(8, 0x1b8080, 0x11de00))
        return;
r1:
    call.r(s1) = Call::sx(call.sp() + 0x10);
    f[12] = call.load<uint32_t>(call.w(s2) + 0x4DC);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x1b8080, 0x11de10))
        return;
r2:
    call.r(at) = 0x3F000000; // 0.5
    f[12] = 0x3F000000;
    call.r(s0) = Call::sx(call.sp() + 0x20);
    call.r(a0) = call.r(s0);
    f[12] = bozo::fmul(ctx, f[20], f[12]);
    if (call.callGuest(8, 0x1b80b0, 0x11de28))
        return;
r3:
    call.r(a2) = call.r(sp);
    call.r(a1) = call.r(s0);
    call.r(a3) = Call::sx(call.w(s2) + 0x4A0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x1b8010, 0x11de3c))
        return;
r4:
    call.r(at) = 0x3E800000; // 0.25
    f[0] = 0x3E800000;
    call.r(a0) = call.r(s0);
    f[20] = bozo::fmul(ctx, f[20], f[0]);
    f[12] = f[20];
    if (call.callGuest(8, 0x1b80b0, 0x11de54))
        return;
r5:
    call.r(a1) = call.r(s0);
    call.r(a2) = call.r(sp);
    call.r(a3) = Call::sx(call.w(s2) + 0x4B0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x1b8010, 0x11de68))
        return;
r6:
    call.r(a0) = call.r(s0);
    f[12] = f[20];
    if (call.callGuest(8, 0x1b80b0, 0x11de74))
        return;
r7:
    call.r(a0) = call.r(s1);
    call.r(a1) = call.r(s0);
    call.r(a3) = Call::sx(call.w(s2) + 0x4C0);
    call.r(a2) = call.r(sp);
    if (call.callGuest(8, 0x1b8010, 0x11de88))
        return;
r8:
    c004LoadQ(call, s0, 0x60);
out:
    c004LoadQ(call, s1, 0x50);
    c004LoadQ(call, s2, 0x40);
    c004LoadD(call, ra, 0x30);
    f[20] = call.load<uint32_t>(call.sp() + 0x70);
    c004Shrink(call, 0x80);
}
TTA_RESUMES(0x11dd50, 0x11de00, 0x11de10, 0x11de28, 0x11de3c, 0x11de54, 0x11de68, 0x11de74, 0x11de88);

// An object's flash (its record at +0x560) by the time step f12: a countdown (+0xC) that, at zero, restarts at a
// random 0.8 to 3.8 (fn_1ba968) and starts the flash (+0x13); while it runs, its clock (+8) goes through the rise,
// hold and fall times (+0x10..+0x12, in 30ths) and scales the brightness at +0x5F4, the record's two words copied to
// +0x5F4.. block (+0x5F0 cleared); after the fall, all is cleared.
TTA_ROUTINE(0x11e430, "fn_11e430", calls, none)
{
    R5900Context *const ctx = call.ctx;
    uint32_t *const f = &call.fbits(0);
    if (call.from == 0x11e47c)
        goto random;
    c004Grow(call, 0x40);
    c004SaveQ(call, s1, 0x10);
    c004SaveQ(call, s0, 0x20);
    call.r(s1) = call.r(a0);
    call.store<uint32_t>(call.sp() + 0x30, f[20]);
    call.r(s0) = Call::sx(call.w(s1) + 0x560);
    c004SaveD(call, ra, 0);
    call.r(v0) = call.load<uint8_t>(call.w(s0) + 0x14);
    f[20] = f[12];
    if (call.r(v0) == 0)
        goto running;
    f[0] = call.load<uint32_t>(call.w(s0) + 0xC);
    f[1] = 0;
    f[0] = bozo::fsub(ctx, f[0], f[20]);
    bozo::fcompare(ctx, bozo::ps2f::le(f[0], f[1]));
    {
        const bool waiting = !bozo::fcond(ctx);
        call.store<uint32_t>(call.w(s0) + 0xC, f[0]);
        if (waiting)
            goto running;
    }
    if (call.callGuest(8, 0x1ba968, 0x11e47c))
        return;
random:
    call.r(v0) = Call::sx(call.w(v0) << 9);
    call.r(v0) = Call::sx(call.w(v0) >> 9);
    call.r(t0) = 0x3F800000;
    call.r(v0) = call.r(v0) | call.r(t0);
    f[0] = call.w(v0);
    f[4] = call.w(t0);
    f[0] = bozo::fsub(ctx, f[0], f[4]);
    call.r(at) = 0x40400000; // 3
    f[1] = 0x40400000;
    call.r(v0) = 1;
    call.r(at) = 0x3F4CCCCD; // 0.8
    f[2] = 0x3F4CCCCD;
    f[0] = bozo::fmul(ctx, f[0], f[1]);
    call.store<uint8_t>(call.w(s0) + 0x13, static_cast<uint8_t>(call.w(v0)));
    f[0] = bozo::fadd(ctx, f[0], f[2]);
    call.store<uint32_t>(call.w(s0) + 0xC, f[0]);
running:
    call.r(v0) = call.load<uint8_t>(call.w(s0) + 0x13);
    call.r(a1) = Call::sx(call.w(s1) + 0x5F0);
    if (call.r(v0) == 0)
    {
        call.r(v0) = Call::sx(call.w(s1) + 0x5F0);
        call.store<uint32_t>(call.w(v0) + 4, 0);
        call.store<uint32_t>(call.w(v0) + 8, 0);
        goto clear;
    }
    f[0] = call.load<uint32_t>(call.w(s0) + 8);
    f[3] = call.load<uint32_t>(call.w(s0));
    f[0] = bozo::fadd(ctx, f[0], f[20]);
    f[1] = call.load<uint32_t>(call.w(s0) + 4);
    call.r(at) = 0x41F00000; // 30
    f[2] = 0x41F00000;
    call.store<uint32_t>(call.w(s0) + 8, f[0]);
    call.store<uint32_t>(call.w(s1) + 0x5F0, 0);
    call.store<uint32_t>(call.w(a1) + 4, f[3]);
    call.store<uint32_t>(call.w(a1) + 8, f[1]);
    call.r(v0) = call.load<uint8_t>(call.w(s0) + 0x10);
    call.r(a0) = call.load<uint8_t>(call.w(s0) + 0x11);
    f[3] = call.w(v0);
    f[3] = bozo::ps2f::fromInt(f[3]);
    call.r(v1) = call.load<uint8_t>(call.w(s0) + 0x12);
    f[0] = call.w(a0);
    f[0] = bozo::ps2f::fromInt(f[0]);
    f[4] = call.load<uint32_t>(call.w(s0) + 8);
    f[1] = call.w(v1);
    f[1] = bozo::ps2f::fromInt(f[1]);
    f[3] = bozo::fdiv(ctx, f[3], f[2]);
    f[0] = bozo::fdiv(ctx, f[0], f[2]);
    f[5] = bozo::fdiv(ctx, f[1], f[2]);
    bozo::fcompare(ctx, bozo::ps2f::lt(f[4], f[3]));
    f[0] = bozo::fadd(ctx, f[3], f[0]);
    {
        const bool pastRise = !bozo::fcond(ctx);
        f[1] = bozo::fadd(ctx, f[0], f[5]);
        if (!pastRise)
        {
            f[0] = bozo::fsub(ctx, f[3], f[4]);
            call.r(at) = 0x3F800000;
            f[1] = 0x3F800000;
            f[0] = bozo::fdiv(ctx, f[0], f[3]);
            f[2] = call.load<uint32_t>(call.w(s1) + 0x5F4);
            goto scale;
        }
    }
    bozo::fcompare(ctx, bozo::ps2f::lt(f[4], f[0]));
    if (bozo::fcond(ctx))
    {
        c004LoadQ(call, s0, 0x20);
        goto out;
    }
    bozo::fcompare(ctx, bozo::ps2f::lt(f[4], f[1]));
    if (!bozo::fcond(ctx))
    {
        call.store<uint8_t>(call.w(s0) + 0x13, static_cast<uint8_t>(0));
        call.store<uint32_t>(call.w(s0) + 8, 0);
        call.store<uint32_t>(call.w(a1) + 4, 0);
        call.store<uint32_t>(call.w(a1) + 8, 0);
        goto clear;
    }
    f[0] = bozo::fsub(ctx, f[4], f[0]);
    call.r(at) = 0x3F800000;
    f[1] = 0x3F800000;
    f[2] = call.load<uint32_t>(call.w(s1) + 0x5F4);
    f[0] = bozo::fdiv(ctx, f[0], f[5]);
scale:
    f[1] = bozo::fsub(ctx, f[1], f[0]);
    f[2] = bozo::fmul(ctx, f[2], f[1]);
    call.store<uint32_t>(call.w(s1) + 0x5F4, f[2]);
    goto restore;
clear:
    call.store<uint32_t>(call.w(s1) + 0x5F0, 0);
restore:
    c004LoadQ(call, s0, 0x20);
out:
    c004LoadQ(call, s1, 0x10);
    c004LoadD(call, ra, 0);
    f[20] = call.load<uint32_t>(call.sp() + 0x30);
    c004Shrink(call, 0x40);
}
TTA_RESUMES(0x11e430, 0x11e47c);

// Clears the in-use byte of an object's slot a1 (0x80 bytes from +0x160, byte +0x1D4) and runs fn_245a30(handle, 0)
// on the slot's handle (+0x1C0) when it has one.
TTA_ROUTINE(0x11e850, "fn_11e850", calls, none)
{
    if (call.from == 0)
    {
        c004Grow(call, 0x10);
        call.r(a1) = Call::sx(call.w(a1) << 7);
        c004SaveD(call, ra, 0);
        call.r(a0) = Call::sx(call.w(a0) + call.w(a1));
        call.store<uint8_t>(call.w(a0) + 0x1D4, static_cast<uint8_t>(0));
        call.r(v0) = c004Lw(call, call.w(a0) + 0x1C0);
        call.r(a0) = call.r(v0);
        if (call.r(v0) != 0)
        {
            call.r(a1) = 0;
            if (call.callGuest(8, 0x245a30, 0x11e878))
                return;
        }
    }
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x10);
}
TTA_RESUMES(0x11e850, 0x11e878);

// When a0's +8 word is clear: the integer of the float its +0xC points to picks fn_11ecb8 (2) or fn_11ed20 (3).
// Returns 0.
TTA_ROUTINE(0x11ec18, "fn_11ec18", calls, v0)
{
    switch (call.from)
    {
    case 0x11ec50: goto after;
    case 0x11ec68: goto after;
    default: break;
    }
    c004Grow(call, 0x10);
    c004SaveD(call, ra, 0);
    call.r(v0) = c004Lw(call, call.w(a0) + 8);
    {
        const bool set = call.r(v0) != 0;
        c004LoadD(call, ra, 0);
        if (set)
            goto out;
    }
    call.r(v0) = c004Lw(call, call.w(a0) + 0xC);
    call.fbits(0) = call.load<uint32_t>(call.w(v0));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(a0) = Call::sx(call.fbits(8));
    call.r(v0) = 2;
    {
        const bool notTwo = call.r(a0) != call.r(v0);
        call.r(v0) = 3;
        if (!notTwo)
        {
            if (call.callGuest(8, 0x11ecb8, 0x11ec50))
                return;
            goto after;
        }
    }
    {
        const bool notThree = call.r(a0) != call.r(v0);
        c004LoadD(call, ra, 0);
        if (notThree)
            goto out;
    }
    if (call.callGuest(8, 0x11ed20, 0x11ec68))
        return;
after:
    c004LoadD(call, ra, 0);
out:
    call.r(v0) = 0;
    c004Shrink(call, 0x10);
}
TTA_RESUMES(0x11ec18, 0x11ec50, 0x11ec68);

// Walks the list from fn_117808 (next at +0x70) and runs fn_11c240 on each node of type 12 (+0x88) whose +0xE20 word
// has bit 0 clear.
TTA_ROUTINE(0x11ed20, "fn_11ed20", calls, none)
{
    switch (call.from)
    {
    case 0x11ed38: goto first;
    case 0x11ed48: goto node;
    case 0x11ed68: goto ran;
    default: break;
    }
    c004Grow(call, 0x30);
    c004SaveQ(call, s0, 0x20);
    c004SaveQ(call, s1, 0x10);
    c004SaveD(call, ra, 0);
    if (call.callGuest(8, 0x117808, 0x11ed38))
        return;
first:
    call.r(s0) = call.r(v0);
    call.r(s1) = 0xC;
    if (call.r(s0) == 0)
        goto out;
    call.r(v0) = c004Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
node:
    if (call.r(v0) != call.r(s1))
    {
        call.r(s0) = c004Lw(call, call.w(s0) + 0x70);
        goto advance;
    }
    call.r(v0) = c004Lw(call, call.w(s0) + 0xE20);
    call.r(v0) = call.r(v0) & 1;
    if (call.r(v0) != 0)
    {
        call.r(s0) = c004Lw(call, call.w(s0) + 0x70);
        goto advance;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11c240, 0x11ed68))
        return;
ran:
    call.r(s0) = c004Lw(call, call.w(s0) + 0x70);
advance:
    if (call.r(s0) != 0)
    {
        call.r(v0) = c004Sx16(call.load<uint16_t>(call.w(s0) + 0x88));
        if (call.checkpoint(32, 0x11ed48))
            return;
        goto node;
    }
out:
    c004LoadQ(call, s0, 0x20);
    c004LoadQ(call, s1, 0x10);
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x30);
}
TTA_RESUMES(0x11ed20, 0x11ed38, 0x11ed48, 0x11ed68);

// fn_121850 with the same arguments.
TTA_ROUTINE(0x11f110, "fn_11f110", calls, v0)
{
    if (call.from == 0)
    {
        c004Grow(call, 0x10);
        c004SaveD(call, ra, 0);
        if (call.callGuest(8, 0x121850, 0x11f120))
            return;
    }
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x10);
}
TTA_RESUMES(0x11f110, 0x11f120);

// fn_11fdc8 with the same arguments.
TTA_ROUTINE(0x11f150, "fn_11f150", calls, v0)
{
    if (call.from == 0)
    {
        c004Grow(call, 0x10);
        c004SaveD(call, ra, 0);
        if (call.callGuest(8, 0x11fdc8, 0x11f160))
            return;
    }
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x10);
}
TTA_RESUMES(0x11f150, 0x11f160);

// fn_1218e8 with the same arguments.
TTA_ROUTINE(0x11f170, "fn_11f170", calls, v0)
{
    if (call.from == 0)
    {
        c004Grow(call, 0x10);
        c004SaveD(call, ra, 0);
        if (call.callGuest(8, 0x1218e8, 0x11f180))
            return;
    }
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x10);
}
TTA_RESUMES(0x11f170, 0x11f180);

// fn_121800 with the same arguments.
TTA_ROUTINE(0x11f1b0, "fn_11f1b0", calls, v0)
{
    if (call.from == 0)
    {
        c004Grow(call, 0x10);
        c004SaveD(call, ra, 0);
        if (call.callGuest(8, 0x121800, 0x11f1c0))
            return;
    }
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x10);
}
TTA_RESUMES(0x11f1b0, 0x11f1c0);

// fn_11f280(a0, 0).
TTA_ROUTINE(0x11f260, "fn_11f260", calls, v0)
{
    if (call.from == 0)
    {
        c004Grow(call, 0x10);
        c004SaveD(call, ra, 0);
        call.r(a1) = 0;
        if (call.callGuest(8, 0x11f280, 0x11f270))
            return;
    }
    c004LoadD(call, ra, 0);
    c004Shrink(call, 0x10);
}
TTA_RESUMES(0x11f260, 0x11f270);
