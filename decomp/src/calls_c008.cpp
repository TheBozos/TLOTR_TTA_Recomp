// Routines that call others, batch c008 (decomp/README.md, "Next"). Same rules as calls.cpp: the frame written as the
// original writes it, each call through Call::callGuest at the original's call site, every return address a label
// (TTA_RESUMES), where the routine runs on from the guest state alone. The FPU, VU0 and MMI work goes through the
// engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped: none.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, s0 = 16, s1 = 17, s2 = 18, s3 = 19,
                  sp = 29, ra = 31;

    inline int64_t c008_sgn(uint64_t v) { return static_cast<int64_t>(v); }
    // addiu sp, sp, -size / +size
    inline void c008_grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c008_shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c008_saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c008_loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits.
    inline void c008_saveQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::store128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    inline void c008_loadQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::load128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    // lw / lb / lh, sign-extended.
    inline uint64_t c008_lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
    inline uint64_t c008_lb(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>(address))));
    }
    inline uint64_t c008_lh(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(call.load<uint16_t>(address))));
    }
}

// The absolute angle between two directions: fn_12e290 (a heading) of a2 - a0 (xyz, on the stack) and of a1, their
// difference wrapped by fn_1ba060 against 2 pi, its magnitude in f0.
TTA_ROUTINE(0x130608, "fn_130608", calls, f0)
{
    switch (call.from)
    {
    case 0x130638: goto L_130638;
    case 0x130644: goto L_130644;
    case 0x130658: goto L_130658;
    default: break;
    }
    c008_grow(call, 0x40);
    c008_saveQ(call, s0, 0x20);
    call.r(s0) = call.r(a1);
    c008_saveD(call, ra, 0x10);
    call.store<uint32_t>(call.sp() + 0x30, call.fbits(20));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &call.ctx->vu0_vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[11]);
    bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[11], call.ctx->vu0_vf[9], call.ctx->vu0_vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[11]);
    call.r(a0) = call.r(sp);
    if (call.callGuest(8, 0x12e290, 0x130638))
        return;
L_130638:
    call.fbits(20) = call.fbits(0);
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x12e290, 0x130644))
        return;
L_130644:
    call.r(at) = 0x40C90FDB; // 2 pi
    call.fbits(13) = call.w(at);
    call.fbits(12) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(20));
    if (call.callGuest(8, 0x1ba060, 0x130658))
        return;
L_130658:
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    c008_loadQ(call, s0, 0x20);
    c008_loadD(call, ra, 0x10);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x30);
    c008_shrink(call, 0x40);
}
TTA_RESUMES(0x130608, 0x130638, 0x130644, 0x130658);

// Raises the object's +0xACC value to a1 when fn_130678 ranks a1 at least as high as the current one.
TTA_ROUTINE(0x130728, "fn_130728", calls, none)
{
    switch (call.from)
    {
    case 0x13074c: goto L_13074c;
    case 0x130758: goto L_130758;
    default: break;
    }
    c008_grow(call, 0x40);
    c008_saveQ(call, s1, 0x20);
    c008_saveQ(call, s2, 0x10);
    call.r(s1) = call.r(a0);
    call.r(s2) = call.r(a1);
    c008_saveQ(call, s0, 0x30);
    c008_saveD(call, ra, 0);
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x130678, 0x13074c))
        return;
L_13074c:
    call.r(a0) = c008_lw(call, call.w(s1) + 0xACCu);
    call.r(s0) = call.r(v0);
    if (call.callGuest(8, 0x130678, 0x130758))
        return;
L_130758:
    call.r(s0) = c008_sgn(call.r(s0)) < c008_sgn(call.r(v0)) ? 1u : 0u;
    if (call.r(s0) == 0)
        call.store<uint32_t>(call.w(s1) + 0xACCu, call.w(s2));
    c008_loadQ(call, s0, 0x30);
    c008_loadQ(call, s1, 0x20);
    c008_loadQ(call, s2, 0x10);
    c008_loadD(call, ra, 0);
    c008_shrink(call, 0x40);
}
TTA_RESUMES(0x130728, 0x13074c, 0x130758);

