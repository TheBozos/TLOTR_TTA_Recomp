// Routines that call others, batch c005 (same rules as calls.cpp): every call's return address is a label
// (TTA_RESUMES) where the routine picks up again from the guest state alone (its registers, its stack frame); the
// frames are written as the original writes them (sd for ra, sq for the saved s-registers). Written close to the
// original's instruction order (its branches as gotos); the FPU and VU0 work goes through the engine's helpers.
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
    inline int64_t c005_sgn(uint64_t v) { return static_cast<int64_t>(v); }

    // addiu sp, sp, -size / addiu sp, sp, size
    inline void c005_grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c005_shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c005_saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c005_loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits of a saved register.
    inline void c005_saveQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(tta::decomp::at(call.ram, call.sp() + offset, 16), &call.ctx->r[reg], 16);
    }
    inline void c005_loadQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(&call.ctx->r[reg], tta::decomp::at(call.ram, call.sp() + offset, 16), 16);
    }
    // lb: the byte sign-extended. lh: the halfword sign-extended.
    inline uint64_t c005_lb(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>(address))));
    }
    inline uint64_t c005_lh(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(call.load<uint16_t>(address))));
    }
}

// With a1 set: fn_1232f0(a0, f12 = 0, 0) then fn_11f290(a0, 0x1F); else fn_11f280(a0, 0x1F) and, when that gives
// something, fn_11f2a8(a0, 0x1F).
TTA_ROUTINE(0x11f6f0, "fn_11f6f0", calls, v0)
{
    switch (call.from)
    {
    case 0x11f710: goto L_11f710;
    case 0x11f71c: goto L_11f71c;
    case 0x11f730: goto L_11f730;
    case 0x11f740: goto L_11f740;
    default: break;
    }
    c005_grow(call, 0x20);
    c005_saveQ(call, s0, 0x10);
    c005_saveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    if (call.r(a1) == 0)
        goto L_11f724;
    call.fbits(12) = 0;
    call.r(a1) = 0;
    if (call.callGuest(8, 0x1232f0, 0x11f710))
        return;
L_11f710:
    call.r(a0) = call.r(s0);
    call.r(a1) = 0x1F;
    if (call.callGuest(8, 0x11f290, 0x11f71c))
        return;
L_11f71c:
    c005_loadQ(call, s0, 0x10);
    goto L_11f744;
L_11f724:
    call.r(a0) = call.r(s0);
    call.r(a1) = 0x1F;
    if (call.callGuest(8, 0x11f280, 0x11f730))
        return;
L_11f730:
    call.r(a0) = call.r(s0);
    if (call.r(v0) == 0)
        goto L_11f740;
    call.r(a1) = 0x1F;
    if (call.callGuest(8, 0x11f2a8, 0x11f740))
        return;
L_11f740:
    c005_loadQ(call, s0, 0x10);
L_11f744:
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x20);
}
TTA_RESUMES(0x11f6f0, 0x11f710, 0x11f71c, 0x11f730, 0x11f740);

// fn_11f280(a0, 0x1F).
TTA_ROUTINE(0x11f750, "fn_11f750", calls, v0)
{
    if (call.from == 0)
    {
        c005_grow(call, 0x10);
        c005_saveD(call, ra, 0);
        call.r(a1) = 0x1F;
        if (call.callGuest(8, 0x11f280, 0x11f760))
            return;
    }
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x10);
}
TTA_RESUMES(0x11f750, 0x11f760);

// fn_11f6f0(a0, 0).
TTA_ROUTINE(0x11f770, "fn_11f770", calls, v0)
{
    if (call.from == 0)
    {
        c005_grow(call, 0x10);
        c005_saveD(call, ra, 0);
        call.r(a1) = 0;
        if (call.callGuest(8, 0x11f6f0, 0x11f780))
            return;
    }
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x10);
}
TTA_RESUMES(0x11f770, 0x11f780);

// fn_17a830 on the record at 0x3A4F98 with the object's +0x80 word, then (when that gives nothing) with its +0x84
// word: a1 the key, a3 the object's +0xC0 word, t0 = 12, t1 what fn_11f798 gave.
TTA_ROUTINE(0x11f7a8, "fn_11f7a8", calls, v0)
{
    switch (call.from)
    {
    case 0x11f7cc: goto L_11f7cc;
    case 0x11f7f4: goto L_11f7f4;
    case 0x11f818: goto L_11f818;
    default: break;
    }
    c005_grow(call, 0x50);
    c005_saveQ(call, s0, 0x40);
    c005_saveQ(call, s1, 0x30);
    call.r(s0) = call.r(a0);
    c005_saveQ(call, s2, 0x20);
    c005_saveQ(call, s3, 0x10);
    c005_saveD(call, ra, 0);
    call.r(s1) = call.r(a1);
    if (call.callGuest(8, 0x11f798, 0x11f7cc))
        return;
L_11f7cc:
    call.r(s2) = call.r(v0);
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(s0) + 0x80));
    call.r(v0) = 0x3A0000;
    call.r(a3) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xC0));
    call.r(s3) = 0x3A4F98;
    call.r(a2) = call.r(s1);
    call.r(a0) = call.r(s3);
    call.r(t0) = 0xC;
    call.r(t1) = call.r(s2);
    if (call.callGuest(8, 0x17a830, 0x11f7f4))
        return;
