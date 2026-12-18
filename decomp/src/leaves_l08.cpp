// Leaf routines, batch l08: float helpers (FPU and VU0 macro mode), list and table walks, small setters.
// Each does exactly what the original does to memory and to every register it writes, temporaries included.
//
// Skipped:
//   0x1b9d80  calls a VU0 microprogram (vcallms 0xa80) twice: bozo_vu0_callms.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, sp = 29;

    inline int64_t l08_sgn(uint64_t v) { return static_cast<int64_t>(v); }
    // lw into a GPR (sign-extended) and lwc1 (the bits).
    inline uint64_t l08_lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
    inline uint32_t l08_lwc1(const Call &call, uint32_t address) { return call.load<uint32_t>(address); }
    // lqc2 / sqc2 on a VU0 register; the low 4 bits of the address ignored.
    inline void l08_lqc2(const Call &call, uint32_t address, int vf) { tta::decomp::lq(call.ram, address, &call.ctx->vu0_vf[vf]); }
    inline void l08_sqc2(const Call &call, uint32_t address, int vf) { tta::decomp::sq(call.ram, address, &call.ctx->vu0_vf[vf]); }
    // qmfc2 t0, vfN / qmtc2 t0, vfN.
    inline void l08_qmfc2(const Call &call, int r, int vf) { std::memcpy(&call.ctx->r[r], &call.ctx->vu0_vf[vf], 16); }
    inline void l08_qmtc2(const Call &call, int vf, int r) { std::memcpy(&call.ctx->vu0_vf[vf], &call.ctx->r[r], 16); }
}

// Scales the two floats at a2 and a3 by 0.01 * the global at 0x36DE7C, eases that global toward 120 (a0's +0x44 zero)
// or down by the float at a1 (by 0.3 of the gap), then rescales the pair when one of them is under 101 or the first
// over 1501 (to 100 / 1500, the other scaled alike).
TTA_ROUTINE(0x1e6bc8, "fn_1e6bc8", leaf, none)
{
    R5900Context *ctx = call.ctx;
    constexpr uint32_t kGlobal = 0x36DE7C;
    const uint32_t p = call.w(a2), q = call.w(a3);
    call.r(v1) = 0x370000;
    call.r(at) = 0x3C23D70A; // 0.01
    call.fbits(2) = 0x3C23D70A;
    call.fbits(0) = l08_lwc1(call, kGlobal);
    call.fbits(1) = l08_lwc1(call, p);
    call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fmul(ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(p, call.fbits(1));
    call.fbits(0) = l08_lwc1(call, kGlobal);
    call.fbits(1) = l08_lwc1(call, q);
    call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fmul(ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(q, call.fbits(1));
    call.r(v0) = l08_lw(call, call.w(a0) + 0x44);
    if (call.r(v0) != 0)
    {
        call.fbits(1) = l08_lwc1(call, call.w(a1));
        goto down;
    }
    call.fbits(2) = l08_lwc1(call, kGlobal);
    call.r(at) = 0x42F00000; // 120
    call.fbits(0) = 0x42F00000;
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(2), call.fbits(0)));
    if (!bozo::fcond(ctx))
    {
        call.fbits(0) = l08_lwc1(call, p);
        goto clampLow;
    }
    call.fbits(0) = bozo::fsub(ctx, call.fbits(0), call.fbits(2));
    call.r(at) = 0x3E99999A; // 0.3
    call.fbits(1) = 0x3E99999A;
    call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(1));
    call.fbits(0) = bozo::fadd(ctx, call.fbits(2), call.fbits(0));
    goto store;
down:
    call.fbits(2) = l08_lwc1(call, kGlobal);
    call.fbits(0) = 0;
    call.fbits(1) = bozo::fsub(ctx, call.fbits(2), call.fbits(1));
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(ctx))
    {
        call.fbits(0) = l08_lwc1(call, p);
        goto clampLow;
    }
    call.r(at) = 0x3E99999A;
    call.fbits(0) = 0x3E99999A;
    call.fbits(0) = bozo::fmul(ctx, call.fbits(1), call.fbits(0));
    call.fbits(0) = bozo::fsub(ctx, call.fbits(2), call.fbits(0));
store:
    call.store<uint32_t>(kGlobal, call.fbits(0));
    call.fbits(0) = l08_lwc1(call, p);
clampLow:
    call.r(at) = 0x42CA0000; // 101
    call.fbits(4) = 0x42CA0000;
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(4)));
    if (!bozo::fcond(ctx))
    {
        call.fbits(0) = l08_lwc1(call, q);
        goto second;
    }
    call.fbits(1) = l08_lwc1(call, q);
    call.r(at) = 0x42C80000; // 100
    call.fbits(3) = 0x42C80000;
    call.fbits(2) = bozo::fdiv(ctx, call.fbits(1), call.fbits(0));
    call.fbits(0) = bozo::fsub(ctx, call.fbits(3), call.fbits(0));
    call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fadd(ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(q, call.fbits(1));
    call.store<uint32_t>(p, call.fbits(3));
    call.fbits(0) = l08_lwc1(call, q);
second:
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(4)));
    if (!bozo::fcond(ctx))
    {
        call.fbits(4) = l08_lwc1(call, p);
        goto clampHigh;
    }
    call.fbits(1) = l08_lwc1(call, p);
    call.r(at) = 0x42C80000;
    call.fbits(3) = 0x42C80000;
    call.fbits(2) = bozo::fdiv(ctx, call.fbits(1), call.fbits(0));
    call.fbits(0) = bozo::fsub(ctx, call.fbits(3), call.fbits(0));
    call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fadd(ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(p, call.fbits(1));
    call.store<uint32_t>(q, call.fbits(3));
    call.fbits(4) = l08_lwc1(call, p);
clampHigh:
    call.r(at) = 0x44BBA000; // 1501
    call.fbits(0) = 0x44BBA000;
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(4)));
    if (!bozo::fcond(ctx))
        return;
    call.fbits(1) = l08_lwc1(call, q);
    call.r(at) = 0x44BB8000; // 1500
    call.fbits(3) = 0x44BB8000;
    call.fbits(2) = bozo::fdiv(ctx, call.fbits(1), call.fbits(4));
    call.fbits(0) = bozo::fsub(ctx, call.fbits(3), call.fbits(4));
    call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fadd(ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(q, call.fbits(1));
    call.store<uint32_t>(p, call.fbits(3));
}