// Picks the object's action code: when fn_17ac18 allows it, the first of a list of checks (fn_186da8 on the tags
// 'pels', 'raef', 'toor', 'zlrp', then fn_182f48's value above 1 or below 1, then fn_187410) whose code (fn_130258)
// fn_13e690 accepts on the object's kind-1 record word: 0x71, 0x72, 0x1A, 0x73, 0x70, 0x6F, 0x6E, else 0xC, else 0xD.
TTA_ROUTINE(0x1307e0, "fn_1307e0", calls, v0)
{
    switch (call.from)
    {
    case 0x130820: goto L_130820;
    case 0x130834: goto L_130834;
    case 0x130844: goto L_130844;
    case 0x130850: goto L_130850;
    case 0x130868: goto L_130868;
    case 0x130878: goto L_130878;
    case 0x130884: goto L_130884;
    case 0x13089c: goto L_13089c;
    case 0x1308ac: goto L_1308ac;
    case 0x1308b8: goto L_1308b8;
    case 0x1308d0: goto L_1308d0;
    case 0x1308e0: goto L_1308e0;
    case 0x1308ec: goto L_1308ec;
    case 0x1308fc: goto L_1308fc;
    case 0x130920: goto L_130920;
    case 0x13092c: goto L_13092c;
    case 0x13093c: goto L_13093c;
    case 0x130960: goto L_130960;
    case 0x13096c: goto L_13096c;
    case 0x13097c: goto L_13097c;
    case 0x13098c: goto L_13098c;
    case 0x130998: goto L_130998;
    case 0x1309b0: goto L_1309b0;
    case 0x1309bc: goto L_1309bc;
    default: break;
    }
    c008_grow(call, 0x30);
    c008_saveQ(call, s0, 0x20);
    c008_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c008_saveD(call, ra, 0);
    call.r(a0) = c008_lw(call, call.w(s0) + 0x74u);
    call.r(s1) = 0;
    if (call.r(a0) != 0)
    {
        call.r(v1) = c008_lb(call, call.w(a0));
        call.r(v0) = 1;
        if (call.r(v1) == call.r(v0))
            call.r(s1) = c008_lw(call, call.w(a0) + 0x4u);
    }
    call.r(a1) = 0;
    call.r(a0) = 0x3A4F98;
    if (call.callGuest(8, 0x17ac18, 0x130820))
        return;
L_130820:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_1309c8;
    }
    call.r(a1) = 0x70656C73;
    if (call.callGuest(8, 0x186da8, 0x130834))
        return;
L_130834:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_130858;
    }
    call.r(a1) = 0x71;
    if (call.callGuest(8, 0x130258, 0x130844))
        return;
L_130844:
    call.r(a1) = call.r(v0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e690, 0x130850))
        return;
L_130850:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x71;
        if (c)
            goto L_1309cc;
    }
L_130858:
    call.r(a1) = 0x72616566;
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x186da8, 0x130868))
        return;
L_130868:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_13088c;
    }
    call.r(a1) = 0x72;
    if (call.callGuest(8, 0x130258, 0x130878))
        return;
L_130878:
    call.r(a1) = call.r(v0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e690, 0x130884))
        return;
L_130884:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x72;
        if (c)
            goto L_1309cc;
    }
L_13088c:
    call.r(a1) = 0x746F6F72;
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x186da8, 0x13089c))
        return;
L_13089c:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_1308c0;
    }
    call.r(a1) = 0x1A;
    if (call.callGuest(8, 0x130258, 0x1308ac))
        return;
L_1308ac:
    call.r(a1) = call.r(v0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e690, 0x1308b8))
        return;
L_1308b8:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x1A;
        if (c)
            goto L_1309cc;
    }
L_1308c0:
    call.r(a1) = 0x7A6C7270;
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x186da8, 0x1308d0))
        return;
L_1308d0:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_1308f4;
    }
    call.r(a1) = 0x73;
    if (call.callGuest(8, 0x130258, 0x1308e0))
        return;
L_1308e0:
    call.r(a1) = call.r(v0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e690, 0x1308ec))
        return;
L_1308ec:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x73;
        if (c)
            goto L_1309cc;
    }
L_1308f4:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x182f48, 0x1308fc))
        return;
L_1308fc:
    call.r(at) = 0x3F800000; // 1.0
    call.fbits(1) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_130934;
    }
    call.r(a1) = 0x70;
    if (call.callGuest(8, 0x130258, 0x130920))
        return;
L_130920:
    call.r(a1) = call.r(v0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e690, 0x13092c))
        return;
L_13092c:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x70;
        if (c)
            goto L_1309cc;
    }
L_130934:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x182f48, 0x13093c))
        return;
L_13093c:
    call.r(at) = 0x3F800000; // 1.0
    call.fbits(1) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_130974;
    }
    call.r(a1) = 0x6F;
    if (call.callGuest(8, 0x130258, 0x130960))
        return;
L_130960:
    call.r(a1) = call.r(v0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e690, 0x13096c))
        return;
L_13096c:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x6F;
        if (c)
            goto L_1309cc;
    }
L_130974:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x187410, 0x13097c))
        return;
L_13097c:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_1309a8;
    }
    call.r(a1) = 0x6E;
    if (call.callGuest(8, 0x130258, 0x13098c))
        return;
L_13098c:
    call.r(a1) = call.r(v0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13e690, 0x130998))
        return;
L_130998:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_1309a8;
    }
    call.r(v0) = 0x6E;
    goto L_1309cc;
L_1309a8:
    call.r(a1) = 0xC;
    if (call.callGuest(8, 0x130258, 0x1309b0))
        return;