L_11f7f4:
    if (call.r(v0) != 0)
    {
        c005_loadQ(call, s0, 0x40);
        goto L_11f81c;
    }
    call.r(a3) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xC0));
    call.r(a0) = call.r(s3);
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(s0) + 0x84));
    call.r(a2) = call.r(s1);
    call.r(t1) = call.r(s2);
    call.r(t0) = 0xC;
    if (call.callGuest(8, 0x17a830, 0x11f818))
        return;
L_11f818:
    c005_loadQ(call, s0, 0x40);
L_11f81c:
    c005_loadQ(call, s1, 0x30);
    c005_loadQ(call, s2, 0x20);
    c005_loadQ(call, s3, 0x10);
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x50);
}
TTA_RESUMES(0x11f7a8, 0x11f7cc, 0x11f7f4, 0x11f818);

// When fn_11f280(a0, 0x1F) holds and a0's +0xE28 key is found by fn_164808 in the table at 0x35B750: fn_1175a0(a1,
// key), fn_117538(a1, a0), fn_1174d8(a1). v0 = 0 when it stops early.
TTA_ROUTINE(0x11f868, "fn_11f868", calls, v0)
{
    switch (call.from)
    {
    case 0x11f888: goto L_11f888;
    case 0x11f8a8: goto L_11f8a8;
    case 0x11f8bc: goto L_11f8bc;
    case 0x11f8c8: goto L_11f8c8;
    case 0x11f8d0: goto L_11f8d0;
    default: break;
    }
    c005_grow(call, 0x30);
    c005_saveQ(call, s0, 0x20);
    c005_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    call.r(s1) = call.r(a1);
    c005_saveD(call, ra, 0);
    call.r(a1) = 0x1F;
    if (call.callGuest(8, 0x11f280, 0x11f888))
        return;
L_11f888:
    {
        const bool none = call.r(v0) == 0;
        call.r(v0) = 0;
        if (none)
            goto L_11f8d8;
    }
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xE28));
    if (call.r(a1) == 0)
    {
        c005_loadQ(call, s0, 0x20);
        goto L_11f8dc;
    }
    call.r(v0) = 0x360000;
    call.r(a0) = Call::sx(call.load<uint32_t>(0x35B750));
    if (call.callGuest(8, 0x164808, 0x11f8a8))
        return;
L_11f8a8:
    {
        const bool none = call.r(v0) == 0;
        call.r(v0) = 0;
        if (none)
            goto L_11f8d8;
    }
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xE28));
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x1175a0, 0x11f8bc))
        return;
L_11f8bc:
    call.r(a0) = call.r(s1);
    call.r(a1) = call.r(s0);
    if (call.callGuest(8, 0x117538, 0x11f8c8))
        return;
L_11f8c8:
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x1174d8, 0x11f8d0))
        return;
L_11f8d0:
    c005_loadQ(call, s0, 0x20);
    goto L_11f8dc;
L_11f8d8:
    c005_loadQ(call, s0, 0x20);
L_11f8dc:
    c005_loadQ(call, s1, 0x10);
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x30);
}
TTA_RESUMES(0x11f868, 0x11f888, 0x11f8a8, 0x11f8bc, 0x11f8c8, 0x11f8d0);

// fn_121850 with the same arguments.
TTA_ROUTINE(0x11f948, "fn_11f948", calls, v0)
{
    if (call.from == 0)
    {
        c005_grow(call, 0x10);
        c005_saveD(call, ra, 0);
        if (call.callGuest(8, 0x121850, 0x11f958))
            return;
    }
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x10);
}
TTA_RESUMES(0x11f948, 0x11f958);

// fn_11fdc8 with the same arguments.
TTA_ROUTINE(0x11f988, "fn_11f988", calls, v0)
{
    if (call.from == 0)
    {
        c005_grow(call, 0x10);
        c005_saveD(call, ra, 0);
        if (call.callGuest(8, 0x11fdc8, 0x11f998))
            return;
    }
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x10);
}
TTA_RESUMES(0x11f988, 0x11f998);

