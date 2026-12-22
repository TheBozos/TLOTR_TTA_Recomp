// Routines that call others, batch c007 (decomp/README.md, "Next"). Same rules as calls.cpp: the frame is written as the
// original writes it (sq/lq for the saved s-registers, sd/ld for ra, swc1/lwc1 for f20), every call is a callGuest whose
// return address is a label (TTA_RESUMES) where the routine picks up again from the registers and the frame alone.
// Written close to the original's instruction order (its branches as gotos, delay slots where they run); the FPU and
// VU0 work goes through the engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped:
// - 0x1300b0: dispatches through a jump table (a jump through a register).
// - 0x130128: dispatches through a jump table (a jump through a register).
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, s0 = 16, s1 = 17,
                  s2 = 18, s3 = 19, s4 = 20, s5 = 21, sp = 29, ra = 31;
    inline int64_t c007_sgn(uint64_t v) { return static_cast<int64_t>(v); }

    // addiu sp, sp, -size / addiu sp, sp, size
    inline void c007_grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c007_shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c007_saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c007_loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits of the register.
    inline void c007_saveQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(tta::decomp::at(call.ram, call.sp() + offset, 16), &call.ctx->r[reg], 16);
    }
    inline void c007_loadQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(&call.ctx->r[reg], tta::decomp::at(call.ram, call.sp() + offset, 16), 16);
    }
    // lw / lh / lb into a 64-bit register (sign-extended).
    inline uint64_t c007_lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
    inline uint64_t c007_lh(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(call.load<uint16_t>(address))));
    }
    inline uint64_t c007_lb(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>(address))));
    }
}

// A game-state step: when fn_15bf00 reports state 2, either (fn_1e0e48 set) clears the flag at 0x35AB5C after calling
// the 0x3B3750 object's +0x20 method, or walks the list at 0x35AB58 (fn_125450 on each node against fn_15c030's
// record, until one answers 2), opens the 0xAF0 panel once (fn_1aec98, flag 0x35AB5D), runs fn_12d208 and fn_196eb8 on
// the record, and when fn_15bf00 still says 2, stores the new flag at 0x35AB5C, calling the object's +0x18 (set) or
// +0x20 (cleared) method on a change.
TTA_ROUTINE(0x126718, "fn_126718", calls, none)
{
    switch (call.from)
    {
    case 0x126738: goto L_126738;
    case 0x12674c: goto L_12674c;
    case 0x12677c: goto L_12677c;
    case 0x126798: goto L_126798;
    case 0x1267a0: goto L_1267a0;
    case 0x1267b4: goto L_1267b4;
    case 0x1267ec: goto L_1267ec;
    case 0x1267fc: goto L_1267fc;
    case 0x126808: goto L_126808;
    case 0x126810: goto L_126810;
    case 0x126850: goto L_126850;
    case 0x126874: goto L_126874;
    default: break;
    }
    c007_grow(call, 0x50);
    c007_saveQ(call, s0, 0x40);
    c007_saveQ(call, s1, 0x30);
    c007_saveQ(call, s2, 0x20);
    c007_saveQ(call, s3, 0x10);
    c007_saveD(call, ra, 0);
    if (call.callGuest(8, 0x15bf00, 0x126738))
        return;
L_126738:;
    call.r(v1) = 2;
    { const bool c = call.r(v0) != call.r(v1); c007_loadQ(call, s0, 0x40); if (c) { goto L_126878; } }
    if (call.callGuest(8, 0x1e0e48, 0x12674c))
        return;
L_12674c:;
    { const bool c = call.r(v0) == 0; call.r(s0) = 0x360000ull; if (c) { goto L_126784; } }
    call.r(v0) = call.load<uint8_t>(call.w(s0) + 0xffffab5cu);
    if (call.r(v0) == 0)
    {
        c007_loadQ(call, s0, 0x40);
        goto L_126878;
    }
    call.r(a0) = 0x3b0000ull;
    call.r(v0) = c007_lw(call, call.w(a0) + 0x3750u);
    call.r(a0) = Call::sx(call.w(a0) + 0x3750u);
    call.r(v1) = c007_lh(call, call.w(v0) + 0x20u);
    call.r(a1) = c007_lw(call, call.w(v0) + 0x24u);
    {
        const uint32_t target = call.w(a1);
        call.r(a0) = Call::sx(call.w(v1) + call.w(a0));
        if (call.callGuest(8, target, 0x12677c))
            return;
    }
L_12677c:;
    call.store<uint8_t>(call.w(s0) + 0xffffab5cu, 0);
    goto L_126874;
L_126784:;
    call.r(v0) = 0x360000ull;
    call.r(s1) = 0;
    call.r(s0) = c007_lw(call, call.w(v0) + 0xffffab58u);
    call.r(s3) = 2;
    if (call.callGuest(8, 0x15c030, 0x126798))
        return;
L_126798:;
    call.r(s2) = call.r(v0);
L_1267a0:;
    { const bool c = call.r(s0) == 0; call.r(a0) = call.r(s2); if (c) { goto L_1267f4; } }
    call.r(a0) = c007_lw(call, call.w(s0) + 0x8u);
    call.r(a1) = call.r(s2);
    if (call.callGuest(8, 0x125450, 0x1267b4))
        return;
L_1267b4:;
    if (call.r(v0) != call.r(s3))
    {
        call.r(s0) = c007_lw(call, call.w(s0) + 0x4u);
        if (call.checkpoint(32, 0x1267a0))
            return;
        goto L_1267a0;
    }
    call.r(s0) = 0x360000ull;
    call.r(v0) = call.load<uint8_t>(call.w(s0) + 0xffffab5du);
    { const bool c = call.r(v0) != 0; call.r(s1) = 1; if (c) { goto L_1267f0; } }
    call.r(a0) = 0xaf0;
    call.r(a1) = 0x10;
    call.r(a2) = 0xe;
    call.r(a3) = 0;
    call.r(t0) = 0;
    call.r(t1) = ~0ull;
    call.r(t2) = ~0ull;
    if (call.callGuest(8, 0x1aec98, 0x1267ec))
        return;
L_1267ec:;
    call.store<uint8_t>(call.w(s0) + 0xffffab5du, static_cast<uint8_t>(call.w(s1)));
L_1267f0:;
    call.r(a0) = call.r(s2);
L_1267f4:;
    call.r(s0) = 1;
    if (call.callGuest(8, 0x12d208, 0x1267fc))
        return;
L_1267fc:;
    if (call.r(v0) != 0)
        call.r(s1) = call.r(s0);
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x196eb8, 0x126808))
        return;