L_1309b0:
    call.r(a0) = call.r(s1);
    call.r(a1) = call.r(v0);
    if (call.callGuest(8, 0x13e690, 0x1309bc))
        return;
L_1309bc:
    call.r(v1) = call.r(v0);
    {
        const bool c = call.r(v1) != 0;
        call.r(v0) = 0xC;
        if (c)
            goto L_1309cc;
    }
L_1309c8:
    call.r(v0) = 0xD;
L_1309cc:
    c008_loadQ(call, s0, 0x20);
    c008_loadQ(call, s1, 0x10);
    c008_loadD(call, ra, 0);
    c008_shrink(call, 0x30);
}
TTA_RESUMES(0x1307e0, 0x130820, 0x130834, 0x130844, 0x130850, 0x130868, 0x130878, 0x130884, 0x13089c, 0x1308ac,
            0x1308b8, 0x1308d0, 0x1308e0, 0x1308ec, 0x1308fc, 0x130920, 0x13092c, 0x13093c, 0x130960, 0x13096c,
            0x13097c, 0x13098c, 0x130998, 0x1309b0, 0x1309bc);

// The object's state code after a check of fn_15ed40 against fn_17c578 and its kind (+0x88): 0x14 mostly, 2 when the
// kind-1 record's +0x48C byte is below 2, else its +0xAC4 code when +0xAB8 is not above 3.0.
TTA_ROUTINE(0x130fa8, "fn_130fa8", calls, v0)
{
    switch (call.from)
    {
    case 0x130fcc: goto L_130fcc;
    case 0x130ff0: goto L_130ff0;
    case 0x131018: goto L_131018;
    default: break;
    }
    c008_grow(call, 0x30);
    c008_saveQ(call, s0, 0x20);
    call.r(v0) = 0x3A4950;
    call.r(s0) = call.r(a0);
    c008_saveQ(call, s1, 0x10);
    c008_saveD(call, ra, 0);
    call.r(a0) = 0x3A49F8;
    if (call.callGuest(8, 0x15ed40, 0x130fcc))
        return;
L_130fcc:
    call.r(s1) = call.r(v0);
    call.r(v1) = 1;
    call.r(v0) = 0x360000;
    call.r(a0) = c008_lw(call, 0x35BD54u);
    {
        const bool c = call.r(a0) == call.r(v1);
        call.r(a0) = 0x3A0000;
        if (c)
            goto L_131084;
    }
    call.r(a1) = call.r(s0);
    call.r(a0) = 0x3A4F98;
    if (call.callGuest(8, 0x17c578, 0x130ff0))
        return;
L_130ff0:
    {
        const bool c = call.r(v0) == call.r(s1);
        call.r(v0) = 0x14;
        if (c)
            goto L_131088;
    }
    call.r(v1) = c008_lh(call, call.w(s0) + 0x88u);
    call.r(v0) = call.r(v1) ^ 0x8u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = call.r(v1) ^ 0xDu;
        if (c)
            goto L_131084;
    }
    if (call.r(v0) != 0)
    {
        call.r(a2) = c008_lw(call, call.w(s0) + 0xAC4u);
        goto L_131024;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11f260, 0x131018))
        return;
L_131018:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x14;
        if (c)
            goto L_131088;
    }
    call.r(a2) = c008_lw(call, call.w(s0) + 0xAC4u);
L_131024:
    call.r(v0) = 0x14;
    if (call.r(a2) != call.r(v0))
    {
        c008_loadQ(call, s0, 0x20);
        goto L_13108c;
    }
    call.r(a0) = c008_lw(call, call.w(s0) + 0x74u);
    call.r(a1) = 0;
    if (call.r(a0) != 0)
    {
        call.r(v1) = c008_lb(call, call.w(a0));
        call.r(v0) = 1;
        if (call.r(v1) == call.r(v0))
            call.r(a1) = c008_lw(call, call.w(a0) + 0x4u);
    }
    call.r(v0) = call.load<uint8_t>(call.w(a1) + 0x48Cu);
    call.r(v0) = call.r(v0) < 0x2u ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 2;
        if (c)
            goto L_131088;
    }
    call.fbits(1) = call.load<uint32_t>(call.w(s0) + 0xAB8u);
    call.r(at) = 0x40400000; // 3.0
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
    {
        call.r(v0) = call.r(a2);
        goto L_131088;
    }
    c008_loadQ(call, s0, 0x20);
    goto L_13108c;
L_131084:
    call.r(v0) = 0x14;
L_131088:
    c008_loadQ(call, s0, 0x20);
L_13108c:
    c008_loadQ(call, s1, 0x10);
    c008_loadD(call, ra, 0);
    c008_shrink(call, 0x30);
}
TTA_RESUMES(0x130fa8, 0x130fcc, 0x130ff0, 0x131018);