// Scales the optional floats at a2, a3, t0 by f12; then the unit direction from a0 to a1 (zero when the distance
// squared is under 2^-30) and a1 = a0 + that direction * the distance scaled (*a2 taken as the length).
TTA_ROUTINE(0x152990, "fn_152990", leaf, none)
{
    R5900Context *ctx = call.ctx;
    auto &vf = ctx->vu0_vf;
    {
        const bool c = call.r(a2) == 0;
        call.r(sp) = Call::sx(call.sp() - 0x20);
        if (!c)
        {
            call.fbits(0) = l08_lwc1(call, call.w(a2));
            call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(12));
            call.store<uint32_t>(call.w(a2), call.fbits(0));
        }
    }
    if (call.r(a3) != 0)
    {
        call.fbits(0) = l08_lwc1(call, call.w(a3));
        call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(12));
        call.store<uint32_t>(call.w(a3), call.fbits(0));
    }
    if (call.r(t0) != 0)
    {
        call.fbits(0) = l08_lwc1(call, call.w(t0));
        call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(12));
        call.store<uint32_t>(call.w(t0), call.fbits(0));
    }
    l08_lqc2(call, call.w(a1), 9);
    l08_lqc2(call, call.w(a0), 10);
    l08_lqc2(call, call.sp(), 11);
    bozo::vu0::sub(ctx, vf[11], vf[9], vf[10], 14);
    l08_sqc2(call, call.sp(), 11);
    call.r(v0) = Call::sx(call.sp() + 0x10);
    l08_lqc2(call, call.sp(), 9);
    l08_lqc2(call, call.w(v0), 11);
    bozo::vu0::add(ctx, vf[12], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(ctx, vf[10], vf[9], vf[9], 14);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(ctx, vf[10], ctx->vu0_acc, vf[12], bozo::vu0::bc(vf[10], 2), 8);
    ctx->vu0_q_bits = bozo::vu0::rsqrt(ctx, vf[0].u[3], vf[10].u[0]);
    l08_qmfc2(call, t0, 10);
    call.fbits(1) = call.w(t0); // the distance squared
    bozo::vu0::mul(ctx, vf[11], vf[9], bozo::vu0::broadcast(ctx->vu0_q_bits), 14);
    l08_sqc2(call, call.w(v0), 11);
    call.r(at) = 0x30800000;
    call.fbits(0) = 0x30800000;
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    if (bozo::fcond(ctx))
    {
        call.store<uint64_t>(call.w(v0), 0);
        call.store<uint32_t>(call.w(v0) + 8, 0);
    }
    call.fbits(0) = l08_lwc1(call, call.w(a2));
    l08_lqc2(call, call.w(a0), 9);
    l08_lqc2(call, call.w(v0), 10);
    l08_lqc2(call, call.w(a1), 12);
    call.r(t0) = Call::sx(call.fbits(0));
    l08_qmtc2(call, 11, t0);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[9], bozo::vu0::bc(vf[0], 0), 14);
    bozo::vu0::madd(ctx, vf[12], ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[11], 0), 14);
    l08_sqc2(call, call.w(a1), 12);
    call.r(sp) = Call::sx(call.sp() + 0x20);
}

