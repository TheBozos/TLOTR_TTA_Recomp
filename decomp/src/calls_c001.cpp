// Routines that call others, batch c001 (decomp/README.md, "Next"). Same rules as calls.cpp: the frame is written as the
// original writes it (sq/lq for the saved s-registers, sd/ld for ra), every call is a callGuest whose return address is
// a label (TTA_RESUMES) where the routine picks up again from the registers and the frame alone. Written close to the
// original's instruction order (its branches as gotos, delay slots where they run); the FPU work goes through the
// engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped: none.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, s0 = 16, s1 = 17, s2 = 18,
                  s3 = 19, s4 = 20, s5 = 21, s6 = 22, s7 = 23, sp = 29, fp = 30, ra = 31;
    inline int64_t c001_sgn(uint64_t v) { return static_cast<int64_t>(v); }

    // addiu sp, sp, -size / addiu sp, sp, size
    inline void c001_grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c001_shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c001_saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c001_loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits of the register.
    inline void c001_saveQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(tta::decomp::at(call.ram, call.sp() + offset, 16), &call.ctx->r[reg], 16);
    }
    inline void c001_loadQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(&call.ctx->r[reg], tta::decomp::at(call.ram, call.sp() + offset, 16), 16);
    }
}

// Looks up a1's 'bogs' entry (fn_188740(a1, 0x73676F62)); when there is one, takes the list fn_117220 gives and, if it
// holds anything, its last element (fn_117250(list, count - 1)); returns the entry, or null when the list's count then
// equals the entry (or no entry).
TTA_ROUTINE(0x1105a8, "fn_1105a8", calls, v0)
{
    switch (call.from)
    {
    case 0x1105c8: goto L_1105c8;
    case 0x1105dc: goto L_1105dc;
    case 0x1105f8: goto L_1105f8;
    case 0x110600: goto L_110600;
    case 0x110610: goto L_110610;
    default: break;
    }
    call.r(a0) = call.r(a1);
    c001_grow(call, 0x30);
    call.r(a1) = 0x73670000ull;
    c001_saveQ(call, s1, 0x10);
    c001_saveQ(call, s0, 0x20);
    c001_saveD(call, ra, 0);
    call.r(a1) = call.r(a1) | 0x6f62ull;
    if (call.callGuest(8, 0x188740, 0x1105c8))
        return;
L_1105c8:;
    call.r(s1) = call.r(v0);
    { const bool c = call.r(s1) == 0; call.r(v0) = 0; if (c) { goto L_110620; } }
    if (call.callGuest(8, 0x117220, 0x1105dc))
        return;
L_1105dc:;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x4u)));
    if (call.r(v1) != 0)
        goto L_1105f0;
    call.r(v0) = call.r(s1);
    goto L_110620;
L_1105f0:;
    if (call.callGuest(8, 0x117220, 0x1105f8))
        return;
L_1105f8:;
    call.r(s0) = call.r(v0);
    if (call.callGuest(8, 0x117220, 0x110600))
        return;
L_110600:;
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x4u)));
    call.r(a0) = call.r(s0);
    call.r(a1) = Call::sx(call.w(a1) + 0xffffffffu);
    if (call.callGuest(8, 0x117250, 0x110610))
        return;
L_110610:;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x4u)));
    { const bool c = call.r(s1) != call.r(v1); call.r(v0) = call.r(s1); if (c) { goto L_110620; } }
    call.r(v0) = 0;
L_110620:;
    c001_loadQ(call, s0, 0x20);
    c001_loadQ(call, s1, 0x10);
    c001_loadD(call, ra, 0);
    c001_shrink(call, 0x30);
}
TTA_RESUMES(0x1105a8, 0x1105c8, 0x1105dc, 0x1105f8, 0x110600, 0x110610);

// Sets up object a0's attachment from *t0 (fn_1105a8): when found, builds it through the 0x3A4F98 manager
// (fn_164880 key 0x56, fn_17d0c8, fn_17d010, fn_1232f0, fn_15d0d0, fn_15d290 with a1-a3), stores it at *t0 and
// a0 + 0x208; otherwise pops the list (fn_117220/fn_117250) and, when the last element's key 0x31 is "onsa"
// (0x61736E6F), runs fn_17d050 on the manager and flags a0 + 0x6DC.
TTA_ROUTINE(0x110638, "fn_110638", calls, none)
{
    switch (call.from)
    {
    case 0x11067c: goto L_11067c;
    case 0x1106a0: goto L_1106a0;
    case 0x1106b8: goto L_1106b8;
    case 0x1106c4: goto L_1106c4;
    case 0x1106d4: goto L_1106d4;
    case 0x1106e4: goto L_1106e4;
    case 0x110700: goto L_110700;
    case 0x110714: goto L_110714;
    case 0x110728: goto L_110728;
    case 0x110730: goto L_110730;
    case 0x110740: goto L_110740;
    case 0x110758: goto L_110758;
    case 0x110774: goto L_110774;
    default: break;
    }
    c001_grow(call, 0x90);
    c001_saveQ(call, s3, 0x50);
    c001_saveQ(call, s1, 0x70);
    call.r(s3) = call.r(a0);
    c001_saveQ(call, s2, 0x60);
    call.r(s1) = call.r(t0);
    c001_saveQ(call, s4, 0x40);
    c001_saveQ(call, s5, 0x30);
    call.r(s4) = call.r(a1);
    c001_saveQ(call, s6, 0x20);
    call.r(s5) = call.r(a2);
    c001_saveQ(call, s0, 0x80);
    call.r(s6) = call.r(a3);
    c001_saveD(call, ra, 0x10);
    call.store<uint8_t>((call.w(s3) + 0x6dcu), 0);
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(s1)));
    if (call.callGuest(8, 0x1105a8, 0x11067c))
        return;