// Clears the object's +0xAA4 flag 8 when set, then by the signs of +0xA58 and +0x9C runs fn_130fa8 or fn_1307e0
// (their result) or returns 0.
TTA_ROUTINE(0x1310a0, "fn_1310a0", calls, v0)
{
    switch (call.from)
    {
    case 0x1310e0: goto L_1310e0;
    case 0x1310fc: goto L_1310fc;
    default: break;
    }
    c008_grow(call, 0x10);
    c008_saveD(call, ra, 0);
    call.r(a1) = c008_lw(call, call.w(a0) + 0xAA4u);
    call.r(v0) = Call::sx(call.w(a1) >> 3);
    call.r(v0) = call.r(v0) & 0x1u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(0xFFFFFFF7u);
        if (c)
            goto L_131104;
    }
    call.r(v1) = c008_lw(call, call.w(a0) + 0xA58u);
    call.r(v0) = call.r(a1) & call.r(v0);
    {
        const bool c = c008_sgn(call.r(v1)) <= 0;
        call.store<uint32_t>(call.w(a0) + 0xAA4u, call.w(v0));
        if (c)
            goto L_1310e8;
    }
    call.r(v0) = c008_lw(call, call.w(a0) + 0x9Cu);
    {
        const bool c = c008_sgn(call.r(v0)) > 0;
        call.r(v0) = 0;
        if (c)
            goto L_131108;
    }
    if (call.callGuest(8, 0x130fa8, 0x1310e0))
        return;
L_1310e0:
    c008_loadD(call, ra, 0);
    goto L_13110c;
L_1310e8:
    call.r(v0) = c008_lw(call, call.w(a0) + 0x9Cu);
    {
        const bool c = c008_sgn(call.r(v0)) <= 0;
        call.r(v0) = 0;
        if (c)
            goto L_131108;
    }
    if (call.callGuest(8, 0x1307e0, 0x1310fc))
        return;
L_1310fc:
    c008_loadD(call, ra, 0);
    goto L_13110c;
L_131104:
    call.r(v0) = 0;
L_131108:
    c008_loadD(call, ra, 0);
L_13110c:
    c008_shrink(call, 0x10);
}
TTA_RESUMES(0x1310a0, 0x1310e0, 0x1310fc);

// The object's next state code from its +0xAC4/+0xACC codes, the byte at a1 and its +0xAB8 value, with fn_130fa8
// when +0x9C is not positive and fn_131668 (codes 0xD or 9) on some paths.
TTA_ROUTINE(0x131118, "fn_131118", calls, v0)
{
    switch (call.from)
    {
    case 0x131140: goto L_131140;
    case 0x131188: goto L_131188;
    case 0x1311cc: goto L_1311cc;
    case 0x131214: goto L_131214;
    default: break;
    }
    c008_grow(call, 0x30);
    c008_saveQ(call, s0, 0x20);
    c008_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c008_saveD(call, ra, 0);
    call.r(v0) = c008_lw(call, call.w(s0) + 0x9Cu);
    {
        const bool c = c008_sgn(call.r(v0)) > 0;
        call.r(s1) = call.r(a1);
        if (c)
            goto L_131148;
    }
    if (call.callGuest(8, 0x130fa8, 0x131140))
        return;
L_131140:
    c008_loadQ(call, s0, 0x20);
    goto L_131220;
L_131148:
    call.r(a0) = c008_lw(call, call.w(s0) + 0xAC4u);
    call.r(v0) = 0x14;
    if (call.r(a0) != call.r(v0))
        goto L_131180;
    call.fbits(1) = call.load<uint32_t>(call.w(s0) + 0xAB8u);
    call.r(at) = 0x40400000; // 3.0
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (bozo::fcond(call.ctx))
    {
        call.r(v0) = 0xD;
        goto L_13121c;
    }
    c008_loadQ(call, s0, 0x20);
    goto L_131220;
L_131180:
    if (call.callGuest(8, 0x130128, 0x131188))
        return;
L_131188:
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 1;
        if (c)
            goto L_1311a4;
    }
    call.r(v1) = call.load<uint8_t>(call.w(s1));
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(v0) = 0x14;
        if (c)
            goto L_13121c;
    }
    call.r(v0) = c008_lw(call, call.w(s0) + 0xAC4u);
    goto L_13121c;
L_1311a4:
    call.r(v1) = c008_lw(call, call.w(s0) + 0xACCu);
    call.r(v0) = 0x24;
    {
        const bool c = call.r(v1) != call.r(v0);
        call.r(v0) = 0;
        if (c)
            goto L_13121c;
    }
    call.r(v0) = call.load<uint64_t>(call.w(s0) + 0xAC0u);
    call.r(v0) = call.r(v0) & 0x1u;
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_1311d4;
    }
    call.r(a1) = 0xD;
    if (call.callGuest(8, 0x131668, 0x1311cc))
        return;
