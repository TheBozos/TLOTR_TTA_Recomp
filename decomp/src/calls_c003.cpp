// Routines that call others, batch c003 (decomp/README.md, "Next"). Same rules as calls.cpp: the frame written as the
// original writes it, each call through Call::callGuest at the original's call site, every return address and every
// loop head with a back-edge checkpoint a label (TTA_RESUMES), where the routine runs on from the guest state alone.
// The FPU and VU0 work goes through the engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped: 0x11a5b0 (calls a VU0 microprogram, bozo_vu0_callms).
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, s0 = 16, s1 = 17,
                  s2 = 18, sp = 29, ra = 31;

    // addiu sp, sp, -size / +size
    inline void c003_grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c003_shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c003_saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c003_loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits.
    inline void c003_saveQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::store128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    inline void c003_loadQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::load128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    // lb: a byte, sign-extended.
    inline uint64_t c003_lb(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>(address))));
    }
    inline uint32_t c003_lw(const Call &call, uint32_t address) { return call.load<uint32_t>(address); }
}

// The point at sp+0x30 (filled by fn_133828 from the object's kind-1 record word and a1) carried by the object's
// matrix at +0x10 (all four rows), written to a2.
TTA_ROUTINE(0x11a530, "fn_11a530", calls, none)
{
    switch (call.from)
    {
    case 0x11a56c: goto L_11a56c;
    default: break;
    }
    c003_grow(call, 0x70);
    c003_saveQ(call, s0, 0x60);
    c003_saveQ(call, s1, 0x50);
    call.r(s0) = call.r(a0);
    c003_saveD(call, ra, 0x40);
    call.r(s1) = call.r(a2);
    call.r(a3) = Call::sx(c003_lw(call, call.w(s0) + 0x74u));
    call.r(a0) = 0;
    if (call.r(a3) != 0)
    {
        call.r(v1) = c003_lb(call, call.w(a3));
        call.r(v0) = 1;
        if (call.r(v1) == call.r(v0))
            call.r(a0) = Call::sx(c003_lw(call, call.w(a3) + 0x4u));
    }
    call.r(a2) = call.r(sp);
    if (call.callGuest(8, 0x133828, 0x11a56c))
        return;
L_11a56c:
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        call.r(v0) = Call::sx(call.w(sp) + 0x30u);
        call.r(v1) = Call::sx(call.w(s0) + 0x10u);
        bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[1]);
        bozo::load128(call.ram, call.ctx, call.rt, (call.w(v1) + 0x10u), &vf[2]);
        bozo::load128(call.ram, call.ctx, call.rt, (call.w(v1) + 0x20u), &vf[3]);
        bozo::load128(call.ram, call.ctx, call.rt, (call.w(v1) + 0x30u), &vf[4]);
        bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[9]);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[9], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[9], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[9], 2), 15);
        bozo::vu0::madd(call.ctx, vf[10], acc, vf[4], bozo::vu0::bc(vf[9], 3), 15);
        bozo::store128(call.ram, call.ctx, call.rt, call.w(s1), &vf[10]);
    }
    c003_loadQ(call, s0, 0x60);
    c003_loadQ(call, s1, 0x50);
    c003_loadD(call, ra, 0x40);
    c003_shrink(call, 0x70);
}
TTA_RESUMES(0x11a530, 0x11a56c);

// fn_1b1b08, then fn_1a8600 with the +0x2B0 word of the record at 0x35D4D4, then fn_1a8558.
TTA_ROUTINE(0x11a788, "fn_11a788", calls, none)
{
    switch (call.from)
    {
    case 0x11a798: goto L_11a798;
    case 0x11a7a8: goto L_11a7a8;
    case 0x11a7b0: goto L_11a7b0;
    default: break;
    }
    c003_grow(call, 0x10);
    c003_saveD(call, ra, 0);
    if (call.callGuest(8, 0x1b1b08, 0x11a798))
        return;
L_11a798:
    call.r(v0) = 0x360000;
    call.r(v1) = Call::sx(c003_lw(call, call.w(v0) + 0xffffd4d4u));
    call.r(a0) = Call::sx(c003_lw(call, call.w(v1) + 0x2b0u));
    if (call.callGuest(8, 0x1a8600, 0x11a7a8))
        return;
L_11a7a8:
    if (call.callGuest(8, 0x1a8558, 0x11a7b0))
        return;
L_11a7b0:
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x10);
}
TTA_RESUMES(0x11a788, 0x11a798, 0x11a7a8, 0x11a7b0);

