// Routines that call others, batch c010 (decomp/README.md, "Next"). Same rules as calls.cpp: the frame written as the
// original writes it, each call through Call::callGuest at the original's call site, every return address and every
// loop head with a back-edge checkpoint a label (TTA_RESUMES), where the routine runs on from the guest state alone.
// The FPU and VU0 work goes through the engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped: none.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, s0 = 16, s1 = 17, s2 = 18,
                  s3 = 19, s4 = 20, sp = 29, ra = 31;

    // addiu sp, sp, -size / +size
    inline void c010_grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void c010_shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void c010_saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void c010_loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits.
    inline void c010_saveQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::store128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    inline void c010_loadQ(const Call &call, int reg, uint32_t offset)
    {
        bozo::load128(call.ram, call.ctx, call.rt, call.sp() + offset, &call.ctx->r[reg]);
    }
    // lw (raw word; Call::sx for the register), lb, lh.
    inline uint32_t c010_lw(const Call &call, uint32_t address) { return call.load<uint32_t>(address); }
    inline uint64_t c010_lb(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>(address))));
    }
    inline uint64_t c010_lh(const Call &call, uint32_t address)
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(call.load<uint16_t>(address))));
    }
    // swc1 / lwc1
    inline void c010_swf(const Call &call, uint32_t address, int f) { call.store<uint32_t>(address, call.fbits(f)); }
    inline void c010_lwf(const Call &call, int f, uint32_t address) { call.fbits(f) = call.load<uint32_t>(address); }
}

// fn_140ae0(a0's +0xB0 record's +0xA8 byte, 1, the a1 record's +0xC entry's +4 word, then its +0xC, +0x14 and +0x1C
// words each through fn_2734c0): a converted triple handed on.
TTA_ROUTINE(0x135ff8, "fn_135ff8", calls, none)
{
    switch (call.from)
    {
    case 0x136034: goto L_136034;
    case 0x136040: goto L_136040;
    case 0x13604c: goto L_13604c;
    case 0x136068: goto L_136068;
    default: break;
    }
    c010_grow(call, 0x60);
    c010_saveQ(call, s2, 0x30);
    c010_saveD(call, ra, 0);
    c010_saveQ(call, s0, 0x50);
    c010_saveQ(call, s1, 0x40);
    c010_saveQ(call, s3, 0x20);
    c010_saveQ(call, s4, 0x10);
    call.r(v0) = Call::sx(c010_lw(call, call.w(a1) + 0xcu));
    call.r(v1) = Call::sx(c010_lw(call, call.w(a0) + 0xb0u));
    call.r(a0) = Call::sx(c010_lw(call, call.w(v0) + 0xcu));
    call.r(s3) = call.load<uint8_t>(call.w(v1) + 0xa8u);
    call.r(s4) = Call::sx(c010_lw(call, call.w(v0) + 0x4u));
    call.r(s0) = Call::sx(c010_lw(call, call.w(v0) + 0x14u));
    call.r(s1) = Call::sx(c010_lw(call, call.w(v0) + 0x1cu));
    if (call.callGuest(8, 0x2734c0, 0x136034))
        return;
L_136034:
    call.r(s2) = call.r(v0);
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x2734c0, 0x136040))
        return;
L_136040:
    call.r(s0) = call.r(v0);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x2734c0, 0x13604c))
        return;
L_13604c:
    call.r(a0) = call.r(s3);
    call.r(a2) = call.r(s4);
    call.r(a3) = call.r(s2);
    call.r(t0) = call.r(s0);
    call.r(t1) = call.r(v0);
    call.r(a1) = 1;
    if (call.callGuest(8, 0x140ae0, 0x136068))
        return;
L_136068:
    c010_loadQ(call, s0, 0x50);
    c010_loadQ(call, s1, 0x40);
    c010_loadQ(call, s2, 0x30);
    c010_loadQ(call, s3, 0x20);
    c010_loadQ(call, s4, 0x10);
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x60);
}
TTA_RESUMES(0x135ff8, 0x136034, 0x136040, 0x13604c, 0x136068);

// Looks the name a0 up: fn_136760 gives a bucket of the table at 0x3CEAA8, whose chain (next at +8) is walked comparing
// each node's +0 name with fn_2717f0; the matching node's +4 word, or 0 (also for an empty name).
TTA_ROUTINE(0x136850, "fn_136850", calls, v0)
{
    switch (call.from)
    {
    case 0x136878: goto L_136878;
    case 0x136898: goto L_136898;
    case 0x1368a0: goto L_1368a0;
    default: break;
    }
    c010_grow(call, 0x30);
    c010_saveQ(call, s1, 0x10);
    c010_saveQ(call, s0, 0x20);
    call.r(s1) = call.r(a0);
    c010_saveD(call, ra, 0);
    call.r(v0) = c010_lb(call, call.w(s1));
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_1368bc;
    }
    if (call.callGuest(8, 0x136760, 0x136878))
        return;
L_136878:
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v1) = 0x3CEAA8;
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(s0) = Call::sx(c010_lw(call, call.w(v0)));
    {
        const bool c = call.r(s0) == 0;
        call.r(v0) = 0;
        if (c)
            goto L_1368bc;
    }
    call.r(a0) = Call::sx(c010_lw(call, call.w(s0)));
L_136898:
    call.r(a1) = call.r(s1);
    if (call.callGuest(8, 0x2717f0, 0x1368a0))
        return;
