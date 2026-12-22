// Small leaf routines, batch l11. Not named yet where the subsystem is not understood: fn_ADDRESS. Each does exactly
// what the original does to memory and to every register it writes, temporaries included (the block after "Left as
// the original leaves them", where the temporaries are not already written in line).
//
// Skipped:
//   0x134600  runs a VU0 microprogram (vcallms 0xDB0, bozo_vu0_callms)
//   0x23a5e8  runs a VU0 microprogram (vcallms 0xA80, bozo_vu0_callms)
//   0x1b9fd0  runs a VU0 microprogram (vcallms 0xD38, bozo_vu0_callms)
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12,
                  t5 = 13, t6 = 14;
    inline int64_t l11Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t l11Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t l11Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    inline uint64_t l11Lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }

    // The point at `vec` through the 4x4 matrix at `mat` (vf1-vf4 its rows, vf9 the point, vf10 the result), stored
    // as a quadword at a1.
    inline void l11Transform(const Call &call, uint32_t mat, uint32_t vec)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        bozo::load128(call.ram, call.ctx, call.rt, mat, &vf[1]);
        bozo::load128(call.ram, call.ctx, call.rt, (mat + 0x10u), &vf[2]);
        bozo::load128(call.ram, call.ctx, call.rt, (mat + 0x20u), &vf[3]);
        bozo::load128(call.ram, call.ctx, call.rt, (mat + 0x30u), &vf[4]);
        bozo::load128(call.ram, call.ctx, call.rt, vec, &vf[9]);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[9], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[9], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[9], 2), 15);
        bozo::vu0::madd(call.ctx, vf[10], acc, vf[4], bozo::vu0::bc(vf[9], 3), 15);
        bozo::store128(call.ram, call.ctx, call.rt, call.w(a1), &vf[10]);
    }
}

// strlen over 128-bit MMI compares: 16 bytes at a time once aligned (pceqb against zero), the zero byte's index found
// with plzcw and the lookup table at 0x379E80 (a3 holds its address in both words).
TTA_ROUTINE(0x271954, "fn_271954", leaf, v0)
{
    auto &q = call.ctx->r;
    switch (call.from)
    {
    case 0x271978: goto L_271978;
    case 0x271980: goto L_271980;
    default: break;
    }
    call.r(a2) = 0x379E80;
    call.r(a1) = call.r(a0) & 0xF;
    q[a3] = bozo::mmi::pextlw(q[a2], q[a2]);
    {
        const bool c = call.r(a1) != 0;
        call.r(v0) = call.r(a0);
        if (c)
            goto L_2719fc;
    }
L_271978:
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &q[t3]);
L_271980:
    q[t4] = bozo::mmi::pceqb(q[t3], q[0]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x10u), &q[t3]);
    {
        const bool c = call.r(t4) != 0;
        q[t0] = bozo::mmi::pcpyud(q[t4], q[0]);
        if (c)
            goto L_2719c8;
    }
    call.r(v0) = Call::sx(call.w(v0) + 0x8u);
    if (call.r(t0) == 0)
    {
        call.r(v0) = Call::sx(call.w(v0) + 0x8u);
        if (call.checkpoint(32, 0x271980))
            return;
        goto L_271980;
    }
    call.r(t1) = 0 - call.r(t0);
    call.r(v0) = Call::sx(call.w(v0) - call.w(a0));
    call.r(t2) = call.r(t1) & call.r(t0);
    q[t3] = bozo::mmi::plzcw(q[t2], q[t3]);
    call.r(t3) = call.r(t3) + call.r(a3);
    q[t4] = bozo::mmi::prot3w(q[t3]);
    call.r(t0) = l11Sx8(call.load<uint8_t>(call.w(t3)));
    call.r(t1) = l11Sx8(call.load<uint8_t>(call.w(t4) + 0x20u));
    call.r(v0) = Call::sx(call.w(v0) + call.w(t0));
    call.r(v0) = Call::sx(call.w(v0) + call.w(t1));
    return;
L_2719c8:
    call.r(t1) = 0 - call.r(t4);
    call.r(v0) = Call::sx(call.w(v0) - call.w(a0));
    call.r(t2) = call.r(t1) & call.r(t4);
    q[t3] = bozo::mmi::plzcw(q[t2], q[t3]);
    call.r(t3) = call.r(t3) + call.r(a3);
    q[t4] = bozo::mmi::prot3w(q[t3]);
    call.r(t0) = l11Sx8(call.load<uint8_t>(call.w(t3)));
    call.r(t1) = l11Sx8(call.load<uint8_t>(call.w(t4) + 0x20u));
    call.r(v0) = Call::sx(call.w(v0) + call.w(t0));
    call.r(v0) = Call::sx(call.w(v0) + call.w(t1));
    return;