// Three walks of the list at a0 (next at +8): fn_1b2828(node +4, 2) for each node, then with 4, then with 8.
TTA_ROUTINE(0x11a7c0, "fn_11a7c0", calls, none)
{
    switch (call.from)
    {
    case 0x11a7e0: goto L_11a7e0;
    case 0x11a7e8: goto L_11a7e8;
    case 0x11a808: goto L_11a808;
    case 0x11a810: goto L_11a810;
    case 0x11a830: goto L_11a830;
    case 0x11a838: goto L_11a838;
    default: break;
    }
    c003_grow(call, 0x30);
    c003_saveQ(call, s0, 0x20);
    c003_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c003_saveD(call, ra, 0);
    call.r(s1) = call.r(s0);
    if (call.r(s0) == 0)
        goto L_11a7f8;
    call.r(a0) = Call::sx(c003_lw(call, call.w(s0) + 0x4u));
L_11a7e0:
    call.r(a1) = 2;
    if (call.callGuest(8, 0x1b2828, 0x11a7e8))
        return;
L_11a7e8:
    call.r(s0) = Call::sx(c003_lw(call, call.w(s0) + 0x8u));
    if (call.r(s0) != 0)
    {
        call.r(a0) = Call::sx(c003_lw(call, call.w(s0) + 0x4u));
        if (call.checkpoint(32, 0x11a7e0))
            return;
        goto L_11a7e0;
    }
L_11a7f8:
    call.r(s0) = call.r(s1);
    if (call.r(s0) == 0)
    {
        c003_loadQ(call, s0, 0x20);
        goto L_11a84c;
    }
    call.r(a0) = Call::sx(c003_lw(call, call.w(s0) + 0x4u));
L_11a808:
    call.r(a1) = 4;
    if (call.callGuest(8, 0x1b2828, 0x11a810))
        return;
L_11a810:
    call.r(s0) = Call::sx(c003_lw(call, call.w(s0) + 0x8u));
    if (call.r(s0) != 0)
    {
        call.r(a0) = Call::sx(c003_lw(call, call.w(s0) + 0x4u));
        if (call.checkpoint(32, 0x11a808))
            return;
        goto L_11a808;
    }
    call.r(s0) = call.r(s1);
    if (call.r(s0) == 0)
    {
        c003_loadQ(call, s0, 0x20);
        goto L_11a84c;
    }
    call.r(a0) = Call::sx(c003_lw(call, call.w(s0) + 0x4u));
L_11a830:
    call.r(a1) = 8;
    if (call.callGuest(8, 0x1b2828, 0x11a838))
        return;
L_11a838:
    call.r(s0) = Call::sx(c003_lw(call, call.w(s0) + 0x8u));
    if (call.r(s0) != 0)
    {
        call.r(a0) = Call::sx(c003_lw(call, call.w(s0) + 0x4u));
        if (call.checkpoint(32, 0x11a830))
            return;
        goto L_11a830;
    }
    c003_loadQ(call, s0, 0x20);
L_11a84c:
    c003_loadQ(call, s1, 0x10);
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x30);
}
TTA_RESUMES(0x11a7c0, 0x11a7e0, 0x11a7e8, 0x11a808, 0x11a810, 0x11a830, 0x11a838);