L_1368a0:
    if (call.r(v0) == 0)
    {
        call.r(v0) = Call::sx(c010_lw(call, call.w(s0) + 0x4u));
        goto L_1368bc;
    }
    call.r(s0) = Call::sx(c010_lw(call, call.w(s0) + 0x8u));
    if (call.r(s0) != 0)
    {
        call.r(a0) = Call::sx(c010_lw(call, call.w(s0)));
        if (call.checkpoint(32, 0x136898))
            return;
        goto L_136898;
    }
    call.r(v0) = 0;
L_1368bc:
    c010_loadQ(call, s0, 0x20);
    c010_loadQ(call, s1, 0x10);
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x30);
}
TTA_RESUMES(0x136850, 0x136878, 0x136898, 0x1368a0);

// Runs the handler named by a1's +4 word on (a0, a1): while the byte at 0x35B6E8 is set, only sets bit 0x4000 of a0's
// word when the name differs from the one at 0x386FB8; otherwise fn_137198, else fn_1370d8 then the handler fn_136850
// finds for the name, if any.
TTA_ROUTINE(0x136950, "fn_136950", calls, none)
{
    switch (call.from)
    {
    case 0x136984: goto L_136984;
    case 0x1369a8: goto L_1369a8;
    case 0x1369bc: goto L_1369bc;
    case 0x1369c4: goto L_1369c4;
    case 0x1369d4: goto L_1369d4;
    default: break;
    }
    c010_grow(call, 0x30);
    call.r(v0) = 0x360000;
    c010_saveQ(call, s0, 0x20);
    c010_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a1);
    call.r(v1) = call.load<uint8_t>(0x35B6E8);
    call.r(s1) = call.r(a0);
    c010_saveD(call, ra, 0);
    if (call.r(v1) == 0)
        goto L_13699c;
    call.r(a0) = Call::sx(c010_lw(call, call.w(s0) + 0x4u));
    call.r(a1) = 0x386FB8;
    if (call.callGuest(8, 0x2717f0, 0x136984))
        return;
L_136984:
    {
        const bool c = call.r(v0) != 0;
        c010_loadQ(call, s0, 0x20);
        if (c)
            goto L_1369d8;
    }
    call.r(v0) = Call::sx(c010_lw(call, call.w(s1)));
    call.r(v0) = call.r(v0) | 0x4000u;
    call.store<uint32_t>(call.w(s1), call.w(v0));
    goto L_1369d8;
L_13699c:
    call.r(a0) = call.r(s1);
    call.r(a1) = call.r(s0);
    if (call.callGuest(8, 0x137198, 0x1369a8))
        return;
L_1369a8:
    if (call.r(v0) != 0)
    {
        c010_loadQ(call, s0, 0x20);
        goto L_1369d8;
    }
    call.r(a0) = call.r(s1);
    call.r(a1) = call.r(s0);
    if (call.callGuest(8, 0x1370d8, 0x1369bc))
        return;
L_1369bc:
    call.r(a0) = Call::sx(c010_lw(call, call.w(s0) + 0x4u));
    if (call.callGuest(8, 0x136850, 0x1369c4))
        return;
L_1369c4:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s1);
        if (c)
            goto L_1369d4;
    }
    call.r(a1) = call.r(s0);
    if (call.callGuest(8, call.w(v0), 0x1369d4))
        return;
L_1369d4:
    c010_loadQ(call, s0, 0x20);
L_1369d8:
    c010_loadQ(call, s1, 0x10);
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x30);
}
TTA_RESUMES(0x136950, 0x136984, 0x1369a8, 0x1369bc, 0x1369c4, 0x1369d4);

// fn_11e608(a0's +0xB0 object, a1's +0xC entry's +4 word, a colour on the stack, 0) with f12 = 0.3, f13 = 0.2: the
// colour (0.63, 0, 0, 0.25) when fn_17c578 on the object at 0x3A4F98 answers 1, else (0.55, 0.83, 0.92, 0.25).
TTA_ROUTINE(0x136a30, "fn_136a30", calls, none)
{
    switch (call.from)
    {
    case 0x136a68: goto L_136a68;
    case 0x136a78: goto L_136a78;
    case 0x136b04: goto L_136b04;
    default: break;
    }
    c010_grow(call, 0x50);
    c010_saveQ(call, s1, 0x30);
    c010_saveQ(call, s2, 0x20);
    c010_saveD(call, ra, 0x10);
    c010_saveQ(call, s0, 0x40);
    call.r(s0) = Call::sx(c010_lw(call, call.w(a0) + 0xb0u));
    call.r(v0) = 0x3a0000;
    if (call.r(s0) == 0)
        goto L_136b04;
    call.r(v1) = Call::sx(c010_lw(call, call.w(a1) + 0xcu));
    call.r(s1) = 0x3A4F98;
    call.r(a1) = 0;
    call.r(s2) = Call::sx(c010_lw(call, call.w(v1) + 0x4u));
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x17ac18, 0x136a68))
        return;
L_136a68:
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = call.r(s1);
        if (c)
            goto L_136a9c;
    }
    call.r(a1) = call.r(s0);
    if (call.callGuest(8, 0x17c578, 0x136a78))
        return;
L_136a78:
    call.r(v1) = 1;
    if (call.r(v0) != call.r(v1))
        goto L_136a9c;
    call.fbits(0) = 0;
    call.r(at) = 0x3f2147ae;
    call.fbits(1) = call.w(at);
    call.fbits(2) = call.fbits(0);
    goto L_136ac0;