L_126808:;
    if (call.r(v0) != 0)
        call.r(s1) = call.r(s0);
    if (call.callGuest(8, 0x15bf00, 0x126810))
        return;
L_126810:;
    call.r(v1) = 2;
    if (call.r(v0) != call.r(v1))
    {
        c007_loadQ(call, s0, 0x40);
        goto L_126878;
    }
    call.r(v1) = 0x360000ull;
    call.r(v0) = call.load<uint8_t>(call.w(v1) + 0xffffab5cu);
    { const bool c = call.r(s1) == call.r(v0); call.r(v0) = call.r(s1) & 0xffull; if (c) { goto L_126874; } }
    {
        const bool c = call.r(v0) == 0;
        call.store<uint8_t>(call.w(v1) + 0xffffab5cu, static_cast<uint8_t>(call.w(s1)));
        if (c) { goto L_126858; }
    }
    call.r(a0) = 0x3b0000ull;
    call.r(v0) = c007_lw(call, call.w(a0) + 0x3750u);
    call.r(a0) = Call::sx(call.w(a0) + 0x3750u);
    call.r(v1) = c007_lh(call, call.w(v0) + 0x18u);
    call.r(a1) = c007_lw(call, call.w(v0) + 0x1cu);
    {
        const uint32_t target = call.w(a1);
        call.r(a0) = Call::sx(call.w(v1) + call.w(a0));
        if (call.callGuest(8, target, 0x126850))
            return;
    }
L_126850:;
    c007_loadQ(call, s0, 0x40);
    goto L_126878;
L_126858:;
    call.r(a0) = 0x3b0000ull;
    call.r(v0) = c007_lw(call, call.w(a0) + 0x3750u);
    call.r(a0) = Call::sx(call.w(a0) + 0x3750u);
    call.r(v1) = c007_lh(call, call.w(v0) + 0x20u);
    call.r(a1) = c007_lw(call, call.w(v0) + 0x24u);
    {
        const uint32_t target = call.w(a1);
        call.r(a0) = Call::sx(call.w(v1) + call.w(a0));
        if (call.callGuest(8, target, 0x126874))
            return;
    }
L_126874:;
    c007_loadQ(call, s0, 0x40);
L_126878:;
    c007_loadQ(call, s1, 0x30);
    c007_loadQ(call, s2, 0x20);
    c007_loadQ(call, s3, 0x10);
    c007_loadD(call, ra, 0);
    c007_shrink(call, 0x50);
}
TTA_RESUMES(0x126718, 0x126738, 0x12674c, 0x12677c, 0x126798, 0x1267a0, 0x1267b4, 0x1267ec, 0x1267fc, 0x126808,
            0x126810, 0x126850, 0x126874);

// Releases the object held at *a0 (fn_127db0, then *a0 = 0) once its +0x88 count has reached its +0x40 limit and,
// when its +0x84 flag is set, its +0x80 word is clear.
TTA_ROUTINE(0x128a18, "fn_128a18", calls, none)
{
    switch (call.from)
    {
    case 0x128a68: goto L_128a68;
    default: break;
    }
    c007_grow(call, 0x20);
    c007_saveQ(call, s0, 0x10);
    c007_saveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    call.r(a0) = c007_lw(call, call.w(s0));
    if (call.r(a0) == 0)
    {
        c007_loadQ(call, s0, 0x10);
        goto L_128a70;
    }
    call.r(v0) = c007_lw(call, call.w(a0) + 0x88u);
    call.r(v1) = c007_lw(call, call.w(a0) + 0x40u);
    call.r(v0) = c007_sgn(call.r(v0)) < c007_sgn(call.r(v1)) ? 1u : 0u;
    if (call.r(v0) != 0)
    {
        c007_loadQ(call, s0, 0x10);
        goto L_128a70;
    }
    call.r(v0) = c007_lw(call, call.w(a0) + 0x84u);
    if (call.r(v0) == 0)
        goto L_128a60;
    call.r(v0) = c007_lw(call, call.w(a0) + 0x80u);
    if (call.r(v0) != 0)
    {
        c007_loadQ(call, s0, 0x10);
        goto L_128a70;
    }
L_128a60:;
    if (call.callGuest(8, 0x127db0, 0x128a68))
        return;
L_128a68:;
    call.store<uint32_t>(call.w(s0), 0);
    c007_loadQ(call, s0, 0x10);
L_128a70:;
    c007_loadD(call, ra, 0);
    c007_shrink(call, 0x20);
}
TTA_RESUMES(0x128a18, 0x128a68);