// Fills a 4x4 projection-like matrix at a0 from f12-f19 and the floats at sp, sp + 8, sp + 0x10 (a caller's
// stack arguments).
TTA_ROUTINE(0x1b9b20, "fn_1b9b20", leaf, none)
{
    R5900Context *ctx = call.ctx;
    auto f = [&](int n) -> uint32_t & { return call.fbits(n); };
    const uint32_t m = call.w(a0);
    f(7) = 0;
    call.r(v0) = Call::sx(m + 0x10);
    f(11) = bozo::fsub(ctx, f(18), f(17));
    f(0) = l08_lwc1(call, call.sp());
    f(10) = bozo::fadd(ctx, f(18), f(7));
    call.r(at) = 0xFFFFFFFFC0000000ull; // -2
    f(2) = 0xC0000000u;
    f(4) = bozo::fsub(ctx, f(0), f(19));
    f(8) = l08_lwc1(call, call.sp() + 8);
    f(2) = bozo::fmul(ctx, f(0), f(2));
    f(9) = l08_lwc1(call, call.sp() + 0x10);
    f(3) = bozo::fadd(ctx, f(10), f(17));
    call.r(at) = 0x3F800000;
    f(6) = 0x3F800000;
    f(5) = bozo::fmul(ctx, f(19), f(11));
    f(1) = bozo::fadd(ctx, f(0), f(0));
    call.store<uint32_t>(m + 0xC, f(6));
    f(3) = bozo::fmul(ctx, f(0), f(3));
    f(18) = bozo::fmul(ctx, f(0), f(18));
    f(17) = bozo::fmul(ctx, f(0), f(17));
    f(5) = bozo::fadd(ctx, f(5), f(3));
    f(2) = bozo::fmul(ctx, f(2), f(19));
    f(3) = bozo::fmul(ctx, f(0), f(4));
    f(13) = bozo::fmul(ctx, f(13), f(8));
    f(1) = bozo::fmul(ctx, f(1), f(4));
    f(18) = bozo::fsub(ctx, f(18), f(17));
    f(15) = bozo::fadd(ctx, f(15), f(7));
    f(14) = bozo::fmul(ctx, f(14), f(9));
    f(16) = bozo::fadd(ctx, f(16), f(7));
    f(2) = bozo::fmul(ctx, f(2), f(10));
    f(0) = bozo::fmul(ctx, f(0), f(5));
    f(15) = bozo::fdiv(ctx, f(15), f(13));
    f(1) = f(1) ^ 0x80000000u;
    f(4) = bozo::fmul(ctx, f(4), f(18));
    f(16) = bozo::fdiv(ctx, f(16), f(14));
    f(2) = bozo::fadd(ctx, f(2), f(0));
    f(3) = bozo::fmul(ctx, f(3), f(11));
    f(13) = bozo::fdiv(ctx, f(6), f(13));
    f(1) = bozo::fdiv(ctx, f(1), f(4));
    f(6) = bozo::fdiv(ctx, f(6), f(14));
    f(2) = bozo::fdiv(ctx, f(2), f(3));
    f(15) = f(15) ^ 0x80000000u;
    f(16) = f(16) ^ 0x80000000u;
    call.store<uint32_t>(m, f(13));
    call.store<uint32_t>(m + 8, f(1));
    call.store<uint32_t>(m + 0x10, f(15));
    call.store<uint32_t>(m + 4, f(6));
    call.store<uint32_t>(m + 0x1C, f(7));
    call.store<uint32_t>(m + 0x14, f(16));
    call.store<uint32_t>(m + 0x18, f(2));
}

// A blend factor from a range record at a0 (enabled byte +0, bounds +4 and +8) for f12 and f13: the mean of their
// positions in the range (each 1 outside it), inverted when the byte at +1 is set; 1 when disabled.
TTA_ROUTINE(0x139270, "fn_139270", leaf, f0)
{
    R5900Context *ctx = call.ctx;
    auto f = [&](int n) -> uint32_t & { return call.fbits(n); };
    const uint32_t r = call.w(a0);
    call.r(v0) = call.load<uint8_t>(r);
    f(3) = f(13);
    if (call.r(v0) == 0)
    {
        call.r(at) = 0x3F800000;
        f(0) = 0x3F800000;
        return;
    }
    f(0) = l08_lwc1(call, r + 4);
    bozo::fcompare(ctx, bozo::ps2f::lt(f(12), f(0)));
    {
        const bool c = bozo::fcond(ctx);
        f(13) = f(0);
        if (c)
            goto one;
    }
    f(2) = l08_lwc1(call, r + 8);
    bozo::fcompare(ctx, bozo::ps2f::lt(f(2), f(12)));
    if (!bozo::fcond(ctx))
    {
        f(0) = bozo::fsub(ctx, f(12), f(13));
        goto inside;
    }
one:
    call.r(at) = 0x3F800000;
    f(2) = 0x3F800000;
    goto second;
inside:
    call.r(at) = 0x3C88AB86;
    f(1) = 0x3C88AB86;
    f(2) = bozo::fsub(ctx, f(2), f(13));
    f(0) = bozo::fadd(ctx, f(0), f(1));
    f(2) = bozo::fdiv(ctx, f(0), f(2));
second:
    bozo::fcompare(ctx, bozo::ps2f::lt(f(3), f(13)));
    if (bozo::fcond(ctx))
        goto secondOne;
    f(1) = l08_lwc1(call, r + 8);
    bozo::fcompare(ctx, bozo::ps2f::lt(f(1), f(3)));
    if (!bozo::fcond(ctx))
    {
        f(1) = bozo::fsub(ctx, f(1), f(13));
        goto secondInside;
    }
secondOne:
    call.r(at) = 0x3F800000;
    f(0) = 0x3F800000;
    f(0) = bozo::fadd(ctx, f(2), f(0));
    goto mean;
secondInside:
    f(0) = bozo::fsub(ctx, f(3), f(13));
    f(0) = bozo::fdiv(ctx, f(0), f(1));
    f(0) = bozo::fadd(ctx, f(2), f(0));
mean:
    call.r(at) = 0x3F000000;
    f(1) = 0x3F000000;
    call.r(v0) = call.load<uint8_t>(r + 1);
    f(1) = bozo::fmul(ctx, f(0), f(1));
    if (call.r(v0) == 0)
    {
        f(0) = f(1);
        return;
    }
    call.r(at) = 0x3F800000;
    f(0) = 0x3F800000;
    f(0) = bozo::fsub(ctx, f(0), f(1));
}