// fn_1218e8 with the same arguments.
TTA_ROUTINE(0x11f9a8, "fn_11f9a8", calls, v0)
{
    if (call.from == 0)
    {
        c005_grow(call, 0x10);
        c005_saveD(call, ra, 0);
        if (call.callGuest(8, 0x1218e8, 0x11f9b8))
            return;
    }
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x10);
}
TTA_RESUMES(0x11f9a8, 0x11f9b8);

// fn_121800 with the same arguments.
TTA_ROUTINE(0x11f9e8, "fn_11f9e8", calls, v0)
{
    if (call.from == 0)
    {
        c005_grow(call, 0x10);
        c005_saveD(call, ra, 0);
        if (call.callGuest(8, 0x121800, 0x11f9f8))
            return;
    }
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x10);
}
TTA_RESUMES(0x11f9e8, 0x11f9f8);

// fn_15a9a0 on the object's member at +0xE4.
TTA_ROUTINE(0x1208d8, "fn_1208d8", calls, v0)
{
    if (call.from == 0)
    {
        c005_grow(call, 0x10);
        c005_saveD(call, ra, 0);
        call.r(a0) = Call::sx(call.w(a0) + 0xE4);
        if (call.callGuest(8, 0x15a9a0, 0x1208e8))
            return;
    }
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x10);
}
TTA_RESUMES(0x1208d8, 0x1208e8);

// fn_123b70(a0, a1); when that gives nothing, fn_11b5a0(a0, a1).
TTA_ROUTINE(0x121800, "fn_121800", calls, v0)
{
    switch (call.from)
    {
    case 0x12181c: goto L_12181c;
    case 0x121830: goto L_121830;
    default: break;
    }
    c005_grow(call, 0x30);
    c005_saveQ(call, s0, 0x20);
    c005_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c005_saveD(call, ra, 0);
    call.r(s1) = call.r(a1);
    if (call.callGuest(8, 0x123b70, 0x12181c))
        return;
L_12181c:
    if (call.r(v0) != 0)
    {
        c005_loadQ(call, s0, 0x20);
        goto L_121834;
    }
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s1);
    if (call.callGuest(8, 0x11b5a0, 0x121830))
        return;
L_121830:
    c005_loadQ(call, s0, 0x20);
L_121834:
    c005_loadQ(call, s1, 0x10);
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x30);
}
TTA_RESUMES(0x121800, 0x12181c, 0x121830);

// fn_11d0a0(a0), then fn_1c1200(0x121848, a0, 12, 0, 1).
TTA_ROUTINE(0x121850, "fn_121850", calls, v0)
{
    switch (call.from)
    {
    case 0x121864: goto L_121864;
    case 0x121880: goto L_121880;
    default: break;
    }
    c005_grow(call, 0x20);
    c005_saveQ(call, s0, 0x10);
    c005_saveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    if (call.callGuest(8, 0x11d0a0, 0x121864))
        return;
L_121864:
    call.r(a0) = 0x120000;
    call.r(a1) = call.r(s0);
    call.r(a0) = 0x121848;
    call.r(a2) = 0xC;
    call.r(a3) = 0;
    call.r(t0) = 1;
    if (call.callGuest(8, 0x1c1200, 0x121880))
        return;
L_121880:
    c005_loadQ(call, s0, 0x10);
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x20);
}
TTA_RESUMES(0x121850, 0x121864, 0x121880);

// fn_11b048 unless f12 is 0.0.
TTA_ROUTINE(0x1218e8, "fn_1218e8", calls, none)
{
    if (call.from == 0)
    {
        call.fbits(0) = 0;
        c005_grow(call, 0x10);
        bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(12), call.fbits(0)));
        const bool zero = bozo::fcond(call.ctx);
        c005_saveD(call, ra, 0);
        if (!zero)
        {
            if (call.callGuest(8, 0x11b048, 0x121908))
                return;
        }
    }
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x10);
}
TTA_RESUMES(0x1218e8, 0x121908);

