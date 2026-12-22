// Routines that call others, batch c009 (decomp/README.md, "Next"). Same rules as calls.cpp: the frame written as the
// original writes it, each call through Call::callGuest at the original's call site, every return address and every
// loop head with a back-edge checkpoint a label (TTA_RESUMES), where the routine runs on from the guest state alone.
// The FPU and MMI work goes through the engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped: 0x133828 (calls VU0 microprograms, bozo_vu0_callms).
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, s0 = 16, s1 = 17, s2 = 18, s3 = 19,
                  s4 = 20, s5 = 21, s6 = 22, sp = 29, ra = 31;

    // addiu sp, sp, -size / +size
    inline void c009_grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c009_shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c009_saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c009_loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits.
    inline void c009_saveQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::store128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    inline void c009_loadQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::load128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    // lw: a word, sign-extended.
    inline uint64_t c009_lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
    // lh: a halfword, sign-extended.
    inline uint64_t c009_lh(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(call.load<uint16_t>(address))));
    }
    inline int64_t c009_sgn(uint64_t v) { return static_cast<int64_t>(v); }
}

// fn_131f30(a0, a1, sp) with a zeroed quad and 1.0 at sp+4 on the stack, unless a0's f12 is <= 0.
TTA_ROUTINE(0x132300, "fn_132300", calls, none)
{
    switch (call.from)
    {
    case 0x132330: goto L_132330;
    default: break;
    }
    call.fbits(0) = call.w(0);
    c009_grow(call, 0x20);
    call.r(at) = 0x3f800000;
    call.fbits(1) = call.w(at);
    call.ctx->r[v0] = bozo::mmi::por(call.ctx->r[0], call.ctx->r[0]);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(12), call.fbits(0)));
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->r[v0]);
    c009_saveD(call, ra, 0x10);
    {
        const bool c = bozo::fcond(call.ctx);
        call.store<uint32_t>(call.w(sp) + 0x4u, call.fbits(1));
        if (c)
            goto L_132330;
    }
    call.r(a2) = call.r(sp);
    if (call.callGuest(8, 0x131f30, 0x132330))
        return;
L_132330:
    c009_loadD(call, ra, 0x10);
    c009_shrink(call, 0x20);
}
TTA_RESUMES(0x132300, 0x132330);

// fn_1573b0 over a record on the stack (the object's +0x620 doubleword, its +0x628 word, the object, f12, a zero
// byte), then vf0 (0,0,0,1) written to the object's +0x620.
TTA_ROUTINE(0x1325e0, "fn_1325e0", calls, none)
{
    switch (call.from)
    {
    case 0x132618: goto L_132618;
    default: break;
    }
    c009_grow(call, 0x50);
    call.r(v0) = call.r(a0);
    c009_saveQ(call, s0, 0x40);
    call.r(a0) = call.r(sp);
    c009_saveD(call, ra, 0x30);
    call.r(s0) = Call::sx(call.w(v0) + 0x620u);
    call.store<uint32_t>(call.w(sp) + 0x24u, call.fbits(12));
    call.store<uint8_t>(call.w(sp) + 0x28u, 0);
    call.store<uint32_t>(call.w(sp) + 0x20u, call.w(v0));
    call.r(v1) = call.load<uint64_t>(call.w(v0) + 0x620u);
    call.r(a1) = c009_lw(call, call.w(s0) + 0x8u);
    call.store<uint64_t>(call.w(sp) + 0x10u, call.r(v1));
    call.store<uint32_t>(call.w(sp) + 0x18u, call.w(a1));
    if (call.callGuest(8, 0x1573b0, 0x132618))
        return;
L_132618:
    bozo::store128(call.ram, call.ctx, call.rt, call.w(s0), &call.ctx->vu0_vf[0]);
    c009_loadQ(call, s0, 0x40);
    c009_loadD(call, ra, 0x30);
    c009_shrink(call, 0x50);
}
TTA_RESUMES(0x1325e0, 0x132618);

// For a step f12 > 0: fn_1324f8(a0), fn_1325e0(a0, f12), then the object's +0x7C divided by f12.
TTA_ROUTINE(0x132638, "fn_132638", calls, none)
{
    switch (call.from)
    {
    case 0x132664: goto L_132664;
    case 0x132670: goto L_132670;
    default: break;
    }
    c009_grow(call, 0x30);
    call.fbits(0) = call.w(0);
    call.store<uint32_t>(call.w(sp) + 0x20u, call.fbits(20));
    call.fbits(20) = call.fbits(12);
    c009_saveQ(call, s0, 0x10);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(20), call.fbits(0)));
    c009_saveD(call, ra, 0);
    {
        const bool c = bozo::fcond(call.ctx);
        call.r(s0) = call.r(a0);
        if (c)
            goto L_132680;
    }
    if (call.callGuest(8, 0x1324f8, 0x132664))
        return;
L_132664:
    call.r(a0) = call.r(s0);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x1325e0, 0x132670))
        return;
L_132670:
    call.fbits(0) = call.load<uint32_t>(call.w(s0) + 0x7cu);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(20));
    call.store<uint32_t>(call.w(s0) + 0x7cu, call.fbits(0));