L_136a9c:
    call.r(at) = 0x3f0ccccd;
    call.fbits(1) = call.w(at);
    call.r(at) = 0x3f547ae1;
    call.fbits(2) = call.w(at);
    call.r(at) = 0x3f6b851f;
    call.fbits(0) = call.w(at);
L_136ac0:
    call.r(at) = 0x3e800000;
    call.fbits(3) = call.w(at);
    call.r(at) = 0x3e99999a;
    call.fbits(12) = call.w(at);
    call.r(a0) = call.r(s0);
    call.r(at) = 0x3e4ccccd;
    call.fbits(13) = call.w(at);
    call.r(a1) = call.r(s2);
    c010_swf(call, call.w(sp), 1);
    call.r(a2) = call.r(sp);
    c010_swf(call, call.w(sp) + 0x4u, 2);
    call.r(a3) = 0;
    c010_swf(call, call.w(sp) + 0x8u, 0);
    c010_swf(call, call.w(sp) + 0xcu, 3);
    if (call.callGuest(8, 0x11e608, 0x136b04))
        return;
L_136b04:
    c010_loadQ(call, s0, 0x40);
    c010_loadQ(call, s1, 0x30);
    c010_loadQ(call, s2, 0x20);
    c010_loadD(call, ra, 0x10);
    c010_shrink(call, 0x50);
}
TTA_RESUMES(0x136a30, 0x136a68, 0x136a78, 0x136b04);

// fn_11e850(a0's +0xB0 object, a1's +0xC entry's +4 word) when there is an object.
TTA_ROUTINE(0x136b20, "fn_136b20", calls, none)
{
    switch (call.from)
    {
    case 0x136b40: goto L_136b40;
    default: break;
    }
    c010_grow(call, 0x10);
    c010_saveD(call, ra, 0);
    call.r(a0) = Call::sx(c010_lw(call, call.w(a0) + 0xb0u));
    {
        const bool c = call.r(a0) == 0;
        c010_loadD(call, ra, 0);
        if (c)
            goto L_136b44;
    }
    call.r(v0) = Call::sx(c010_lw(call, call.w(a1) + 0xcu));
    call.r(a1) = Call::sx(c010_lw(call, call.w(v0) + 0x4u));
    if (call.callGuest(8, 0x11e850, 0x136b40))
        return;
L_136b40:
    c010_loadD(call, ra, 0);
L_136b44:
    c010_shrink(call, 0x10);
}
TTA_RESUMES(0x136b20, 0x136b40);

// 1 when the record a0's slot at index [0x35B068] (8 bytes each, under its +8 count) is empty with the key at 0x35B06C
// and the record's +4 name equals the one at 0x35B064 (fn_2717f0 answering 0); else 0.
TTA_ROUTINE(0x137060, "fn_137060", calls, v0)
{
    switch (call.from)
    {
    case 0x1370bc: goto L_1370bc;
    default: break;
    }
    c010_grow(call, 0x10);
    call.r(a1) = call.r(a0);
    c010_saveD(call, ra, 0);
    call.r(v1) = Call::sx(c010_lw(call, 0x35B068));
    call.r(v0) = Call::sx(c010_lw(call, call.w(a1) + 0x8u));
    call.r(v0) = static_cast<int64_t>(call.r(v1)) < static_cast<int64_t>(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = Call::sx(call.w(v1) << 3);
        if (c)
            goto L_1370c8;
    }
    call.r(v0) = Call::sx(c010_lw(call, call.w(a1) + 0xcu));
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(a0) = Call::sx(c010_lw(call, call.w(v1)));
    {
        const bool c = call.r(a0) != 0;
        call.r(v0) = 0;
        if (c)
            goto L_1370cc;
    }
    call.r(v0) = 0x360000;
    call.r(a0) = Call::sx(c010_lw(call, call.w(v1) + 0x4u));
    call.r(v1) = Call::sx(c010_lw(call, 0x35B06C));
    if (call.r(a0) != call.r(v1))
    {
        call.r(v0) = 0;
        goto L_1370cc;
    }
    call.r(v0) = 0x360000;
    call.r(a0) = Call::sx(c010_lw(call, call.w(a1) + 0x4u));
    call.r(a1) = Call::sx(c010_lw(call, 0x35B064));
    if (call.callGuest(8, 0x2717f0, 0x1370bc))
        return;
L_1370bc:
    call.r(v1) = call.r(v0);
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 1;
        if (c)
            goto L_1370cc;
    }
L_1370c8:
    call.r(v0) = 0;
L_1370cc:
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x10);
}
TTA_RESUMES(0x137060, 0x1370bc);