// A search over a0's entries through the iterator at sp (fn_18dfc0 / fn_18dfd8 / fn_18dff8): over each entry's two
// 0x28-byte slots, the first whose +4 word is a2 or a3 and whose address is a1 (or the first such when a1 is 0).
// v0 = the slot found (0 when none).
TTA_ROUTINE(0x121920, "fn_121920", calls, v0)
{
    switch (call.from)
    {
    case 0x121970: goto L_121970;
    case 0x121980: goto L_121980;
    case 0x1219a4: goto L_1219a4;
    case 0x1219b0: goto L_1219b0;
    case 0x1219e0: goto L_1219e0;
    case 0x121a60: goto L_121a60;
    default: break;
    }
    c005_grow(call, 0xC0);
    c005_saveQ(call, s5, 0x60);
    c005_saveQ(call, s2, 0x90);
    call.r(s5) = call.r(a0);
    c005_saveQ(call, s3, 0x80);
    call.r(a0) = call.r(sp);
    c005_saveQ(call, s4, 0x70);
    call.r(s3) = call.r(a3);
    c005_saveQ(call, s0, 0xB0);
    call.r(s4) = call.r(a2);
    c005_saveQ(call, s1, 0xA0);
    call.r(s2) = call.r(a1);
    c005_saveQ(call, s6, 0x50);
    call.r(s0) = 0;
    c005_saveQ(call, s7, 0x40);
    call.r(s6) = 0;
    c005_saveQ(call, fp, 0x30);
    c005_saveD(call, ra, 0x20);
    call.r(s1) = 0;
    if (call.callGuest(8, 0x18dfc0, 0x121970))
        return;
L_121970:
    call.r(a0) = call.r(sp);
    call.store<uint8_t>(call.sp() + 0x10, 0);
    call.r(a1) = 1;
    if (call.callGuest(8, 0x18dfd8, 0x121980))
        return;
L_121980:
    call.r(a2) = Call::sx(call.w(sp) + 0x14);
    call.r(a3) = Call::sx(call.w(sp) + 0x10);
    call.r(fp) = call.r(a2);
    call.r(s7) = call.r(a3);
    call.r(a0) = call.r(sp);
    call.r(a1) = call.r(s5);
    call.r(t0) = 1;
    call.r(t1) = 0;
    if (call.callGuest(8, 0x18dff8, 0x1219a4))
        return;
L_1219a4:
    call.r(v1) = call.load<uint8_t>(call.sp() + 0x10);
    if (call.r(v1) != 0)
    {
        call.r(v0) = call.r(s0);
        goto L_121a78;
    }
L_1219b0:
    {
        const bool done = call.r(v0) == 0;
        call.r(a1) = Call::sx(call.load<uint32_t>(call.sp() + 0x14));
        if (done)
            goto L_121a44;
    }
    call.r(a0) = call.r(sp);
    if (call.r(a1) == 0)
        goto L_121a48;
    call.r(a3) = 0;
    if (call.r(s1) != 0)
        goto L_121a48;
    call.r(t0) = 1;
    call.r(v1) = Call::sx(call.w(a1) + 0xC);
    call.r(a2) = 0xC;
    call.r(a0) = Call::sx(call.w(a1) + 0x24);
    call.r(v0) = c005_lb(call, call.w(a0));
L_1219e0:
    if (call.r(v0) == 0)
    {
        call.r(a3) = Call::sx(call.w(a3) + 1);
        goto L_121a28;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
    if (call.r(v0) == call.r(s4))
        goto L_1219fc;
    if (call.r(v0) != call.r(s3))
    {
        call.r(a3) = Call::sx(call.w(a3) + 1);
        goto L_121a28;
    }
L_1219fc:
    if (call.r(s6) == call.r(t0))
    {
        call.r(s0) = Call::sx(call.w(a1) + call.w(a2));
        goto L_121a10;
    }
    if (call.r(s2) != 0)
        goto L_121a18;
    call.r(s0) = Call::sx(call.w(a1) + call.w(a2));
L_121a10:
    call.r(s1) = 1;
    goto L_121a24;
L_121a18:
    if (call.r(v1) != call.r(s2))
    {
        if (call.r(s0) == 0)
            call.r(s0) = call.r(v1);
        goto L_121a24;
    }
    call.r(s6) = 1;
L_121a24:
    call.r(a3) = Call::sx(call.w(a3) + 1);
L_121a28:
    call.r(v1) = Call::sx(call.w(v1) + 0x28);
    call.r(a2) = Call::sx(call.w(a2) + 0x28);
    call.r(v0) = c005_sgn(call.r(a3)) < 2 ? 1 : 0;
    {
        const bool out = call.r(v0) == 0;
        call.r(a0) = Call::sx(call.w(a0) + 0x28);
        if (out)
            goto L_121a44;
    }
    if (call.r(s1) == 0)
    {
        call.r(v0) = c005_lb(call, call.w(a0));
        if (call.checkpoint(32, 0x1219e0))
            return;
        goto L_1219e0;
    }
L_121a44:
    call.r(a0) = call.r(sp);
L_121a48:
    call.r(a1) = call.r(s5);
    call.r(a2) = call.r(fp);
    call.r(a3) = call.r(s7);
    call.r(t0) = 2;
    call.r(t1) = 0;
    if (call.callGuest(8, 0x18dff8, 0x121a60))
        return;
L_121a60:
    call.r(v1) = call.load<uint8_t>(call.sp() + 0x10);
    if (call.r(v1) != 0)
    {
        call.r(v0) = call.r(s0);
        goto L_121a78;
    }
    if (call.r(s1) == 0)
    {
        if (call.checkpoint(32, 0x1219b0))
            return;
        goto L_1219b0;
    }
    call.r(v0) = call.r(s0);
L_121a78:
    c005_loadQ(call, s1, 0xA0);
    c005_loadQ(call, s0, 0xB0);
    c005_loadQ(call, s2, 0x90);
    c005_loadQ(call, s3, 0x80);
    c005_loadQ(call, s4, 0x70);
    c005_loadQ(call, s5, 0x60);
    c005_loadQ(call, s6, 0x50);
    c005_loadQ(call, s7, 0x40);
    c005_loadQ(call, fp, 0x30);
    c005_loadD(call, ra, 0x20);
    c005_shrink(call, 0xC0);
}
TTA_RESUMES(0x121920, 0x121970, 0x121980, 0x1219a4, 0x1219b0, 0x1219e0, 0x121a60);

// Turns the object a0 toward a1: the unit direction between their positions (+0x40), its dot with a0's facing
// (+0x30) clamped to [-1, 1] and compared (fn_1b9f70, f12 = 2.443461) against the angle; when it is to turn (or a2 is
// set) the target is stored (+0xAF4, +0x531, +0xCAC), fn_130728(a0, 0x37), fn_11dec8, fn_131ce0 when not turning,
// then the target's position with fn_1683c0's float added to y goes to fn_11dee0.
TTA_ROUTINE(0x122f08, "fn_122f08", calls, none)
{
    auto &vf = call.ctx->vu0_vf;
    switch (call.from)
    {
    case 0x123018: goto L_123018;
    case 0x123054: goto L_123054;
    case 0x12305c: goto L_12305c;
    case 0x123080: goto L_123080;
    case 0x1230b4: goto L_1230b4;
    case 0x1230cc: goto L_1230cc;
    default: break;
    }
    c005_grow(call, 0x80);
    c005_saveQ(call, s0, 0x60);
    c005_saveQ(call, s2, 0x40);
    call.r(s0) = call.r(a0);
    c005_saveQ(call, s3, 0x30);
    call.r(s2) = call.r(a1);
    c005_saveQ(call, s1, 0x50);
    call.r(s3) = call.r(a2);
    c005_saveD(call, ra, 0x20);
    call.r(v1) = Call::sx(call.w(s2) + 0x40);
    call.store<uint32_t>(call.sp() + 0x70, call.fbits(20));
    call.r(v0) = Call::sx(call.w(s0) + 0x40);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[10]);
    bozo::vu0::sub(call.ctx, vf[10], vf[9], vf[10], 15);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &vf[10]);
    call.r(v0) = call.r(sp);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::vu0::add(call.ctx, vf[12], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[10], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], call.ctx->vu0_acc, vf[12], bozo::vu0::bc(vf[10], 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, vf[0].u[3], vf[10].u[0]);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(1) = call.w(t0);
    bozo::vu0::mul(call.ctx, vf[11], vf[9], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    call.r(at) = 0x30800000;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    if (!bozo::fcond(call.ctx))
    {
        call.r(v0) = Call::sx(call.w(s0) + 0x30);
        goto L_122fa4;
    }
    call.store<uint64_t>(call.w(v0), 0);
    call.store<uint32_t>(call.w(v0) + 8, 0);
    call.r(v0) = Call::sx(call.w(s0) + 0x30);
L_122fa4:
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[10]);
    bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[10], vf[9], vf[10], 15);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], call.ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[10], 2), 8);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(20) = call.w(t0);
    call.r(at) = 0xFFFFFFFFBF800000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(20), call.fbits(0)));
    if (bozo::fcond(call.ctx))
        goto L_123000;
    call.r(at) = 0x3F800000;
    call.fbits(1) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(20)));
    {
        const bool inRange = !bozo::fcond(call.ctx);
        call.fbits(0) = call.fbits(20);
        if (inRange)
            goto L_123000;
    }
    call.fbits(0) = call.fbits(1);