L_132680:
    c009_loadQ(call, s0, 0x10);
    c009_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.w(sp) + 0x20u);
    c009_shrink(call, 0x30);
}
TTA_RESUMES(0x132638, 0x132664, 0x132670);

// For a step f12 > 0: fn_132300(a0, a0 + 0x10), fn_132340(a0), fn_1325e0(a0, f12), then the object's +0x7C divided
// by f12.
TTA_ROUTINE(0x132698, "fn_132698", calls, none)
{
    switch (call.from)
    {
    case 0x1326c4: goto L_1326c4;
    case 0x1326cc: goto L_1326cc;
    case 0x1326d8: goto L_1326d8;
    default: break;
    }
    c009_grow(call, 0x30);
    call.fbits(0) = call.w(0);
    call.store<uint32_t>(call.w(sp) + 0x20u, call.fbits(20));
    call.fbits(20) = call.fbits(12);
    c009_saveQ(call, s0, 0x10);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(20), call.fbits(0)));
    c009_saveD(call, ra, 0);
    {
        const bool c = bozo::fcond(call.ctx);
        call.r(s0) = call.r(a0);
        if (c)
            goto L_1326e8;
    }
    call.r(a1) = Call::sx(call.w(s0) + 0x10u);
    if (call.callGuest(8, 0x132300, 0x1326c4))
        return;
L_1326c4:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x132340, 0x1326cc))
        return;
L_1326cc:
    call.r(a0) = call.r(s0);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x1325e0, 0x1326d8))
        return;
L_1326d8:
    call.fbits(0) = call.load<uint32_t>(call.w(s0) + 0x7cu);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(20));
    call.store<uint32_t>(call.w(s0) + 0x7cu, call.fbits(0));
L_1326e8:
    c009_loadQ(call, s0, 0x10);
    c009_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.w(sp) + 0x20u);
    c009_shrink(call, 0x30);
}
TTA_RESUMES(0x132698, 0x1326c4, 0x1326cc, 0x1326d8);

// For a step f12 > 0: fn_132300(a0, a0 + 0x10), fn_1324f8(a0), fn_1325e0(a0, f12), then the object's +0x7C divided
// by f12.
TTA_ROUTINE(0x132710, "fn_132710", calls, none)
{
    switch (call.from)
    {
    case 0x13273c: goto L_13273c;
    case 0x132744: goto L_132744;
    case 0x132750: goto L_132750;
    default: break;
    }
    c009_grow(call, 0x30);
    call.fbits(0) = call.w(0);
    call.store<uint32_t>(call.w(sp) + 0x20u, call.fbits(20));
    call.fbits(20) = call.fbits(12);
    c009_saveQ(call, s0, 0x10);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(20), call.fbits(0)));
    c009_saveD(call, ra, 0);
    {
        const bool c = bozo::fcond(call.ctx);
        call.r(s0) = call.r(a0);
        if (c)
            goto L_132760;
    }
    call.r(a1) = Call::sx(call.w(s0) + 0x10u);
    if (call.callGuest(8, 0x132300, 0x13273c))
        return;
L_13273c:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x1324f8, 0x132744))
        return;
L_132744:
    call.r(a0) = call.r(s0);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x1325e0, 0x132750))
        return;
L_132750:
    call.fbits(0) = call.load<uint32_t>(call.w(s0) + 0x7cu);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(20));
    call.store<uint32_t>(call.w(s0) + 0x7cu, call.fbits(0));
L_132760:
    c009_loadQ(call, s0, 0x10);
    c009_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.w(sp) + 0x20u);
    c009_shrink(call, 0x30);
}
TTA_RESUMES(0x132710, 0x13273c, 0x132744, 0x132750);

// Allocates the object's buffers when its flags (0x9000) ask: fn_1ba838 for count*128 bytes (rounded to 128) into
// +0xE0/+0xE4; with flag 0x2000 a second one (count*128 + 0x130, rounded to 16) into +0x4B4, filled by fn_13ac30, or
// the first freed again (fn_1ba8a8) when that fails. Flag 0x80000 set, 0x1000 cleared on success.
TTA_ROUTINE(0x133e18, "fn_133e18", calls, none)
{
    switch (call.from)
    {
    case 0x133e60: goto L_133e60;
    case 0x133eb0: goto L_133eb0;
    case 0x133ec0: goto L_133ec0;
    case 0x133ed4: goto L_133ed4;
    default: break;
    }
    c009_grow(call, 0x20);
    c009_saveQ(call, s0, 0x10);
    c009_saveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    call.r(v0) = c009_lw(call, call.w(s0));
    call.r(v0) = call.r(v0) & 0x9000;
    if (call.r(v0) == 0)
    {
        c009_loadQ(call, s0, 0x10);
        goto L_133ee8;
    }
    call.r(v0) = c009_lh(call, call.w(s0) + 0x1cu);
    call.r(a0) = Call::sx(call.w(v0) << 7);
    call.r(v1) = call.r(a0) & 0x7f;
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 0x80;
        if (c)
            goto L_133e54;
    }
    call.r(v0) = Call::sx(call.w(v0) - call.w(v1));
    call.r(a0) = Call::sx(call.w(a0) + call.w(v0));
L_133e54:
    call.r(a1) = 0x80;
    call.r(a2) = 0;
    if (call.callGuest(8, 0x1ba838, 0x133e60))
        return;