// By the object's state (+0x154): in state 1 or 3, when its +0x74 record is of kind 1, asks fn_137220(record word,
// f12) and on yes runs fn_12cc20(object, 0 or 2, 1); then (states 1-3 and the rest alike) fn_11b1e8(object, f12).
TTA_ROUTINE(0x12cd20, "fn_12cd20", calls, v0)
{
    switch (call.from)
    {
    case 0x12cd90: goto L_12cd90;
    case 0x12cdb0: goto L_12cdb0;
    case 0x12cdd8: goto L_12cdd8;
    case 0x12cdf8: goto L_12cdf8;
    case 0x12ce04: goto L_12ce04;
    default: break;
    }
    c007_grow(call, 0x30);
    c007_saveQ(call, s0, 0x10);
    call.store<uint32_t>(call.sp() + 0x20u, call.fbits(20));
    call.r(s0) = call.r(a0);
    c007_saveD(call, ra, 0);
    call.r(a0) = 1;
    call.r(v1) = c007_lw(call, call.w(s0) + 0x154u);
    { const bool c = call.r(v1) == call.r(a0); call.fbits(20) = call.fbits(12); if (c) { goto L_12cd6c; } }
    call.r(v0) = c007_sgn(call.r(v1)) < 2 ? 1u : 0u;
    if (call.r(v0) != 0)
    {
        call.r(a0) = call.r(s0);
        goto L_12cdfc;
    }
    call.r(v0) = 2;
    { const bool c = call.r(v1) == call.r(v0); call.r(v0) = 3; if (c) { goto L_12cdf8; } }
    if (call.r(v1) == call.r(v0))
    {
        call.r(v1) = c007_lw(call, call.w(s0) + 0x74u);
        goto L_12cdb8;
    }
    call.r(a0) = call.r(s0);
    goto L_12cdfc;
L_12cd6c:;
    call.r(v1) = c007_lw(call, call.w(s0) + 0x74u);
    { const bool c = call.r(v1) == 0; call.r(v0) = 1; if (c) { goto L_12cd98; } }
    call.r(v0) = c007_lb(call, call.w(v1));
    { const bool c = call.r(v0) != call.r(a0); call.r(v0) = 1; if (c) { goto L_12cd98; } }
    call.r(a0) = c007_lw(call, call.w(v1) + 0x4u);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x137220, 0x12cd90))
        return;
L_12cd90:;
    call.r(v0) = call.r(v0) & 0xffull;
    goto L_12cd9c;
L_12cd98:;
    call.r(v0) = call.r(v0) & 0xffull;
L_12cd9c:;
    { const bool c = call.r(v0) == 0; call.r(a0) = call.r(s0); if (c) { goto L_12cdf8; } }
    call.r(a1) = 0;
    call.r(a2) = 1;
    if (call.callGuest(8, 0x12cc20, 0x12cdb0))
        return;
L_12cdb0:;
    call.r(a0) = call.r(s0);
    goto L_12cdfc;
L_12cdb8:;
    { const bool c = call.r(v1) == 0; call.r(v0) = 1; if (c) { goto L_12cde0; } }
    call.r(v0) = c007_lb(call, call.w(v1));
    { const bool c = call.r(v0) != call.r(a0); call.r(v0) = 1; if (c) { goto L_12cde0; } }
    call.r(a0) = c007_lw(call, call.w(v1) + 0x4u);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x137220, 0x12cdd8))
        return;
L_12cdd8:;
    call.r(v0) = call.r(v0) & 0xffull;
    goto L_12cde4;
L_12cde0:;
    call.r(v0) = call.r(v0) & 0xffull;
L_12cde4:;
    { const bool c = call.r(v0) == 0; call.r(a0) = call.r(s0); if (c) { goto L_12cdf8; } }
    call.r(a1) = 2;
    call.r(a2) = 1;
    if (call.callGuest(8, 0x12cc20, 0x12cdf8))
        return;
L_12cdf8:;
    call.r(a0) = call.r(s0);
L_12cdfc:;
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x11b1e8, 0x12ce04))
        return;
L_12ce04:;
    c007_loadQ(call, s0, 0x10);
    c007_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x20u);
    c007_shrink(call, 0x30);
}
TTA_RESUMES(0x12cd20, 0x12cd90, 0x12cdb0, 0x12cdd8, 0x12cdf8, 0x12ce04);