L_2719fc:
    // An unaligned start: the first 16 bytes through ldl/ldr.
    call.r(t4) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v0), call.r(t4));
    call.r(t4) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(v0) + 0x7u), call.r(t4));
    call.r(a2) = ~(call.r(a1) | 0);
    call.r(t2) = bozo::ldr(call.ram, call.ctx, call.rt, (call.w(v0) + 0x8u), call.r(t2));
    call.r(t2) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(v0) + 0xFu), call.r(t2));
    call.r(a2) = call.r(a2) & 0xF;
    q[t5] = bozo::mmi::pceqb(q[t4], q[0]);
    q[t6] = bozo::mmi::pceqb(q[t2], q[0]);
    {
        const bool c = call.r(t5) != 0;
        call.r(a2) = Call::sx(call.w(a2) + 0x1u);
        if (c)
            goto L_271a50;
    }
    {
        const bool c = call.r(t6) == 0;
        call.r(v0) = Call::sx(call.w(v0) + call.w(a2));
        if (c)
        {
            if (call.checkpoint(32, 0x271978))
                return;
            goto L_271978;
        }
    }
    call.r(t0) = 0 - call.r(t6);
    call.r(t1) = call.r(t0) & call.r(t6);
    q[v0] = bozo::mmi::plzcw(q[t1], q[v0]);
    call.r(v0) = call.r(v0) + call.r(a3);
    q[v1] = bozo::mmi::prot3w(q[v0]);
    call.r(a0) = l11Sx8(call.load<uint8_t>(call.w(v0) + 0x40u));
    call.r(a1) = l11Sx8(call.load<uint8_t>(call.w(v1) + 0x60u));
    call.r(v0) = Call::sx(call.w(a0) + call.w(a1));
    return;
L_271a50:
    call.r(t1) = 0 - call.r(t5);
    call.r(t2) = call.r(t1) & call.r(t5);
    q[v0] = bozo::mmi::plzcw(q[t2], q[v0]);
    call.r(v0) = call.r(v0) + call.r(a3);
    q[v1] = bozo::mmi::prot3w(q[v0]);
    call.r(a0) = l11Sx8(call.load<uint8_t>(call.w(v0)));
    call.r(a1) = l11Sx8(call.load<uint8_t>(call.w(v1) + 0x20u));
    call.r(v0) = Call::sx(call.w(a0) + call.w(a1));
}
TTA_RESUMES(0x271954, 0x271978, 0x271980);

// An object's point in world space into the quadword at a1: when its target (+0x18) has a kind-1 owner (+0x74) with
// a bone table (+0xE0) and a bone index (+0x1C6, not -1), that bone's matrix times the target's +0x10 point;
// otherwise the object's own matrix (*(+0x20)) times its point at +0x30.
TTA_ROUTINE(0x24c510, "fn_24c510", leaf, none)
{
    call.r(t0) = l11Lw(call, call.w(a0) + 0x18u);
    {
        const bool c = call.r(t0) == 0;
        call.r(v1) = Call::sx(call.w(a0) + 0x30u);
        if (c)
            goto L_24c598;
    }
    call.r(a2) = l11Lw(call, call.w(t0) + 0x74u);
    {
        const bool c = call.r(a2) == 0;
        call.r(a3) = 0;
        if (c)
            goto L_24c538;
    }
    call.r(v1) = l11Sx8(call.load<uint8_t>(call.w(a2)));
    call.r(v0) = 1;
    if (call.r(v1) == call.r(v0))
        call.r(a3) = l11Lw(call, call.w(a2) + 0x4u);
L_24c538:
    {
        const bool c = call.r(a3) == 0;
        call.r(v1) = Call::sx(call.w(a0) + 0x30u);
        if (c)
            goto L_24c598;
    }
    call.r(a2) = l11Lw(call, call.w(a3) + 0xE0u);
    {
        const bool c = call.r(a2) == 0;
        call.r(v0) = Call::sx(0xFFFFFFFFu);
        if (c)
            goto L_24c598;
    }
    call.r(v1) = l11Sx16(call.load<uint16_t>(call.w(a3) + 0x1C6u));
    if (call.r(v1) == call.r(v0))
    {
        call.r(v1) = Call::sx(call.w(a0) + 0x30u);
        goto L_24c598;
    }
    call.r(v0) = Call::sx(call.w(v1) << 6);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a2));
    call.r(v1) = Call::sx(call.w(t0) + 0x10u);
    call.r(v0) = Call::sx(call.w(v0) + 0x30u);
    l11Transform(call, call.w(v1), call.w(v0));
    return;
L_24c598:
    call.r(v0) = l11Lw(call, call.w(a0) + 0x20u);
    l11Transform(call, call.w(v0), call.w(v1));
}