// Projects the vector at a0 onto the one at a1 into a2 (xyz); 0 and a zero vector when a1's length squared is not
// above 2^-23, else 1.
TTA_ROUTINE(0x1bb320, "fn_1bb320", leaf, v0)
{
    R5900Context *ctx = call.ctx;
    auto &vf = ctx->vu0_vf;
    l08_lqc2(call, call.w(a0), 9);
    l08_lqc2(call, call.w(a1), 10);
    bozo::vu0::add(ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(ctx, vf[10], vf[9], vf[10], 15);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(ctx, vf[10], ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[10], 2), 8);
    l08_qmfc2(call, t0, 10);
    call.fbits(3) = call.w(t0); // a0 . a1
    l08_lqc2(call, call.w(a1), 9);
    l08_lqc2(call, call.w(a1), 10);
    bozo::vu0::add(ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(ctx, vf[10], vf[9], vf[10], 15);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(ctx, vf[10], ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[10], 2), 8);
    l08_qmfc2(call, t0, 10);
    call.fbits(2) = call.w(t0); // a1 . a1
    call.fbits(1) = call.fbits(2) & 0x7FFFFFFFu;
    call.r(at) = 0x34000000;
    call.fbits(0) = 0x34000000;
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    {
        const bool c = bozo::fcond(ctx);
        call.r(v0) = 0;
        if (!c)
        {
            const uint32_t out = call.w(a2);
            call.store<uint32_t>(out, 0);
            call.store<uint32_t>(out + 8, 0);
            call.store<uint32_t>(out + 4, 0);
            return;
        }
    }
    call.fbits(0) = bozo::fdiv(ctx, call.fbits(3), call.fbits(2));
    l08_lqc2(call, call.w(a1), 9);
    l08_lqc2(call, call.w(a2), 12);
    call.r(t0) = Call::sx(call.fbits(0));
    l08_qmtc2(call, 11, t0);
    bozo::vu0::mul(ctx, vf[12], vf[9], bozo::vu0::bc(vf[11], 0), 14);
    l08_sqc2(call, call.w(a2), 12);
    call.r(v0) = 1;
}