// Whether object a0 (its +0x15C flag set, in state 2) is within 3 units (squared distance under 9) of a1's position;
// when so, asks fn_15c160's object (its +0x80 method), fn_1658f8(13, that) and the 0x3B3750 object's +0x38 method, and
// on yes runs fn_12cc20(a0, 1, 1). Returns 1 when within reach, else 0.
TTA_ROUTINE(0x12d110, "fn_12d110", calls, v0)
{
    switch (call.from)
    {
    case 0x12d194: goto L_12d194;
    case 0x12d1a8: goto L_12d1a8;
    case 0x12d1b4: goto L_12d1b4;
    case 0x12d1d4: goto L_12d1d4;
    case 0x12d1e8: goto L_12d1e8;
    default: break;
    }
    c007_grow(call, 0x20);
    c007_saveQ(call, s0, 0x10);
    call.r(s0) = call.r(a0);
    { const bool c = call.r(s0) == 0; c007_saveD(call, ra, 0); if (c) { goto L_12d1f0; } }
    { const bool c = call.r(a1) == 0; call.r(v0) = 0; if (c) { goto L_12d1f4; } }
    call.r(v0) = call.load<uint8_t>(call.w(s0) + 0x15cu);
    { const bool c = call.r(v0) == 0; call.r(v1) = Call::sx(call.w(a1) + 0x40u); if (c) { goto L_12d1f0; } }
    call.r(v0) = Call::sx(call.w(s0) + 0x40u);
    {
        // The squared distance (x, y, z) between the two positions (+0x40).
        auto &vf = call.ctx->vu0_vf;
        bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[9]);
        bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[10]);
        bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
        bozo::vu0::sub(call.ctx, vf[10], vf[10], vf[9], 14);
        bozo::vu0::mul(call.ctx, vf[10], vf[10], vf[10], 14);
        bozo::vu0::add(call.ctx, call.ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
        bozo::vu0::madd(call.ctx, vf[10], call.ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[10], 2), 8);
        std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    }
    call.fbits(1) = call.w(t0);
    call.r(a0) = c007_lw(call, call.w(s0) + 0x154u);
    call.r(v0) = 2;
    { const bool c = call.r(a0) != call.r(v0); call.r(v0) = 0; if (c) { goto L_12d1f4; } }
    call.r(at) = 0x41100000ull; // 9.0f
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    if (!bozo::fcond(call.ctx))
    {
        c007_loadQ(call, s0, 0x10);
        goto L_12d1f8;
    }
    if (call.callGuest(8, 0x15c160, 0x12d194))
        return;
L_12d194:;
    call.r(v1) = c007_lw(call, call.w(v0));
    call.r(a0) = c007_lh(call, call.w(v1) + 0x80u);
    call.r(a1) = c007_lw(call, call.w(v1) + 0x84u);
    {
        const uint32_t target = call.w(a1);
        call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
        if (call.callGuest(8, target, 0x12d1a8))
            return;
    }
L_12d1a8:;
    call.r(a1) = call.r(v0);
    call.r(a0) = 0xd;
    if (call.callGuest(8, 0x1658f8, 0x12d1b4))
        return;
L_12d1b4:;
    { const bool c = call.r(v0) == 0; call.r(a0) = 0x3b0000ull; if (c) { goto L_12d1e8; } }
    call.r(v1) = c007_lw(call, call.w(a0) + 0x3750u);
    call.r(a0) = Call::sx(call.w(a0) + 0x3750u);
    call.r(a1) = c007_lh(call, call.w(v1) + 0x38u);
    call.r(v0) = c007_lw(call, call.w(v1) + 0x3cu);
    {
        const uint32_t target = call.w(v0);
        call.r(a0) = Call::sx(call.w(a1) + call.w(a0));
        if (call.callGuest(8, target, 0x12d1d4))
            return;
    }
L_12d1d4:;
    { const bool c = call.r(v0) == 0; call.r(a0) = call.r(s0); if (c) { goto L_12d1e8; } }
    call.r(a1) = 1;
    call.r(a2) = 1;
    if (call.callGuest(8, 0x12cc20, 0x12d1e8))
        return;
L_12d1e8:;
    call.r(v0) = 1;
    goto L_12d1f4;
L_12d1f0:;
    call.r(v0) = 0;
L_12d1f4:;
    c007_loadQ(call, s0, 0x10);
L_12d1f8:;
    c007_loadD(call, ra, 0);
    c007_shrink(call, 0x20);
}
TTA_RESUMES(0x12d110, 0x12d194, 0x12d1a8, 0x12d1b4, 0x12d1d4, 0x12d1e8);

// fn_12d110(node object, a0) over the list at 0x35AC3C until one answers yes (1); 0 when none does or a0 is null.
TTA_ROUTINE(0x12d208, "fn_12d208", calls, v0)
{
    switch (call.from)
    {
    case 0x12d240: goto L_12d240;
    case 0x12d248: goto L_12d248;
    default: break;
    }
    c007_grow(call, 0x30);
    c007_saveQ(call, s1, 0x10);
    c007_saveQ(call, s0, 0x20);
    call.r(s1) = call.r(a0);
    { const bool c = call.r(s1) == 0; c007_saveD(call, ra, 0); if (c) { goto L_12d268; } }
    call.r(v0) = 0x360000ull;
    call.r(v0) = c007_lw(call, call.w(v0) + 0xffffac3cu);
    { const bool c = call.r(v0) == 0; call.r(s0) = call.r(v0); if (c) { goto L_12d268; } }
    call.r(v0) = c007_lw(call, call.w(s0) + 0x8u);
    { const bool c = call.r(v0) == 0; call.r(v0) = 0; if (c) { goto L_12d26c; } }
    call.r(a0) = c007_lw(call, call.w(s0) + 0x8u);
L_12d240:;
    call.r(a1) = call.r(s1);
    if (call.callGuest(8, 0x12d110, 0x12d248))
        return;
L_12d248:;
    { const bool c = call.r(v0) != 0; call.r(v0) = 1; if (c) { goto L_12d26c; } }
    call.r(s0) = c007_lw(call, call.w(s0) + 0x4u);
    { const bool c = call.r(s0) == 0; call.r(v0) = 0; if (c) { goto L_12d26c; } }
    call.r(v0) = c007_lw(call, call.w(s0) + 0x8u);
    if (call.r(v0) != 0)
    {
        call.r(a0) = c007_lw(call, call.w(s0) + 0x8u);
        if (call.checkpoint(32, 0x12d240))
            return;
        goto L_12d240;
    }
L_12d268:;
    call.r(v0) = 0;
L_12d26c:;
    c007_loadQ(call, s0, 0x20);
    c007_loadQ(call, s1, 0x10);
    c007_loadD(call, ra, 0);
    c007_shrink(call, 0x30);
}
TTA_RESUMES(0x12d208, 0x12d240, 0x12d248);