// When fn_137060(a1) holds: over the four (time, end) pairs at a0 +0x6F0, frees (time -1) those whose end passed the
// clock at +0x6D4 and picks the last free one, which gets (clock, clock + [0x35B070]).
TTA_ROUTINE(0x1370d8, "fn_1370d8", calls, none)
{
    switch (call.from)
    {
    case 0x1370f0: goto L_1370f0;
    case 0x137110: goto L_137110;
    default: break;
    }
    c010_grow(call, 0x20);
    c010_saveQ(call, s0, 0x10);
    call.r(s0) = call.r(a0);
    c010_saveD(call, ra, 0);
    call.r(a0) = call.r(a1);
    if (call.callGuest(8, 0x137060, 0x1370f0))
        return;
L_1370f0:
    {
        const bool c = call.r(v0) == 0;
        call.r(a2) = Call::sx(0xffffffffu);
        if (c)
            goto L_137184;
    }
    call.fbits(3) = 0;
    call.r(at) = 0xffffffffbf800000ull;
    call.fbits(2) = call.w(at); // -1.0f
    call.r(a0) = 0;
    call.r(a1) = Call::sx(call.w(s0) + 0x6f4u);
    call.r(v1) = Call::sx(call.w(s0) + 0x6f0u);
L_137110:
    c010_lwf(call, 0, call.w(v1));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(3)));
    if (bozo::fcond(call.ctx))
    {
        call.r(a2) = call.r(a0);
        goto L_137144;
    }
    c010_lwf(call, 1, call.w(s0) + 0x6d4u);
    c010_lwf(call, 0, call.w(a1));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
    {
        call.r(a0) = Call::sx(call.w(a0) + 0x1u);
        goto L_137148;
    }
    c010_swf(call, call.w(v1), 2);
    call.r(a2) = call.r(a0);
L_137144:
    call.r(a0) = Call::sx(call.w(a0) + 0x1u);
L_137148:
    call.r(a1) = Call::sx(call.w(a1) + 0x8u);
    call.r(v0) = static_cast<int64_t>(call.r(a0)) < 4 ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(v1) = Call::sx(call.w(v1) + 0x8u);
        if (c)
        {
            if (call.checkpoint(32, 0x137110))
                return;
            goto L_137110;
        }
    }
    {
        const bool c = static_cast<int64_t>(call.r(a2)) < 0;
        call.r(v0) = Call::sx(call.w(a2) << 3);
        if (c)
            goto L_137184;
    }
    c010_lwf(call, 2, call.w(s0) + 0x6d4u);
    call.r(v0) = Call::sx(call.w(v0) + 0x6f0u);
    call.r(v1) = 0x360000;
    c010_lwf(call, 1, 0x35B070);
    call.r(v0) = Call::sx(call.w(s0) + call.w(v0));
    c010_swf(call, call.w(v0), 2);
    c010_lwf(call, 0, call.w(s0) + 0x6d4u);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    c010_swf(call, call.w(v0) + 0x4u, 0);
L_137184:
    c010_loadQ(call, s0, 0x10);
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x20);
}
TTA_RESUMES(0x1370d8, 0x1370f0, 0x137110);

// 1 when fn_137060(a1) holds and one of the four end times at a0 +0x6F4 (8 bytes apart) is past the clock at +0x6D4;
// else 0.
TTA_ROUTINE(0x137198, "fn_137198", calls, v0)
{
    switch (call.from)
    {
    case 0x1371b8: goto L_1371b8;
    case 0x1371e0: goto L_1371e0;
    default: break;
    }
    c010_grow(call, 0x30);
    c010_saveQ(call, s0, 0x20);
    c010_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c010_saveD(call, ra, 0);
    call.r(s1) = 0;
    call.r(a0) = call.r(a1);
    if (call.callGuest(8, 0x137060, 0x1371b8))
        return;
L_1371b8:
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = call.r(s1);
        if (c)
            goto L_137208;
    }
    call.r(v1) = Call::sx(call.w(s0) + 0x6f0u);
    c010_lwf(call, 0, call.w(s0) + 0x6d4u);
    c010_lwf(call, 1, call.w(v1) + 0x4u);
    call.r(a0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    call.fbits(2) = call.fbits(0);
    goto L_1371f4;
L_1371e0:
    call.r(v0) = static_cast<int64_t>(call.r(a0)) < 4 ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = Call::sx(call.w(v1) + 0x8u);
        if (c)
            goto L_137204;
    }
    c010_lwf(call, 0, call.w(v1) + 0x4u);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(2), call.fbits(0)));
L_1371f4:
    if (!bozo::fcond(call.ctx))
    {
        call.r(a0) = Call::sx(call.w(a0) + 0x1u);
        if (call.checkpoint(32, 0x1371e0))
            return;
        goto L_1371e0;
    }
    call.r(s1) = 1;
L_137204:
    call.r(v0) = call.r(s1);
L_137208:
    c010_loadQ(call, s0, 0x20);
    c010_loadQ(call, s1, 0x10);
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x30);
}
TTA_RESUMES(0x137198, 0x1371b8, 0x1371e0);

// Whether the object a0 (its value at +0x10, its limit at +0x18) can step by f12: 1 for no object, a limit <= 1 or
// flag 0x40000; else compares fn_13b6e8 of (value + step * fn_13ec98, limit) with that of (value, limit), the
// direction by the step's sign: 1 when it moves the expected way, else 0.
TTA_ROUTINE(0x137220, "fn_137220", calls, v0)
{
    switch (call.from)
    {
    case 0x137298: goto L_137298;
    case 0x1372ac: goto L_1372ac;
    case 0x1372bc: goto L_1372bc;
    case 0x1372d0: goto L_1372d0;
    case 0x1372e4: goto L_1372e4;
    case 0x1372f4: goto L_1372f4;
    default: break;
    }
    c010_grow(call, 0x30);
    c010_saveQ(call, s0, 0x10);
    c010_swf(call, call.w(sp) + 0x20u, 20);
    call.r(s0) = call.r(a0);
    c010_saveD(call, ra, 0);
    {
        const bool c = call.r(s0) == 0;
        call.fbits(20) = call.fbits(12);
        if (c)
            goto L_137270;
    }
    c010_lwf(call, 1, call.w(s0) + 0x18u);
    call.r(at) = 0x3f800000;
    call.fbits(0) = call.w(at); // 1.0f
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(1), call.fbits(0)));
    {
        const bool c = bozo::fcond(call.ctx);
        call.r(v0) = 1;
        if (c)
            goto L_137304;
    }
    call.r(v0) = Call::sx(c010_lw(call, call.w(s0)));
    call.r(v1) = 0x40000;
    call.r(v0) = call.r(v0) & call.r(v1);
    if (call.r(v0) == 0)
        goto L_137278;