// Copies the 12-byte vector a1 to the object's +0x40 and +0x50, runs fn_15aa30(object + 0xE4, object + 0x10, object)
// and a chain of state checks (fn_15c030, fn_15bf00, fn_15bfe0, fn_148358, fn_148380) that may start an effect
// (fn_1aec98), then fn_11a460(object, 0x62, 0, 0, 0).
TTA_ROUTINE(0x11a880, "fn_11a880", calls, none)
{
    switch (call.from)
    {
    case 0x11a8d0: goto L_11a8d0;
    case 0x11a8d8: goto L_11a8d8;
    case 0x11a8e8: goto L_11a8e8;
    case 0x11a8fc: goto L_11a8fc;
    case 0x11a904: goto L_11a904;
    case 0x11a924: goto L_11a924;
    case 0x11a958: goto L_11a958;
    case 0x11a970: goto L_11a970;
    default: break;
    }
    c003_grow(call, 0x40);
    call.r(a3) = call.r(a1);
    c003_saveQ(call, s0, 0x30);
    c003_saveQ(call, s2, 0x10);
    call.r(s0) = call.r(a0);
    c003_saveQ(call, s1, 0x20);
    call.r(s2) = call.r(a2);
    c003_saveD(call, ra, 0);
    call.r(a0) = Call::sx(call.w(s0) + 0xe4u);
    call.r(a1) = Call::sx(call.w(s0) + 0x10u);
    call.r(a2) = call.r(s0);
    call.r(v0) = call.load<uint64_t>(call.w(a3));
    call.r(v1) = Call::sx(c003_lw(call, call.w(a3) + 0x8u));
    call.store<uint64_t>(call.w(s0) + 0x40u, call.r(v0));
    call.store<uint32_t>(call.w(s0) + 0x48u, call.w(v1));
    call.r(v0) = Call::sx(c003_lw(call, call.w(a3) + 0x8u));
    call.r(v1) = call.load<uint64_t>(call.w(a3));
    call.store<uint32_t>(call.w(s0) + 0x58u, call.w(v0));
    call.store<uint64_t>(call.w(s0) + 0x50u, call.r(v1));
    if (call.callGuest(8, 0x15aa30, 0x11a8d0))
        return;
L_11a8d0:
    if (call.callGuest(8, 0x15c030, 0x11a8d8))
        return;
L_11a8d8:
    {
        const bool c = call.r(s0) != call.r(v0);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_11a95c;
    }
    if (call.callGuest(8, 0x15bf00, 0x11a8e8))
        return;
L_11a8e8:
    call.r(v1) = 2;
    {
        const bool c = call.r(v0) != call.r(v1);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_11a95c;
    }
    if (call.callGuest(8, 0x15bfe0, 0x11a8fc))
        return;
L_11a8fc:
    if (call.callGuest(8, 0x148358, 0x11a904))
        return;
L_11a904:
    call.r(s1) = call.r(v0);
    call.r(v0) = 7;
    {
        const bool c = call.r(s1) != call.r(v0);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_11a95c;
    }
    {
        const bool c = call.r(s2) == 0;
        call.r(a1) = 0x62;
        if (c)
            goto L_11a960;
    }
    if (call.callGuest(8, 0x148380, 0x11a924))
        return;
L_11a924:
    call.r(v1) = call.r(v0);
    {
        const bool c = call.r(v1) == call.r(s1);
        call.r(v0) = 0x11;
        if (c)
            goto L_11a938;
    }
    {
        const bool c = call.r(v1) != call.r(v0);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_11a95c;
    }
L_11a938:
    call.r(a0) = 0x12c;
    call.r(a1) = 0x12c;
    call.r(a2) = 0x33;
    call.r(a3) = 0;
    call.r(t0) = 0;
    call.r(t1) = 0x1d;
    call.r(t2) = 0;
    if (call.callGuest(8, 0x1aec98, 0x11a958))
        return;
L_11a958:
    call.r(a0) = call.r(s0);
L_11a95c:
    call.r(a1) = 0x62;
L_11a960:
    call.r(a2) = 0;
    call.r(a3) = 0;
    call.r(t0) = 0;
    if (call.callGuest(8, 0x11a460, 0x11a970))
        return;
L_11a970:
    c003_loadQ(call, s0, 0x30);
    c003_loadQ(call, s1, 0x20);
    c003_loadQ(call, s2, 0x10);
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x40);
}
TTA_RESUMES(0x11a880, 0x11a8d0, 0x11a8d8, 0x11a8e8, 0x11a8fc, 0x11a904, 0x11a924, 0x11a958, 0x11a970);

// Copies the three 12-byte rows at a1 into the object's +0x10 matrix, fn_131f08(object, object + 0x30) when the
// object's +0x98 bit 27 is set, then fn_11a880(object, a1 + 0x30, a2).
TTA_ROUTINE(0x11aa10, "fn_11aa10", calls, none)
{
    switch (call.from)
    {
    case 0x11aa8c: goto L_11aa8c;
    case 0x11aa9c: goto L_11aa9c;
    default: break;
    }
    c003_grow(call, 0x40);
    c003_saveQ(call, s0, 0x30);
    c003_saveQ(call, s1, 0x20);
    call.r(s0) = call.r(a0);
    c003_saveQ(call, s2, 0x10);
    call.r(s1) = call.r(a1);
    c003_saveD(call, ra, 0);
    call.r(v0) = Call::sx(call.w(s0) + 0x10u);
    call.r(s2) = call.r(a2);
    call.r(a0) = 0;
    call.r(v1) = call.load<uint64_t>(call.w(s1));
    call.r(a1) = Call::sx(c003_lw(call, call.w(s1) + 0x8u));
    call.store<uint64_t>(call.w(s0) + 0x10u, call.r(v1));
    call.store<uint32_t>(call.w(v0) + 0x8u, call.w(a1));
    call.r(a1) = Call::sx(c003_lw(call, call.w(s1) + 0x18u));
    call.r(v1) = call.load<uint64_t>(call.w(s1) + 0x10u);
    call.store<uint32_t>(call.w(v0) + 0x18u, call.w(a1));
    call.store<uint64_t>(call.w(v0) + 0x10u, call.r(v1));
    call.r(v1) = call.load<uint64_t>(call.w(s1) + 0x20u);
    call.r(a1) = Call::sx(c003_lw(call, call.w(s1) + 0x28u));
    call.store<uint64_t>(call.w(v0) + 0x20u, call.r(v1));
    call.store<uint32_t>(call.w(v0) + 0x28u, call.w(a1));
    if (call.r(s0) != 0)
    {
        call.r(v0) = Call::sx(c003_lw(call, call.w(s0) + 0x98u));
        call.r(v0) = Call::sx(call.w(v0) >> 27);
        call.r(v0) = call.r(v0) & 0x1u;
        if (call.r(v0) != 0)
            call.r(a0) = call.r(s0);
    }
    if (call.r(a0) == 0)
    {
        call.r(a0) = call.r(s0);
        goto L_11aa90;
    }
    call.r(a1) = Call::sx(call.w(s0) + 0x30u);
    if (call.callGuest(8, 0x131f08, 0x11aa8c))
        return;
L_11aa8c:
    call.r(a0) = call.r(s0);
L_11aa90:
    call.r(a1) = Call::sx(call.w(s1) + 0x30u);
    call.r(a2) = call.r(s2);
    if (call.callGuest(8, 0x11a880, 0x11aa9c))
        return;
L_11aa9c:
    c003_loadQ(call, s0, 0x30);
    c003_loadQ(call, s1, 0x20);
    c003_loadQ(call, s2, 0x10);
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x40);
}
TTA_RESUMES(0x11aa10, 0x11aa8c, 0x11aa9c);