// The heading of the vector at a0 in its x-z plane: atan2(x, z) through fn_1ba0f0 (atan of f12 = x / z, put in the
// right quadrant with +-pi), +-pi/2 when z is 0, and 0 for a vector shorter than 0.01 in x and z.
TTA_ROUTINE(0x12e290, "fn_12e290", calls, f0)
{
    switch (call.from)
    {
    case 0x12e35c: goto L_12e35c;
    case 0x12e378: goto L_12e378;
    case 0x12e394: goto L_12e394;
    default: break;
    }
    c007_grow(call, 0x10);
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    c007_saveD(call, ra, 0);
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    call.r(at) = 0x3c23d70aull; // 0.01f
    call.fbits(1) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
    {
        call.fbits(12) = call.load<uint32_t>(call.w(a0) + 0x8u);
        goto L_12e2e8;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x8u);
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); c007_loadD(call, ra, 0); if (c) { goto L_12e2e4; } }
    call.fbits(0) = 0;
    goto L_12e398;
L_12e2e4:;
    call.fbits(12) = call.load<uint32_t>(call.w(a0) + 0x8u);
L_12e2e8:;
    call.fbits(1) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(12), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); call.fbits(0) = call.load<uint32_t>(call.w(a0)); if (c) { goto L_12e32c; } }
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    call.r(at) = 0x3fc90fdbull; // pi / 2
    call.fbits(0) = call.w(at);
    { const bool c = !bozo::fcond(call.ctx); c007_loadD(call, ra, 0); if (c) { goto L_12e394; } }
    call.r(at) = 0xffffffffbfc90fdbull; // -pi / 2
    call.fbits(0) = call.w(at);
    goto L_12e398;
L_12e32c:;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(1)));
    call.fbits(12) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(12));
    if (!bozo::fcond(call.ctx))
        goto L_12e38c;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
        goto L_12e370;
    if (call.callGuest(8, 0x1ba0f0, 0x12e35c))
        return;
L_12e35c:;
    call.r(at) = 0x40490fdbull; // pi
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(1));
    goto L_12e394;
L_12e370:;
    if (call.callGuest(8, 0x1ba0f0, 0x12e378))
        return;
L_12e378:;
    call.r(at) = 0x40490fdbull; // pi
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    goto L_12e394;
L_12e38c:;
    if (call.callGuest(8, 0x1ba0f0, 0x12e394))
        return;
L_12e394:;
    c007_loadD(call, ra, 0);
L_12e398:;
    c007_shrink(call, 0x10);
}
TTA_RESUMES(0x12e290, 0x12e35c, 0x12e378, 0x12e394);

// The pitch of the vector at a0: atan2(y, length in x-z) through fn_1ba0f0, +-pi/2 when the x-z length is 0, and 0
// for a vector shorter than 0.01 on all three axes.
TTA_ROUTINE(0x12e3a0, "fn_12e3a0", calls, f0)
{
    switch (call.from)
    {
    case 0x12e4a0: goto L_12e4a0;
    case 0x12e4bc: goto L_12e4bc;
    case 0x12e4d8: goto L_12e4d8;
    default: break;
    }
    c007_grow(call, 0x10);
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    c007_saveD(call, ra, 0);
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    call.r(at) = 0x3c23d70aull; // 0.01f
    call.fbits(1) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
    {
        call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x8u);
        goto L_12e410;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x4u);
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
    {
        call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x8u);
        goto L_12e410;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x8u);
    call.fbits(0) = call.fbits(0) & 0x7FFFFFFFu;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); c007_loadD(call, ra, 0); if (c) { goto L_12e40c; } }
    call.fbits(0) = 0;
    goto L_12e4dc;
L_12e40c:;
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x8u);
L_12e410:;
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(1));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(0));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.fbits(12) = bozo::fsqrt(call.ctx, call.fbits(1));
    call.fbits(1) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(12), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x4u); if (c) { goto L_12e470; } }
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    call.r(at) = 0x3fc90fdbull; // pi / 2
    call.fbits(0) = call.w(at);
    { const bool c = !bozo::fcond(call.ctx); c007_loadD(call, ra, 0); if (c) { goto L_12e4d8; } }
    call.r(at) = 0xffffffffbfc90fdbull; // -pi / 2
    call.fbits(0) = call.w(at);
    goto L_12e4dc;
L_12e470:;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(1)));
    call.fbits(12) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(12));
    if (!bozo::fcond(call.ctx))
        goto L_12e4d0;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
        goto L_12e4b4;
    if (call.callGuest(8, 0x1ba0f0, 0x12e4a0))
        return;
L_12e4a0:;
    call.r(at) = 0x40490fdbull; // pi
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(1));
    goto L_12e4d8;
L_12e4b4:;
    if (call.callGuest(8, 0x1ba0f0, 0x12e4bc))
        return;
L_12e4bc:;
    call.r(at) = 0x40490fdbull; // pi
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    goto L_12e4d8;
L_12e4d0:;
    if (call.callGuest(8, 0x1ba0f0, 0x12e4d8))
        return;