L_133e60:
    call.store<uint32_t>(call.w(s0) + 0xe4u, call.w(v0));
    {
        const bool c = call.r(v0) == 0;
        call.store<uint32_t>(call.w(s0) + 0xe0u, call.w(v0));
        if (c)
            goto L_133ee4;
    }
    call.r(v0) = c009_lw(call, call.w(s0));
    call.r(v1) = 0x80000;
    call.r(v0) = call.r(v0) | call.r(v1);
    call.r(a0) = call.r(v0) & 0x2000;
    {
        const bool c = call.r(a0) == 0;
        call.store<uint32_t>(call.w(s0), call.w(v0));
        if (c)
            goto L_133ed4;
    }
    call.r(v0) = c009_lh(call, call.w(s0) + 0x1cu);
    call.r(v0) = Call::sx(call.w(v0) << 7);
    call.r(a0) = Call::sx(call.w(v0) + 0x130u);
    call.r(v1) = call.r(a0) & 0xf;
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 0x10;
        if (c)
            goto L_133ea4;
    }
    call.r(v0) = Call::sx(call.w(v0) - call.w(v1));
    call.r(a0) = Call::sx(call.w(a0) + call.w(v0));
L_133ea4:
    call.r(a1) = 0x10;
    call.r(a2) = 0;
    if (call.callGuest(8, 0x1ba838, 0x133eb0))
        return;
L_133eb0:
    {
        const bool c = call.r(v0) != 0;
        call.store<uint32_t>(call.w(s0) + 0x4b4u, call.w(v0));
        if (c)
            goto L_133ec8;
    }
    call.r(a0) = c009_lw(call, call.w(s0) + 0xe4u);
    if (call.callGuest(8, 0x1ba8a8, 0x133ec0))
        return;
L_133ec0:
    c009_loadQ(call, s0, 0x10);
    goto L_133ee8;
L_133ec8:
    call.r(a1) = c009_lh(call, call.w(s0) + 0x1cu);
    call.r(a0) = call.r(v0);
    if (call.callGuest(8, 0x13ac30, 0x133ed4))
        return;
L_133ed4:
    call.r(v0) = c009_lw(call, call.w(s0));
    call.r(v1) = Call::sx(0xffffefffu);
    call.r(v0) = call.r(v0) & call.r(v1);
    call.store<uint32_t>(call.w(s0), call.w(v0));
L_133ee4:
    c009_loadQ(call, s0, 0x10);
L_133ee8:
    c009_loadD(call, ra, 0);
    c009_shrink(call, 0x20);
}
TTA_RESUMES(0x133e18, 0x133e60, 0x133eb0, 0x133ec0, 0x133ed4);

// Frees the object's buffers (fn_1ba8a8 on +0x4B4, then on +0xE4, clearing +0x4B4, +0xE0, +0xE4); flag 0x1000 set,
// 0x8000 cleared.
TTA_ROUTINE(0x133ef8, "fn_133ef8", calls, none)
{
    switch (call.from)
    {
    case 0x133f30: goto L_133f30;
    case 0x133f48: goto L_133f48;
    default: break;
    }
    c009_grow(call, 0x20);
    call.r(v1) = 0xffffffffffff0000ull;
    c009_saveQ(call, s0, 0x10);
    call.r(v1) = call.r(v1) | 0x7fff;
    c009_saveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    call.r(v0) = c009_lw(call, call.w(s0));
    call.r(a0) = c009_lw(call, call.w(s0) + 0x4b4u);
    call.r(v0) = call.r(v0) | 0x1000;
    call.r(v0) = call.r(v0) & call.r(v1);
    {
        const bool c = call.r(a0) == 0;
        call.store<uint32_t>(call.w(s0), call.w(v0));
        if (c)
            goto L_133f34;
    }
    if (call.callGuest(8, 0x1ba8a8, 0x133f30))
        return;
L_133f30:
    call.store<uint32_t>(call.w(s0) + 0x4b4u, 0);
L_133f34:
    call.r(a0) = c009_lw(call, call.w(s0) + 0xe4u);
    if (call.r(a0) == 0)
    {
        c009_loadQ(call, s0, 0x10);
        goto L_133f54;
    }
    if (call.callGuest(8, 0x1ba8a8, 0x133f48))
        return;
L_133f48:
    call.store<uint32_t>(call.w(s0) + 0xe0u, 0);
    call.store<uint32_t>(call.w(s0) + 0xe4u, 0);
    c009_loadQ(call, s0, 0x10);
L_133f54:
    c009_loadD(call, ra, 0);
    c009_shrink(call, 0x20);
}
TTA_RESUMES(0x133ef8, 0x133f30, 0x133f48);