L_11067c:;
    call.r(s2) = call.r(v0);
    { const bool c = call.r(s2) == 0; call.r(v0) = 0x360000ull; if (c) { goto L_11070c; } }
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(s1)));
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xffffb750u)));
    call.r(s0) = 0x3a0000ull;
    call.r(s0) = Call::sx(call.w(s0) + 0x4f98u);
    call.r(a2) = 0x56;
    if (call.callGuest(8, 0x164880, 0x1106a0))
        return;
L_1106a0:;
    call.r(a2) = call.r(v0);
    call.r(a3) = call.r(s6);
    call.r(t0) = call.r(s5);
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s4);
    if (call.callGuest(8, 0x17d0c8, 0x1106b8))
        return;
L_1106b8:;
    call.r(a0) = call.r(s0);
    call.r(a1) = 0;
    if (call.callGuest(8, 0x17d010, 0x1106c4))
        return;
L_1106c4:;
    call.fbits(12) = 0;
    call.r(a0) = call.r(v0);
    call.r(a1) = 0;
    if (call.callGuest(8, 0x1232f0, 0x1106d4))
        return;
L_1106d4:;
    call.r(v0) = call.load<uint8_t>((call.w(s3) + 0x204u));
    call.r(v0) = call.r(v0) | 0x2ull;
    call.store<uint8_t>(call.w(sp), static_cast<uint8_t>(call.w(v0)));
    if (call.callGuest(8, 0x15d0d0, 0x1106e4))
        return;
L_1106e4:;
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(s1)));
    call.r(a0) = call.r(v0);
    call.r(a3) = call.r(s4);
    call.r(t0) = call.r(s5);
    call.r(t1) = call.r(s6);
    call.r(a2) = call.r(sp);
    if (call.callGuest(8, 0x15d290, 0x110700))
        return;
L_110700:;
    call.store<uint32_t>(call.w(s1), call.w(s2));
    call.store<uint32_t>((call.w(s3) + 0x208u), call.w(s2));
    goto L_11077c;
L_11070c:;
    if (call.callGuest(8, 0x117220, 0x110714))
        return;
L_110714:;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x4u)));
    { const bool c = c001_sgn(call.r(v1)) <= 0; c001_loadQ(call, s0, 0x80); if (c) { goto L_110780; } }
    if (call.callGuest(8, 0x117220, 0x110728))
        return;
L_110728:;
    call.r(s0) = call.r(v0);
    if (call.callGuest(8, 0x117220, 0x110730))
        return;
L_110730:;
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x4u)));
    call.r(a0) = call.r(s0);
    call.r(a1) = Call::sx(call.w(a1) + 0xffffffffu);
    if (call.callGuest(8, 0x117250, 0x110740))
        return;
L_110740:;
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x4u)));
    { const bool c = call.r(a1) == 0; call.r(v0) = 0x360000ull; if (c) { goto L_11077c; } }
    call.r(a2) = 0x31;
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xffffb750u)));
    if (call.callGuest(8, 0x164880, 0x110758))
        return;
L_110758:;
    call.r(v1) = 0x61730000ull;
    call.r(v1) = call.r(v1) | 0x6e6full;
    { const bool c = call.r(v0) != call.r(v1); c001_loadQ(call, s0, 0x80); if (c) { goto L_110780; } }
    call.r(a0) = 0x3a0000ull;
    call.r(a0) = Call::sx(call.w(a0) + 0x4f98u);
    if (call.callGuest(8, 0x17d050, 0x110774))
        return;
L_110774:;
    call.r(v0) = 1;
    call.store<uint8_t>((call.w(s3) + 0x6dcu), static_cast<uint8_t>(call.w(v0)));
L_11077c:;
    c001_loadQ(call, s0, 0x80);
L_110780:;
    c001_loadQ(call, s1, 0x70);
    c001_loadQ(call, s2, 0x60);
    c001_loadQ(call, s3, 0x50);
    c001_loadQ(call, s4, 0x40);
    c001_loadQ(call, s5, 0x30);
    c001_loadQ(call, s6, 0x20);
    c001_loadD(call, ra, 0x10);
    c001_shrink(call, 0x90);
}
TTA_RESUMES(0x110638, 0x11067c, 0x1106a0, 0x1106b8, 0x1106c4, 0x1106d4, 0x1106e4, 0x110700, 0x110714, 0x110728,
            0x110730, 0x110740, 0x110758, 0x110774);