L_137270:
    call.r(v0) = 1;
    goto L_137304;
L_137278:
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(20), call.fbits(0)));
    if (!bozo::fcond(call.ctx))
        goto L_1372c8;
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x13ec98, 0x137298))
        return;
L_137298:
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(20));
    c010_lwf(call, 12, call.w(s0) + 0x10u);
    c010_lwf(call, 13, call.w(s0) + 0x18u);
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(0));
    if (call.callGuest(8, 0x13b6e8, 0x1372ac))
        return;
L_1372ac:
    c010_lwf(call, 13, call.w(s0) + 0x18u);
    call.fbits(20) = call.fbits(0);
    c010_lwf(call, 12, call.w(s0) + 0x10u);
    if (call.callGuest(8, 0x13b6e8, 0x1372bc))
        return;
L_1372bc:
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(20)));
    call.r(v0) = 1;
    goto L_1372fc;
L_1372c8:
    call.r(a0) = call.r(s0);
    if (call.callGuest(8, 0x13ec98, 0x1372d0))
        return;
L_1372d0:
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(20));
    c010_lwf(call, 12, call.w(s0) + 0x10u);
    c010_lwf(call, 13, call.w(s0) + 0x18u);
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(0));
    if (call.callGuest(8, 0x13b6e8, 0x1372e4))
        return;
L_1372e4:
    c010_lwf(call, 13, call.w(s0) + 0x18u);
    call.fbits(20) = call.fbits(0);
    c010_lwf(call, 12, call.w(s0) + 0x10u);
    if (call.callGuest(8, 0x13b6e8, 0x1372f4))
        return;
L_1372f4:
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(20), call.fbits(0)));
    call.r(v0) = 1;
L_1372fc:
    if (!bozo::fcond(call.ctx))
        call.r(v0) = 0;
L_137304:
    c010_loadQ(call, s0, 0x10);
    c010_loadD(call, ra, 0);
    c010_lwf(call, 20, call.w(sp) + 0x20u);
    c010_shrink(call, 0x30);
}
TTA_RESUMES(0x137220, 0x137298, 0x1372ac, 0x1372bc, 0x1372d0, 0x1372e4, 0x1372f4);

// For the object a0 and slot a1 (-1: none): unless fn_13fa70 says it is already so, fn_13f760(a0, a1, a2, f12); then
// clears bit 0x4000 of a0's word (1 back) and in every case bit 0x40001 (0 back for slot -1).
TTA_ROUTINE(0x137318, "fn_137318", calls, v0)
{
    switch (call.from)
    {
    case 0x137354: goto L_137354;
    case 0x137370: goto L_137370;
    default: break;
    }
    c010_grow(call, 0x50);
    call.r(v0) = Call::sx(0xffffffffu);
    c010_saveQ(call, s0, 0x30);
    c010_saveQ(call, s1, 0x20);
    call.r(s0) = call.r(a1);
    c010_saveQ(call, s2, 0x10);
    call.r(s1) = call.r(a0);
    c010_swf(call, call.w(sp) + 0x40u, 20);
    call.r(s2) = call.r(a2);
    c010_saveD(call, ra, 0);
    call.fbits(20) = call.fbits(12);
    {
        const bool c = call.r(s0) == call.r(v0);
        call.r(a1) = 0;
        if (c)
            goto L_137384;
    }
    call.r(a1) = call.r(s0);
    if (call.callGuest(8, 0x13fa70, 0x137354))
        return;
L_137354:
    if (call.r(v0) != 0)
    {
        call.r(v0) = Call::sx(c010_lw(call, call.w(s1)));
        goto L_137374;
    }
    call.r(a1) = call.r(s0);
    call.r(a2) = call.r(s2);
    call.fbits(12) = call.fbits(20);
    call.r(a0) = call.r(s1);
    if (call.callGuest(8, 0x13f760, 0x137370))
        return;
L_137370:
    call.r(v0) = Call::sx(c010_lw(call, call.w(s1)));
L_137374:
    call.r(v1) = Call::sx(0xffffbfffu);
    call.r(a1) = 1;
    call.r(v0) = call.r(v0) & call.r(v1);
    call.store<uint32_t>(call.w(s1), call.w(v0));
L_137384:
    call.r(a0) = Call::sx(c010_lw(call, call.w(s1)));
    call.r(v1) = 0xfffffffffffbfffeull;
    c010_loadQ(call, s0, 0x30);
    call.r(a0) = call.r(a0) & call.r(v1);
    c010_loadQ(call, s2, 0x10);
    call.store<uint32_t>(call.w(s1), call.w(a0));
    call.r(v0) = call.r(a1);
    c010_loadQ(call, s1, 0x20);
    c010_loadD(call, ra, 0);
    c010_lwf(call, 20, call.w(sp) + 0x40u);
    c010_shrink(call, 0x50);
}
TTA_RESUMES(0x137318, 0x137354, 0x137370);