// Frees the buffers (fn_133ef8) of every object in the current half of the double-buffered list at 0x3BB898 (its
// count at 0x3BB890 + 4*half, the half index at 0x3BB888), then flips the half and clears the new half's count.
TTA_ROUTINE(0x133f60, "fn_133f60", calls, none)
{
    switch (call.from)
    {
    case 0x133fc0: goto L_133fc0;
    case 0x133fdc: goto L_133fdc;
    default: break;
    }
    c009_grow(call, 0x70);
    call.r(v1) = 0x3c0000;
    c009_saveQ(call, s5, 0x10);
    call.r(a0) = 0x3c0000;
    call.r(v0) = c009_lw(call, call.w(v1) + 0xffffb888u);
    call.r(s5) = call.r(a0);
    c009_saveQ(call, s0, 0x60);
    call.r(a0) = Call::sx(call.w(a0) + 0xffffb890u);
    c009_saveQ(call, s2, 0x40);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    c009_saveQ(call, s1, 0x50);
    call.r(s2) = call.r(v1);
    c009_saveQ(call, s3, 0x30);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
    c009_saveQ(call, s4, 0x20);
    c009_saveD(call, ra, 0);
    call.r(v1) = c009_lw(call, call.w(v0));
    {
        const bool c = c009_sgn(call.r(v1)) <= 0;
        call.r(s0) = 0;
        if (c)
            goto L_133ff8;
    }
    call.r(v0) = 0x3c0000;
    call.r(s4) = call.r(a0);
    call.r(s3) = Call::sx(call.w(v0) + 0xffffb898u);
    call.r(s1) = call.r(s2);
    call.r(v1) = c009_lw(call, call.w(s1) + 0xffffb888u);
L_133fc0:
    call.r(v0) = Call::sx(call.w(s0) << 2);
    call.r(s0) = Call::sx(call.w(s0) + 1);
    call.r(v1) = Call::sx(call.w(v1) << 9);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + call.w(s3));
    call.r(a0) = c009_lw(call, call.w(v0));
    if (call.callGuest(8, 0x133ef8, 0x133fdc))
        return;
L_133fdc:
    call.r(v0) = c009_lw(call, call.w(s1) + 0xffffb888u);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(s4));
    call.r(v1) = c009_lw(call, call.w(v0));
    call.r(v1) = c009_sgn(call.r(s0)) < c009_sgn(call.r(v1)) ? 1 : 0;
    {
        const bool c = call.r(v1) != 0;
        call.r(v1) = c009_lw(call, call.w(s1) + 0xffffb888u);
        if (c)
        {
            if (call.checkpoint(32, 0x133fc0))
                return;
            goto L_133fc0;
        }
    }
L_133ff8:
    call.r(v0) = c009_lw(call, call.w(s2) + 0xffffb888u);
    call.r(a0) = Call::sx(call.w(s5) + 0xffffb890u);
    c009_loadQ(call, s0, 0x60);
    call.r(v1) = Call::sx(call.w(v0) << 2);
    c009_loadQ(call, s1, 0x50);
    call.r(v0) = call.r(v0) ^ 1;
    call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
    call.store<uint32_t>(call.w(s2) + 0xffffb888u, call.w(v0));
    c009_loadQ(call, s2, 0x40);
    c009_loadQ(call, s3, 0x30);
    c009_loadQ(call, s4, 0x20);
    c009_loadQ(call, s5, 0x10);
    c009_loadD(call, ra, 0);
    call.store<uint32_t>(call.w(v1), 0);
    c009_shrink(call, 0x70);
}
TTA_RESUMES(0x133f60, 0x133fc0, 0x133fdc);

// fn_139ed0(a0, record +0x38, record +0x20) for the record at a1's +4 when it has a +0x34 entry and a positive count;
// -1 when a1, its record or the entry is missing.
TTA_ROUTINE(0x134160, "fn_134160", calls, v0)
{
    switch (call.from)
    {
    case 0x134198: goto L_134198;
    default: break;
    }
    c009_grow(call, 0x10);
    {
        const bool c = call.r(a1) == 0;
        c009_saveD(call, ra, 0);
        if (c)
            goto L_1341a0;
    }
    call.r(a1) = c009_lw(call, call.w(a1) + 0x4u);
    {
        const bool c = call.r(a1) == 0;
        call.r(v0) = Call::sx(0xffffffffu);
        if (c)
            goto L_1341a4;
    }
    call.r(v0) = c009_lw(call, call.w(a1) + 0x34u);
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(0xffffffffu);
        if (c)
            goto L_1341a4;
    }
    call.r(a2) = c009_lw(call, call.w(a1) + 0x20u);
    {
        const bool c = c009_sgn(call.r(a2)) <= 0;
        c009_loadD(call, ra, 0);
        if (c)
            goto L_1341a8;
    }
    call.r(a1) = c009_lw(call, call.w(a1) + 0x38u);
    if (call.callGuest(8, 0x139ed0, 0x134198))
        return;
L_134198:
    c009_loadD(call, ra, 0);
    goto L_1341a8;
L_1341a0:
    call.r(v0) = Call::sx(0xffffffffu);
L_1341a4:
    c009_loadD(call, ra, 0);
L_1341a8:
    c009_shrink(call, 0x10);
}
TTA_RESUMES(0x134160, 0x134198);