// Unless object a0's flag bit 2 (+0x204) is set or a3 has a 'cnat' entry (fn_18cb00): when a2 is not among the
// object's +0x282 keys at +0x210 and has an 'aidA' entry (fn_186da8), takes a2's owner (fn_187188); when the owner and
// a1 differ in fn_17c578's view of the 0x3A4F98 manager, neither is busy (fn_1872f0) and both have +0x9C > 0, sends
// an event 8 (fn_18b328, fn_15d0d0, fn_15d340) from the owner to a1.
TTA_ROUTINE(0x114100, "fn_114100", calls, none)
{
    switch (call.from)
    {
    case 0x114144: goto L_114144;
    case 0x114170: goto L_114170;
    case 0x1141a8: goto L_1141a8;
    case 0x1141b8: goto L_1141b8;
    case 0x1141d0: goto L_1141d0;
    case 0x1141e0: goto L_1141e0;
    case 0x1141f0: goto L_1141f0;
    case 0x114218: goto L_114218;
    case 0x114230: goto L_114230;
    case 0x114244: goto L_114244;
    case 0x114260: goto L_114260;
    default: break;
    }
    c001_grow(call, 0x70);
    c001_saveQ(call, s0, 0x60);
    c001_saveQ(call, s1, 0x50);
    call.r(s0) = call.r(a0);
    c001_saveQ(call, s3, 0x30);
    call.r(s1) = call.r(a2);
    c001_saveQ(call, s2, 0x40);
    call.r(s3) = call.r(a1);
    c001_saveD(call, ra, 0x20);
    call.r(v0) = call.load<uint8_t>((call.w(s0) + 0x204u));
    call.r(v0) = call.r(v0) >> 2;
    call.r(v0) = call.r(v0) & 0x1ull;
    { const bool c = call.r(v0) != 0; call.r(a0) = call.r(a3); if (c) { goto L_114260; } }
    call.r(a1) = 0x74610000ull;
    call.r(a1) = call.r(a1) | 0x636eull;
    if (call.callGuest(8, 0x18cb00, 0x114144))
        return;
L_114144:;
    if (call.r(v0) != 0)
    {
        c001_loadQ(call, s0, 0x60);
        goto L_114264;
    }
    call.r(v0) = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(s0) + 0x282u)))));
    call.r(a2) = 0;
    { const bool c = c001_sgn(call.r(v0)) <= 0; call.r(a1) = 0; if (c) { goto L_114190; } }
    call.r(a3) = call.r(v0);
    call.r(a0) = Call::sx(call.w(s0) + 0x210u);
    call.r(t0) = 1;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
L_114170:;
    call.r(a2) = Call::sx(call.w(a2) + 0x1u);
    call.r(a0) = Call::sx(call.w(a0) + 0x4u);
    call.r(v1) = c001_sgn(call.r(a2)) < c001_sgn(call.r(a3)) ? 1u : 0u;
    call.r(v0) = call.r(s1) ^ call.r(v0);
    { const bool c = call.r(v1) == 0; if (call.r(v0) == 0) call.r(a1) = call.r(t0); if (c) { goto L_114190; } }
    {
        const bool c = call.r(a1) == 0;
        if (c)
        {
            call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
            if (call.checkpoint(32, 0x114170))
                return;
            goto L_114170;
        }
    }
L_114190:;
    { const bool c = call.r(a1) != 0; c001_loadQ(call, s0, 0x60); if (c) { goto L_114264; } }
    call.r(a1) = 0x41640000ull;
    call.r(a0) = call.r(s1);
    call.r(a1) = call.r(a1) | 0x6961ull;
    if (call.callGuest(8, 0x186da8, 0x1141a8))
        return;
L_1141a8:;
    { const bool c = call.r(v0) == 0; c001_loadQ(call, s0, 0x60); if (c) { goto L_114264; } }
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x187188, 0x1141b8))
        return;
L_1141b8:;
    call.r(s0) = 0x3a0000ull;
    call.r(s2) = call.r(v0);
    call.r(s0) = Call::sx(call.w(s0) + 0x4f98u);
    call.r(a1) = call.r(s3);
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x17c578, 0x1141d0))
        return;
L_1141d0:;
    call.r(s1) = call.r(v0);
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(s2);
    if (call.callGuest(8, 0x17c578, 0x1141e0))
        return;
L_1141e0:;
    if (call.r(s1) == call.r(v0))
    {
        c001_loadQ(call, s0, 0x60);
        goto L_114264;
    }
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x1872f0, 0x1141f0))
        return;
L_1141f0:;
    { const bool c = call.r(v0) != 0; c001_loadQ(call, s0, 0x60); if (c) { goto L_114264; } }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(s2) + 0x9cu)));
    if (c001_sgn(call.r(v0)) <= 0)
        goto L_114264;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(s3) + 0x9cu)));
    if (c001_sgn(call.r(v0)) <= 0)
    {
        c001_loadQ(call, s1, 0x50);
        goto L_114268;
    }
    call.r(a0) = call.r(s2);
    if (call.callGuest(8, 0x1872f0, 0x114218))
        return;