// fn_137318(a0, fn_134160(a1, a0), a2, f12) when both a0 and a1 are set; else 0.
TTA_ROUTINE(0x1373c0, "fn_1373c0", calls, v0)
{
    switch (call.from)
    {
    case 0x1373fc: goto L_1373fc;
    case 0x137410: goto L_137410;
    default: break;
    }
    c010_grow(call, 0x40);
    call.r(v0) = 0;
    c010_saveQ(call, s0, 0x20);
    c010_saveQ(call, s1, 0x10);
    call.r(s0) = call.r(a0);
    c010_swf(call, call.w(sp) + 0x30u, 20);
    call.r(a0) = call.r(a1);
    c010_saveD(call, ra, 0);
    call.r(s1) = call.r(a2);
    {
        const bool c = call.r(s0) == 0;
        call.fbits(20) = call.fbits(12);
        if (c)
            goto L_137410;
    }
    if (call.r(a0) == 0)
    {
        c010_loadQ(call, s0, 0x20);
        goto L_137414;
    }
    call.r(a1) = call.r(s0);
    if (call.callGuest(8, 0x134160, 0x1373fc))
        return;
L_1373fc:
    call.r(a0) = call.r(s0);
    call.r(a1) = call.r(v0);
    call.r(a2) = call.r(s1);
    call.fbits(12) = call.fbits(20);
    if (call.callGuest(8, 0x137318, 0x137410))
        return;
L_137410:
    c010_loadQ(call, s0, 0x20);
L_137414:
    c010_loadQ(call, s1, 0x10);
    c010_loadD(call, ra, 0);
    c010_lwf(call, 20, call.w(sp) + 0x30u);
    c010_shrink(call, 0x40);
}
TTA_RESUMES(0x1373c0, 0x1373fc, 0x137410);

// fn_1373c0(a0, a1, 0) with f12 = 0.
TTA_ROUTINE(0x137510, "fn_137510", calls, v0)
{
    if (call.from == 0)
    {
        c010_grow(call, 0x10);
        call.fbits(12) = 0;
        c010_saveD(call, ra, 0);
        call.r(a2) = 0;
        if (call.callGuest(8, 0x1373c0, 0x137524))
            return;
    }
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x10);
}
TTA_RESUMES(0x137510, 0x137524);

// fn_1373c0(a0, a1, 1, f12).
TTA_ROUTINE(0x137530, "fn_137530", calls, v0)
{
    if (call.from == 0)
    {
        c010_grow(call, 0x10);
        c010_saveD(call, ra, 0);
        call.r(a2) = 1;
        if (call.callGuest(8, 0x1373c0, 0x137540))
            return;
    }
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x10);
}
TTA_RESUMES(0x137530, 0x137540);

// fn_13f760(a0, a1, ...) and clearing bit 0x4000 of a0's word (1 back) unless a1 is -1 (0 back); bit 0x40001 cleared
// in every case.
TTA_ROUTINE(0x137550, "fn_137550", calls, v0)
{
    switch (call.from)
    {
    case 0x137574: goto L_137574;
    default: break;
    }
    c010_grow(call, 0x20);
    call.r(a3) = 0;
    c010_saveQ(call, s0, 0x10);
    call.r(v0) = Call::sx(0xffffffffu);
    c010_saveD(call, ra, 0);
    {
        const bool c = call.r(a1) == call.r(v0);
        call.r(s0) = call.r(a0);
        if (c)
            goto L_137588;
    }
    if (call.callGuest(8, 0x13f760, 0x137574))
        return;
L_137574:
    call.r(v0) = Call::sx(c010_lw(call, call.w(s0)));
    call.r(v1) = Call::sx(0xffffbfffu);
    call.r(a3) = 1;
    call.r(v0) = call.r(v0) & call.r(v1);
    call.store<uint32_t>(call.w(s0), call.w(v0));
L_137588:
    call.r(a0) = Call::sx(c010_lw(call, call.w(s0)));
    call.r(v1) = 0xfffffffffffbfffeull;
    c010_loadD(call, ra, 0);
    call.r(a0) = call.r(a0) & call.r(v1);
    call.r(v0) = call.r(a3);
    call.store<uint32_t>(call.w(s0), call.w(a0));
    c010_loadQ(call, s0, 0x10);
    c010_shrink(call, 0x20);
}
TTA_RESUMES(0x137550, 0x137574);

// fn_137550 for a set a0; else 0.
TTA_ROUTINE(0x1375b0, "fn_1375b0", calls, v0)
{
    switch (call.from)
    {
    case 0x1375cc: goto L_1375cc;
    default: break;
    }
    c010_grow(call, 0x10);
    {
        const bool c = call.r(a0) != 0;
        c010_saveD(call, ra, 0);
        if (c)
            goto L_1375c4;
    }
    call.r(v0) = 0;
    goto L_1375cc;
L_1375c4:
    if (call.callGuest(8, 0x137550, 0x1375cc))
        return;
L_1375cc:
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x10);
}
TTA_RESUMES(0x1375b0, 0x1375cc);