// Takes the next of 16 slots (0x12E0 bytes each at 0x3BBCA0, the counter at 0x3CEAA0) for the record fn_139f98(a1)
// finds, works out the frame time f12 (clamped, or through fn_13b6e8), fills the slot through fn_13a638 and resets the
// two matrix rows at the current index (0x35B000); returns the slot, or 0.
TTA_ROUTINE(0x134eb8, "fn_134eb8", calls, v0)
{
    switch (call.from)
    {
    case 0x134ef4: goto L_134ef4;
    case 0x134f48: goto L_134f48;
    case 0x134fb8: goto L_134fb8;
    default: break;
    }
    c009_grow(call, 0x70);
    c009_saveQ(call, s2, 0x30);
    c009_saveQ(call, s3, 0x20);
    call.r(s2) = call.r(a1);
    c009_saveQ(call, s1, 0x40);
    call.r(s3) = call.r(a0);
    c009_saveQ(call, s4, 0x10);
    call.r(s1) = call.r(a2);
    call.store<uint32_t>(call.w(sp) + 0x60u, call.fbits(20));
    call.r(s4) = call.r(a3);
    c009_saveQ(call, s0, 0x50);
    call.fbits(20) = call.fbits(12);
    c009_saveD(call, ra, 0);
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x139f98, 0x134ef4))
        return;
L_134ef4:
    call.r(s0) = call.r(v0);
    {
        const bool c = call.r(s0) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_135008;
    }
    {
        const bool c = call.r(s1) == 0;
        call.r(a2) = 0x3d0000;
        if (c)
            goto L_135008;
    }
    call.r(v0) = 0x10;
    call.r(a0) = c009_lw(call, call.w(a2) + 0xffffeaa0u);
    {
        const bool c = call.r(a0) == call.r(v0);
        call.r(v1) = 0x12e0;
        if (c)
            goto L_134f8c;
    }
    call.r(v0) = 0x3c0000;
    call.r(v1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + 0xffffbca0u);
    call.r(a0) = Call::sx(call.w(a0) + 1);
    call.r(a1) = c009_lw(call, call.w(s2) + 0xcu);
    call.store<uint32_t>(call.w(a2) + 0xffffeaa0u, call.w(a0));
    {
        const bool c = call.r(a1) == 0;
        call.r(s1) = Call::sx(call.w(v1) + call.w(v0));
        if (c)
            goto L_134f50;
    }
    call.fbits(13) = call.load<uint32_t>(call.w(s0));
    call.fbits(13) = bozo::ps2f::fromInt(call.fbits(13));
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x13b6e8, 0x134f48))
        return;
L_134f48:
    call.fbits(20) = call.fbits(0);
    goto L_134f74;
L_134f50:
    call.r(v0) = c009_lw(call, call.w(s0));
    call.r(v0) = Call::sx(call.w(v0) - 1);
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(20)));
    if (bozo::fcond(call.ctx))
        call.fbits(20) = call.fbits(0);
L_134f74:
    call.r(a1) = c009_lw(call, call.w(s0) + 0x8u);
    {
        const bool c = call.r(a1) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_135008;
    }
    call.r(v0) = c009_lh(call, call.w(a1) + 0xcu);
    if (call.r(v0) != 0)
    {
        call.r(v0) = c009_lh(call, call.w(s3) + 0x1cu);
        goto L_134f94;
    }
L_134f8c:
    call.r(v0) = 0;
    goto L_135008;
L_134f94:
    call.r(v1) = c009_lw(call, call.w(a1) + 0x1cu);
    call.r(v0) = Call::sx(call.w(v0) + 1);
    {
        const bool c = call.r(v0) != call.r(v1);
        call.r(v0) = 0;
        if (c)
            goto L_135008;
    }
    call.r(a0) = c009_lw(call, call.w(s3) + 0x4b4u);
    call.fbits(12) = call.fbits(20);
    call.r(a3) = call.r(s4) & 0x4;
    call.r(a2) = call.r(s1);
    if (call.callGuest(8, 0x13a638, 0x134fb8))
        return;
L_134fb8:
    call.r(v1) = 0x360000;
    call.r(v0) = Call::sx(0xffffffffu);
    call.r(v1) = c009_lw(call, call.w(v1) + 0xffffb000u);
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(v0) = Call::sx(call.w(v1) << 5);
        if (c)
            goto L_135004;
    }
    call.r(at) = 0x3f800000;
    call.fbits(0) = call.w(at);
    call.r(v1) = Call::sx(call.w(v0) + call.w(s1));
    call.r(v0) = call.r(v1);
    call.r(v1) = Call::sx(call.w(v1) + 0x20u);
    call.r(v0) = Call::sx(call.w(v0) + 0x30u);
    call.store<uint32_t>(call.w(v1) + 0xcu, call.fbits(0));
    call.store<uint32_t>(call.w(v1), 0);
    call.store<uint32_t>(call.w(v1) + 0x4u, 0);
    call.store<uint32_t>(call.w(v1) + 0x8u, 0);
    call.store<uint32_t>(call.w(v0) + 0xcu, call.fbits(0));
    call.store<uint32_t>(call.w(v0), 0);
    call.store<uint32_t>(call.w(v0) + 0x4u, 0);
    call.store<uint32_t>(call.w(v0) + 0x8u, 0);
L_135004:
    call.r(v0) = call.r(s1);
L_135008:
    c009_loadQ(call, s0, 0x50);
    c009_loadQ(call, s1, 0x40);
    c009_loadQ(call, s2, 0x30);
    c009_loadQ(call, s3, 0x20);
    c009_loadQ(call, s4, 0x10);
    c009_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.w(sp) + 0x60u);
    c009_shrink(call, 0x70);
}
TTA_RESUMES(0x134eb8, 0x134ef4, 0x134f48, 0x134fb8);