// fn_11ab40(a0, a1 & 0xFF, 1).
TTA_ROUTINE(0x11af08, "fn_11af08", calls, none)
{
    if (call.from == 0)
    {
        c003_grow(call, 0x10);
        call.r(a1) = call.r(a1) & 0xffu;
        c003_saveD(call, ra, 0);
        call.r(a2) = 1;
        if (call.callGuest(8, 0x11ab40, 0x11af1c))
            return;
    }
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x10);
}
TTA_RESUMES(0x11af08, 0x11af1c);

// fn_11ab40(a0, a1 & 0xFF, 0).
TTA_ROUTINE(0x11af28, "fn_11af28", calls, none)
{
    if (call.from == 0)
    {
        c003_grow(call, 0x10);
        call.r(a1) = call.r(a1) & 0xffu;
        c003_saveD(call, ra, 0);
        call.r(a2) = 0;
        if (call.callGuest(8, 0x11ab40, 0x11af3c))
            return;
    }
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x10);
}
TTA_RESUMES(0x11af28, 0x11af3c);

// fn_1b2858(object +0x74, object + 0x10, object + 0xD0, 0) when the object has something at +0x74.
TTA_ROUTINE(0x11af48, "fn_11af48", calls, none)
{
    if (call.from == 0)
    {
        c003_grow(call, 0x10);
        call.r(a1) = call.r(a0);
        c003_saveD(call, ra, 0);
        call.r(a0) = Call::sx(c003_lw(call, call.w(a1) + 0x74u));
        call.r(a2) = Call::sx(call.w(a1) + 0xd0u);
        if (call.r(a0) != 0)
        {
            call.r(a3) = 0;
            call.r(a1) = Call::sx(call.w(a1) + 0x10u);
            if (call.callGuest(8, 0x1b2858, 0x11af6c))
                return;
        }
    }
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x10);
}
TTA_RESUMES(0x11af48, 0x11af6c);

// The object's move from +0x50 to +0x40: its length (f0, the result) and direction; the velocity at +0x60 (the
// direction, or +0x30 when it did not move) and the speed at +0x7C (length / f12); fn_142520 for its +0xA8 slot, and
// fn_157578 when the object is free (+0x94 zero), fn_148358 is not 15 and it moved.
TTA_ROUTINE(0x11b048, "fn_11b048", calls, f0)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    switch (call.from)
    {
    case 0x11b150: goto L_11b150;
    case 0x11b164: goto L_11b164;
    case 0x11b1cc: goto L_11b1cc;
    default: break;
    }
    c003_grow(call, 0x50);
    c003_saveQ(call, s0, 0x30);
    call.r(s0) = call.r(a0);
    c003_saveD(call, ra, 0x20);
    call.store<uint32_t>(call.w(sp) + 0x40u, call.fbits(20));
    call.r(v0) = Call::sx(call.w(s0) + 0x40u);
    call.r(v1) = Call::sx(call.w(s0) + 0x50u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::vu0::sub(call.ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    call.r(v0) = call.r(sp);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::vu0::add(call.ctx, vf[12], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[10], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[12], bozo::vu0::bc(vf[10], 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, vf[0].u[3], vf[10].u[0]);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(20) = call.w(t0);
    call.fbits(20) = bozo::fsqrt(call.ctx, call.fbits(20));
    bozo::vu0::mul(call.ctx, vf[11], vf[9], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    call.r(at) = 0x30800000;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(20), call.fbits(0)));
    if (bozo::fcond(call.ctx))
    {
        call.store<uint64_t>(call.w(v0), 0);
        call.store<uint32_t>(call.w(v0) + 0x8u, 0);
    }
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(20)));
    if (!bozo::fcond(call.ctx))
    {
        call.r(v0) = call.load<uint64_t>(call.w(s0) + 0x30u);
        goto L_11b120;
    }
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(12)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(v0) = call.load<uint64_t>(call.w(sp));
        if (c)
            goto L_11b110;
    }
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(20), call.fbits(12));
    call.store<uint32_t>(call.w(s0) + 0x7cu, call.fbits(0));
    call.r(v0) = call.load<uint64_t>(call.w(sp));