// Whether a0 is among the ids of two lists (a1, a2: count then 0x10-byte entries from +4); false for a0 = 0.
TTA_ROUTINE(0x1736d0, "fn_1736d0", leaf, v0)
{
    switch (call.from)
    {
    case 0x1736e0: goto found;
    case 0x1736f8: goto first;
    case 0x173728: goto second;
    default: break;
    }
    if (call.r(a0) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(a3) = l08_lw(call, call.w(a1));
    {
        const bool c = l08_sgn(call.r(a3)) <= 0;
        call.r(v1) = 0;
        if (c)
            goto other;
    }
    call.r(a1) = Call::sx(call.w(a1) + 4);
first:
    for (;;)
    {
        call.r(v0) = l08_lw(call, call.w(a1));
        {
            const bool c = call.r(v0) == call.r(a0);
            call.r(v1) = Call::sx(call.w(v1) + 1);
            if (c)
            {
                if (call.checkpoint(32, 0x1736e0))
                    return;
                goto found;
            }
        }
        call.r(v0) = l08_sgn(call.r(v1)) < l08_sgn(call.r(a3));
        {
            const bool c = call.r(v0) != 0;
            call.r(a1) = Call::sx(call.w(a1) + 0x10);
            if (!c)
                break;
        }
        if (call.checkpoint(32, 0x1736f8))
            return;
    }
other:
    call.r(v0) = l08_lw(call, call.w(a2));
    {
        const bool c = l08_sgn(call.r(v0)) <= 0;
        call.r(v1) = 0;
        if (c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(a1) = call.r(v0);
    call.r(a2) = Call::sx(call.w(a2) + 4);
second:
    for (;;)
    {
        call.r(v0) = l08_lw(call, call.w(a2));
        {
            const bool c = call.r(v0) == call.r(a0);
            call.r(v1) = Call::sx(call.w(v1) + 1);
            if (c)
            {
                if (call.checkpoint(32, 0x1736e0))
                    return;
                goto found;
            }
        }
        call.r(v0) = l08_sgn(call.r(v1)) < l08_sgn(call.r(a1));
        {
            const bool c = call.r(v0) != 0;
            call.r(a2) = Call::sx(call.w(a2) + 0x10);
            if (!c)
                break;
        }
        if (call.checkpoint(32, 0x173728))
            return;
    }
    call.r(v0) = 0;
    return;
found:
    call.r(v0) = 1;
}
TTA_RESUMES(0x1736d0, 0x1736e0, 0x1736f8, 0x173728);

// Best fit in a free list (*a0, next at +4; flags +8, bit 0 = in use; size +0xC): the free block whose size less
// a2 - 1, masked to a2's alignment, is the smallest at least a1; null if none.
TTA_ROUTINE(0x1b8e38, "fn_1b8e38", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(a2) = Call::sx(call.w(a2) - 1);
        call.r(t0) = 0x7FFF0000;
        call.r(a0) = l08_lw(call, call.w(a0));
        call.r(t2) = ~call.r(a2);
        call.r(t1) = 0;
        {
            const bool c = call.r(a0) == 0;
            call.r(t0) = call.r(t0) | 0xFFFF;
            if (c)
            {
                call.r(v0) = call.r(t1);
                return;
            }
        }
        call.r(v0) = l08_lw(call, call.w(a0) + 8);
    }
    // 0x1b8e58: the loop's head.
    for (;;)
    {
        call.r(v0) = call.r(v0) & 1;
        if (call.r(v0) == 0)
        {
            call.r(v0) = l08_lw(call, call.w(a0) + 0xC);
            call.r(v0) = Call::sx(call.w(v0) - call.w(a2));
            call.r(a3) = call.r(v0) & call.r(t2);
            call.r(v1) = call.r(a3) < call.r(a1);
            if (call.r(v1) == 0)
            {
                call.r(v0) = call.r(a3) < call.r(t0);
                if (call.r(v0) != 0)
                {
                    call.r(t0) = call.r(a3);
                    call.r(t1) = call.r(a0);
                }
            }
        }
        call.r(a0) = l08_lw(call, call.w(a0) + 4);
        if (call.r(a0) == 0)
            break;
        call.r(v0) = l08_lw(call, call.w(a0) + 8);
        if (call.checkpoint(32, 0x1b8e58))
            return;
    }
    call.r(v0) = call.r(t1);
}
TTA_RESUMES(0x1b8e38, 0x1b8e58);

// A cubic: the row (t^3, t^2, t, 1) for t = f12 times the 4x4 matrix at a0, into a1 (its w set to 1).
TTA_ROUTINE(0x23a690, "fn_23a690", leaf, none)
{
    R5900Context *ctx = call.ctx;
    auto &vf = ctx->vu0_vf;
    call.fbits(0) = bozo::fmul(ctx, call.fbits(12), call.fbits(12));
    call.r(sp) = Call::sx(call.sp() - 0x10);
    const uint32_t s = call.sp();
    call.store<uint32_t>(s + 8, call.fbits(12));
    call.r(v0) = call.r(sp);
    call.r(at) = 0x3F800000;
    call.fbits(1) = 0x3F800000;
    call.fbits(12) = bozo::fmul(ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(s + 4, call.fbits(0));
    call.store<uint32_t>(s + 0xC, call.fbits(1));
    call.store<uint32_t>(s, call.fbits(12));
    const uint32_t m = call.w(a0);
    l08_lqc2(call, m, 1);
    l08_lqc2(call, m + 0x10, 2);
    l08_lqc2(call, m + 0x20, 3);
    l08_lqc2(call, m + 0x30, 4);
    l08_lqc2(call, call.w(v0), 9);
    bozo::vu0::mul(ctx, ctx->vu0_acc, vf[1], bozo::vu0::bc(vf[9], 0), 15);
    bozo::vu0::madd(ctx, ctx->vu0_acc, ctx->vu0_acc, vf[2], bozo::vu0::bc(vf[9], 1), 15);
    bozo::vu0::madd(ctx, ctx->vu0_acc, ctx->vu0_acc, vf[3], bozo::vu0::bc(vf[9], 2), 15);
    bozo::vu0::madd(ctx, vf[10], ctx->vu0_acc, vf[4], bozo::vu0::bc(vf[9], 3), 15);
    l08_sqc2(call, call.w(a1), 10);
    call.store<uint32_t>(call.w(a1) + 0xC, call.fbits(1));
    call.r(sp) = Call::sx(call.sp() + 0x10);
}

// A hash table's lookup by float key f12 (buckets *a0, mask count at +8, 0x14-byte entries: kind +0 (2), key +4,
// next +0x10): the entry's data (+8), or the default at 0x390A48.
TTA_ROUTINE(0x25aeb0, "fn_25aeb0", leaf, v0)
{
    R5900Context *ctx = call.ctx;
    if (call.from == 0)
    {
        call.r(v1) = l08_lw(call, call.w(a0) + 8);
        call.fbits(0) = bozo::ps2f::toInt(call.fbits(12));
        call.r(v0) = Call::sx(call.fbits(0));
        call.r(a1) = 0x14;
        call.r(a2) = l08_lw(call, call.w(a0));
        call.r(v1) = Call::sx(call.w(v1) - 1);
        call.r(a0) = 2;
        call.r(v0) = call.r(v0) & call.r(v1);
        call.r(v0) = bozo::mult(ctx->hi, ctx->lo, call.w(v0), call.w(a1));
        call.r(a2) = Call::sx(call.w(a2) + call.w(v0));
        call.r(v0) = l08_lw(call, call.w(a2));
    }
    // 0x25aee0: the loop's head.
    for (;;)
    {
        if (call.r(v0) == call.r(a0))
        {
            call.fbits(0) = l08_lwc1(call, call.w(a2) + 4);
            bozo::fcompare(ctx, bozo::ps2f::eq(call.fbits(0), call.fbits(12)));
            if (bozo::fcond(ctx))
            {
                call.r(v0) = Call::sx(call.w(a2) + 8);
                return;
            }
        }
        call.r(a2) = l08_lw(call, call.w(a2) + 0x10);
        if (call.r(a2) == 0)
            break;
        call.r(v0) = l08_lw(call, call.w(a2));
        if (call.checkpoint(32, 0x25aee0))
            return;
    }
    call.r(v0) = 0x390A48;
}
TTA_RESUMES(0x25aeb0, 0x25aee0);

// The index in [a1, a2) of the 0x20-byte slot (from a0 + 0xB9C) whose object (+8) has a3 at +0x84; -1 if none.
TTA_ROUTINE(0x1931d8, "fn_1931d8", leaf, v0)
{
    if (call.from == 0)
    {
        const bool any = l08_sgn(call.r(a1)) < l08_sgn(call.r(a2));
        call.r(v0) = Call::sx(call.w(a1) << 5);
        if (!any)
        {
            call.r(v0) = Call::sx(0xFFFFFFFFu);
            return;
        }
        call.r(v0) = Call::sx(call.w(v0) + 0xB9C);
        call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    }
    // 0x1931f0: the loop's head.
    for (;;)
    {
        call.r(v0) = l08_lw(call, call.w(a0) + 8);
        if (call.r(v0) != 0)
        {
            call.r(v0) = l08_lw(call, call.w(v0) + 0x84);
            if (call.r(a3) == call.r(v0))
            {
                call.r(v0) = call.r(a1);
                return;
            }
        }
        call.r(a1) = Call::sx(call.w(a1) + 1);
        call.r(v0) = l08_sgn(call.r(a1)) < l08_sgn(call.r(a2));
        call.r(a0) = Call::sx(call.w(a0) + 0x20);
        if (call.r(v0) == 0)
            break;
        if (call.checkpoint(32, 0x1931f0))
            return;
    }
    call.r(v0) = Call::sx(0xFFFFFFFFu);
}
TTA_RESUMES(0x1931d8, 0x1931f0);

// Normalizes the four floats at a0 so they sum to 1.
TTA_ROUTINE(0x144708, "fn_144708", leaf, none)
{
    R5900Context *ctx = call.ctx;
    switch (call.from)
    {
    case 0x144718: goto sum;
    case 0x144748: goto scale;
    default: break;
    }
    call.fbits(1) = 0;
    call.r(v0) = call.r(a0);
    call.r(v1) = 3;
sum:
    for (;;)
    {
        call.fbits(0) = l08_lwc1(call, call.w(v0));
        call.r(v1) = Call::sx(call.w(v1) - 1);
        call.r(v0) = Call::sx(call.w(v0) + 4);
        const bool more = l08_sgn(call.r(v1)) >= 0;
        call.fbits(1) = bozo::fadd(ctx, call.fbits(1), call.fbits(0));
        if (!more)
            break;
        if (call.checkpoint(32, 0x144718))
            return;
    }
    call.r(at) = 0x3F800000;
    call.fbits(0) = 0x3F800000;
    call.r(v1) = 3;
    call.fbits(1) = bozo::fdiv(ctx, call.fbits(0), call.fbits(1));
scale:
    for (;;)
    {
        call.fbits(0) = l08_lwc1(call, call.w(a0));
        call.r(v1) = Call::sx(call.w(v1) - 1);
        call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(1));
        call.store<uint32_t>(call.w(a0), call.fbits(0));
        const bool more = l08_sgn(call.r(v1)) >= 0;
        call.r(a0) = Call::sx(call.w(a0) + 4);
        if (!more)
            break;
        if (call.checkpoint(32, 0x144748))
            return;
    }
}
TTA_RESUMES(0x144708, 0x144718, 0x144748);

// A dead zone: 0 while |*a0| <= f12, else (*a0 -+ f12) / (1 - f12) * f13.
TTA_ROUTINE(0x1462e8, "fn_1462e8", leaf, f0)
{
    R5900Context *ctx = call.ctx;
    auto f = [&](int n) -> uint32_t & { return call.fbits(n); };
    f(2) = l08_lwc1(call, call.w(a0));
    f(3) = 0;
    f(0) = f(2) & 0x7FFFFFFFu;
    bozo::fcompare(ctx, bozo::ps2f::lt(f(12), f(0)));
    if (bozo::fcond(ctx))
    {
        call.r(at) = 0x3F800000;
        f(1) = 0x3F800000;
        bozo::fcompare(ctx, bozo::ps2f::lt(f(3), f(2)));
        f(0) = bozo::fsub(ctx, f(1), f(12));
        f(1) = bozo::fdiv(ctx, f(1), f(0));
        if (!bozo::fcond(ctx))
            f(0) = bozo::fadd(ctx, f(2), f(12));
        else
            f(0) = bozo::fsub(ctx, f(2), f(12));
        f(0) = bozo::fmul(ctx, f(0), f(1));
        f(3) = bozo::fmul(ctx, f(0), f(13));
    }
    f(0) = f(3);
}

// Whether the vector at a0 has a length squared (xyz) of at least 2^-23.
TTA_ROUTINE(0x1495e0, "fn_1495e0", leaf, v0)
{
    R5900Context *ctx = call.ctx;
    auto &vf = ctx->vu0_vf;
    l08_lqc2(call, call.w(a0), 9);
    bozo::vu0::add(ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(ctx, vf[9], vf[9], vf[9], 14);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[9], bozo::vu0::bc(vf[9], 1), 8);
    bozo::vu0::madd(ctx, vf[9], ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[9], 2), 8);
    l08_qmfc2(call, t0, 9);
    call.fbits(1) = call.w(t0);
    call.r(at) = 0x34000000;
    call.fbits(0) = 0x34000000;
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    call.r(v0) = bozo::fcond(ctx) ? 0 : 1;
}

// Sets up a record: words a1, a2, a3 at +0, +4, +8, the byte t0 at +0xC, the rest (+0xD to +0x1B) cleared.
TTA_ROUTINE(0x174760, "fn_174760", leaf, none)
{
    const uint32_t r = call.w(a0);
    call.store<uint32_t>(r, call.w(a1));
    call.store<uint32_t>(r + 4, call.w(a2));
    call.store<uint32_t>(r + 8, call.w(a3));
    call.store<uint8_t>(r + 0xC, static_cast<uint8_t>(call.w(t0)));
    call.store<uint16_t>(r + 0x1A, 0);
    call.store<uint8_t>(r + 0xD, 0);
    call.store<uint8_t>(r + 0xE, 0);
    call.store<uint8_t>(r + 0xF, 0);
    call.store<uint16_t>(r + 0x10, 0);
    call.store<uint16_t>(r + 0x12, 0);
    call.store<uint16_t>(r + 0x14, 0);
    call.store<uint16_t>(r + 0x16, 0);
    call.store<uint16_t>(r + 0x18, 0);
}

// Initializes a record (+0 = 100, +4, +8, +0xC, +0x14 cleared, +0x10 = -1); returns it.
TTA_ROUTINE(0x17fbc0, "fn_17fbc0", leaf, v0)
{
    const uint32_t r = call.w(a0);
    call.r(v0) = 0x64;
    call.r(v1) = Call::sx(r + 0xC);
    call.store<uint32_t>(r, 0x64);
    call.store<uint32_t>(r + 4, 0);
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    call.store<uint32_t>(r + 8, 0);
    call.store<uint32_t>(r + 0xC, 0);
    call.store<uint32_t>(call.w(v1) + 4, call.w(v0));
    const bool none = call.r(v1) == 0;
    call.store<uint32_t>(r + 0x14, 0);
    if (!none)
    {
        call.r(v0) = l08_lw(call, r + 0xC);
        if (call.r(v0) != 0)
            call.store<uint32_t>(r + 0xC, 0);
    }
    call.r(v0) = call.r(a0);
}

// Counts one more for slot a1 (+0x2C table), sets +0x124 = *a2 * f13 + f12 and bit 3 of the slot's flags (+0x310).
TTA_ROUTINE(0x174560, "fn_174560", leaf, none)
{
    R5900Context *ctx = call.ctx;
    call.r(a1) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a0) + 0x2C);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.r(a3) = Call::sx(call.w(a0) + 0x310);
    call.r(v0) = l08_lw(call, call.w(v1));
    call.r(a3) = Call::sx(call.w(a3) + call.w(a1));
    call.r(v0) = Call::sx(call.w(v0) + 1);
    call.store<uint32_t>(call.w(v1), call.w(v0));
    call.fbits(0) = l08_lwc1(call, call.w(a2));
    call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(13));
    call.fbits(0) = bozo::fadd(ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0x124, call.fbits(0));
    call.r(v0) = l08_lw(call, call.w(a3));
    call.r(v0) = call.r(v0) | 8;
    call.store<uint32_t>(call.w(a3), call.w(v0));
}