L_123000:
    call.fbits(20) = call.fbits(0) & 0x7FFFFFFFu;
    call.r(at) = 0x401C0000;
    call.r(at) = call.r(at) | 0x61AA;
    call.fbits(12) = call.w(at);
    call.r(s1) = 1;
    if (call.callGuest(8, 0x1b9f70, 0x123018))
        return;
L_123018:
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(20)));
    if (!bozo::fcond(call.ctx))
        call.r(s1) = 0;
    if (call.r(s3) != 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xAC4));
        goto L_12303c;
    }
    if (call.r(s1) == 0)
    {
        c005_loadQ(call, s0, 0x60);
        goto L_1230d0;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xAC4));
L_12303c:
    call.r(a0) = call.r(s0);
    call.store<uint32_t>(call.w(s0) + 0xAF4, call.w(s2));
    call.r(a1) = 0x37;
    call.store<uint8_t>(call.w(s0) + 0x531, static_cast<uint8_t>(call.w(s3)));
    call.store<uint32_t>(call.w(s0) + 0xCAC, call.w(v0));
    if (call.callGuest(8, 0x130728, 0x123054))
        return;
L_123054:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11dec8, 0x12305c))
        return;
L_12305c:
    if (call.r(s1) != 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xAF4));
        goto L_123084;
    }
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xAF4));
    call.r(a0) = call.r(s0);
    call.r(at) = 0x3D080000;
    call.r(at) = call.r(at) | 0x8889;
    call.fbits(12) = call.w(at);
    call.r(a1) = Call::sx(call.w(a1) + 0x40);
    if (call.callGuest(8, 0x131ce0, 0x123080))
        return;