L_114218:;
    { const bool c = call.r(v0) != 0; c001_loadQ(call, s0, 0x60); if (c) { goto L_114264; } }
    call.store<uint32_t>((call.w(sp) + 0x10u), call.w(s3));
    call.r(a0) = call.r(s2);
    call.r(a1) = 1;
    if (call.callGuest(8, 0x18b328, 0x114230))
        return;
L_114230:;
    call.r(s0) = call.r(v0);
    { const bool c = call.r(s0) == 0; call.r(v0) = 8; if (c) { goto L_114260; } }
    call.store<uint8_t>(call.w(sp), static_cast<uint8_t>(call.w(v0)));
    if (call.callGuest(8, 0x15d0d0, 0x114244))
        return;
L_114244:;
    call.r(a0) = call.r(v0);
    call.r(a1) = call.r(s0);
    call.r(a3) = call.r(s2);
    call.r(a2) = call.r(sp);
    call.r(t0) = Call::sx(call.w(sp) + 0x10u);
    call.r(t1) = 1;
    if (call.callGuest(8, 0x15d340, 0x114260))
        return;
L_114260:;
    c001_loadQ(call, s0, 0x60);
L_114264:;
    c001_loadQ(call, s1, 0x50);
L_114268:;
    c001_loadQ(call, s2, 0x40);
    c001_loadQ(call, s3, 0x30);
    c001_loadD(call, ra, 0x20);
    c001_shrink(call, 0x70);
}
TTA_RESUMES(0x114100, 0x114144, 0x114170, 0x1141a8, 0x1141b8, 0x1141d0, 0x1141e0, 0x1141f0, 0x114218, 0x114230,
            0x114244, 0x114260);

// fn_113118(a0, a1, mode): mode 3 when a1's +0x88 half is not 13; else 0 when fn_11f2c8(a1), else 3 after
// fn_11f290(a1, 0x1D) when fn_11f260(a1) is false.
TTA_ROUTINE(0x116068, "fn_116068", calls, v0)
{
    switch (call.from)
    {
    case 0x11609c: goto L_11609c;
    case 0x1160b4: goto L_1160b4;
    case 0x1160c8: goto L_1160c8;
    case 0x1160d8: goto L_1160d8;
    default: break;
    }
    c001_grow(call, 0x40);
    c001_saveQ(call, s0, 0x30);
    c001_saveQ(call, s1, 0x20);
    call.r(s0) = call.r(a1);
    c001_saveQ(call, s2, 0x10);
    call.r(s1) = call.r(a0);
    c001_saveD(call, ra, 0);
    call.r(v0) = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(call.load<uint16_t>((call.w(s0) + 0x88u)))));
    call.r(v0) = call.r(v0) ^ 0xdull;
    { const bool c = call.r(v0) != 0; call.r(s2) = 3; if (c) { goto L_1160c8; } }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11f2c8, 0x11609c))
        return;
L_11609c:;
    if (call.r(v0) == 0)
        goto L_1160ac;
    call.r(s2) = 0;
    goto L_1160c8;
L_1160ac:;
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x11f260, 0x1160b4))
        return;
L_1160b4:;
    { const bool c = call.r(v0) != 0; call.r(a0) = call.r(s1); if (c) { goto L_1160cc; } }
    call.r(a0) = call.r(s0);
    call.r(a1) = 0x1d;
    if (call.callGuest(8, 0x11f290, 0x1160c8))
        return;
L_1160c8:;
    call.r(a0) = call.r(s1);
L_1160cc:;
    call.r(a1) = call.r(s0);
    call.r(a2) = call.r(s2);
    if (call.callGuest(8, 0x113118, 0x1160d8))
        return;
L_1160d8:;
    c001_loadQ(call, s0, 0x30);
    c001_loadQ(call, s1, 0x20);
    c001_loadQ(call, s2, 0x10);
    c001_loadD(call, ra, 0);
    c001_shrink(call, 0x40);
}
TTA_RESUMES(0x116068, 0x11609c, 0x1160b4, 0x1160c8, 0x1160d8);

// A random factor around 1: with x = 100 * (fn_167b88()'s float at +0x14C), r = rand (fn_1ba9c8) modulo (int)(2x),
// returns 1 + (r - x) / 10000.
TTA_ROUTINE(0x116a40, "fn_116a40", calls, f0)
{
    switch (call.from)
    {
    case 0x116a58: goto L_116a58;
    case 0x116a88: goto L_116a88;
    default: break;
    }
    c001_grow(call, 0x30);
    c001_saveQ(call, s0, 0x10);
    call.store<uint32_t>((call.w(sp) + 0x20u), call.fbits(20));
    c001_saveD(call, ra, 0);
    if (call.callGuest(8, 0x167b88, 0x116a58))
        return;
L_116a58:;
    call.fbits(0) = call.load<uint32_t>((call.w(v0) + 0x14cu));
    call.r(at) = 0x42c80000ull; // 100.0f
    call.fbits(1) = call.w(at);
    call.fbits(20) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(2) = bozo::fadd(call.ctx, call.fbits(20), call.fbits(20));
    call.fbits(0) = bozo::ps2f::toInt(call.fbits(2));
    call.r(s0) = Call::sx(call.fbits(0));
    { const bool c = call.r(s0) == 0; call.r(v0) = 0; if (c) { goto L_116a90; } }
    if (call.callGuest(8, 0x1ba9c8, 0x116a88))
        return;
L_116a88:;
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(s0));
    call.r(v0) = call.ctx->hi;