// A soft limit: f12 while it is at most f14 - f13; past that it approaches f14: f14 - f13^2 / (f12 - f14 + 2 f13).
TTA_ROUTINE(0x1444a0, "fn_1444a0", leaf, f0)
{
    R5900Context *ctx = call.ctx;
    auto f = [&](int n) -> uint32_t & { return call.fbits(n); };
    f(0) = bozo::fsub(ctx, f(14), f(13));
    bozo::fcompare(ctx, bozo::ps2f::le(f(12), f(0)));
    if (bozo::fcond(ctx))
    {
        f(0) = f(12);
        return;
    }
    f(0) = bozo::fsub(ctx, f(12), f(14));
    f(2) = bozo::fadd(ctx, f(13), f(13));
    f(1) = bozo::fmul(ctx, f(13), f(13));
    f(0) = bozo::fadd(ctx, f(0), f(2));
    f(1) = f(1) ^ 0x80000000u;
    f(1) = bozo::fdiv(ctx, f(1), f(0));
    f(0) = bozo::fadd(ctx, f(1), f(14));
}

// Word a2 (below 2) of entry a1 of the two-word table at 0x35BAC0; 0 for a2 >= 2.
TTA_ROUTINE(0x18e4a8, "fn_18e4a8", leaf, v0)
{
    call.r(v0) = l08_sgn(call.r(a2)) < 2;
    {
        const bool c = call.r(v0) != 0;
        call.r(v1) = Call::sx(call.w(a2) << 2);
        if (!c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(a0) = Call::sx(call.w(a1) << 3);
    call.r(v0) = 0x360000;
    call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
    call.r(v0) = 0x35BAC0;
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = l08_lw(call, call.w(v1));
}

// Sets bit 0 of slot a1's flags (+0x310) and its float (+0x330) = *a2 * f13 + f12.
TTA_ROUTINE(0x1744a0, "fn_1744a0", leaf, none)
{
    R5900Context *ctx = call.ctx;
    call.r(a1) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a0) + 0x310);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.r(a0) = Call::sx(call.w(a0) + call.w(a1));
    call.r(v0) = l08_lw(call, call.w(v1));
    call.r(v0) = call.r(v0) | 1;
    call.store<uint32_t>(call.w(v1), call.w(v0));
    call.fbits(0) = l08_lwc1(call, call.w(a2));
    call.fbits(0) = bozo::fmul(ctx, call.fbits(0), call.fbits(13));
    call.fbits(0) = bozo::fadd(ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0x330, call.fbits(0));
}