L_123080:
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(s0) + 0xAF4));
L_123084:
    call.r(s1) = Call::sx(call.w(sp) + 0x10);
    call.r(v0) = Call::sx(call.w(v0) + 0x40);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(s1), &call.ctx->r[t0]);
    call.r(a0) = 0;
    if (call.r(s0) == 0)
        goto L_1230ac;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(s0) + 0x98));
    call.r(v0) = Call::sx(call.w(v0) >> 27);
    call.r(v0) = call.r(v0) & 1;
    if (call.r(v0) != 0)
        call.r(a0) = call.r(s0);
L_1230ac:
    if (call.callGuest(8, 0x1683c0, 0x1230b4))
        return;
L_1230b4:
    call.fbits(1) = call.load<uint32_t>(call.sp() + 0x14);
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s1);
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(call.sp() + 0x14, call.fbits(1));
    if (call.callGuest(8, 0x11dee0, 0x1230cc))
        return;
L_1230cc:
    c005_loadQ(call, s0, 0x60);
L_1230d0:
    c005_loadQ(call, s1, 0x50);
    c005_loadQ(call, s2, 0x40);
    c005_loadQ(call, s3, 0x30);
    c005_loadD(call, ra, 0x20);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x70);
    c005_shrink(call, 0x80);
}
TTA_RESUMES(0x122f08, 0x123018, 0x123054, 0x12305c, 0x123080, 0x1230b4, 0x1230cc);

// fn_11ded8(a0), fn_130728(a0, 0x39), then clears the object's target (+0xAF4).
TTA_ROUTINE(0x1230f0, "fn_1230f0", calls, none)
{
    switch (call.from)
    {
    case 0x123104: goto L_123104;
    case 0x123110: goto L_123110;
    default: break;
    }
    c005_grow(call, 0x20);
    c005_saveQ(call, s0, 0x10);
    c005_saveD(call, ra, 0);
    call.r(s0) = call.r(a0);
    if (call.callGuest(8, 0x11ded8, 0x123104))
        return;
L_123104:
    call.r(a0) = call.r(s0);
    call.r(a1) = 0x39;
    if (call.callGuest(8, 0x130728, 0x123110))
        return;
L_123110:
    call.store<uint32_t>(call.w(s0) + 0xAF4, 0);
    c005_loadQ(call, s0, 0x10);
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x20);
}
TTA_RESUMES(0x1230f0, 0x123104, 0x123110);

// Switches the object a0's mode. a1 set: clears bits 31 and 5 of +0xAA4, fn_245f38(a0, 1), and over the object's
// three 12-byte slots at +0x460 marks each kind-0x13 member's kind-1 record (+0x48C = 0x80, bit 13 of +0x480 cleared).
// a1 = 0: fn_11e850(a0, 0..5), sets bits 31 and 5 of +0xAA4, unless the name at +0xAA0 matches one of three strings
// (fn_271790) fn_245f38(a0, 0) and clears bit 0 of +0xA9, then marks the same records (+0x48C = 0, bit 13 set).
TTA_ROUTINE(0x123128, "fn_123128", calls, none)
{
    switch (call.from)
    {
    case 0x123168: goto L_123168;
    case 0x123188: goto L_123188;
    case 0x1231e8: goto L_1231e8;
    case 0x1231f0: goto L_1231f0;
    case 0x123228: goto L_123228;
    case 0x12323c: goto L_12323c;
    case 0x123250: goto L_123250;
    case 0x123264: goto L_123264;
    case 0x123288: goto L_123288;
    default: break;
    }
    c005_grow(call, 0x40);
    c005_saveQ(call, s1, 0x20);
    c005_saveQ(call, s0, 0x30);
    call.r(s1) = call.r(a0);
    c005_saveQ(call, s2, 0x10);
    c005_saveD(call, ra, 0);
    if (call.r(a1) == 0)
        goto L_1231dc;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(s1) + 0xAA4));
    call.r(v1) = 0x7FFF0000;
    call.r(v1) = call.r(v1) | 0xFFFF;
    call.r(a1) = 0xFFFFFFFFFFFFFFDFull;
    call.r(v0) = call.r(v0) & call.r(v1);
    call.r(v0) = call.r(v0) & call.r(a1);
    call.r(a1) = 1;
    call.store<uint32_t>(call.w(s1) + 0xAA4, call.w(v0));
    if (call.callGuest(8, 0x245f38, 0x123168))
        return;