L_12e4d8:;
    c007_loadD(call, ra, 0);
L_12e4dc:;
    c007_shrink(call, 0x10);
}
TTA_RESUMES(0x12e3a0, 0x12e4a0, 0x12e4bc, 0x12e4d8);

// Fills the event record a1 for object a0: adds its +4 time to the object's +0xAB8 clock, copies the position (+0x40)
// of the object's +0x154 target (when that target's +0x80 matches the handle at +0x158), else its own, into +0x10, and
// stores fn_137220(kind-1 word of the object's +0x74 record, the time) at +0 (+1 cleared).
TTA_ROUTINE(0x12ece0, "fn_12ece0", calls, none)
{
    switch (call.from)
    {
    case 0x12eda0: goto L_12eda0;
    default: break;
    }
    c007_grow(call, 0x20);
    call.r(v0) = Call::sx(call.w(a0) + 0x154u);
    c007_saveQ(call, s0, 0x10);
    call.r(v1) = 0;
    c007_saveD(call, ra, 0);
    call.r(s0) = call.r(a1);
    call.store<uint8_t>(call.w(s0) + 0x1u, 0);
    call.fbits(1) = call.load<uint32_t>(call.w(s0) + 0x4u);
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0xab8u);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    { const bool c = call.r(v0) == 0; call.store<uint32_t>(call.w(a0) + 0xab8u, call.fbits(0)); if (c) { goto L_12ed30; } }
    call.r(a1) = c007_lw(call, call.w(a0) + 0x154u);
    if (call.r(a1) == 0)
        goto L_12ed30;
    call.r(v1) = c007_lw(call, call.w(v0) + 0x4u);
    call.r(v0) = c007_lw(call, call.w(a1) + 0x80u);
    call.r(v0) = call.r(v0) ^ call.r(v1);
    call.r(v1) = 0;
    if (call.r(v0) == 0)
        call.r(v1) = call.r(a1);
L_12ed30:;
    { const bool c = call.r(v1) == 0; call.r(v0) = Call::sx(call.w(a0) + 0x154u); if (c) { goto L_12ed68; } }
    { const bool c = call.r(v0) == 0; call.r(v1) = 0; if (c) { goto L_12ed60; } }
    call.r(a1) = c007_lw(call, call.w(a0) + 0x154u);
    if (call.r(a1) == 0)
    {
        call.r(v1) = Call::sx(call.w(v1) + 0x40u);
        goto L_12ed6c;
    }
    call.r(v1) = c007_lw(call, call.w(v0) + 0x4u);
    call.r(v0) = c007_lw(call, call.w(a1) + 0x80u);
    call.r(v0) = call.r(v0) ^ call.r(v1);
    call.r(v1) = 0;
    if (call.r(v0) == 0)
        call.r(v1) = call.r(a1);
L_12ed60:;
    call.r(v1) = Call::sx(call.w(v1) + 0x40u);
    goto L_12ed6c;
L_12ed68:;
    call.r(v1) = Call::sx(call.w(a0) + 0x40u);
L_12ed6c:;
    call.r(v0) = Call::sx(call.w(s0) + 0x10u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    call.r(a0) = c007_lw(call, call.w(a0) + 0x74u);
    { const bool c = call.r(a0) == 0; call.r(a1) = 0; if (c) { goto L_12ed94; } }
    call.r(v1) = c007_lb(call, call.w(a0));
    call.r(v0) = 1;
    if (call.r(v1) == call.r(v0))
        call.r(a1) = c007_lw(call, call.w(a0) + 0x4u);
L_12ed94:;
    call.fbits(12) = call.load<uint32_t>(call.w(s0) + 0x4u);
    call.r(a0) = call.r(a1);
    if (call.callGuest(8, 0x137220, 0x12eda0))
        return;
L_12eda0:;
    call.store<uint8_t>(call.w(s0), static_cast<uint8_t>(call.w(v0)));
    c007_loadQ(call, s0, 0x10);
    c007_loadD(call, ra, 0);
    c007_shrink(call, 0x20);
}
TTA_RESUMES(0x12ece0, 0x12eda0);

// fn_131510 with the same arguments (a wrapper with its own frame).
TTA_ROUTINE(0x12edb8, "fn_12edb8", calls, v0)
{
    if (call.from == 0)
    {
        c007_grow(call, 0x10);
        c007_saveD(call, ra, 0);
        if (call.callGuest(8, 0x131510, 0x12edc8))
            return;
    }
    c007_loadD(call, ra, 0);
    c007_shrink(call, 0x10);
}
TTA_RESUMES(0x12edb8, 0x12edc8);