L_1311cc:
    c008_loadQ(call, s0, 0x20);
    goto L_131220;
L_1311d4:
    call.r(v1) = c008_lw(call, call.w(s0) + 0xAC4u);
    call.r(v0) = 0x22;
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(v0) = 0x30;
        if (c)
            goto L_1311f4;
    }
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(v0) = 0x21;
        if (c)
            goto L_1311f4;
    }
    {
        const bool c = call.r(v1) != call.r(v0);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_13120c;
    }
L_1311f4:
    call.r(v1) = call.load<uint8_t>(call.w(s1));
    call.r(v0) = 1;
    {
        const bool c = call.r(v1) != call.r(v0);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_13120c;
    }
    call.r(v0) = 0x14;
    goto L_13121c;
L_13120c:
    call.r(a1) = 9;
    if (call.callGuest(8, 0x131668, 0x131214))
        return;
L_131214:
    c008_loadQ(call, s0, 0x20);
    goto L_131220;
L_13121c:
    c008_loadQ(call, s0, 0x20);
L_131220:
    c008_loadQ(call, s1, 0x10);
    c008_loadD(call, ra, 0);
    c008_shrink(call, 0x30);
}
TTA_RESUMES(0x131118, 0x131140, 0x131188, 0x1311cc, 0x131214);

// The object's state code from its +0xAC4 and +0xACC codes and the byte at a1 (0xD, 0x3B, 0x57, 0x14, 0x15, ...),
// asking fn_1212a0 on one path.
TTA_ROUTINE(0x131230, "fn_131230", calls, v0)
{
    switch (call.from)
    {
    case 0x1312f4: goto L_1312f4;
    default: break;
    }
    c008_grow(call, 0x20);
    c008_saveQ(call, s0, 0x10);
    c008_saveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    call.r(a0) = c008_lw(call, call.w(s0) + 0xAC4u);
    call.r(v0) = Call::sx(call.w(a0) + 0xFFFFFFC2u);
    call.r(v0) = call.r(v0) < 0x2u ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 1;
        if (c)
            goto L_131260;
    }
    call.r(v1) = call.load<uint8_t>(call.w(a1));
    {
        const bool c = call.r(v1) != call.r(v0);
        call.r(v0) = call.r(a0);
        if (c)
            goto L_13130c;
    }
L_131260:
    call.r(a0) = c008_lw(call, call.w(s0) + 0xACCu);
    call.r(v0) = 0x43;
    {
        const bool c = call.r(a0) != call.r(v0);
        call.r(v0) = 0x3D;
        if (c)
            goto L_131278;
    }
    call.r(v0) = 0xD;
    goto L_13130c;
L_131278:
    if (call.r(a0) != call.r(v0))
    {
        call.r(a2) = c008_lw(call, call.w(s0) + 0xAC4u);
        goto L_131288;
    }
    call.r(v0) = 0x3B;
    goto L_13130c;
L_131288:
    call.r(v0) = 0x3B;
    if (call.r(a2) != call.r(v0))
    {
        call.r(v0) = 0x3C;
        goto L_1312a8;
    }
    call.r(v1) = call.load<uint8_t>(call.w(a1));
    call.r(v0) = 0x14;
    call.r(v1) = call.r(v1) ^ 0x1u;
    if (call.r(v1) != 0)
        call.r(v0) = call.r(a2);
    goto L_13130c;
L_1312a8:
    {
        const bool c = call.r(a0) == call.r(v0);
        call.r(v0) = 0x57;
        if (c)
            goto L_1312c8;
    }
    {
        const bool c = call.r(a2) != call.r(v0);
        call.r(v0) = 0x2E;
        if (c)
            goto L_1312d0;
    }
    call.r(v1) = call.load<uint8_t>(call.w(a1));
    call.r(v0) = 1;
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(v0) = 0x2E;
        if (c)
            goto L_1312d0;
    }
L_1312c8:
    call.r(v0) = 0x57;
    goto L_13130c;
L_1312d0:
    if (call.r(a0) == call.r(v0))
    {
        c008_loadQ(call, s0, 0x10);
        goto L_131310;
    }
    call.r(v0) = 0x2F;
    if (call.r(a0) == call.r(v0))
    {
        c008_loadQ(call, s0, 0x10);
        goto L_131310;
    }
    if (call.r(a2) != call.r(v0))
    {
        call.r(v1) = c008_lw(call, call.w(s0) + 0xACCu);
        goto L_131300;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x1212a0, 0x1312f4))
        return;
L_1312f4:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x14;
        if (c)
            goto L_13130c;
    }
    call.r(v1) = c008_lw(call, call.w(s0) + 0xACCu);
L_131300:
    call.r(v0) = 0x15;
    call.r(v1) = call.r(v1) ^ 0x41u;
    if (call.r(v1) != 0)
        call.r(v0) = 0;
L_13130c:
    c008_loadQ(call, s0, 0x10);