// Adds the step at +0x2C (a halfword) to two sets of 16-bit counters: for each of the +0x12 records (0x50 bytes, from
// *(+0x20)) its +0x3D entries' halfwords at +0x10 (0xC apart), then the halfword at +6 of each of the +0x14 entries
// (0xC bytes, from *(+0x24)).
TTA_ROUTINE(0x219a40, "fn_219a40", leaf, none)
{
    switch (call.from)
    {
    case 0x219a58: goto L_219a58;
    case 0x219a78: goto L_219a78;
    case 0x219ac0: goto L_219ac0;
    default: break;
    }
    call.r(a3) = call.r(a0);
    call.r(v0) = l11Sx16(call.load<uint16_t>(call.w(a3) + 0x12u));
    {
        const bool c = l11Sgn(call.r(v0)) <= 0;
        call.r(a1) = 0;
        if (c)
            goto L_219ab0;
    }
    call.r(t1) = 0x50;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a1), call.w(t1));
L_219a58:
    call.r(v1) = l11Lw(call, call.w(a3) + 0x20u);
    call.r(t0) = Call::sx(call.w(a1) + 0x1u);
    call.r(a2) = Call::sx(call.w(v1) + call.w(a0));
    call.r(v0) = l11Sx8(call.load<uint8_t>(call.w(a2) + 0x3Du));
    {
        const bool c = l11Sgn(call.r(v0)) <= 0;
        call.r(a1) = 0;
        if (c)
            goto L_219a9c;
    }
    call.r(a0) = call.r(a2);
L_219a78:
    call.r(v1) = call.load<uint16_t>(call.w(a0) + 0x10u);
    call.r(a1) = Call::sx(call.w(a1) + 0x1u);
    call.r(v0) = call.load<uint16_t>(call.w(a3) + 0x2Cu);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.store<uint16_t>(call.w(a0) + 0x10u, static_cast<uint16_t>(call.w(v1)));
    call.r(v0) = l11Sx8(call.load<uint8_t>(call.w(a2) + 0x3Du));
    call.r(v0) = l11Sgn(call.r(a1)) < l11Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a0) = Call::sx(call.w(a0) + 0xCu);
        if (c)
        {
            if (call.checkpoint(32, 0x219a78))
                return;
            goto L_219a78;
        }
    }
L_219a9c:
    call.r(v0) = l11Sx16(call.load<uint16_t>(call.w(a3) + 0x12u));
    call.r(a1) = call.r(t0);
    call.r(v0) = l11Sgn(call.r(a1)) < l11Sgn(call.r(v0)) ? 1u : 0u;
    if (call.r(v0) != 0)
    {
        call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a1), call.w(t1));
        if (call.checkpoint(32, 0x219a58))
            return;
        goto L_219a58;
    }
L_219ab0:
    call.r(v0) = l11Sx16(call.load<uint16_t>(call.w(a3) + 0x14u));
    {
        const bool c = l11Sgn(call.r(v0)) <= 0;
        call.r(a1) = 0;
        if (c)
            return;
    }
    call.r(a2) = 0;
L_219ac0:
    call.r(a0) = l11Lw(call, call.w(a3) + 0x24u);
    call.r(a1) = Call::sx(call.w(a1) + 0x1u);
    call.r(v0) = call.load<uint16_t>(call.w(a3) + 0x2Cu);
    call.r(a0) = Call::sx(call.w(a0) + call.w(a2));
    call.r(v1) = call.load<uint16_t>(call.w(a0) + 0x6u);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.store<uint16_t>(call.w(a0) + 0x6u, static_cast<uint16_t>(call.w(v1)));
    call.r(v0) = l11Sx16(call.load<uint16_t>(call.w(a3) + 0x14u));
    call.r(v0) = l11Sgn(call.r(a1)) < l11Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a2) = Call::sx(call.w(a2) + 0xCu);
        if (c)
        {
            if (call.checkpoint(32, 0x219ac0))
                return;
            goto L_219ac0;
        }
    }
}
TTA_RESUMES(0x219a40, 0x219a58, 0x219a78, 0x219ac0);