// Picks the object's next timer: retries fn_271790(object +0xAA0, 0x3854B0) until it fails (first pass only), gets
// fn_130258(object, +0xAC4); on the first pass with a1 > 0, a random draw (fn_1ba9c8) modulo min(a1, the count
// fn_13e4e8 gives for the +0x74 record's entry fn_134160 finds), then fn_137530(kind-1 word, that) with f12 the draw.
TTA_ROUTINE(0x12fca8, "fn_12fca8", calls, none)
{
    switch (call.from)
    {
    case 0x12fce8: goto L_12fce8;
    case 0x12fd0c: goto L_12fd0c;
    case 0x12fd24: goto L_12fd24;
    case 0x12fd4c: goto L_12fd4c;
    case 0x12fd74: goto L_12fd74;
    case 0x12fd94: goto L_12fd94;
    case 0x12fddc: goto L_12fddc;
    default: break;
    }
    c007_grow(call, 0x70);
    call.r(v0) = 0x380000ull;
    c007_saveQ(call, s0, 0x60);
    c007_saveQ(call, s1, 0x50);
    call.r(s0) = 0;
    c007_saveQ(call, s2, 0x40);
    call.r(s1) = call.r(a0);
    c007_saveQ(call, s3, 0x30);
    call.r(s2) = 1;
    c007_saveQ(call, s4, 0x20);
    call.r(s3) = call.r(a1);
    c007_saveQ(call, s5, 0x10);
    call.r(s4) = 0;
    c007_saveD(call, ra, 0);
    call.r(s5) = Call::sx(call.w(v0) + 0x54b0u);
L_12fce8:;
    if (call.r(s0) != 0)
    {
        call.r(a1) = c007_lw(call, call.w(s1) + 0xac4u);
        goto L_12fd1c;
    }
    if (call.r(s1) == 0)
    {
        call.r(s0) = Call::sx(call.w(s0) + 0x1u);
        if (call.checkpoint(32, 0x12fce8))
            return;
        goto L_12fce8;
    }
    call.r(a0) = c007_lw(call, call.w(s1) + 0xaa0u);
    call.r(a1) = call.r(s5);
    if (call.callGuest(8, 0x271790, 0x12fd0c))
        return;
L_12fd0c:;
    if (call.r(v0) != 0)
    {
        call.r(s0) = Call::sx(call.w(s0) + 0x1u);
        if (call.checkpoint(32, 0x12fce8))
            return;
        goto L_12fce8;
    }
    call.r(s2) = 0;
    call.r(a1) = c007_lw(call, call.w(s1) + 0xac4u);
L_12fd1c:;
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x130258, 0x12fd24))
        return;
L_12fd24:;
    { const bool c = call.r(s2) == 0; call.r(s5) = call.r(v0); if (c) { goto L_12fda4; } }
    if (c007_sgn(call.r(s3)) <= 0)
    {
        call.r(a0) = c007_lw(call, call.w(s1) + 0x74u);
        goto L_12fda8;
    }
    call.r(s0) = c007_lw(call, call.w(s1) + 0x74u);
    call.r(a1) = c007_lw(call, call.w(s0) + 0x4u);
    if (call.r(a1) == 0)
    {
        c007_loadQ(call, s0, 0x60);
        goto L_12fde0;
    }
    call.r(a0) = call.r(s5);
    if (call.callGuest(8, 0x134160, 0x12fd4c))
        return;
L_12fd4c:;
    call.r(v1) = call.r(v0);
    call.r(v0) = ~0ull;
    { const bool c = call.r(v1) == call.r(v0); call.r(v1) = Call::sx(call.w(v1) << 2); if (c) { goto L_12fddc; } }
    call.r(a0) = c007_lw(call, call.w(s0) + 0x4u);
    call.r(a1) = c007_lw(call, call.w(a0) + 0x4u);
    call.r(v0) = c007_lw(call, call.w(a1) + 0x24u);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(a1) = c007_lw(call, call.w(v1));
    if (call.callGuest(8, 0x13e4e8, 0x12fd74))
        return;
L_12fd74:;
    call.fbits(1) = bozo::ps2f::toInt(call.fbits(0));
    call.r(s0) = Call::sx(call.fbits(1));
    call.r(v0) = c007_sgn(call.r(s3)) < c007_sgn(call.r(s0)) ? 1u : 0u;
    if (call.r(v0) != 0)
        call.r(s0) = call.r(s3);
    { const bool c = call.r(s0) == 0; call.r(s4) = 0; if (c) { goto L_12fda4; } }
    if (call.callGuest(8, 0x1ba9c8, 0x12fd94))
        return;
L_12fd94:;
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(s0));
    call.r(s4) = call.ctx->hi;
    call.r(a0) = c007_lw(call, call.w(s1) + 0x74u);
    goto L_12fda8;
L_12fda4:;
    call.r(a0) = c007_lw(call, call.w(s1) + 0x74u);
L_12fda8:;
    call.fbits(12) = call.w(s4);
    call.fbits(12) = bozo::ps2f::fromInt(call.fbits(12));
    { const bool c = call.r(a0) == 0; call.r(v0) = 1; if (c) { goto L_12fddc; } }
    call.r(v1) = c007_lb(call, call.w(a0));
    { const bool c = call.r(v1) != call.r(v0); c007_loadQ(call, s0, 0x60); if (c) { goto L_12fde0; } }
    call.r(a0) = c007_lw(call, call.w(a0) + 0x4u);
    { const bool c = call.r(a0) == 0; c007_loadQ(call, s1, 0x50); if (c) { goto L_12fde4; } }
    call.r(a1) = call.r(s5);
    if (call.callGuest(8, 0x137530, 0x12fddc))
        return;
L_12fddc:;
    c007_loadQ(call, s0, 0x60);
L_12fde0:;
    c007_loadQ(call, s1, 0x50);
L_12fde4:;
    c007_loadQ(call, s2, 0x40);
    c007_loadQ(call, s3, 0x30);
    c007_loadQ(call, s4, 0x20);
    c007_loadQ(call, s5, 0x10);
    c007_loadD(call, ra, 0);
    c007_shrink(call, 0x70);
}
TTA_RESUMES(0x12fca8, 0x12fce8, 0x12fd0c, 0x12fd24, 0x12fd4c, 0x12fd74, 0x12fd94, 0x12fddc);