// fn_13da98 on the point (f12, f13, f15) divided by f14, then fn_1389c0(result, f14) when it found something;
// returns fn_13da98's result.
TTA_ROUTINE(0x135030, "fn_135030", calls, v0)
{
    switch (call.from)
    {
    case 0x135060: goto L_135060;
    case 0x135074: goto L_135074;
    default: break;
    }
    c009_grow(call, 0x30);
    call.store<uint32_t>(call.w(sp) + 0x20u, call.fbits(20));
    call.fbits(20) = call.fbits(14);
    c009_saveQ(call, s0, 0x10);
    call.fbits(14) = bozo::fdiv(call.ctx, call.fbits(15), call.fbits(20));
    c009_saveD(call, ra, 0);
    call.fbits(12) = bozo::fdiv(call.ctx, call.fbits(12), call.fbits(20));
    call.fbits(13) = bozo::fdiv(call.ctx, call.fbits(13), call.fbits(20));
    if (call.callGuest(8, 0x13da98, 0x135060))
        return;
L_135060:
    call.r(s0) = call.r(v0);
    {
        const bool c = call.r(s0) == 0;
        call.fbits(12) = call.fbits(20);
        if (c)
            goto L_135074;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x1389c0, 0x135074))
        return;
L_135074:
    call.r(v0) = call.r(s0);
    c009_loadD(call, ra, 0);
    c009_loadQ(call, s0, 0x10);
    call.fbits(20) = call.load<uint32_t>(call.w(sp) + 0x20u);
    c009_shrink(call, 0x30);
}
TTA_RESUMES(0x135030, 0x135060, 0x135074);

// fn_134eb8(a0, a1, fn_13a260(...), a2, f12).
TTA_ROUTINE(0x135298, "fn_135298", calls, v0)
{
    switch (call.from)
    {
    case 0x1352c4: goto L_1352c4;
    case 0x1352dc: goto L_1352dc;
    default: break;
    }
    c009_grow(call, 0x50);
    c009_saveQ(call, s0, 0x30);
    c009_saveQ(call, s1, 0x20);
    call.r(s0) = call.r(a0);
    c009_saveQ(call, s2, 0x10);
    call.r(s1) = call.r(a1);
    call.store<uint32_t>(call.w(sp) + 0x40u, call.fbits(20));
    call.r(s2) = call.r(a2);
    c009_saveD(call, ra, 0);
    call.fbits(20) = call.fbits(12);
    if (call.callGuest(8, 0x13a260, 0x1352c4))
        return;
L_1352c4:
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s1);
    call.fbits(12) = call.fbits(20);
    call.r(a3) = call.r(s2);
    call.r(a2) = call.r(v0);
    if (call.callGuest(8, 0x134eb8, 0x1352dc))
        return;
L_1352dc:
    c009_loadQ(call, s0, 0x30);
    c009_loadQ(call, s1, 0x20);
    c009_loadQ(call, s2, 0x10);
    c009_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.w(sp) + 0x40u);
    c009_shrink(call, 0x50);
}
TTA_RESUMES(0x135298, 0x1352c4, 0x1352dc);

// fn_13ac88(record, (int)f12, 0x3A2040) for the record at *a3 (or a1 +8 when a3 is null), storing it back to *a3;
// returns 0x3A2040, or 0 without a record.
TTA_ROUTINE(0x1352f8, "fn_1352f8", calls, v0)
{
    switch (call.from)
    {
    case 0x135344: goto L_135344;
    default: break;
    }
    c009_grow(call, 0x40);
    c009_saveQ(call, s1, 0x20);
    c009_saveQ(call, s0, 0x30);
    call.r(s1) = call.r(a3);
    c009_saveQ(call, s2, 0x10);
    {
        const bool c = call.r(s1) == 0;
        c009_saveD(call, ra, 0);
        if (c)
            goto L_13531c;
    }
    call.r(s0) = c009_lw(call, call.w(s1));
    goto L_135320;
L_13531c:
    call.r(s0) = c009_lw(call, call.w(a1) + 0x8u);
L_135320:
    {
        const bool c = call.r(s0) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_135350;
    }
    call.r(v0) = 0x3a0000;
    call.fbits(0) = bozo::ps2f::toInt(call.fbits(12));
    call.r(a1) = Call::sx(call.fbits(0));
    call.r(s2) = Call::sx(call.w(v0) + 0x2040u);
    call.r(a0) = call.r(s0);
    call.r(a2) = call.r(s2);
    if (call.callGuest(8, 0x13ac88, 0x135344))
        return;
L_135344:
    if (call.r(s1) != 0)
        call.store<uint32_t>(call.w(s1), call.w(s0));
    call.r(v0) = call.r(s2);
L_135350:
    c009_loadQ(call, s0, 0x30);
    c009_loadQ(call, s1, 0x20);
    c009_loadQ(call, s2, 0x10);
    c009_loadD(call, ra, 0);
    c009_shrink(call, 0x40);
}
TTA_RESUMES(0x1352f8, 0x135344);