// Links node a1 after node a0 in a doubly linked list (prev +0, next +4).
TTA_ROUTINE(0x1b8c38, "fn_1b8c38", leaf, none)
{
    const uint32_t node = call.w(a0), added = call.w(a1);
    if (call.r(a0) == 0)
        return;
    call.store<uint32_t>(added, node);
    call.r(v0) = l08_lw(call, node + 4);
    call.store<uint32_t>(added + 4, call.w(v0));
    call.r(v0) = l08_lw(call, node + 4);
    if (call.r(v0) != 0)
        call.store<uint32_t>(call.w(v0), added);
    call.store<uint32_t>(node + 4, added);
}

// Whether the word at *(a0 + 4) equals the word at a1; false for a0 = 0.
TTA_ROUTINE(0x1792c0, "fn_1792c0", leaf, v0)
{
    const bool none = call.r(a0) == 0;
    call.r(v0) = 0;
    if (none)
        return;
    call.r(v0) = l08_lw(call, call.w(a0) + 4);
    call.r(a0) = l08_lw(call, call.w(a1));
    call.r(v1) = l08_lw(call, call.w(v0));
    call.r(v1) = call.r(v1) ^ call.r(a0);
    call.r(v1) = call.r(v1) < 1;
    call.r(v0) = call.r(v1);
}