L_131310:
    c008_loadD(call, ra, 0);
    c008_shrink(call, 0x20);
}
TTA_RESUMES(0x131230, 0x1312f4);

// When fn_131a78 allows it, picks the object's target (fn_1b4da8 / fn_1b4c70 over its +0xB30 list from its position)
// and copies that entry's point (+0x20, entries 0x30 bytes) to the stack for fn_131c48 with a1's +4 value, then
// fn_1309e0; else fn_1300b0 and fn_131b60 decide between fn_1309e0, fn_12e4f0 (code 0xD) or 0.
TTA_ROUTINE(0x131320, "fn_131320", calls, v0)
{
    switch (call.from)
    {
    case 0x131344: goto L_131344;
    case 0x131368: goto L_131368;
    case 0x131374: goto L_131374;
    case 0x1313b4: goto L_1313b4;
    case 0x1313c4: goto L_1313c4;
    case 0x1313d4: goto L_1313d4;
    case 0x13142c: goto L_13142c;
    case 0x13143c: goto L_13143c;
    default: break;
    }
    c008_grow(call, 0x60);
    c008_saveQ(call, s2, 0x30);
    c008_saveQ(call, s3, 0x20);
    call.r(s2) = call.r(a0);
    c008_saveQ(call, s0, 0x50);
    c008_saveQ(call, s1, 0x40);
    c008_saveD(call, ra, 0x10);
    call.r(s3) = call.r(a1);
    if (call.callGuest(8, 0x131a78, 0x131344))
        return;
L_131344:
    {
        const bool c = call.r(v0) == 0;
        call.r(s0) = Call::sx(call.w(s2) + 0xB30u);
        if (c)
            goto L_1313bc;
    }
    call.r(s1) = Call::sx(call.w(s2) + 0x40u);
    call.fbits(12) = 0;
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s1);
    call.r(a2) = 0;
    call.r(a3) = 0;
    if (call.callGuest(8, 0x1b4da8, 0x131368))
        return;
L_131368:
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s1);
    if (call.callGuest(8, 0x1b4c70, 0x131374))
        return;
L_131374:
    call.r(a0) = call.r(v0);
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    {
        const bool c = call.r(a0) == call.r(v0);
        call.r(v0) = 0x30;
        if (c)
            goto L_1313bc;
    }
    call.r(v1) = c008_lw(call, call.w(s2) + 0xB30u);
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v0));
    call.ctx->r[a0] = bozo::mmi::por(call.ctx->r[0], call.ctx->r[0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->r[a0]);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + 0x20u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->r[t0]);
    call.fbits(12) = call.load<uint32_t>(call.w(s3) + 0x4u);
    call.r(a0) = call.r(s2);
    call.r(a1) = call.r(sp);
    if (call.callGuest(8, 0x131c48, 0x1313b4))
        return;
L_1313b4:
    goto L_131434;
L_1313bc:
    call.r(a0) = c008_lw(call, call.w(s2) + 0xAC4u);
    if (call.callGuest(8, 0x1300b0, 0x1313c4))
        return;
L_1313c4:
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_131444;
    }
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x131b60, 0x1313d4))
        return;
L_1313d4:
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(s2) + 0x154u);
        if (c)
            goto L_131434;
    }
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = 0;
        if (c)
            goto L_131404;
    }
    call.r(a0) = c008_lw(call, call.w(s2) + 0x154u);
    if (call.r(a0) == 0)
        goto L_131404;
    call.r(v1) = c008_lw(call, call.w(v0) + 0x4u);
    call.r(v0) = c008_lw(call, call.w(a0) + 0x80u);
    call.r(v0) = call.r(v0) ^ call.r(v1);
    call.r(v1) = 0;
    if (call.r(v0) == 0)
        call.r(v1) = call.r(a0);
L_131404:
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 0xD;
        if (c)
            goto L_131444;
    }
    call.r(v0) = c008_lw(call, call.w(s2) + 0xC18u);
    call.r(v0) = Call::sx(call.w(v0) >> 6);
    call.r(v0) = call.r(v0) & 0x1u;
    call.r(v0) = call.r(v0) ^ 0x1u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0xD;
        if (c)
            goto L_131444;
    }
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x12e4f0, 0x13142c))
        return;
L_13142c:
    call.r(v0) = 0xD;
    goto L_131444;
L_131434:
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x1309e0, 0x13143c))
        return;
L_13143c:
    c008_loadQ(call, s0, 0x50);
    goto L_131448;
L_131444:
    c008_loadQ(call, s0, 0x50);
L_131448:
    c008_loadQ(call, s1, 0x40);
    c008_loadQ(call, s2, 0x30);
    c008_loadQ(call, s3, 0x20);
    c008_loadD(call, ra, 0x10);
    c008_shrink(call, 0x60);
}
TTA_RESUMES(0x131320, 0x131344, 0x131368, 0x131374, 0x1313b4, 0x1313c4, 0x1313d4, 0x13142c, 0x13143c);