// Builds a perspective projection matrix at a0 from f12-f16 (the identity's layout first, then the terms: f13 the near
// plane, f14 the far one, f15 and f16 the screen extents scaled by f13 / f12).
TTA_ROUTINE(0x1b9cc0, "fn_1b9cc0", leaf, none)
{
    R5900Context *const ctx = call.ctx;
    auto &q = ctx->r;
    uint32_t *const f = &call.fbits(0);
    f[16] = bozo::fmul(ctx, f[13], f[16]);
    f[15] = bozo::fmul(ctx, f[13], f[15]);
    f[16] = bozo::fdiv(ctx, f[16], f[12]);
    f[15] = bozo::fdiv(ctx, f[15], f[12]);
    q[t0] = bozo::mmi::pand(q[0], q[0]);
    call.r(t0) = 0x3F800000;
    bozo::store128(call.ram, ctx, call.rt, call.w(a0), &q[t0]);
    q[t0] = bozo::mmi::pextlw(q[t0], q[0]);
    bozo::store128(call.ram, ctx, call.rt, (call.w(a0) + 0x10u), &q[t0]);
    q[t1] = bozo::mmi::pextlw(q[0], q[t0]);
    bozo::store128(call.ram, ctx, call.rt, (call.w(a0) + 0x20u), &q[t1]);
    q[t1] = bozo::mmi::pextlw(q[t0], q[0]);
    bozo::store128(call.ram, ctx, call.rt, (call.w(a0) + 0x30u), &q[t1]);
    f[0] = bozo::fmul(ctx, f[14], f[13]);
    call.r(at) = 0xFFFFFFFFC0000000ull;
    f[3] = call.w(at);
    f[4] = bozo::fsub(ctx, f[14], f[13]);
    call.r(at) = 0x3F800000;
    f[2] = call.w(at);
    f[1] = bozo::fadd(ctx, f[13], f[13]);
    call.store<uint32_t>(call.w(a0) + 0x3Cu, 0);
    f[16] = bozo::fadd(ctx, f[16], f[16]);
    call.store<uint32_t>(call.w(a0) + 0x2Cu, f[2]);
    f[0] = bozo::fmul(ctx, f[0], f[3]);
    f[15] = bozo::fadd(ctx, f[15], f[15]);
    f[14] = bozo::fadd(ctx, f[14], f[13]);
    f[16] = bozo::fdiv(ctx, f[1], f[16]);
    f[0] = bozo::fdiv(ctx, f[0], f[4]);
    f[1] = bozo::fdiv(ctx, f[1], f[15]);
    f[14] = bozo::fdiv(ctx, f[14], f[4]);
    call.store<uint32_t>(call.w(a0) + 0x14u, f[16]);
    call.store<uint32_t>(call.w(a0) + 0x38u, f[0]);
    call.store<uint32_t>(call.w(a0), f[1]);
    call.store<uint32_t>(call.w(a0) + 0x28u, f[14]);
}

// Inserts the node a0 into the doubly linked list headed at 0x35BA94 (prev +0x124, next +0x128), sorted by the float
// at +0 (after the last node whose key is <= a0's); counts the insertions at 0x35BA90.
TTA_ROUTINE(0x1727c8, "fn_1727c8", leaf, none)
{
    if (call.from == 0x172808)
        goto L_172808;
    call.r(v1) = 0x360000;
    call.r(a3) = 0x360000;
    call.r(v0) = l11Lw(call, call.w(v1) + 0xFFFFBA90u);
    call.r(t0) = call.r(a3);
    call.r(a1) = l11Lw(call, call.w(a3) + 0xFFFFBA94u);
    call.r(a2) = 0;
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    {
        const bool c = call.r(a1) == 0;
        call.store<uint32_t>(call.w(v1) + 0xFFFFBA90u, call.w(v0));
        if (c)
            goto L_172854;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a1));
    call.fbits(1) = call.load<uint32_t>(call.w(a0));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
    {
        call.store<uint32_t>(call.w(a0) + 0x128u, call.w(a1));
        goto L_17282c;
    }
    call.r(a2) = call.r(a1);
L_172808:
    call.r(a1) = l11Lw(call, call.w(a2) + 0x128u);
    if (call.r(a1) == 0)
    {
        call.store<uint32_t>(call.w(a0) + 0x128u, 0);
        goto L_172848;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(1)));
    if (bozo::fcond(call.ctx))
    {
        call.r(a2) = call.r(a1);
        if (call.checkpoint(32, 0x172808))
            return;
        goto L_172808;
    }
    call.store<uint32_t>(call.w(a0) + 0x128u, call.w(a1));
L_17282c:
    call.store<uint32_t>(call.w(a1) + 0x124u, call.w(a0));
    {
        const bool c = call.r(a2) == 0;
        call.store<uint32_t>(call.w(a0) + 0x124u, call.w(a2));
        if (c)
        {
            call.store<uint32_t>(call.w(t0) + 0xFFFFBA94u, call.w(a0));
            return;
        }
    }
    call.store<uint32_t>(call.w(a2) + 0x128u, call.w(a0));
    return;
L_172848:
    call.store<uint32_t>(call.w(a0) + 0x124u, call.w(a2));
    call.store<uint32_t>(call.w(a2) + 0x128u, call.w(a0));
    return;
L_172854:
    call.store<uint32_t>(call.w(a0) + 0x128u, 0);
    call.store<uint32_t>(call.w(a0) + 0x124u, 0);
    call.store<uint32_t>(call.w(a3) + 0xFFFFBA94u, call.w(a0));
}
TTA_RESUMES(0x1727c8, 0x172808);

// 1 when a1 is one of the codes 2, 3, 4, 11, 19, 2002 or 2008; else 0.
TTA_ROUTINE(0x178ca8, "fn_178ca8", leaf, v0)
{
    call.r(v0) = 0xB;
    {
        const bool c = call.r(a1) == call.r(v0);
        call.r(v0) = l11Sgn(call.r(a1)) < 12 ? 1u : 0u;
        if (c)
            goto L_178d04;
    }
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = l11Sgn(call.r(a1)) < 5 ? 1u : 0u;
        if (c)
            goto L_178cd4;
    }
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = l11Sgn(call.r(a1)) < 2 ? 1u : 0u;
        if (c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0;
        if (c)
            return;
    }
    call.r(v0) = 1;
    return;