L_116a90:;
    { const bool c = c001_sgn(call.r(v0)) < 0; call.r(v1) = Call::sx(call.w(v0) >> 1); if (c) { goto L_116aac; } }
    call.fbits(1) = call.w(v0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(20));
    goto L_116ac8;
L_116aac:;
    call.r(v0) = call.r(v0) & 0x1ull;
    call.r(v0) = call.r(v0) | call.r(v1);
    call.fbits(1) = call.w(v0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(1));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(20));
L_116ac8:;
    call.r(at) = 0x461c0000ull;
    call.r(at) = call.r(at) | 0x4000ull; // 10000.0f
    call.fbits(2) = call.w(at);
    call.r(at) = 0x3f800000ull; // 1.0f
    call.fbits(0) = call.w(at);
    c001_loadQ(call, s0, 0x10);
    call.fbits(1) = bozo::fdiv(call.ctx, call.fbits(1), call.fbits(2));
    c001_loadD(call, ra, 0);
    call.fbits(20) = call.load<uint32_t>((call.w(sp) + 0x20u));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    c001_shrink(call, 0x30);
}
TTA_RESUMES(0x116a40, 0x116a58, 0x116a88);

// When a2 has a 'self' entry (fn_18cb00) only for a1 == a3: finds a1's record (fn_189618 over a2's list, into the
// frame's word); without one, clears a0 + 0x418. Else, over a0's +0x418 slots at +0x69C whose key is a1, arms up to two
// free entries of the slot's 0x28-byte block (+0x41C): cleared links, fn_31dcf8(entry + 0x18 + 0xC, ..., 15), the
// slot's word from +0x424, the slot's vector at +0x428 and the tag 'weap' (0x70616577); then clears a0 + 0x418.
TTA_ROUTINE(0x116e60, "fn_116e60", calls, none)
{
    switch (call.from)
    {
    case 0x116eac: goto L_116eac;
    case 0x116ecc: goto L_116ecc;
    case 0x116ee4: goto L_116ee4;
    case 0x116f10: goto L_116f10;
    case 0x116f70: goto L_116f70;
    case 0x116fa4: goto L_116fa4;
    default: break;
    }
    c001_grow(call, 0xd0);
    c001_saveQ(call, s0, 0xc0);
    c001_saveQ(call, s3, 0x90);
    call.r(s0) = call.r(a2);
    call.store<uint32_t>((call.w(sp) + 0x4u), call.w(a1));
    call.r(s3) = call.r(a0);
    c001_saveQ(call, s1, 0xb0);
    call.r(a1) = 0x666c0000ull;
    c001_saveQ(call, s2, 0xa0);
    call.r(s1) = call.r(a3);
    c001_saveQ(call, s4, 0x80);
    call.r(a0) = call.r(s0);
    c001_saveQ(call, s5, 0x70);
    c001_saveQ(call, s6, 0x60);
    c001_saveQ(call, s7, 0x50);
    c001_saveQ(call, fp, 0x40);
    c001_saveD(call, ra, 0x30);
    call.r(a1) = call.r(a1) | 0x6573ull;
    if (call.callGuest(8, 0x18cb00, 0x116eac))
        return;
L_116eac:;
    { const bool c = call.r(v0) == 0; call.r(v0) = Call::sx(call.load<uint32_t>((call.w(sp) + 0x4u))); if (c) { goto L_116ebc; } }
    if (call.r(v0) != call.r(s1))
    {
        c001_loadQ(call, s0, 0xc0);
        goto L_117030;
    }
L_116ebc:;
    { const bool c = call.r(s0) == 0; call.store<uint32_t>(call.w(sp), 0); if (c) { goto L_116ee4; } }
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x164aa8, 0x116ecc))
        return;
L_116ecc:;
    { const bool c = c001_sgn(call.r(v0)) <= 0; call.r(a2) = call.r(s1); if (c) { goto L_116ee4; } }
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(s0) + 0x4u)));
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(sp) + 0x4u)));
    call.r(a3) = call.r(sp);
    if (call.callGuest(8, 0x189618, 0x116ee4))
        return;