// Whether the word at +0x30 is 1.
TTA_ROUTINE(0x1f1c40, "fn_1f1c40", leaf, v0)
{
    call.r(v1) = l08_lw(call, call.w(a0) + 0x30);
    call.r(v0) = 1;
    call.r(a0) = call.r(v1) == call.r(v0) ? 1 : 0;
    call.r(v0) = call.r(a0);
}

// The float at +0x88 of an object's +0xAA0 record, or the default at 0x35BA68 for no object.
TTA_ROUTINE(0x1683e0, "fn_1683e0", leaf, f0)
{
    const bool none = call.r(a0) == 0;
    call.r(v0) = 0x360000;
    if (none)
    {
        call.fbits(0) = l08_lwc1(call, 0x35BA68);
        return;
    }
    call.r(v0) = l08_lw(call, call.w(a0) + 0xAA0);
    call.fbits(0) = l08_lwc1(call, call.w(v0) + 0x88);
}

// Sets the byte at +4 when clear.
TTA_ROUTINE(0x161a30, "fn_161a30", leaf, none)
{
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 4);
    const bool set = call.r(v0) != 0;
    call.r(v0) = 1;
    if (!set)
        call.store<uint8_t>(call.w(a0) + 4, 1);
}

// Clears the words at +4 and +0, the byte at +8 = 0xFF.
TTA_ROUTINE(0x140868, "fn_140868", leaf, none)
{
    const uint32_t r = call.w(a0);
    call.r(v0) = 0xFF;
    call.store<uint32_t>(r + 4, 0);
    call.store<uint8_t>(r + 8, 0xFF);
    call.store<uint32_t>(r, 0);
}

// Points the +0xC of the object at *a0 (when there is one) back at a0.
TTA_ROUTINE(0x245710, "fn_245710", leaf, none)
{
    call.r(v0) = l08_lw(call, call.w(a0));
    if (call.r(v0) != 0)
        call.store<uint32_t>(call.w(v0) + 0xC, call.w(a0));
}

// *a1 = 16; returns 0xA40 (a size query: the record's size, its alignment through a1).
TTA_ROUTINE(0x23a710, "fn_23a710", leaf, v0)
{
    call.r(v1) = 0x10;
    call.r(v0) = 0xA40;
    call.store<uint32_t>(call.w(a1), 0x10);
}

// *a1 = 16; returns 0xC0 (a size query, as fn_23a710).
TTA_ROUTINE(0x23fbc0, "fn_23fbc0", leaf, v0)
{
    call.r(v1) = 0x10;
    call.r(v0) = 0xC0;
    call.store<uint32_t>(call.w(a1), 0x10);
}

// Whether the word at +0x34 is non-zero.
TTA_ROUTINE(0x1e65a8, "fn_1e65a8", leaf, v0)
{
    call.r(v0) = l08_lw(call, call.w(a0) + 0x34);
    call.r(v0) = 0 < call.r(v0);
}

// The low 7 bits of the word at +0x20.
TTA_ROUTINE(0x1baba8, "fn_1baba8", leaf, v0)
{
    call.r(v0) = l08_lw(call, call.w(a0) + 0x20) & 0x7F;
}

// The address 0x3A1FE8 (a global's).
TTA_ROUTINE(0x117220, "fn_117220", leaf, v0)
{
    call.r(v0) = 0x3A1FE8;
}

// Stores a0 into the global at 0x359510.
TTA_ROUTINE(0x118b38, "fn_118b38", leaf, none)
{
    call.r(v0) = 0x360000;
    call.store<uint32_t>(0x359510, call.w(a0));
}

// Sets the word at +0x84 to a1.
TTA_ROUTINE(0x1f1eb0, "fn_1f1eb0", leaf, none)
{
    call.store<uint32_t>(call.w(a0) + 0x84, call.w(a1));
}

// Clears the word at a0.
TTA_ROUTINE(0x16b848, "fn_16b848", leaf, none)
{
    call.store<uint32_t>(call.w(a0), 0);
}