L_178cd4:
    call.r(v0) = 0x7D2;
    {
        const bool c = call.r(a1) == call.r(v0);
        call.r(v0) = l11Sgn(call.r(a1)) < 2003 ? 1u : 0u;
        if (c)
            goto L_178d04;
    }
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0x13;
        if (c)
            goto L_178cf8;
    }
    {
        const bool c = call.r(a1) == call.r(v0);
        call.r(v0) = 0;
        if (c)
            goto L_178d04;
    }
    return;
L_178cf8:
    call.r(v0) = 0x7D8;
    {
        const bool c = call.r(a1) != call.r(v0);
        call.r(v0) = 0;
        if (c)
            return;
    }
L_178d04:
    call.r(v0) = 1;
}

// Resets a record: its +0 byte, +4, +0x28 = a1, the bytes +0x2EC and +0x120, words +0x2E8 and +0x1D4, and eight
// entries of six parallel arrays (words at +0x2C = 1, +0x6C, +0x160, +0x1B4, +0x310; bytes at +0x184 and +0x1AC).
TTA_ROUTINE(0x173900, "fn_173900", leaf, none)
{
    if (call.from == 0)
    {
        call.store<uint32_t>(call.w(a0) + 0x28u, call.w(a1));
        call.r(a2) = 1;
        call.store<uint8_t>(call.w(a0), 0);
        call.r(v0) = Call::sx(call.w(a0) + 0x160u);
        call.store<uint32_t>(call.w(a0) + 0x4u, 0);
        call.r(v1) = Call::sx(call.w(a0) + 0x1ACu);
        call.store<uint8_t>(call.w(a0) + 0x2ECu, 0);
        call.r(a1) = 7;
    }
    // 0x173920: the loop's head.
    for (;;)
    {
        call.store<uint8_t>(call.w(v1) + 0xFFFFFFD8u, 0);
        call.r(a1) = Call::sx(call.w(a1) + 0xFFFFFFFFu);
        call.store<uint32_t>(call.w(v0) + 0xFFFFFECCu, call.w(a2));
        call.store<uint32_t>(call.w(v0) + 0xFFFFFF0Cu, 0);
        call.store<uint32_t>(call.w(v0) + 0x1B0u, 0);
        call.store<uint8_t>(call.w(v1), 0);
        call.store<uint32_t>(call.w(v0) + 0x54u, 0);
        call.r(v1) = Call::sx(call.w(v1) + 0x1u);
        call.store<uint32_t>(call.w(v0), 0);
        const bool more = l11Sgn(call.r(a1)) >= 0;
        call.r(v0) = Call::sx(call.w(v0) + 0x4u);
        if (!more)
            break;
        if (call.checkpoint(32, 0x173920))
            return;
    }
    call.store<uint32_t>(call.w(a0) + 0x2E8u, 0);
    call.store<uint8_t>(call.w(a0) + 0x120u, 0);
    call.store<uint32_t>(call.w(a0) + 0x1D4u, 0);
}
TTA_RESUMES(0x173900, 0x173920);

// The index of the first free slot (word 0) of the 16 slots of 0xC bytes after a0's header; -1 when the header word
// is 16 (full) or none is free.
TTA_ROUTINE(0x17d550, "fn_17d550", leaf, v0)
{
    switch (call.from)
    {
    case 0x17d568: goto L_17d568;
    case 0x17d578: goto L_17d578;
    default: break;
    }
    call.r(v0) = l11Lw(call, call.w(a0));
    call.r(v1) = 0x10;
    {
        const bool c = call.r(v0) != call.r(v1);
        call.r(a0) = Call::sx(call.w(a0) + 0xCu);
        if (c)
            goto L_17d570;
    }
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    return;
L_17d568:
    call.r(v0) = call.r(a1);
    return;
L_17d570:
    call.r(a1) = 0;
L_17d578:
    {
        const bool c = !(call.r(a1) < 0x10ull);
        call.r(v0) = call.r(a1) < 0x10ull ? 1u : 0u;
        call.r(v1) = 0;
        if (!c)
            call.r(v1) = l11Lw(call, call.w(a0));
    }
    if (call.r(v1) == 0)
    {
        if (call.checkpoint(32, 0x17d568))
            return;
        goto L_17d568;
    }
    call.r(a1) = Call::sx(call.w(a1) + 0x1u);
    call.r(v0) = l11Sgn(call.r(a1)) < 16 ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a0) = Call::sx(call.w(a0) + 0xCu);
        if (c)
        {
            if (call.checkpoint(32, 0x17d578))
                return;
            goto L_17d578;
        }
    }
    call.r(v0) = Call::sx(0xFFFFFFFFu);
}
TTA_RESUMES(0x17d550, 0x17d568, 0x17d578);