// The object's state step: the first of fn_1310a0, fn_131230, fn_131118, fn_131468 (unless its kind is 0xD or 8) to
// give a code, else fn_1307e0 when +0xAA4 bit 20 is set, else fn_131460; when the player (fn_15c030) is the object and
// fn_15bf38 allows it, a1 + 0x10 = its position + fn_15bfb8's vector times 10 (fn_15c018 to its +0x644), code 0x6D;
// otherwise fn_131320, then fn_1316a8.
TTA_ROUTINE(0x131510, "fn_131510", calls, v0)
{
    switch (call.from)
    {
    case 0x131530: goto L_131530;
    case 0x131544: goto L_131544;
    case 0x131558: goto L_131558;
    case 0x131580: goto L_131580;
    case 0x1315a4: goto L_1315a4;
    case 0x1315b4: goto L_1315b4;
    case 0x1315c4: goto L_1315c4;
    case 0x1315d8: goto L_1315d8;
    case 0x1315e8: goto L_1315e8;
    case 0x1315f0: goto L_1315f0;
    case 0x131638: goto L_131638;
    case 0x131650: goto L_131650;
    default: break;
    }
    c008_grow(call, 0x50);
    c008_saveQ(call, s0, 0x40);
    c008_saveQ(call, s2, 0x20);
    call.r(s0) = call.r(a0);
    c008_saveQ(call, s1, 0x30);
    c008_saveD(call, ra, 0x10);
    call.r(s2) = call.r(a1);
    if (call.callGuest(8, 0x1310a0, 0x131530))
        return;
L_131530:
    if (call.r(v0) != 0)
    {
        c008_loadQ(call, s0, 0x40);
        goto L_131654;
    }
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s2);
    if (call.callGuest(8, 0x131230, 0x131544))
        return;
L_131544:
    if (call.r(v0) != 0)
    {
        c008_loadQ(call, s0, 0x40);
        goto L_131654;
    }
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s2);
    if (call.callGuest(8, 0x131118, 0x131558))
        return;
L_131558:
    if (call.r(v0) != 0)
    {
        c008_loadQ(call, s0, 0x40);
        goto L_131654;
    }
    call.r(v1) = c008_lh(call, call.w(s0) + 0x88u);
    call.r(v0) = 0xD;
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(v0) = 8;
        if (c)
            goto L_131588;
    }
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_131588;
    }
    call.r(a1) = call.r(s2);
    if (call.callGuest(8, 0x131468, 0x131580))
        return;
L_131580:
    if (call.r(v0) != 0)
    {
        c008_loadQ(call, s0, 0x40);
        goto L_131654;
    }
L_131588:
    call.r(v0) = c008_lw(call, call.w(s0) + 0xAA4u);
    call.r(v0) = Call::sx(call.w(v0) >> 20);
    call.r(v0) = call.r(v0) & 0x1u;
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_1315ac;
    }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x1307e0, 0x1315a4))
        return;
L_1315a4:
    c008_loadQ(call, s0, 0x40);
    goto L_131654;
L_1315ac:
    call.r(a1) = call.r(s2);
    if (call.callGuest(8, 0x131460, 0x1315b4))
        return;
L_1315b4:
    if (call.r(v0) != 0)
    {
        c008_loadQ(call, s0, 0x40);
        goto L_131654;
    }
    if (call.callGuest(8, 0x15c030, 0x1315c4))
        return;
L_1315c4:
    call.r(s1) = call.r(v0);
    {
        const bool c = call.r(s1) != call.r(s0);
        call.r(a0) = call.r(s0);
        if (c)
            goto L_131630;
    }
    if (call.callGuest(8, 0x15bf38, 0x1315d8))
        return;
L_1315d8:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s0);
        if (c)
            goto L_131630;
    }
    call.r(a0) = call.r(sp);
    if (call.callGuest(8, 0x15bfb8, 0x1315e8))
        return;
L_1315e8:
    if (call.callGuest(8, 0x15c018, 0x1315f0))
        return;
L_1315f0:
    call.store<uint32_t>(call.w(s1) + 0x644u, call.fbits(0));
    call.r(at) = 0x41200000; // 10.0
    call.fbits(0) = call.w(at);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[9]);
    call.r(t0) = Call::sx(call.fbits(0));
    std::memcpy(&call.ctx->vu0_vf[11], &call.ctx->r[t0], 16);
    bozo::vu0::mul(call.ctx, call.ctx->vu0_vf[12], call.ctx->vu0_vf[9], bozo::vu0::bc(call.ctx->vu0_vf[11], 0), 15);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[12]);
    call.r(v1) = Call::sx(call.w(s1) + 0x40u);
    call.r(v0) = Call::sx(call.w(s2) + 0x10u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->vu0_vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &call.ctx->vu0_vf[10]);
    bozo::vu0::add(call.ctx, call.ctx->vu0_vf[10], call.ctx->vu0_vf[9], call.ctx->vu0_vf[10], 15);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->vu0_vf[10]);
    call.r(v0) = 0x6D;
    goto L_131650;