L_11b110:
    call.r(v1) = Call::sx(c003_lw(call, call.w(sp) + 0x8u));
    call.store<uint64_t>(call.w(s0) + 0x60u, call.r(v0));
    call.store<uint32_t>(call.w(s0) + 0x68u, call.w(v1));
    goto L_11b130;
L_11b120:
    call.r(v1) = Call::sx(c003_lw(call, call.w(s0) + 0x38u));
    call.store<uint64_t>(call.w(s0) + 0x60u, call.r(v0));
    call.store<uint32_t>(call.w(s0) + 0x68u, call.w(v1));
    call.store<uint32_t>(call.w(s0) + 0x7cu, call.fbits(0));
L_11b130:
    call.r(v1) = call.load<uint8_t>(call.w(s0) + 0xa8u);
    call.r(v0) = 0xff;
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(a0) = call.r(v1);
        if (c)
            goto L_11b150;
    }
    call.r(a1) = Call::sx(call.w(s0) + 0x40u);
    call.r(a2) = 0;
    call.r(a3) = 0;
    if (call.callGuest(8, 0x142520, 0x11b150))
        return;
L_11b150:
    call.r(v0) = Call::sx(c003_lw(call, call.w(s0) + 0x94u));
    {
        const bool c = call.r(v0) != 0;
        call.fbits(0) = call.fbits(20);
        if (c)
            goto L_11b1d0;
    }
    if (call.callGuest(8, 0x148358, 0x11b164))
        return;
L_11b164:
    call.r(v1) = 0xf;
    {
        const bool c = call.r(v0) == call.r(v1);
        call.r(v1) = Call::sx(call.w(s0) + 0x50u);
        if (c)
            goto L_11b1cc;
    }
    call.r(a0) = Call::sx(call.w(s0) + 0x40u);
    call.r(v0) = Call::sx(call.w(sp) + 0x10u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[11]);
    bozo::vu0::sub(call.ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &vf[11]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[9]);
    bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[9], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, acc, vf[9], bozo::vu0::bc(vf[9], 1), 8);
    bozo::vu0::madd(call.ctx, vf[9], acc, vf[31], bozo::vu0::bc(vf[9], 2), 8);
    std::memcpy(&call.ctx->r[t0], &vf[9], 16);
    call.fbits(1) = call.w(t0);
    call.fbits(1) = bozo::fsqrt(call.ctx, call.fbits(1));
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.fbits(0) = call.fbits(20);
        if (c)
            goto L_11b1d0;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x157578, 0x11b1cc))
        return;
L_11b1cc:
    call.fbits(0) = call.fbits(20);
L_11b1d0:
    c003_loadQ(call, s0, 0x30);
    c003_loadD(call, ra, 0x20);
    call.fbits(20) = c003_lw(call, call.w(sp) + 0x40u);
    c003_shrink(call, 0x50);
}
TTA_RESUMES(0x11b048, 0x11b150, 0x11b164, 0x11b1cc);