// The entry of the range table at 0x35DDF8 (35 entries of 0xC bytes: low, high) whose range holds a0; null if none.
TTA_ROUTINE(0x1aea50, "fn_1aea50", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v0) = 0x360000;
        call.r(v1) = 0x35DDF8;
        call.r(a1) = 0x35DF9C;
        call.r(v0) = l11Lw(call, call.w(v1));
    }
    // 0x1aea60: the loop's head.
    for (;;)
    {
        call.r(v0) = l11Sgn(call.r(a0)) < l11Sgn(call.r(v0)) ? 1u : 0u;
        if (call.r(v0) == 0)
        {
            call.r(v0) = l11Lw(call, call.w(v1) + 0x4u);
            call.r(v0) = l11Sgn(call.r(v0)) < l11Sgn(call.r(a0)) ? 1u : 0u;
            if (call.r(v0) == 0)
            {
                call.r(v0) = call.r(v1);
                return;
            }
        }
        call.r(v1) = Call::sx(call.w(v1) + 0xCu);
        call.r(v0) = l11Sgn(call.r(v1)) < l11Sgn(call.r(a1)) ? 1u : 0u;
        if (call.r(v0) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(v0) = l11Lw(call, call.w(v1));
        if (call.checkpoint(32, 0x1aea60))
            return;
    }
}
TTA_RESUMES(0x1aea50, 0x1aea60);

// Points each of an object's +0xA6 children (pointers at +0xE4, 0x14 apart) back at the object's +0x40 (child +0x90).
TTA_ROUTINE(0x24ca58, "fn_24ca58", leaf, none)
{
    if (call.from == 0)
    {
        call.r(v0) = l11Sx16(call.load<uint16_t>(call.w(a0) + 0xA6u));
        {
            const bool c = l11Sgn(call.r(v0)) <= 0;
            call.r(a1) = 0;
            if (c)
                return;
        }
        call.r(a2) = Call::sx(call.w(a0) + 0x40u);
        call.r(v1) = Call::sx(call.w(a0) + 0xE4u);
    }
    // 0x24ca70: the loop's head.
    for (;;)
    {
        call.r(v0) = l11Lw(call, call.w(v1));
        if (call.r(v0) != 0)
            call.store<uint32_t>(call.w(v0) + 0x90u, call.w(a2));
        call.r(v0) = l11Sx16(call.load<uint16_t>(call.w(a0) + 0xA6u));
        call.r(a1) = Call::sx(call.w(a1) + 0x1u);
        call.r(v0) = l11Sgn(call.r(a1)) < l11Sgn(call.r(v0)) ? 1u : 0u;
        const bool more = call.r(v0) != 0;
        call.r(v1) = Call::sx(call.w(v1) + 0x14u);
        if (!more)
            return;
        if (call.checkpoint(32, 0x24ca70))
            return;
    }
}
TTA_RESUMES(0x24ca58, 0x24ca70);

// A float test chosen by the flags a0: f14 < f13 when exactly one of bits 0 and 1 is set, else f13 < 0.
TTA_ROUTINE(0x13b798, "fn_13b798", leaf, v0)
{
    call.r(v0) = call.r(a0) & 0x1;
    call.r(a0) = call.r(a0) & 0x2;
    {
        const bool c = call.r(a0) == 0;
        call.r(v1) = 0;
        if (c)
            goto L_13b7bc;
    }
    call.r(v0) = call.r(v0) ^ 0x1;
    if (call.r(v0) != 0)
        goto L_13b7c4;
    goto L_13b7d0;
L_13b7bc:
    if (call.r(v0) == 0)
        goto L_13b7d0;
L_13b7c4:
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(14), call.fbits(13)));
    goto L_13b7dc;
L_13b7d0:
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(13), call.fbits(0)));
L_13b7dc:
    if (bozo::fcond(call.ctx))
        call.r(v1) = 1;
    call.r(v0) = call.r(v1);
}

// With t = *a0 and the index i = t's word at +4 (also stored at a0 + 8): the word at t + 0xC + i * 0xC; 0 when i is
// -1 or not below 16 (unsigned).
TTA_ROUTINE(0x17e1b0, "fn_17e1b0", leaf, v0)
{
    call.r(a1) = l11Lw(call, call.w(a0));
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    call.r(v1) = l11Lw(call, call.w(a1) + 0x4u);
    {
        const bool c = call.r(v1) == call.r(v0);
        call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v1));
        if (c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(v0) = call.r(v1) < 0x10ull ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0xC;
        if (!c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(v0));
    call.r(v0) = Call::sx(call.w(a0) + call.w(a1));
    call.r(v0) = l11Lw(call, call.w(v0) + 0xCu);
}