L_131630:
    call.r(a1) = call.r(s2);
    if (call.callGuest(8, 0x131320, 0x131638))
        return;
L_131638:
    if (call.r(v0) != 0)
    {
        c008_loadQ(call, s0, 0x40);
        goto L_131654;
    }
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s2);
    call.r(a2) = call.r(s1);
    if (call.callGuest(8, 0x1316a8, 0x131650))
        return;
L_131650:
    c008_loadQ(call, s0, 0x40);
L_131654:
    c008_loadQ(call, s1, 0x30);
    c008_loadQ(call, s2, 0x20);
    c008_loadD(call, ra, 0x10);
    c008_shrink(call, 0x50);
}
TTA_RESUMES(0x131510, 0x131530, 0x131544, 0x131558, 0x131580, 0x1315a4, 0x1315b4, 0x1315c4, 0x1315d8, 0x1315e8,
            0x1315f0, 0x131638, 0x131650);

// Whether the object may act (1) or not (0): not when fn_1300b0 accepts its +0xAC4 code; else by its +0xC0C target
// (-1: +0xC18 bit 0 and, with a matching kind-1 record, bit 4; otherwise, with one, +0xC18 bit 3 clear).
TTA_ROUTINE(0x131a78, "fn_131a78", calls, v0)
{
    switch (call.from)
    {
    case 0x131a90: goto L_131a90;
    default: break;
    }
    c008_grow(call, 0x20);
    c008_saveQ(call, s0, 0x10);
    c008_saveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    call.r(a0) = c008_lw(call, call.w(s0) + 0xAC4u);
    if (call.callGuest(8, 0x1300b0, 0x131a90))
        return;
L_131a90:
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0;
        if (c)
            goto L_131b4c;
    }
    call.r(v1) = c008_lw(call, call.w(s0) + 0xC0Cu);
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    {
        const bool c = call.r(v1) == call.r(v0);
        call.r(v0) = Call::sx(call.w(s0) + 0x154u);
        if (c)
            goto L_131aec;
    }
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = 0;
        if (c)
            goto L_131ad0;
    }
    call.r(a0) = c008_lw(call, call.w(s0) + 0x154u);
    if (call.r(a0) == 0)
        goto L_131ad0;
    call.r(v1) = c008_lw(call, call.w(v0) + 0x4u);
    call.r(v0) = c008_lw(call, call.w(a0) + 0x80u);
    call.r(v0) = call.r(v0) ^ call.r(v1);
    call.r(v1) = 0;
    if (call.r(v0) == 0)
        call.r(v1) = call.r(a0);
L_131ad0:
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_131b40;
    }
    call.r(v1) = c008_lw(call, call.w(s0) + 0xC18u);
    call.r(v1) = Call::sx(call.w(v1) >> 3);
    call.r(v1) = call.r(v1) & 0x1u;
    call.r(v1) = call.r(v1) ^ 0x1u;
    goto L_131b38;
L_131aec:
    call.r(v0) = c008_lw(call, call.w(s0) + 0xC18u);
    call.r(a1) = call.r(v0);
    call.r(v0) = call.r(v0) & 0x1u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(s0) + 0x154u);
        if (c)
            goto L_131b48;
    }
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = 0;
        if (c)
            goto L_131b28;
    }
    call.r(a0) = c008_lw(call, call.w(s0) + 0x154u);
    if (call.r(a0) == 0)
        goto L_131b28;
    call.r(v1) = c008_lw(call, call.w(v0) + 0x4u);
    call.r(v0) = c008_lw(call, call.w(a0) + 0x80u);
    call.r(v0) = call.r(v0) ^ call.r(v1);
    call.r(v1) = 0;
    if (call.r(v0) == 0)
        call.r(v1) = call.r(a0);
L_131b28:
    {
        const bool c = call.r(v1) == 0;
        call.r(v1) = Call::sx(call.w(a1) >> 4);
        if (c)
            goto L_131b40;
    }
    call.r(v0) = 0;
    call.r(v1) = call.r(v1) & 0x1u;
L_131b38:
    {
        const bool c = call.r(v1) != 0;
        c008_loadQ(call, s0, 0x10);
        if (c)
            goto L_131b50;
    }
L_131b40:
    call.r(v0) = 1;
    goto L_131b4c;
L_131b48:
    call.r(v0) = 0;
L_131b4c:
    c008_loadQ(call, s0, 0x10);
L_131b50:
    c008_loadD(call, ra, 0);
    c008_shrink(call, 0x20);
}
TTA_RESUMES(0x131a78, 0x131a90);