// One step of the object with the time f12: fn_137800 on its kind-1 record word when it is free (+0x94 zero), then
// fn_11b048 (its move) and fn_128a18 on its +0xC4 part.
TTA_ROUTINE(0x11b1e8, "fn_11b1e8", calls, none)
{
    switch (call.from)
    {
    case 0x11b234: goto L_11b234;
    case 0x11b240: goto L_11b240;
    case 0x11b248: goto L_11b248;
    default: break;
    }
    c003_grow(call, 0x30);
    c003_saveQ(call, s0, 0x10);
    call.store<uint32_t>(call.w(sp) + 0x20u, call.fbits(20));
    call.r(s0) = call.r(a0);
    c003_saveD(call, ra, 0);
    call.r(v0) = Call::sx(c003_lw(call, call.w(s0) + 0x94u));
    {
        const bool c = call.r(v0) != 0;
        call.fbits(20) = call.fbits(12);
        if (c)
            goto L_11b234;
    }
    call.r(a0) = Call::sx(c003_lw(call, call.w(s0) + 0x74u));
    {
        const bool c = call.r(a0) == 0;
        call.r(v0) = 1;
        if (c)
            goto L_11b234;
    }
    call.r(v1) = c003_lb(call, call.w(a0));
    if (call.r(v1) != call.r(v0))
    {
        call.fbits(12) = call.fbits(20);
        goto L_11b238;
    }
    call.r(a0) = Call::sx(c003_lw(call, call.w(a0) + 0x4u));
    if (call.r(a0) == 0)
    {
        call.fbits(12) = call.fbits(20);
        goto L_11b238;
    }
    if (call.callGuest(8, 0x137800, 0x11b234))
        return;
L_11b234:
    call.fbits(12) = call.fbits(20);
L_11b238:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11b048, 0x11b240))
        return;
L_11b240:
    call.r(a0) = Call::sx(call.w(s0) + 0xc4u);
    if (call.callGuest(8, 0x128a18, 0x11b248))
        return;
L_11b248:
    c003_loadQ(call, s0, 0x10);
    c003_loadD(call, ra, 0);
    call.fbits(20) = c003_lw(call, call.w(sp) + 0x20u);
    c003_shrink(call, 0x30);
}
TTA_RESUMES(0x11b1e8, 0x11b234, 0x11b240, 0x11b248);

// fn_11b1e8(a0, f12).
TTA_ROUTINE(0x11b260, "fn_11b260", calls, none)
{
    if (call.from == 0)
    {
        c003_grow(call, 0x10);
        c003_saveD(call, ra, 0);
        if (call.callGuest(8, 0x11b1e8, 0x11b270))
            return;
    }
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x10);
}
TTA_RESUMES(0x11b260, 0x11b270);

// fn_141188(the object's +0xA8 slot byte, a1's +0xC word); returns 1.
TTA_ROUTINE(0x11b578, "fn_11b578", calls, v0)
{
    if (call.from == 0)
    {
        c003_grow(call, 0x10);
        c003_saveD(call, ra, 0);
        call.r(a0) = call.load<uint8_t>(call.w(a0) + 0xa8u);
        call.r(a1) = Call::sx(c003_lw(call, call.w(a1) + 0xcu));
        if (call.callGuest(8, 0x141188, 0x11b58c))
            return;
    }
    c003_loadD(call, ra, 0);
    call.r(v0) = 1;
    c003_shrink(call, 0x10);
}
TTA_RESUMES(0x11b578, 0x11b58c);

// Over the 16 pairs at 0x3BAE38: for each whose first word is set and passes fn_11c408, fn_11c3c8(first, second) and
// the pair cleared.
TTA_ROUTINE(0x11c358, "fn_11c358", calls, none)
{
    switch (call.from)
    {
    case 0x11c378: goto L_11c378;
    case 0x11c390: goto L_11c390;
    case 0x11c3a4: goto L_11c3a4;
    default: break;
    }
    c003_grow(call, 0x30);
    call.r(v0) = 0x3c0000;
    c003_saveQ(call, s0, 0x20);
    c003_saveQ(call, s1, 0x10);
    call.r(s0) = Call::sx(call.w(v0) + 0xffffae38u);
    c003_saveD(call, ra, 0);
    call.r(s1) = 0xf;
L_11c378:
    call.r(v0) = Call::sx(c003_lw(call, call.w(s0)));
    call.r(s1) = Call::sx(call.w(s1) + 0xffffffffu);
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(v0);
        if (c)
            goto L_11c3ac;
    }
    if (call.callGuest(8, 0x11c408, 0x11c390))
        return;
L_11c390:
    if (call.r(v0) == 0)
        goto L_11c3ac;
    call.r(a0) = Call::sx(c003_lw(call, call.w(s0)));
    call.r(a1) = Call::sx(c003_lw(call, call.w(s0) + 0x4u));
    if (call.callGuest(8, 0x11c3c8, 0x11c3a4))
        return;
L_11c3a4:
    call.store<uint32_t>(call.w(s0), 0);
    call.store<uint32_t>(call.w(s0) + 0x4u, 0);