// For the object's +0xB0 actor and a kind below 5 (a1's +0xC record): once fn_17ac18 / fn_17adc0 allow it, walks its
// six 0x80-byte entries (+0x1A8 on, from +0x160) and for each of that kind stores the record's +0xC and +0x14 words
// (when fn_130028 agrees, for actors with flag bit 27) and clears the entry's +0x76 byte.
TTA_ROUTINE(0x135c28, "fn_135c28", calls, none)
{
    switch (call.from)
    {
    case 0x135c84: goto L_135c84;
    case 0x135c98: goto L_135c98;
    case 0x135ca8: goto L_135ca8;
    case 0x135cb4: goto L_135cb4;
    case 0x135cc0: goto L_135cc0;
    case 0x135cf4: goto L_135cf4;
    default: break;
    }
    c009_grow(call, 0x80);
    c009_saveQ(call, s0, 0x70);
    c009_saveQ(call, s2, 0x50);
    c009_saveQ(call, s3, 0x40);
    c009_saveQ(call, s4, 0x30);
    c009_saveQ(call, s5, 0x20);
    c009_saveQ(call, s6, 0x10);
    c009_saveD(call, ra, 0);
    c009_saveQ(call, s1, 0x60);
    call.r(s1) = c009_lw(call, call.w(a0) + 0xb0u);
    {
        const bool c = call.r(s1) == 0;
        c009_loadQ(call, s0, 0x70);
        if (c)
            goto L_135d1c;
    }
    call.r(v0) = c009_lw(call, call.w(a1) + 0xcu);
    call.r(s4) = c009_lw(call, call.w(v0) + 0x4u);
    call.r(s6) = c009_lw(call, call.w(v0) + 0x14u);
    call.r(v1) = call.r(s4) < 5 ? 1 : 0;
    {
        const bool c = call.r(v1) == 0;
        call.r(s5) = c009_lw(call, call.w(v0) + 0xcu);
        if (c)
            goto L_135d1c;
    }
    call.r(v0) = 0x3a0000;
    call.r(a1) = 0;
    call.r(s0) = Call::sx(call.w(v0) + 0x4f98u);
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x17ac18, 0x135c84))
        return;
L_135c84:
    if (call.r(v0) == 0)
    {
        c009_loadQ(call, s0, 0x70);
        goto L_135d1c;
    }
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s1);
    if (call.callGuest(8, 0x17adc0, 0x135c98))
        return;
L_135c98:
    {
        const bool c = call.r(v0) == 0;
        c009_loadQ(call, s0, 0x70);
        if (c)
            goto L_135d1c;
    }
    call.r(s0) = Call::sx(call.w(s1) + 0x160u);
    if (call.callGuest(8, 0x110438, 0x135ca8))
        return;
L_135ca8:
    call.r(a0) = call.r(v0);
    call.r(s2) = Call::sx(call.w(s1) + 0x1a8u);
    if (call.callGuest(8, 0x110e38, 0x135cb4))
        return;
L_135cb4:
    call.r(s3) = 5;
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x172d98, 0x135cc0))
        return;
L_135cc0:
    call.r(v0) = c009_lw(call, call.w(s2));
    if (call.r(v0) != call.r(s4))
    {
        call.r(s0) = Call::sx(call.w(s0) + 0x80u);
        goto L_135d0c;
    }
    call.r(v0) = c009_lw(call, call.w(s1) + 0x98u);
    call.r(v0) = Call::sx(call.w(v0) >> 27);
    call.r(v0) = call.r(v0) & 0x1;
    if (call.r(v0) == 0)
    {
        call.store<uint32_t>(call.w(s0) + 0x58u, call.w(s5));
        goto L_135d00;
    }
    {
        const bool c = call.r(s1) == 0;
        call.r(v1) = 0;
        if (c)
            goto L_135cec;
    }
    if (call.r(v0) != 0)
        call.r(v1) = call.r(s1);
L_135cec:
    call.r(a0) = c009_lw(call, call.w(v1) + 0xac4u);
    if (call.callGuest(8, 0x130028, 0x135cf4))
        return;
L_135cf4:
    if (call.r(v0) == 0)
    {
        call.r(s0) = Call::sx(call.w(s0) + 0x80u);
        goto L_135d0c;
    }
    call.store<uint32_t>(call.w(s0) + 0x58u, call.w(s5));
L_135d00:
    call.store<uint32_t>(call.w(s0) + 0x5cu, call.w(s6));
    call.store<uint8_t>(call.w(s0) + 0x76u, 0);
    call.r(s0) = Call::sx(call.w(s0) + 0x80u);
L_135d0c:
    call.r(s3) = Call::sx(call.w(s3) - 1);
    {
        const bool c = c009_sgn(call.r(s3)) >= 0;
        call.r(s2) = Call::sx(call.w(s2) + 0x80u);
        if (c)
        {
            if (call.checkpoint(32, 0x135cc0))
                return;
            goto L_135cc0;
        }
    }
    c009_loadQ(call, s0, 0x70);
L_135d1c:
    c009_loadQ(call, s1, 0x60);
    c009_loadQ(call, s2, 0x50);
    c009_loadQ(call, s3, 0x40);
    c009_loadQ(call, s4, 0x30);
    c009_loadQ(call, s5, 0x20);
    c009_loadQ(call, s6, 0x10);
    c009_loadD(call, ra, 0);
    c009_shrink(call, 0x80);
}
TTA_RESUMES(0x135c28, 0x135c84, 0x135c98, 0x135ca8, 0x135cb4, 0x135cc0, 0x135cf4);