// fn_139ed0(a1, entry's +0x14 word, entry's +0 word) for the 24-byte entry a0's +8 halfword indexes in the table at
// a0's +4 record's +0x1C; -1 for a missing piece.
TTA_ROUTINE(0x137b68, "fn_137b68", calls, v0)
{
    switch (call.from)
    {
    case 0x137ba8: goto L_137ba8;
    default: break;
    }
    c010_grow(call, 0x10);
    {
        const bool c = call.r(a0) == 0;
        c010_saveD(call, ra, 0);
        if (c)
            goto L_137bb0;
    }
    call.r(v0) = Call::sx(c010_lw(call, call.w(a0) + 0x4u));
    if (call.r(v0) == 0)
    {
        call.r(v0) = Call::sx(0xffffffffu);
        goto L_137bb4;
    }
    call.r(a2) = Call::sx(c010_lw(call, call.w(v0) + 0x1cu));
    {
        const bool c = call.r(a2) == 0;
        call.r(v1) = 0x18;
        if (c)
            goto L_137bb0;
    }
    call.r(v0) = c010_lh(call, call.w(a0) + 0x8u);
    call.r(a0) = call.r(a1);
    call.r(a1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(v0) = Call::sx(call.w(a1) + call.w(a2));
    call.r(a2) = Call::sx(c010_lw(call, call.w(v0)));
    call.r(a1) = Call::sx(c010_lw(call, call.w(v0) + 0x14u));
    if (call.callGuest(8, 0x139ed0, 0x137ba8))
        return;
L_137ba8:
    c010_loadD(call, ra, 0);
    goto L_137bb8;
L_137bb0:
    call.r(v0) = Call::sx(0xffffffffu);
L_137bb4:
    c010_loadD(call, ra, 0);
L_137bb8:
    c010_shrink(call, 0x10);
}
TTA_RESUMES(0x137b68, 0x137ba8);

// As fn_137b68 with the arguments the other way (a1 the destination), the result kept; -1 for a missing piece.
TTA_ROUTINE(0x137bc0, "fn_137bc0", calls, v0)
{
    switch (call.from)
    {
    case 0x137bfc: goto L_137bfc;
    default: break;
    }
    c010_grow(call, 0x10);
    call.r(a2) = call.r(a1);
    {
        const bool c = call.r(a0) == 0;
        c010_saveD(call, ra, 0);
        if (c)
            goto L_137c0c;
    }
    call.r(a1) = Call::sx(c010_lw(call, call.w(a0) + 0x4u));
    {
        const bool c = call.r(a1) == 0;
        call.r(v1) = 0x18;
        if (c)
            goto L_137c0c;
    }
    call.r(v0) = c010_lh(call, call.w(a0) + 0x8u);
    call.r(a1) = Call::sx(c010_lw(call, call.w(a1) + 0x1cu));
    call.r(a0) = call.r(a2);
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
    call.r(a2) = Call::sx(c010_lw(call, call.w(v0)));
    call.r(a1) = Call::sx(c010_lw(call, call.w(v0) + 0x14u));
    if (call.callGuest(8, 0x139ed0, 0x137bfc))
        return;
L_137bfc:
    call.r(v1) = call.r(v0);
    call.r(a0) = Call::sx(0xffffffffu);
    {
        const bool c = call.r(v1) != call.r(a0);
        c010_loadD(call, ra, 0);
        if (c)
            goto L_137c14;
    }
L_137c0c:
    call.r(v0) = Call::sx(0xffffffffu);
    c010_loadD(call, ra, 0);
L_137c14:
    c010_shrink(call, 0x10);
}
TTA_RESUMES(0x137bc0, 0x137bfc);

// Scales the rotation quaternion at a0 by f12: made w >= 0 (negated whole) and w <= 1, the half angle from fn_278c30
// (acos) times f12, then the axis rescaled to sin and w set to cos of it (fn_1b9f70) when the axis is not ~0.
TTA_ROUTINE(0x138838, "fn_138838", calls, none)
{
    switch (call.from)
    {
    case 0x1388bc: goto L_1388bc;
    case 0x138904: goto L_138904;
    case 0x13893c: goto L_13893c;
    default: break;
    }
    c010_grow(call, 0x30);
    call.fbits(0) = 0;
    c010_saveQ(call, s0, 0x10);
    c010_swf(call, call.w(sp) + 0x20u, 20);
    call.r(s0) = call.r(a0);
    c010_saveD(call, ra, 0);
    c010_swf(call, call.w(sp) + 0x28u, 21);
    c010_lwf(call, 3, call.w(s0) + 0xcu);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(3), call.fbits(0)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.fbits(20) = call.fbits(12);
        if (c)
            goto L_138894;
    }
    c010_lwf(call, 2, call.w(s0));
    call.fbits(3) = call.fbits(3) ^ 0x80000000u;
    c010_lwf(call, 0, call.w(s0) + 0x4u);
    c010_lwf(call, 1, call.w(s0) + 0x8u);
    call.fbits(2) = call.fbits(2) ^ 0x80000000u;
    call.fbits(0) = call.fbits(0) ^ 0x80000000u;
    c010_swf(call, call.w(s0) + 0xcu, 3);
    call.fbits(1) = call.fbits(1) ^ 0x80000000u;
    c010_swf(call, call.w(s0), 2);
    c010_swf(call, call.w(s0) + 0x4u, 0);
    c010_swf(call, call.w(s0) + 0x8u, 1);
L_138894:
    c010_lwf(call, 0, call.w(s0) + 0xcu);
    call.r(at) = 0x3f800000;
    call.fbits(1) = call.w(at); // 1.0f
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    if (bozo::fcond(call.ctx))
        c010_swf(call, call.w(s0) + 0xcu, 1);
    c010_lwf(call, 12, call.w(s0) + 0xcu);
    if (call.callGuest(8, 0x278c30, 0x1388bc))
        return;
L_1388bc:
    {
        auto &vf = call.ctx->vu0_vf;
        call.fbits(21) = bozo::fmul(call.ctx, call.fbits(20), call.fbits(0));
        bozo::load128(call.ram, call.ctx, call.rt, call.w(s0), &vf[9]);
        bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
        bozo::vu0::mul(call.ctx, vf[9], vf[9], vf[9], 14);
        bozo::vu0::add(call.ctx, call.ctx->vu0_acc, vf[9], bozo::vu0::bc(vf[9], 1), 8);
        bozo::vu0::madd(call.ctx, vf[9], call.ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[9], 2), 8);
        std::memcpy(&call.ctx->r[t0], &vf[9], 16);
    }
    call.fbits(20) = call.w(t0);
    call.r(at) = 0x33d6bf95;
    call.fbits(0) = call.w(at); // 1e-7f
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(20)));
    if (!bozo::fcond(call.ctx))
    {
        c010_loadQ(call, s0, 0x10);
        goto L_138944;
    }
    call.fbits(12) = call.fbits(21);
    if (call.callGuest(8, 0x1b9f70, 0x138904))
        return;