L_123168:
    call.r(a2) = 0xFFFFFFFFFFFF0000ull;
    call.r(a3) = Call::sx(call.w(s1) + 0x484);
    call.r(t2) = 0x13;
    call.r(t1) = 1;
    call.r(t0) = 0x80;
    call.r(a0) = Call::sx(call.w(s1) + 0x460);
    call.r(a2) = call.r(a2) | 0xDFFF;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
L_123188:
    if (call.r(v1) == 0)
    {
        call.r(a0) = Call::sx(call.w(a0) + 0xC);
        goto L_1231c8;
    }
    call.r(v0) = c005_lh(call, call.w(v1) + 0x88);
    if (call.r(v0) != call.r(t2))
    {
        call.r(a0) = Call::sx(call.w(a0) + 0xC);
        goto L_1231c8;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x74));
    call.r(a1) = 0;
    if (call.r(v1) == 0)
        goto L_1231b4;
    call.r(v0) = c005_lb(call, call.w(v1));
    if (call.r(v0) == call.r(t1))
        call.r(a1) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
L_1231b4:
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x480));
    call.store<uint8_t>(call.w(a1) + 0x48C, static_cast<uint8_t>(call.w(t0)));
    call.r(v0) = call.r(v0) & call.r(a2);
    call.store<uint32_t>(call.w(a1) + 0x480, call.w(v0));
    call.r(a0) = Call::sx(call.w(a0) + 0xC);
L_1231c8:
    call.r(v0) = c005_sgn(call.r(a0)) < c005_sgn(call.r(a3)) ? 1 : 0;
    if (call.r(v0) != 0)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
        if (call.checkpoint(32, 0x123188))
            return;
        goto L_123188;
    }
    c005_loadQ(call, s0, 0x30);
    goto L_1232d8;
L_1231dc:
    call.r(s0) = 0;
    call.r(s2) = Call::sx(call.w(s1) + 0x460);
    call.r(a1) = call.r(s0);
L_1231e8:
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x11e850, 0x1231f0))
        return;
L_1231f0:
    call.r(s0) = Call::sx(call.w(s0) + 1);
    call.r(v0) = c005_sgn(call.r(s0)) < 6 ? 1 : 0;
    call.r(a1) = call.r(s0);
    if (call.r(v0) != 0)
    {
        if (call.checkpoint(32, 0x1231e8))
            return;
        goto L_1231e8;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(s1) + 0xAA4));
    call.r(v0) = 0xFFFFFFFF80000000ull;
    call.r(v0) = call.r(v0) | 0x20;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(s1) + 0xAA0));
    call.r(v1) = call.r(v1) | call.r(v0);
    call.store<uint32_t>(call.w(s1) + 0xAA4, call.w(v1));
    if (call.r(a0) == 0)
        goto L_123258;
    call.r(a1) = 0x380000;
    call.r(a1) = 0x3854B0;
    if (call.callGuest(8, 0x271790, 0x123228))
        return;
L_123228:
    call.r(a1) = 0x380000;
    if (call.r(v0) == 0)
        goto L_123270;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(s1) + 0xAA0));
    call.r(a1) = 0x385560;
    if (call.callGuest(8, 0x271790, 0x12323c))
        return;
L_12323c:
    call.r(a1) = 0x380000;
    if (call.r(v0) == 0)
        goto L_123270;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(s1) + 0xAA0));
    call.r(a1) = 0x385498;
    if (call.callGuest(8, 0x271790, 0x123250))
        return;
L_123250:
    call.r(a1) = call.r(s2);
    if (call.r(v0) == 0)
        goto L_123274;
L_123258:
    call.r(a0) = call.r(s1);
    call.r(a1) = 0;
    if (call.callGuest(8, 0x245f38, 0x123264))
        return;
L_123264:
    call.r(v0) = call.load<uint8_t>(call.w(s1) + 0xA9);
    call.r(v0) = call.r(v0) & 0xFE;
    call.store<uint8_t>(call.w(s1) + 0xA9, static_cast<uint8_t>(call.w(v0)));
L_123270:
    call.r(a1) = call.r(s2);
L_123274:
    call.r(t0) = 0x13;
    call.r(a2) = Call::sx(call.w(a1) + 0x24);
    call.r(a3) = 1;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