// Copies six words from a1 to a0 (unless a1 is a0 or null).
TTA_ROUTINE(0x17ff50, "fn_17ff50", leaf, none)
{
    if (call.r(a0) == call.r(a1))
        return;
    if (call.r(a1) == 0)
        return;
    call.r(v0) = l11Lw(call, call.w(a1));
    call.store<uint32_t>(call.w(a0), call.w(v0));
    call.r(v1) = l11Lw(call, call.w(a1) + 0x4u);
    call.store<uint32_t>(call.w(a0) + 0x4u, call.w(v1));
    call.r(v0) = l11Lw(call, call.w(a1) + 0x8u);
    call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v0));
    call.r(v1) = l11Lw(call, call.w(a1) + 0xCu);
    call.store<uint32_t>(call.w(a0) + 0xCu, call.w(v1));
    call.r(v0) = l11Lw(call, call.w(a1) + 0x10u);
    call.store<uint32_t>(call.w(a0) + 0x10u, call.w(v0));
    call.r(v1) = l11Lw(call, call.w(a1) + 0x14u);
    call.store<uint32_t>(call.w(a0) + 0x14u, call.w(v1));
}

// 1 when no node of the list at +0x4AC (next at +0) has bit 4 of its flags (+8) set; else 0.
TTA_ROUTINE(0x1b1ad0, "fn_1b1ad0", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v1) = l11Lw(call, call.w(a0) + 0x4ACu);
        if (call.r(v1) == 0)
        {
            call.r(v0) = 1;
            return;
        }
        call.r(v0) = l11Lw(call, call.w(v1) + 0x8u);
    }
    // 0x1b1ae0: the loop's head.
    for (;;)
    {
        call.r(v0) = call.r(v0) & 0x10;
        if (call.r(v0) != 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(v1) = l11Lw(call, call.w(v1));
        if (call.r(v1) == 0)
        {
            call.r(v0) = 1;
            return;
        }
        call.r(v0) = l11Lw(call, call.w(v1) + 0x8u);
        if (call.checkpoint(32, 0x1b1ae0))
            return;
    }
}
TTA_RESUMES(0x1b1ad0, 0x1b1ae0);

// Writes five constant header words into a record at a0 (+0, +8, +0xCC, +0x2D0, +0x2F4) and clears +0x2F8 and +0x2FC.
TTA_ROUTINE(0x21ea28, "fn_21ea28", leaf, none)
{
    call.r(v0) = 0x6E018000;
    call.r(v1) = 0x6030C001;
    call.r(a1) = 0x6C20C041;
    call.r(a2) = 0x6F10C031;
    call.r(a3) = 0x17000000;
    call.store<uint32_t>(call.w(a0), call.w(v0));
    call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v1));
    call.store<uint32_t>(call.w(a0) + 0xCCu, call.w(a1));
    call.store<uint32_t>(call.w(a0) + 0x2D0u, call.w(a2));
    call.store<uint32_t>(call.w(a0) + 0x2F4u, call.w(a3));
    call.store<uint32_t>(call.w(a0) + 0x2FCu, 0);
    call.store<uint32_t>(call.w(a0) + 0x2F8u, 0);
}

// Appends the node a0 to the doubly linked list at 0x3F2A38 (head) / 0x3F2A3C (tail); next at +0xC, prev at +0x10.
TTA_ROUTINE(0x1d50e0, "fn_1d50e0", leaf, none)
{
    call.r(v0) = 0x3F0000;
    call.r(v1) = call.r(v0);
    call.r(v0) = l11Lw(call, call.w(v0) + 0x2A3Cu);
    if (call.r(v0) == 0)
    {
        call.r(v0) = 0x3F0000;
        call.store<uint32_t>(call.w(v0) + 0x2A38u, call.w(a0));
    }
    else
        call.store<uint32_t>(call.w(v0) + 0xCu, call.w(a0));
    call.r(v0) = l11Lw(call, call.w(v1) + 0x2A3Cu);
    call.store<uint32_t>(call.w(a0) + 0xCu, 0);
    call.store<uint32_t>(call.w(a0) + 0x10u, call.w(v0));
    call.store<uint32_t>(call.w(v1) + 0x2A3Cu, call.w(a0));
}

// 1 when the words at +4 and +8 are both set and differ; else 0.
TTA_ROUTINE(0x153518, "fn_153518", leaf, v0)
{
    call.r(v1) = l11Lw(call, call.w(a0) + 0x4u);
    call.r(v0) = 0;
    if (call.r(v1) == 0)
        return;
    call.r(a0) = l11Lw(call, call.w(a0) + 0x8u);
    if (call.r(a0) == 0)
        return;
    call.r(v0) = 1;
    if (call.r(v1) != call.r(a0))
        return;
    call.r(v0) = 0;
}

// The float at +0xC4 of the record at +0xAA0 of the object a0 when its flags (+0x98) have bit 27 set, else of the
// record at 0xAA0 (no object).
TTA_ROUTINE(0x186c78, "fn_186c78", leaf, f0)
{
    {
        const bool c = call.r(a0) == 0;
        call.r(v0) = 0;
        if (!c)
        {
            call.r(v0) = l11Lw(call, call.w(a0) + 0x98u);
            call.r(v0) = Call::sx(call.w(v0) >> 27);
            call.r(v0) = call.r(v0) & 0x1;
            if (call.r(v0) == 0)
                call.r(a0) = 0;
            call.r(v0) = call.r(a0);
        }
    }
    call.r(v0) = l11Lw(call, call.w(v0) + 0xAA0u);
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0xC4u);
}