L_116ee4:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(sp)));
    if (call.r(v0) == 0)
    {
        call.store<uint32_t>((call.w(s3) + 0x418u), 0);
        goto L_11702c;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(s3) + 0x418u)));
    { const bool c = c001_sgn(call.r(v0)) <= 0; call.r(a0) = 0; if (c) { goto L_117028; } }
    call.r(v1) = Call::sx(call.w(s3) + 0x69cu);
    call.r(a1) = Call::sx(call.w(s3) + 0x424u);
    call.store<uint32_t>((call.w(sp) + 0x8u), call.w(v1));
    call.store<uint32_t>((call.w(sp) + 0xcu), call.w(a1));
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(sp) + 0x8u)));
L_116f10:;
    call.r(v0) = Call::sx(call.w(a0) + 0x1u);
    call.r(v1) = Call::sx(call.w(a0) << 2);
    call.store<uint32_t>((call.w(sp) + 0x10u), call.w(v0));
    call.r(v1) = Call::sx(call.w(a1) + call.w(v1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(sp) + 0x4u)));
    if (call.r(v0) != call.r(a1))
    {
        call.r(v0) = Call::sx(call.load<uint32_t>((call.w(s3) + 0x418u)));
        goto L_117018;
    }
    call.r(a1) = 0x28;
    call.r(a3) = call.r(v1);
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(a1));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(sp) + 0xcu)));
    call.r(s2) = 0x70610000ull;
    call.r(s6) = 0;
    call.r(s5) = 0;
    call.r(s2) = call.r(s2) | 0x6577ull;
    call.r(s4) = 0xc;
    call.r(s0) = 0;
    call.r(s1) = Call::sx(call.w(v0) + call.w(s3));
    call.r(fp) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = Call::sx(call.w(v0) + 0x41cu);
    call.r(s1) = Call::sx(call.w(s1) + 0x428u);
    call.r(s7) = Call::sx(call.w(s3) + call.w(v0));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(sp)));
L_116f70:;
    call.r(v0) = Call::sx(call.w(a0) + call.w(s0));
    call.r(v1) = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(v0) + 0x24u)))));
    if (call.r(v1) != 0)
    {
        call.r(s5) = Call::sx(call.w(s5) + 0x1u);
        goto L_116ffc;
    }
    call.store<uint32_t>((call.w(v0) + 0xcu), 0);
    call.r(a1) = Call::sx(call.w(s7) + 0x18u);
    c001_saveQ(call, a3, 0x20);
    call.r(a2) = 0xf;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(sp)));
    call.r(s6) = 1;
    call.r(a0) = Call::sx(call.w(a0) + call.w(s4));
    call.r(a0) = Call::sx(call.w(a0) + 0x18u);
    if (call.callGuest(8, 0x31dcf8, 0x116fa4))
        return;
L_116fa4:;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(sp)));
    call.r(v1) = Call::sx(call.w(v1) + call.w(s0));
    call.store<uint8_t>((call.w(v1) + 0x33u), 0);
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(sp)));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(fp)));
    call.r(v0) = Call::sx(call.w(v0) + call.w(s0));
    call.store<uint32_t>((call.w(v0) + 0x14u), call.w(a0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(sp)));
    call.fbits(1) = call.load<uint32_t>(call.w(s1));
    call.r(v1) = Call::sx(call.w(s0) + call.w(v1));
    call.r(v1) = Call::sx(call.w(v1) + 0x18u);
    call.store<uint32_t>(call.w(v1), call.fbits(1));
    call.fbits(0) = call.load<uint32_t>((call.w(s1) + 0x4u));
    call.store<uint32_t>((call.w(v1) + 0x4u), call.fbits(0));
    call.fbits(1) = call.load<uint32_t>((call.w(s1) + 0x8u));
    call.store<uint32_t>((call.w(v1) + 0x8u), call.fbits(1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(sp)));
    call.r(v0) = Call::sx(call.w(v0) + call.w(s0));
    call.store<uint32_t>((call.w(v0) + 0x10u), call.w(s2));
    c001_loadQ(call, a3, 0x20);
    call.store<uint32_t>(call.w(a3), 0);
    call.r(s5) = Call::sx(call.w(s5) + 0x1u);
L_116ffc:;
    call.r(s4) = Call::sx(call.w(s4) + 0x28u);
    call.r(v0) = c001_sgn(call.r(s5)) < 2ll ? 1u : 0u;
    { const bool c = call.r(v0) == 0; call.r(s0) = Call::sx(call.w(s0) + 0x28u); if (c) { goto L_117014; } }
    {
        const bool c = call.r(s6) == 0;
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(sp)));
        if (c)
        {
            if (call.checkpoint(32, 0x116f70))
                return;
            goto L_116f70;
        }
    }
L_117014:;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(s3) + 0x418u)));
L_117018:;
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(sp) + 0x10u)));
    call.r(v0) = c001_sgn(call.r(a0)) < c001_sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a1) = Call::sx(call.load<uint32_t>((call.w(sp) + 0x8u)));
        if (c)
        {
            if (call.checkpoint(32, 0x116f10))
                return;
            goto L_116f10;
        }
    }
L_117028:;
    call.store<uint32_t>((call.w(s3) + 0x418u), 0);
L_11702c:;
    c001_loadQ(call, s0, 0xc0);