L_123288:
    if (call.r(v1) == 0)
    {
        call.r(a1) = Call::sx(call.w(a1) + 0xC);
        goto L_1232c8;
    }
    call.r(v0) = c005_lh(call, call.w(v1) + 0x88);
    if (call.r(v0) != call.r(t0))
    {
        call.r(a1) = Call::sx(call.w(a1) + 0xC);
        goto L_1232c8;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x74));
    call.r(a0) = 0;
    if (call.r(v1) == 0)
        goto L_1232b4;
    call.r(v0) = c005_lb(call, call.w(v1));
    if (call.r(v0) == call.r(a3))
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
L_1232b4:
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x480));
    call.store<uint8_t>(call.w(a0) + 0x48C, 0);
    call.r(v0) = call.r(v0) | 0x2000;
    call.store<uint32_t>(call.w(a0) + 0x480, call.w(v0));
    call.r(a1) = Call::sx(call.w(a1) + 0xC);
L_1232c8:
    call.r(v0) = c005_sgn(call.r(a1)) < c005_sgn(call.r(a2)) ? 1 : 0;
    if (call.r(v0) != 0)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
        if (call.checkpoint(32, 0x123288))
            return;
        goto L_123288;
    }
    c005_loadQ(call, s0, 0x30);
L_1232d8:
    c005_loadQ(call, s1, 0x20);
    c005_loadQ(call, s2, 0x10);
    c005_loadD(call, ra, 0);
    c005_shrink(call, 0x40);
}
TTA_RESUMES(0x123128, 0x123168, 0x123188, 0x1231e8, 0x1231f0, 0x123228, 0x12323c, 0x123250, 0x123264, 0x123288);

// Sets the object a0's turn rate from f12 through its kind-1 record (+0x74): bit 13 of the record's +0x480 set; with
// f12 <= 0 the record's +0x48C cleared, both rates (+0xCA4, +0xCA8) zeroed and fn_123128(a0, 0); else +0xCA4 =
// -128 / f12. With a1 set, fn_1233b0(a0, 0, f12 = 0) first.
TTA_ROUTINE(0x1232f0, "fn_1232f0", calls, none)
{
    switch (call.from)
    {
    case 0x123348: goto L_123348;
    case 0x123378: goto L_123378;
    default: break;
    }
    c005_grow(call, 0x40);
    c005_saveQ(call, s0, 0x20);
    call.store<uint32_t>(call.sp() + 0x30, call.fbits(20));
    call.r(s0) = call.r(a0);
    c005_saveQ(call, s1, 0x10);
    call.fbits(20) = call.fbits(12);
    c005_saveD(call, ra, 0);
    if (call.r(s0) == 0)
        goto L_123394;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(s0) + 0x74));
    call.r(s1) = 0;
    if (call.r(a0) == 0)
        goto L_12332c;
    call.r(v1) = c005_lb(call, call.w(a0));
    call.r(v0) = 1;
    if (call.r(v1) == call.r(v0))
        call.r(s1) = Call::sx(call.load<uint32_t>(call.w(a0) + 4));
L_12332c:
    if (call.r(s1) == 0)
    {
        c005_loadQ(call, s0, 0x20);
        goto L_123398;
    }
    {
        const bool skip = call.r(a1) == 0;
        call.r(a0) = call.r(s0);
        if (skip)
            goto L_123348;
    }
    call.fbits(12) = 0;
    call.r(a1) = 0;
    if (call.callGuest(8, 0x1233b0, 0x123348))
        return;
L_123348:
    call.fbits(0) = 0;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(s1) + 0x480));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(20), call.fbits(0)));
    call.r(v0) = call.r(v0) | 0x2000;
    call.store<uint32_t>(call.w(s1) + 0x480, call.w(v0));
    if (!bozo::fcond(call.ctx))
        goto L_123380;
    call.store<uint8_t>(call.w(s1) + 0x48C, 0);
    call.r(a0) = call.r(s0);
    call.store<uint32_t>(call.w(s0) + 0xCA8, call.fbits(0));
    call.r(a1) = 0;
    call.store<uint32_t>(call.w(s0) + 0xCA4, call.fbits(0));
    if (call.callGuest(8, 0x123128, 0x123378))
        return;
L_123378:
    c005_loadQ(call, s0, 0x20);
    goto L_123398;
L_123380:
    call.r(at) = 0xFFFFFFFFC3000000ull;
    call.fbits(0) = call.w(at);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(20));
    call.store<uint32_t>(call.w(s0) + 0xCA4, call.fbits(0));
L_123394:
    c005_loadQ(call, s0, 0x20);
L_123398:
    c005_loadQ(call, s1, 0x10);
    c005_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>(call.sp() + 0x30);
    c005_shrink(call, 0x40);
}
TTA_RESUMES(0x1232f0, 0x123348, 0x123378);