// fn_11a460(actor, 0x289, sp, 0, 0) for the object's +0xB0 actor, with (float) of a1's record +4 at sp.
TTA_ROUTINE(0x135de0, "fn_135de0", calls, none)
{
    switch (call.from)
    {
    case 0x135e14: goto L_135e14;
    default: break;
    }
    c009_grow(call, 0x20);
    c009_saveD(call, ra, 0x10);
    call.r(a0) = c009_lw(call, call.w(a0) + 0xb0u);
    {
        const bool c = call.r(a0) == 0;
        call.r(a2) = call.r(sp);
        if (c)
            goto L_135e14;
    }
    call.r(v0) = c009_lw(call, call.w(a1) + 0xcu);
    call.r(a1) = 0x289;
    call.r(a3) = 0;
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x4u);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.r(t0) = 0;
    call.store<uint32_t>(call.w(sp), call.fbits(0));
    if (call.callGuest(8, 0x11a460, 0x135e14))
        return;
L_135e14:
    c009_loadD(call, ra, 0x10);
    c009_shrink(call, 0x20);
}
TTA_RESUMES(0x135de0, 0x135e14);

// For the object's +0xB0 actor (flag bit 27 set, or its +0x88 state 0x60): fn_169460 / fn_2493d0 with a1's record +4,
// then unless fn_17ac18 says otherwise, fn_142938(actor +0xA8, 4, fn_1436b0(6 or 7 by its +0xAC below 0.5, else its
// +0xB0 byte)).
TTA_ROUTINE(0x135e60, "fn_135e60", calls, none)
{
    switch (call.from)
    {
    case 0x135ec8: goto L_135ec8;
    case 0x135ee0: goto L_135ee0;
    case 0x135ef0: goto L_135ef0;
    case 0x135f38: goto L_135f38;
    case 0x135f48: goto L_135f48;
    default: break;
    }
    c009_grow(call, 0x40);
    call.r(v1) = 0;
    c009_saveQ(call, s0, 0x30);
    c009_saveQ(call, s1, 0x20);
    c009_saveQ(call, s2, 0x10);
    c009_saveD(call, ra, 0);
    call.r(v0) = c009_lw(call, call.w(a1) + 0xcu);
    call.r(s0) = c009_lw(call, call.w(a0) + 0xb0u);
    {
        const bool c = call.r(s0) == 0;
        call.r(s2) = c009_lw(call, call.w(v0) + 0x4u);
        if (c)
            goto L_135eb0;
    }
    call.r(v0) = c009_lw(call, call.w(s0) + 0x98u);
    call.r(v0) = Call::sx(call.w(v0) >> 27);
    call.r(v0) = call.r(v0) & 0x1;
    if (call.r(v0) != 0)
    {
        call.r(v1) = 1;
        goto L_135eb0;
    }
    call.r(v0) = c009_lh(call, call.w(s0) + 0x88u);
    call.r(v0) = call.r(v0) ^ 0x60;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = call.r(v1) & 0xff;
        if (c)
            goto L_135eb4;
    }
    call.r(v1) = 1;
L_135eb0:
    call.r(v0) = call.r(v1) & 0xff;
L_135eb4:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_135f48;
    }
    call.r(s1) = call.load<uint8_t>(call.w(s0) + 0xb0u);
    call.r(a1) = call.r(s1);
    if (call.callGuest(8, 0x169460, 0x135ec8))
        return;
L_135ec8:
    call.r(a2) = c009_lw(call, call.w(v0));
    {
        const bool c = call.r(a2) == 0;
        call.r(a1) = call.r(s2);
        if (c)
            goto L_135ee0;
    }
    call.r(a0) = call.r(s0);
    call.r(a3) = 0;
    if (call.callGuest(8, 0x2493d0, 0x135ee0))
        return;
L_135ee0:
    call.r(a0) = 0x3a0000;
    call.r(a1) = 0;
    call.r(a0) = Call::sx(call.w(a0) + 0x4f98u);
    if (call.callGuest(8, 0x17ac18, 0x135ef0))
        return;
L_135ef0:
    if (call.r(v0) != 0)
    {
        c009_loadQ(call, s0, 0x30);
        goto L_135f4c;
    }
    call.r(v0) = c009_lw(call, call.w(s0) + 0xb0u);
    call.r(v1) = 0x10000;
    call.r(v0) = call.r(v0) & call.r(v1);
    if (call.r(v0) == 0)
        goto L_135f30;
    call.fbits(1) = call.load<uint32_t>(call.w(s0) + 0xacu);
    call.r(at) = 0x3f000000;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(s1) = 7;
        if (c)
            goto L_135f30;
    }
    call.r(s1) = 6;
L_135f30:
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x1436b0, 0x135f38))
        return;
L_135f38:
    call.r(a0) = call.load<uint8_t>(call.w(s0) + 0xa8u);
    call.r(a2) = call.r(v0);
    call.r(a1) = 4;
    if (call.callGuest(8, 0x142938, 0x135f48))
        return;
L_135f48:
    c009_loadQ(call, s0, 0x30);
L_135f4c:
    c009_loadQ(call, s1, 0x20);
    c009_loadQ(call, s2, 0x10);
    c009_loadD(call, ra, 0);
    c009_shrink(call, 0x40);
}
TTA_RESUMES(0x135e60, 0x135ec8, 0x135ee0, 0x135ef0, 0x135f38, 0x135f48);