L_138904:
    {
        auto &vf = call.ctx->vu0_vf;
        call.fbits(0) = bozo::frsqrt(call.ctx, call.fbits(0), call.fbits(20));
        bozo::load128(call.ram, call.ctx, call.rt, call.w(s0), &vf[9]);
        bozo::load128(call.ram, call.ctx, call.rt, call.w(s0), &vf[12]);
        call.r(t0) = Call::sx(call.fbits(0));
        std::memcpy(&vf[11], &call.ctx->r[t0], 16);
        bozo::vu0::mul(call.ctx, vf[12], vf[9], bozo::vu0::bc(vf[11], 0), 14);
        bozo::store128(call.ram, call.ctx, call.rt, call.w(s0), &vf[12]);
    }
    call.r(at) = 0x3fc90fdb;
    call.fbits(12) = call.w(at); // pi / 2
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(21), call.fbits(12));
    if (call.callGuest(8, 0x1b9f70, 0x13893c))
        return;
L_13893c:
    c010_swf(call, call.w(s0) + 0xcu, 0);
    c010_loadQ(call, s0, 0x10);
L_138944:
    c010_loadD(call, ra, 0);
    c010_lwf(call, 21, call.w(sp) + 0x28u);
    c010_lwf(call, 20, call.w(sp) + 0x20u);
    c010_shrink(call, 0x30);
}
TTA_RESUMES(0x138838, 0x1388bc, 0x138904, 0x13893c);

// fn_138838(a0, f12), then the vector at a0 +0x10 scaled by f12 * f13.
TTA_ROUTINE(0x138958, "fn_138958", calls, none)
{
    switch (call.from)
    {
    case 0x13897c: goto L_13897c;
    default: break;
    }
    c010_grow(call, 0x30);
    c010_saveQ(call, s0, 0x10);
    c010_swf(call, call.w(sp) + 0x20u, 20);
    call.r(s0) = call.r(a0);
    c010_swf(call, call.w(sp) + 0x28u, 21);
    call.fbits(20) = call.fbits(12);
    c010_saveD(call, ra, 0);
    call.fbits(21) = call.fbits(13);
    if (call.callGuest(8, 0x138838, 0x13897c))
        return;
L_13897c:
    call.fbits(20) = bozo::fmul(call.ctx, call.fbits(20), call.fbits(21));
    c010_lwf(call, 1, call.w(s0) + 0x10u);
    c010_lwf(call, 2, call.w(s0) + 0x14u);
    c010_lwf(call, 0, call.w(s0) + 0x18u);
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(20));
    c010_loadD(call, ra, 0);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(20));
    c010_lwf(call, 21, call.w(sp) + 0x28u);
    call.fbits(2) = bozo::fmul(call.ctx, call.fbits(2), call.fbits(20));
    c010_swf(call, call.w(s0) + 0x10u, 1);
    c010_swf(call, call.w(s0) + 0x18u, 0);
    c010_swf(call, call.w(s0) + 0x14u, 2);
    c010_loadQ(call, s0, 0x10);
    c010_lwf(call, 20, call.w(sp) + 0x20u);
    c010_shrink(call, 0x30);
}
TTA_RESUMES(0x138958, 0x13897c);

// fn_138958(a0, 1 / f12, 1.0).
TTA_ROUTINE(0x1389c0, "fn_1389c0", calls, none)
{
    if (call.from == 0)
    {
        call.r(at) = 0x3f800000;
        call.fbits(13) = call.w(at); // 1.0f
        c010_grow(call, 0x10);
        c010_saveD(call, ra, 0);
        call.fbits(12) = bozo::fdiv(call.ctx, call.fbits(13), call.fbits(12));
        if (call.callGuest(8, 0x138958, 0x1389dc))
            return;
    }
    c010_loadD(call, ra, 0);
    c010_shrink(call, 0x10);
}
TTA_RESUMES(0x1389c0, 0x1389dc);