L_11c3ac:
    {
        const bool c = static_cast<int64_t>(call.r(s1)) >= 0;
        call.r(s0) = Call::sx(call.w(s0) + 0x8u);
        if (c)
        {
            if (call.checkpoint(32, 0x11c378))
                return;
            goto L_11c378;
        }
    }
    c003_loadQ(call, s0, 0x20);
    c003_loadQ(call, s1, 0x10);
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x30);
}
TTA_RESUMES(0x11c358, 0x11c378, 0x11c390, 0x11c3a4);

// fn_1b1ad0 of the object's kind-1 record word (its +0x74 record of kind 1, the record's +4); 0 when it has none.
TTA_ROUTINE(0x11c408, "fn_11c408", calls, v0)
{
    switch (call.from)
    {
    case 0x11c448: goto L_11c448;
    default: break;
    }
    c003_grow(call, 0x10);
    c003_saveD(call, ra, 0);
    if (call.r(a0) == 0)
        goto L_11c438;
    call.r(a0) = Call::sx(c003_lw(call, call.w(a0) + 0x74u));
    call.r(a1) = 0;
    if (call.r(a0) != 0)
    {
        call.r(v1) = c003_lb(call, call.w(a0));
        call.r(v0) = 1;
        if (call.r(v1) == call.r(v0))
            call.r(a1) = Call::sx(c003_lw(call, call.w(a0) + 0x4u));
    }
    if (call.r(a1) != 0)
        goto L_11c440;
L_11c438:
    call.r(v0) = 0;
    goto L_11c448;
L_11c440:
    call.r(a0) = call.r(a1);
    if (call.callGuest(8, 0x1b1ad0, 0x11c448))
        return;
L_11c448:
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x10);
}
TTA_RESUMES(0x11c408, 0x11c448);

// The object's point a1 (+0x490 index) into a2 through fn_11a530; its position (+0x40) when the index is -1.
TTA_ROUTINE(0x11c7d0, "fn_11c7d0", calls, none)
{
    if (call.from == 0)
    {
        c003_grow(call, 0x10);
        call.r(a2) = call.r(a1);
        c003_saveD(call, ra, 0);
        call.r(v0) = Call::sx(0xffffffffu);
        call.r(a1) = Call::sx(c003_lw(call, call.w(a0) + 0x490u));
        {
            const bool c = call.r(a1) == call.r(v0);
            call.r(v0) = Call::sx(call.w(a0) + 0x40u);
            if (c)
            {
                bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
                bozo::store128(call.ram, call.ctx, call.rt, call.w(a2), &call.ctx->r[t0]);
                c003_loadD(call, ra, 0);
                c003_shrink(call, 0x10);
                return;
            }
        }
        if (call.callGuest(8, 0x11a530, 0x11c7f4))
            return;
    }
    c003_loadD(call, ra, 0);
    c003_shrink(call, 0x10);
}
TTA_RESUMES(0x11c7d0, 0x11c7f4);

// The object's aim point at +0x630: its position (+0x40) when +0x488 is -1, else the point +0x488 of its kind-1
// record (fn_133828, fn_138778, fn_1b9338) carried by its matrix and moved by its position; the angle from
// fn_1ba060(.., 2 pi) at +0x4E0.
TTA_ROUTINE(0x11c810, "fn_11c810", calls, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    switch (call.from)
    {
    case 0x11c864: goto L_11c864;
    case 0x11c878: goto L_11c878;
    case 0x11c88c: goto L_11c88c;
    case 0x11c8a0: goto L_11c8a0;
    default: break;
    }
    c003_grow(call, 0xd0);
    call.r(v1) = Call::sx(0xffffffffu);
    c003_saveQ(call, s1, 0xb0);
    c003_saveQ(call, s0, 0xc0);
    call.r(s1) = call.r(a0);
    c003_saveQ(call, s2, 0xa0);
    c003_saveD(call, ra, 0x90);
    call.r(v0) = Call::sx(c003_lw(call, call.w(s1) + 0x488u));
    {
        const bool c = call.r(v0) == call.r(v1);
        call.r(v1) = Call::sx(call.w(s1) + 0x630u);
        if (c)
            goto L_11c8f8;
    }
    call.r(a0) = Call::sx(c003_lw(call, call.w(s1) + 0x74u));
    call.r(s2) = 0;
    if (call.r(a0) != 0)
    {
        call.r(v1) = c003_lb(call, call.w(a0));
        call.r(v0) = 1;
        if (call.r(v1) == call.r(v0))
            call.r(s2) = Call::sx(c003_lw(call, call.w(a0) + 0x4u));
    }
    call.r(a1) = Call::sx(c003_lw(call, call.w(s1) + 0x488u));
    call.r(a2) = call.r(sp);
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x133828, 0x11c864))
        return;