// Points the object's +0xAA8 handler at 0x132710 and, unless it is of type 13 that fn_11f750 turns down, either
// fn_131d88(object, entry +0x20, 1.0, f12) for the entry fn_17c768 finds in the 0x3A4F98 table (when fn_17ac18 says
// 1), or fn_131c48(object, position of its +0x154 or else +0xAD4 target, f12).
TTA_ROUTINE(0x12fef8, "fn_12fef8", calls, none)
{
    switch (call.from)
    {
    case 0x12ff28: goto L_12ff28;
    case 0x12ff50: goto L_12ff50;
    case 0x12ff6c: goto L_12ff6c;
    case 0x12ff88: goto L_12ff88;
    case 0x12ffcc: goto L_12ffcc;
    case 0x130010: goto L_130010;
    default: break;
    }
    c007_grow(call, 0x40);
    c007_saveQ(call, s0, 0x20);
    call.store<uint32_t>(call.sp() + 0x30u, call.fbits(20));
    call.r(s0) = call.r(a0);
    c007_saveQ(call, s1, 0x10);
    c007_saveD(call, ra, 0);
    call.r(v0) = c007_lh(call, call.w(s0) + 0x88u);
    call.r(v0) = call.r(v0) ^ 0xdull;
    { const bool c = call.r(v0) != 0; call.fbits(20) = call.fbits(12); if (c) { goto L_12ff30; } }
    if (call.callGuest(8, 0x11f750, 0x12ff28))
        return;
L_12ff28:;
    if (call.r(v0) != 0)
    {
        c007_loadQ(call, s0, 0x20);
        goto L_130014;
    }
L_12ff30:;
    call.r(v1) = 0x3a0000ull;
    call.r(v0) = 0x130000ull;
    call.r(s1) = Call::sx(call.w(v1) + 0x4f98u);
    call.r(v0) = Call::sx(call.w(v0) + 0x2710u);
    call.store<uint32_t>(call.w(s0) + 0xaa8u, call.w(v0));
    call.r(a0) = call.r(s1);
    call.r(a1) = 0;
    if (call.callGuest(8, 0x17ac18, 0x12ff50))
        return;
L_12ff50:;
    call.r(v1) = 1;
    { const bool c = call.r(v0) != call.r(v1); call.r(v0) = Call::sx(call.w(s0) + 0x154u); if (c) { goto L_12ff94; } }
    call.r(a0) = call.r(s1);
    call.r(a1) = call.r(s0);
    call.r(a2) = 0;
    if (call.callGuest(8, 0x17c768, 0x12ff6c))
        return;
L_12ff6c:;
    { const bool c = call.r(v0) == 0; call.r(a0) = call.r(s0); if (c) { goto L_12ff90; } }
    call.r(at) = 0x3f800000ull; // 1.0f
    call.fbits(12) = call.w(at);
    call.r(a1) = Call::sx(call.w(v0) + 0x20u);
    call.fbits(13) = call.fbits(20);
    if (call.callGuest(8, 0x131d88, 0x12ff88))
        return;
L_12ff88:;
    c007_loadQ(call, s0, 0x20);
    goto L_130014;
L_12ff90:;
    call.r(v0) = Call::sx(call.w(s0) + 0x154u);
L_12ff94:;
    { const bool c = call.r(v0) == 0; call.r(a1) = 0; if (c) { goto L_12ffb8; } }
    call.r(a0) = c007_lw(call, call.w(s0) + 0x154u);
    if (call.r(a0) == 0)
        goto L_12ffb8;
    call.r(v1) = c007_lw(call, call.w(v0) + 0x4u);
    call.r(v0) = c007_lw(call, call.w(a0) + 0x80u);
    call.r(v0) = call.r(v0) ^ call.r(v1);
    if (call.r(v0) == 0)
        call.r(a1) = call.r(a0);
L_12ffb8:;
    { const bool c = call.r(a1) == 0; call.r(a0) = call.r(s0); if (c) { goto L_12ffd4; } }
    call.r(a1) = Call::sx(call.w(a1) + 0x40u);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x131c48, 0x12ffcc))
        return;
L_12ffcc:;
    c007_loadQ(call, s0, 0x20);
    goto L_130014;
L_12ffd4:;
    call.r(v0) = Call::sx(call.w(s0) + 0xad4u);
    { const bool c = call.r(v0) == 0; call.r(a1) = 0; if (c) { goto L_12fffc; } }
    call.r(a0) = c007_lw(call, call.w(s0) + 0xad4u);
    if (call.r(a0) == 0)
        goto L_12fffc;
    call.r(v1) = c007_lw(call, call.w(v0) + 0x4u);
    call.r(v0) = c007_lw(call, call.w(a0) + 0x80u);
    call.r(v0) = call.r(v0) ^ call.r(v1);
    if (call.r(v0) == 0)
        call.r(a1) = call.r(a0);
L_12fffc:;
    { const bool c = call.r(a1) == 0; call.r(a0) = call.r(s0); if (c) { goto L_130010; } }
    call.r(a1) = Call::sx(call.w(a1) + 0x40u);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x131c48, 0x130010))
        return;
L_130010:;
    c007_loadQ(call, s0, 0x20);
L_130014:;
    c007_loadQ(call, s1, 0x10);
    c007_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x30u);
    c007_shrink(call, 0x40);
}
TTA_RESUMES(0x12fef8, 0x12ff28, 0x12ff50, 0x12ff6c, 0x12ff88, 0x12ffcc, 0x130010);