L_117030:;
    c001_loadQ(call, s1, 0xb0);
    c001_loadQ(call, s2, 0xa0);
    c001_loadQ(call, s3, 0x90);
    c001_loadQ(call, s4, 0x80);
    c001_loadQ(call, s5, 0x70);
    c001_loadQ(call, s6, 0x60);
    c001_loadQ(call, s7, 0x50);
    c001_loadQ(call, fp, 0x40);
    c001_loadD(call, ra, 0x30);
    c001_shrink(call, 0xd0);
}
TTA_RESUMES(0x116e60, 0x116eac, 0x116ecc, 0x116ee4, 0x116f10, 0x116f70, 0x116fa4);

// (int)max(a1 * (1 - a2 / s[+0x54]) - a2 / s[+0x58], 0), s the record fn_167b88 gives (each call), a1 and a2 as floats.
TTA_ROUTINE(0x117060, "fn_117060", calls, v0)
{
    switch (call.from)
    {
    case 0x117090: goto L_117090;
    case 0x1170ac: goto L_1170ac;
    default: break;
    }
    c001_grow(call, 0x20);
    call.store<uint32_t>((call.w(sp) + 0x18u), call.fbits(21));
    call.store<uint32_t>((call.w(sp) + 0x10u), call.fbits(20));
    call.fbits(21) = call.w(a1);
    call.fbits(21) = bozo::ps2f::fromInt(call.fbits(21));
    call.fbits(20) = call.w(a2);
    call.fbits(20) = bozo::ps2f::fromInt(call.fbits(20));
    c001_saveD(call, ra, 0);
    if (call.callGuest(8, 0x167b88, 0x117090))
        return;
L_117090:;
    call.fbits(0) = call.load<uint32_t>((call.w(v0) + 0x54u));
    call.r(at) = 0x3f800000ull; // 1.0f
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(20), call.fbits(0));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(0));
    call.fbits(21) = bozo::fmul(call.ctx, call.fbits(21), call.fbits(1));
    if (call.callGuest(8, 0x167b88, 0x1170ac))
        return;
L_1170ac:;
    call.fbits(0) = call.load<uint32_t>((call.w(v0) + 0x58u));
    call.fbits(1) = 0;
    call.fbits(20) = bozo::fdiv(call.ctx, call.fbits(20), call.fbits(0));
    call.fbits(21) = bozo::fsub(call.ctx, call.fbits(21), call.fbits(20));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(21), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); if (c) { call.fbits(21) = call.fbits(1); goto L_1170d4; } }
L_1170d4:;
    call.fbits(0) = bozo::ps2f::toInt(call.fbits(21));
    call.r(v0) = Call::sx(call.fbits(0));
    c001_loadD(call, ra, 0);
    call.fbits(21) = call.load<uint32_t>((call.w(sp) + 0x18u));
    call.fbits(20) = call.load<uint32_t>((call.w(sp) + 0x10u));
    c001_shrink(call, 0x20);
}
TTA_RESUMES(0x117060, 0x117090, 0x1170ac);

// 0 without a1 or a2; else, from n = fn_187bf8(a2) and m = fn_187b70(a1): min(m, n) when either is positive (m when
// n is not); otherwise the number of rolls (fn_1ba9c8() % 100 below a3, up to 3) that succeed in a row.
TTA_ROUTINE(0x1170f0, "fn_1170f0", calls, v0)
{
    switch (call.from)
    {
    case 0x117134: goto L_117134;
    case 0x117140: goto L_117140;
    case 0x117160: goto L_117160;
    case 0x117178: goto L_117178;
    case 0x117180: goto L_117180;
    default: break;
    }
    c001_grow(call, 0x50);
    call.r(a0) = call.r(a2);
    c001_saveQ(call, s1, 0x30);
    c001_saveQ(call, s2, 0x20);
    call.r(s1) = 0;
    c001_saveQ(call, s3, 0x10);
    call.r(s2) = call.r(a3);
    c001_saveQ(call, s0, 0x40);
    call.r(s3) = call.r(a1);
    { const bool c = call.r(s3) == 0; c001_saveD(call, ra, 0); if (c) { goto L_117124; } }
    if (call.r(a0) != 0)
        goto L_11712c;
L_117124:;
    call.r(v0) = 0;
    goto L_1171a0;
L_11712c:;
    if (call.callGuest(8, 0x187bf8, 0x117134))
        return;
L_117134:;
    call.r(s0) = call.r(v0);
    call.r(a0) = call.r(s3);
    if (call.callGuest(8, 0x187b70, 0x117140))
        return;
L_117140:;
    { const bool c = c001_sgn(call.r(s0)) > 0; call.r(v1) = c001_sgn(call.r(v0)) < c001_sgn(call.r(s0)) ? 1u : 0u; if (c) { goto L_117150; } }
    if (c001_sgn(call.r(v0)) <= 0)
        goto L_117158;
L_117150:;
    if (call.r(v1) != 0)
        call.r(v0) = call.r(s0);
    goto L_1171a0;
L_117158:;
    if (call.callGuest(8, 0x1ba9c8, 0x117160))
        return;
L_117160:;
    call.r(v1) = 0x64;
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(a0) = call.ctx->hi;
    call.r(a0) = c001_sgn(call.r(a0)) < c001_sgn(call.r(s2)) ? 1u : 0u;
    { const bool c = call.r(a0) == 0; call.r(s0) = 0x64; if (c) { goto L_11719c; } }
L_117178:;
    call.r(s1) = Call::sx(call.w(s1) + 0x1u);
    if (call.callGuest(8, 0x1ba9c8, 0x117180))
        return;
L_117180:;
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(s0));
    call.r(v0) = c001_sgn(call.r(s1)) < 3ll ? 1u : 0u;
    call.r(v1) = call.ctx->hi;
    { const bool c = call.r(v0) == 0; call.r(v0) = c001_sgn(call.r(v1)) < c001_sgn(call.r(s2)) ? 1u : 0u; if (c) { goto L_11719c; } }
    if (call.r(v0) != 0)
    {
        if (call.checkpoint(32, 0x117178))
            return;
        goto L_117178;
    }