// Resets a record: +0 and +0x24 to 1.0, +0x30 and +0x40 cleared, the quadword at +0x50 from vf0 (0, 0, 0, 1).
TTA_ROUTINE(0x1a0d00, "fn_1a0d00", leaf, none)
{
    call.r(at) = 0x3F800000;
    call.fbits(0) = call.w(at);
    call.r(v0) = Call::sx(call.w(a0) + 0x50u);
    call.store<uint32_t>(call.w(a0) + 0x40u, 0);
    call.store<uint32_t>(call.w(a0), call.fbits(0));
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->vu0_vf[0]);
    call.r(a0) = Call::sx(call.w(a0) + 0x10u);
    call.store<uint32_t>(call.w(a0) + 0x14u, call.fbits(0));
    call.store<uint32_t>(call.w(a0) + 0x20u, 0);
}

// Stores the byte a2 at a0 + a1 when a1 < 2 (unsigned).
TTA_ROUTINE(0x15c948, "fn_15c948", leaf, none)
{
    call.r(a2) = Call::sx(call.w(a2) << 24);
    call.r(v0) = call.r(a1) < 0x2ull ? 1u : 0u;
    call.r(a2) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(a2)) >> 24));
    if (call.r(v0) == 0)
        return;
    call.r(v0) = Call::sx(call.w(a0) + call.w(a1));
    call.store<uint8_t>(call.w(v0), static_cast<uint8_t>(call.w(a2)));
}

// Entry a0 of the 0x68-byte table at *0x3D4990.
TTA_ROUTINE(0x169828, "fn_169828", leaf, v0)
{
    call.r(v0) = 0x68;
    call.r(v1) = 0x3D0000;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v0));
    call.r(v0) = l11Lw(call, call.w(v1) + 0x4990u);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
}

// Copies three words (a point) from a0 to a1, through f0 and f1.
TTA_ROUTINE(0x157478, "fn_157478", leaf, none)
{
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    call.store<uint32_t>(call.w(a1), call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x4u);
    call.store<uint32_t>(call.w(a1) + 0x4u, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x8u);
    call.store<uint32_t>(call.w(a1) + 0x8u, call.fbits(0));
}

// The word at 0x35BD54 is not 2.
TTA_ROUTINE(0x17c498, "fn_17c498", leaf, v0)
{
    call.r(v1) = 0x360000;
    call.r(v0) = l11Lw(call, call.w(v1) + 0xFFFFBD54u);
    call.r(v0) = call.r(v0) ^ 0x2;
    call.r(v0) = 0 < call.r(v0) ? 1u : 0u;
}

// The word at 0x35BD54 is 1.
TTA_ROUTINE(0x15e088, "fn_15e088", leaf, v0)
{
    call.r(v1) = 0x360000;
    call.r(v0) = l11Lw(call, call.w(v1) + 0xFFFFBD54u);
    call.r(v0) = call.r(v0) ^ 0x1;
    call.r(v0) = call.r(v0) < 0x1ull ? 1u : 0u;
}

// *a0 - *a1 (a sort comparator on the first word).
TTA_ROUTINE(0x1d7fa8, "fn_1d7fa8", leaf, v0)
{
    call.r(v1) = l11Lw(call, call.w(a0));
    call.r(v0) = l11Lw(call, call.w(a1));
    call.r(v0) = Call::sx(call.w(v1) - call.w(v0));
}

// (a1 << 16) | a0 | a2.
TTA_ROUTINE(0x1a48d8, "fn_1a48d8", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a1) << 16);
    call.r(v0) = call.r(v0) | call.r(a0);
    call.r(v0) = call.r(v0) | call.r(a2);
}

// a1 + a0 * 4: the address of word a0 of the array a1.
TTA_ROUTINE(0x168f40, "fn_168f40", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
}

// 0x48 when a0 is 0, else 0.
TTA_ROUTINE(0x23a700, "fn_23a700", leaf, v0)
{
    call.r(v0) = 0x48;
    if (call.r(a0) != 0)
        call.r(v0) = 0;
}

// a1 == 2000.
TTA_ROUTINE(0x11f798, "fn_11f798", leaf, v0)
{
    call.r(v0) = call.r(a1) ^ 0x7D0;
    call.r(v0) = call.r(v0) < 0x1ull ? 1u : 0u;
}

// The word at +0x1EC.
TTA_ROUTINE(0x17ccc0, "fn_17ccc0", leaf, v0)
{
    call.r(v0) = l11Lw(call, call.w(a0) + 0x1ECu);
}

// Returns 1.
TTA_ROUTINE(0x1b5520, "fn_1b5520", leaf, v0)
{
    call.r(v0) = 1;
}

// Returns 0.
TTA_ROUTINE(0x152468, "fn_152468", leaf, v0)
{
    call.r(v0) = 0;
}

// Does nothing.
TTA_ROUTINE(0x1603c8, "fn_1603c8", leaf, none)
{
}