L_11c864:
    call.r(s0) = Call::sx(call.w(sp) + 0x40u);
    call.r(a1) = call.r(sp);
    call.r(a0) = call.r(s2);
    call.r(a2) = call.r(s0);
    if (call.callGuest(8, 0x138778, 0x11c878))
        return;
L_11c878:
    call.r(a0) = call.r(s0);
    call.r(a3) = Call::sx(call.w(sp) + 0x88u);
    call.r(a1) = Call::sx(call.w(sp) + 0x80u);
    call.r(a2) = Call::sx(call.w(sp) + 0x84u);
    if (call.callGuest(8, 0x1b9338, 0x11c88c))
        return;
L_11c88c:
    call.r(at) = 0x40c90000;
    call.r(at) = call.r(at) | 0xfdbu;
    call.fbits(13) = call.w(at); // 2 pi
    call.fbits(12) = c003_lw(call, call.w(sp) + 0x80u);
    if (call.callGuest(8, 0x1ba060, 0x11c8a0))
        return;
L_11c8a0:
    call.r(a0) = Call::sx(call.w(sp) + 0x30u);
    call.r(v1) = Call::sx(call.w(s1) + 0x630u);
    call.store<uint32_t>(call.w(s1) + 0x4e0u, call.fbits(0));
    call.r(v0) = Call::sx(call.w(s1) + 0x10u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[1]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x10u), &vf[2]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x20u), &vf[3]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x30u), &vf[4]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[10]);
    bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[9], 0), 14);
    bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[9], 1), 14);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[3], bozo::vu0::bc(vf[9], 2), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v1), &vf[10]);
    call.r(v0) = Call::sx(call.w(s1) + 0x40u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[11]);
    bozo::vu0::add(call.ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v1), &vf[11]);
    c003_loadQ(call, s0, 0xc0);
    goto L_11c908;
L_11c8f8:
    call.r(v0) = Call::sx(call.w(s1) + 0x40u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v1), &call.ctx->r[t0]);
    c003_loadQ(call, s0, 0xc0);
L_11c908:
    c003_loadQ(call, s1, 0xb0);
    c003_loadQ(call, s2, 0xa0);
    c003_loadD(call, ra, 0x90);
    c003_shrink(call, 0xd0);
}
TTA_RESUMES(0x11c810, 0x11c864, 0x11c878, 0x11c88c, 0x11c8a0);

// The object's frame step with the time f12: its +0x150 record's timer (+0xC) run down by f12 to no less than 0 and
// its +0x10 bit 7 cleared, then fn_11ce18, fn_11d7f8 (both with f12) and fn_11c810 (its aim point).
TTA_ROUTINE(0x11cd90, "fn_11cd90", calls, none)
{
    switch (call.from)
    {
    case 0x11cdf0: goto L_11cdf0;
    case 0x11cdfc: goto L_11cdfc;
    case 0x11ce04: goto L_11ce04;
    default: break;
    }
    c003_grow(call, 0x30);
    call.fbits(1) = 0;
    c003_saveQ(call, s0, 0x10);
    call.r(v1) = Call::sx(0xffffff7fu);
    call.store<uint32_t>(call.w(sp) + 0x20u, call.fbits(20));
    call.r(s0) = call.r(a0);
    c003_saveD(call, ra, 0);
    call.fbits(20) = call.fbits(12);
    call.r(a0) = Call::sx(c003_lw(call, call.w(s0) + 0x150u));
    call.fbits(0) = c003_lw(call, call.w(a0) + 0xcu);
    call.r(v0) = Call::sx(c003_lw(call, call.w(a0) + 0x10u));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    call.r(v0) = call.r(v0) & call.r(v1);
    {
        const bool c = !bozo::fcond(call.ctx);
        call.store<uint32_t>(call.w(a0) + 0x10u, call.w(v0));
        if (c)
            goto L_11cde4;
    }
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(20));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.store<uint32_t>(call.w(a0) + 0xcu, call.fbits(0));
        if (c)
            goto L_11cde4;
    }
    call.store<uint32_t>(call.w(a0) + 0xcu, call.fbits(1));
L_11cde4:
    call.r(a0) = call.r(s0);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x11ce18, 0x11cdf0))
        return;
L_11cdf0:
    call.fbits(12) = call.fbits(20);
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11d7f8, 0x11cdfc))
        return;
L_11cdfc:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11c810, 0x11ce04))
        return;
L_11ce04:
    c003_loadQ(call, s0, 0x10);
    c003_loadD(call, ra, 0);
    call.fbits(20) = c003_lw(call, call.w(sp) + 0x20u);
    c003_shrink(call, 0x30);
}
TTA_RESUMES(0x11cd90, 0x11cdf0, 0x11cdfc, 0x11ce04);