L_11719c:;
    call.r(v0) = call.r(s1);
L_1171a0:;
    c001_loadQ(call, s0, 0x40);
    c001_loadQ(call, s1, 0x30);
    c001_loadQ(call, s2, 0x20);
    c001_loadQ(call, s3, 0x10);
    c001_loadD(call, ra, 0);
    c001_shrink(call, 0x50);
}
TTA_RESUMES(0x1170f0, 0x117134, 0x117140, 0x117160, 0x117178, 0x117180);

// Pushes into a ring of 50 records of 0x80 bytes (base at a0, count at a0 + 4): fn_32f9c0(base + (count % 50) * 0x80,
// a1, ...), then count + 1.
TTA_ROUTINE(0x117270, "fn_117270", calls, none)
{
    if (call.from == 0)
    {
        c001_grow(call, 0x20);
        call.r(v1) = 0x32;
        c001_saveQ(call, s0, 0x10);
        c001_saveD(call, ra, 0);
        call.r(s0) = call.r(a0);
        call.r(v0) = Call::sx(call.load<uint32_t>((call.w(s0) + 0x4u)));
        call.r(a2) = Call::sx(call.load<uint32_t>(call.w(s0)));
        bozo::div(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
        call.r(a0) = call.ctx->hi;
        call.r(a0) = Call::sx(call.w(a0) << 7);
        call.r(a0) = Call::sx(call.w(a2) + call.w(a0));
        if (call.callGuest(8, 0x32f9c0, 0x1172a0))
            return;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(s0) + 0x4u)));
    c001_loadD(call, ra, 0);
    call.r(v1) = Call::sx(call.w(v1) + 0x1u);
    call.store<uint32_t>((call.w(s0) + 0x4u), call.w(v1));
    c001_loadQ(call, s0, 0x10);
    c001_shrink(call, 0x20);
}
TTA_RESUMES(0x117270, 0x1172a0);

// The list a0's last element (fn_117250(a0, count - 1), the count at a0 + 4); null when empty.
TTA_ROUTINE(0x1172c0, "fn_1172c0", calls, v0)
{
    if (call.from == 0)
    {
        c001_grow(call, 0x10);
        c001_saveD(call, ra, 0);
        call.r(a1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x4u)));
        { const bool c = c001_sgn(call.r(a1)) <= 0; call.r(v0) = 0; if (c) { goto L_1172dc; } }
        call.r(a1) = Call::sx(call.w(a1) + 0xffffffffu);
        if (call.callGuest(8, 0x117250, 0x1172dc))
            return;
    }
L_1172dc:;
    c001_loadD(call, ra, 0);
    c001_shrink(call, 0x10);
}
TTA_RESUMES(0x1172c0, 0x1172dc);

// The word at +4 of the list a0's last element (fn_1172c0); 0 when empty.
TTA_ROUTINE(0x1172e8, "fn_1172e8", calls, v0)
{
    if (call.from == 0)
    {
        c001_grow(call, 0x10);
        c001_saveD(call, ra, 0);
        if (call.callGuest(8, 0x1172c0, 0x1172f8))
            return;
    }
    if (call.r(v0) != 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x4u)));
        goto L_117304;
    }
    call.r(v0) = 0;
L_117304:;
    c001_loadD(call, ra, 0);
    c001_shrink(call, 0x10);
}
TTA_RESUMES(0x1172e8, 0x1172f8);

// Clears the byte at a0, runs fn_1174c0(a0) and returns a0 (an initializer).
TTA_ROUTINE(0x117490, "fn_117490", calls, v0)
{
    if (call.from == 0)
    {
        c001_grow(call, 0x20);
        c001_saveQ(call, s0, 0x10);
        c001_saveD(call, ra, 0);
        call.r(s0) = call.r(a0);
        call.store<uint8_t>(call.w(s0), 0);
        if (call.callGuest(8, 0x1174c0, 0x1174a8))
            return;
    }
    call.r(v0) = call.r(s0);
    c001_loadD(call, ra, 0);
    c001_loadQ(call, s0, 0x10);
    c001_shrink(call, 0x20);
}
TTA_RESUMES(0x117490, 0x1174a8);
