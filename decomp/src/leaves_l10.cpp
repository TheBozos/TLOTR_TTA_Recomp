// Small leaf routines, batch l10. Not named yet where the subsystem is not understood: fn_ADDRESS. Each does exactly
// what the original does to memory and to every register it writes, temporaries included (the block after "Left as
// the original leaves them", where the temporaries are not already written in line).
//
// Skipped: none.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12,
                  t5 = 13, t6 = 14, t7 = 15, t8 = 24, sp = 29;
    inline int64_t l10Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t l10Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t l10Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    inline uint64_t l10Lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
}

// Three steps of a cubic curve's integration over a 3x3 block (a0: rows of 0x10 bytes, ten floats per column), driven
// by the three factors at a1 and the coefficients built from f12-f14; the step's terms are kept in a frame scratch.
TTA_ROUTINE(0x1a4f78, "fn_1a4f78", leaf, none)
{
    R5900Context *const ctx = call.ctx;
    uint32_t *const f = &call.fbits(0);
    if (call.from == 0)
    {
        call.r(at) = 0x40400000;
        f[0] = 0x40400000;
        f[4] = bozo::fmul(ctx, f[12], f[12]);
        f[5] = bozo::fmul(ctx, f[13], f[13]);
        f[1] = 0x3F700002;
        f[0] = bozo::fmul(ctx, f[14], f[0]);
        f[2] = 0x3EF00002;
        f[6] = 0x3F800000;
        f[1] = bozo::fmul(ctx, f[12], f[1]);
        f[4] = bozo::fsub(ctx, f[4], f[5]);
        call.r(sp) = Call::sx(call.sp() - 0x90);
        const uint32_t s = call.sp();
        f[0] = bozo::fmul(ctx, f[0], f[14]);
        f[3] = 0x3F000012;
        f[2] = bozo::fmul(ctx, f[13], f[2]);
        f[7] = 0x3EA17B0F;
        f[8] = 0x3E700002;
        call.r(v0) = 2;
        f[0] = bozo::fsub(ctx, f[0], f[6]);
        call.store<uint32_t>(s + 0x70, f[28]);
        call.store<uint32_t>(s + 0x68, f[27]);
        f[28] = bozo::fmul(ctx, f[1], f[14]);
        call.store<uint32_t>(s + 0x60, f[26]);
        call.store<uint32_t>(s + 0x58, f[25]);
        f[27] = bozo::fmul(ctx, f[0], f[7]);
        call.store<uint32_t>(s + 0x50, f[24]);
        f[26] = bozo::fmul(ctx, f[2], f[14]);
        call.store<uint32_t>(s + 0x48, f[23]);
        f[25] = bozo::fmul(ctx, f[1], f[13]);
        call.store<uint32_t>(s + 0x40, f[22]);
        f[24] = bozo::fmul(ctx, f[4], f[8]);
        call.store<uint32_t>(s + 0x38, f[21]);
        f[23] = bozo::fmul(ctx, f[12], f[3]);
        call.store<uint32_t>(s + 0x88, f[31]);
        f[22] = bozo::fmul(ctx, f[13], f[3]);
        call.store<uint32_t>(s + 0x80, f[30]);
        f[21] = bozo::fmul(ctx, f[14], f[3]);
        call.store<uint32_t>(s + 0x78, f[29]);
        call.store<uint32_t>(s + 0x30, f[20]);
        f[31] = 0x3E800007;
        f[30] = 0x3E7DA72A;
        f[29] = 0x3F3E3D71;
        call.r(at) = 0x3F3E3D71;
    }
    // 0x1a5060: the loop's head.
    for (;;)
    {
        const uint32_t s = call.sp();
        f[0] = call.load<uint32_t>(call.w(a1));
        call.r(v0) = Call::sx(call.w(v0) - 1);
        f[15] = call.load<uint32_t>(call.w(a0) + 0x10);
        call.r(a1) = Call::sx(call.w(a1) + 4);
        f[17] = bozo::fmul(ctx, f[0], f[27]);
        f[6] = call.load<uint32_t>(call.w(a0) + 0x20);
        f[13] = bozo::fmul(ctx, f[0], f[31]);
        f[7] = call.load<uint32_t>(call.w(a0) + 0x30);
        f[16] = bozo::fmul(ctx, f[0], f[24]);
        f[8] = call.load<uint32_t>(call.w(a0) + 0x40);
        f[1] = bozo::fmul(ctx, f[17], f[30]);
        f[9] = call.load<uint32_t>(call.w(a0) + 0x50);
        f[19] = bozo::fmul(ctx, f[0], f[22]);
        f[10] = call.load<uint32_t>(call.w(a0) + 0x60);
        f[18] = bozo::fmul(ctx, f[0], f[21]);
        f[11] = call.load<uint32_t>(call.w(a0) + 0x70);
        f[14] = bozo::fmul(ctx, f[0], f[23]);
        f[5] = call.load<uint32_t>(call.w(a0) + 0x80);
        f[2] = bozo::fmul(ctx, f[0], f[25]);
        f[3] = call.load<uint32_t>(call.w(a0) + 0x90);
        f[4] = bozo::fmul(ctx, f[0], f[26]);
        f[12] = call.load<uint32_t>(call.w(a0));
        f[0] = bozo::fmul(ctx, f[0], f[28]);
        call.store<uint32_t>(s, f[13]);
        f[20] = bozo::fmul(ctx, f[17], f[29]);
        call.store<uint32_t>(s + 0x4, f[19]);
        f[1] = bozo::fsub(ctx, f[13], f[1]);
        call.store<uint32_t>(s + 0x8, f[18]);
        f[6] = bozo::fsub(ctx, f[6], f[16]);
        call.store<uint32_t>(s + 0xC, f[14]);
        f[7] = bozo::fadd(ctx, f[7], f[20]);
        call.store<uint32_t>(s + 0x10, f[2]);
        f[12] = bozo::fadd(ctx, f[12], f[1]);
        call.store<uint32_t>(s + 0x14, f[4]);
        f[8] = bozo::fadd(ctx, f[8], f[2]);
        call.store<uint32_t>(call.w(a0) + 0x20, f[6]);
        f[9] = bozo::fadd(ctx, f[9], f[0]);
        call.store<uint32_t>(call.w(a0) + 0x30, f[7]);
        f[10] = bozo::fadd(ctx, f[10], f[4]);
        call.store<uint32_t>(call.w(a0), f[12]);
        f[11] = bozo::fadd(ctx, f[11], f[14]);
        call.store<uint32_t>(call.w(a0) + 0x40, f[8]);
        f[5] = bozo::fadd(ctx, f[5], f[19]);
        call.store<uint32_t>(call.w(a0) + 0x50, f[9]);
        f[3] = bozo::fadd(ctx, f[3], f[18]);
        call.store<uint32_t>(call.w(a0) + 0x60, f[10]);
        f[15] = bozo::fadd(ctx, f[15], f[16]);
        call.store<uint32_t>(call.w(a0) + 0x70, f[11]);
        call.store<uint32_t>(call.w(a0) + 0x80, f[5]);
        call.store<uint32_t>(call.w(a0) + 0x90, f[3]);
        call.store<uint32_t>(call.w(a0) + 0x10, f[15]);
        call.store<uint32_t>(s + 0x1C, f[0]);
        call.r(a0) = Call::sx(call.w(a0) + 4);
        call.store<uint32_t>(s + 0x18, f[17]);
        const bool more = l10Sgn(call.r(v0)) >= 0;
        call.store<uint32_t>(s + 0x20, f[16]);
        if (!more)
            break;
        if (call.checkpoint(32, 0x1a5060))
            return;
    }
    const uint32_t s = call.sp();
    f[31] = call.load<uint32_t>(s + 0x88);
    f[30] = call.load<uint32_t>(s + 0x80);
    f[29] = call.load<uint32_t>(s + 0x78);
    f[28] = call.load<uint32_t>(s + 0x70);
    f[27] = call.load<uint32_t>(s + 0x68);
    f[26] = call.load<uint32_t>(s + 0x60);
    f[25] = call.load<uint32_t>(s + 0x58);
    f[24] = call.load<uint32_t>(s + 0x50);
    f[23] = call.load<uint32_t>(s + 0x48);
    f[22] = call.load<uint32_t>(s + 0x40);
    f[21] = call.load<uint32_t>(s + 0x38);
    f[20] = call.load<uint32_t>(s + 0x30);
    call.r(sp) = Call::sx(s + 0x90);
}
TTA_RESUMES(0x1a4f78, 0x1a5060);

// Adds a reference to the 128-bit key at a0 in the table of 0x20-byte entries at 0x40E540 (count at 0x37812C, below
// 19): the matching entry's count (+0x14) goes up, else the first free one (count 0) or a new one at the end takes the
// key. Returns the entry; null for a zero key or a full table.
TTA_ROUTINE(0x2484a0, "fn_2484a0", leaf, v0)
{
    if (call.from == 0x248510)
        goto loop;
    call.r(v1) = 0x380000;
    call.r(t4) = call.r(a0);
    call.r(v0) = l10Lw(call, 0x37812C);
    call.r(v0) = l10Sgn(call.r(v0)) < 19;
    call.r(t7) = call.r(v1);
    if (call.r(v0) == 0)
        goto none;
    call.r(t2) = call.load<uint64_t>(call.w(t4));
    call.r(v1) = 0;
    if (call.r(t2) != 0)
        goto keyed;
    call.r(v0) = call.load<uint64_t>(call.w(t4) + 8);
    {
        const bool zero = call.r(v0) == 0;
        call.r(v0) = call.r(v1) & 0xFF;
        if (zero)
            goto tested;
    }
keyed:
    call.r(v1) = 1;
    call.r(v0) = 1;
tested:
    {
        const bool key = call.r(v0) != 0;
        call.r(v0) = l10Lw(call, call.w(t7) + 0xFFFF812Cu);
        if (key)
            goto search;
    }
none:
    call.r(v0) = 0;
    return;
search:
    call.r(v1) = ~0ull;
    call.r(t1) = ~0ull;
    call.r(t0) = 0;
    {
        const bool empty = l10Sgn(call.r(v0)) < 0;
        call.r(a0) = 0x410000;
        if (empty)
            goto chosen;
    }
    call.r(t6) = call.r(v0);
    call.r(t5) = call.r(t2);
    call.r(t8) = 1;
    call.r(t3) = ~0ull;
    call.r(a3) = 0x40E540;
loop:
    // 0x248510: the loop's head.
    for (;;)
    {
        call.r(v0) = call.load<uint64_t>(call.w(a3));
        {
            const bool differ = call.r(t5) != call.r(v0);
            call.r(v0) = call.r(t2) < call.r(v0);
            if (differ)
                goto highDiffer;
        }
        call.r(a2) = call.load<uint64_t>(call.w(t4) + 8);
        call.r(a1) = call.load<uint64_t>(call.w(a3) + 8);
        call.r(v0) = call.r(a2) < call.r(a1);
        {
            const bool notLess = call.r(v0) == 0;
            call.r(v0) = call.r(a1) < call.r(a2);
            if (notLess)
                goto lowNotLess;
        }
        call.r(a1) = ~0ull;
        goto compared;
    lowNotLess:
        call.r(a1) = call.r(t8);
        if (call.r(v0) == 0)
            call.r(a1) = 0;
        goto compared;
    highDiffer:
        call.r(a1) = 1;
        if (call.r(v0) != 0)
            call.r(a1) = call.r(t3);
    compared:
        if (call.r(a1) == 0)
        {
            call.r(t1) = call.r(t0);
            goto chosen;
        }
        if (call.r(v1) != call.r(t3))
        {
            call.r(t0) = Call::sx(call.w(t0) + 1);
            goto next;
        }
        call.r(v0) = l10Sx16(call.load<uint16_t>(call.w(a3) + 0x14));
        if (call.r(v0) == 0)
            call.r(v1) = call.r(t0);
        call.r(t0) = Call::sx(call.w(t0) + 1);
    next:
        call.r(v0) = l10Sgn(call.r(t6)) < l10Sgn(call.r(t0));
        call.r(a3) = Call::sx(call.w(a3) + 0x20);
        if (call.r(v0) != 0)
            break;
        if (call.checkpoint(32, 0x248510))
            return;
    }
chosen:
    call.r(v0) = ~0ull;
    if (call.r(t1) == call.r(v0))
        goto noMatch;
    call.r(v1) = Call::sx(call.w(t1) << 5);
    goto haveIndex;
noMatch:
    {
        const bool noFree = call.r(v1) == call.r(t1);
        call.r(v1) = Call::sx(call.w(v1) << 5);
        if (noFree)
            goto append;
    }
haveIndex:
    call.r(v0) = Call::sx(call.w(a0) + 0xFFFFE540u);
    call.r(a1) = Call::sx(call.w(v1) + call.w(v0));
    goto copy;
append:
    call.r(v0) = l10Lw(call, call.w(t7) + 0xFFFF812Cu);
    call.r(a0) = Call::sx(call.w(a0) + 0xFFFFE540u);
    call.r(v0) = Call::sx(call.w(v0) + 1);
    call.r(v1) = Call::sx(call.w(v0) << 5);
    call.store<uint32_t>(call.w(t7) + 0xFFFF812Cu, call.w(v0));
    call.r(a1) = Call::sx(call.w(v1) + call.w(a0));
copy:
    call.r(v1) = call.load<uint64_t>(call.w(t4));
    call.r(v0) = call.r(a1);
    call.r(a0) = call.load<uint16_t>(call.w(a1) + 0x14);
    call.store<uint64_t>(call.w(a1), call.r(v1));
    call.r(a0) = Call::sx(call.w(a0) + 1);
    call.r(v1) = call.load<uint64_t>(call.w(t4) + 8);
    call.store<uint16_t>(call.w(a1) + 0x14, static_cast<uint16_t>(call.w(a0)));
    call.store<uint64_t>(call.w(a1) + 8, call.r(v1));
}
TTA_RESUMES(0x2484a0, 0x248510);

// Copies a1's quadword at +0x30 to a0, then moves the point at a0 + 0x10 toward a1's +0x40: when its squared distance
// from a0 is under 0.01, by the unit direction from a1 + 0x30 to a1 + 0x40 (zero when that is too short).
TTA_ROUTINE(0x153678, "fn_153678", leaf, none)
{
    R5900Context *const ctx = call.ctx;
    uint8_t *const ram = call.ram;
    Runtime *const rt = call.rt;
    auto &vf = ctx->vu0_vf;
    call.r(sp) = Call::sx(call.sp() - 0x10);
    call.r(v1) = Call::sx(call.w(a1) + 0x30);
    bozo::load128(ram, ctx, rt, call.w(v1), &ctx->r[t0]);
    bozo::store128(ram, ctx, rt, call.w(a0), &ctx->r[t0]);
    call.r(a2) = Call::sx(call.w(a0) + 0x10);
    bozo::load128(ram, ctx, rt, call.w(a0), &vf[9]);
    bozo::load128(ram, ctx, rt, call.w(a2), &vf[10]);
    bozo::vu0::add(ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::sub(ctx, vf[10], vf[10], vf[9], 14);
    bozo::vu0::mul(ctx, vf[10], vf[10], vf[10], 14);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(ctx, vf[10], ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[10], 2), 8);
    std::memcpy(&ctx->r[t0], &vf[10], 16);
    call.fbits(1) = call.w(t0);
    call.r(at) = 0x3C23D70A;
    call.fbits(0) = 0x3C23D70A;
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    {
        const bool outside = !bozo::fcond(ctx);
        call.r(v0) = Call::sx(call.w(a1) + 0x40);
        if (outside)
        {
            call.r(sp) = Call::sx(call.sp() + 0x10);
            return;
        }
    }
    bozo::load128(ram, ctx, rt, call.w(v0), &vf[9]);
    bozo::load128(ram, ctx, rt, call.w(v1), &vf[10]);
    bozo::load128(ram, ctx, rt, call.w(sp), &vf[11]);
    bozo::vu0::sub(ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(ram, ctx, rt, call.w(sp), &vf[11]);
    call.r(v0) = call.r(sp);
    bozo::load128(ram, ctx, rt, call.w(sp), &vf[9]);
    bozo::load128(ram, ctx, rt, call.w(sp), &vf[11]);
    bozo::vu0::add(ctx, vf[12], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(ctx, vf[10], vf[9], vf[9], 14);
    bozo::vu0::add(ctx, ctx->vu0_acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(ctx, vf[10], ctx->vu0_acc, vf[12], bozo::vu0::bc(vf[10], 2), 8);
    ctx->vu0_q_bits = bozo::vu0::rsqrt(ctx, vf[0].u[3], vf[10].u[0]);
    std::memcpy(&ctx->r[t0], &vf[10], 16);
    call.fbits(1) = call.w(t0);
    bozo::vu0::mul(ctx, vf[11], vf[9], bozo::vu0::broadcast(ctx->vu0_q_bits), 14);
    bozo::store128(ram, ctx, rt, call.w(sp), &vf[11]);
    call.r(at) = 0x30800000;
    call.fbits(0) = 0x30800000;
    bozo::fcompare(ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    if (bozo::fcond(ctx))
    {
        call.store<uint64_t>(call.w(v0), 0);
        call.store<uint32_t>(call.w(v0) + 8, 0);
    }
    bozo::load128(ram, ctx, rt, call.w(a0), &vf[9]);
    bozo::load128(ram, ctx, rt, call.w(sp), &vf[10]);
    bozo::load128(ram, ctx, rt, call.w(a2), &vf[11]);
    bozo::vu0::add(ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(ram, ctx, rt, call.w(a2), &vf[11]);
    call.r(sp) = Call::sx(call.sp() + 0x10);
}

// Sets the state of key a1 in an object's list of {key, state} pairs (from +0x3D4, count at +0x414, at most 8; the key
// added with state 1 when missing) from its state and a2: 3 stays or becomes 3, 0 or a2 = 0 gives 0, states 2 and a2 2
// give 3, else 1.
TTA_ROUTINE(0x113118, "fn_113118", leaf, none)
{
    switch (call.from)
    {
    case 0x113138: goto scan;
    case 0x1131b0: goto setState;
    default: break;
    }
    call.r(v0) = l10Lw(call, call.w(a0) + 0x414);
    call.r(t1) = 0;
    {
        const bool empty = l10Sgn(call.r(v0)) <= 0;
        call.r(t0) = 0;
        if (empty)
            goto counted;
    }
    call.r(v1) = Call::sx(call.w(a0) + 0x3D4);
    call.r(t2) = call.r(v0);
    call.r(a3) = call.r(v1);
    call.r(v0) = l10Lw(call, call.w(a3));
scan:
    // 0x113138: the loop's head.
    for (;;)
    {
        if (call.r(v0) == call.r(a1))
            call.r(t0) = call.r(v1);
        call.r(t1) = Call::sx(call.w(t1) + 1);
        call.r(v1) = Call::sx(call.w(v1) + 8);
        call.r(v0) = l10Sgn(call.r(t1)) < l10Sgn(call.r(t2));
        {
            const bool done = call.r(v0) == 0;
            call.r(a3) = Call::sx(call.w(a3) + 8);
            if (done)
                goto counted;
        }
        if (call.r(t0) != 0)
            break;
        call.r(v0) = l10Lw(call, call.w(a3));
        if (call.checkpoint(32, 0x113138))
            return;
    }
counted:
    call.r(v1) = l10Lw(call, call.w(a0) + 0x414);
    call.r(v0) = l10Sgn(call.r(v1)) < 8;
    if (call.r(v0) == 0)
        return;
    if (call.r(t0) != 0)
    {
        call.r(v0) = l10Lw(call, call.w(t0) + 4);
        goto have;
    }
    call.r(v0) = Call::sx(call.w(v1) << 3);
    call.r(v0) = Call::sx(call.w(v0) + 0x3D4);
    call.r(v1) = 1;
    call.r(t0) = Call::sx(call.w(a0) + call.w(v0));
    call.store<uint32_t>(call.w(t0), call.w(a1));
    call.store<uint32_t>(call.w(t0) + 4, call.w(v1));
    call.r(v0) = l10Lw(call, call.w(a0) + 0x414);
    call.r(v0) = Call::sx(call.w(v0) + 1);
    call.store<uint32_t>(call.w(a0) + 0x414, call.w(v0));
    call.r(v0) = l10Lw(call, call.w(t0) + 4);
have:
    call.r(v1) = 3;
    if (call.r(v0) == call.r(v1))
        goto setState;
    if (call.r(a2) != call.r(v1))
        goto other;
setState:
    // 0x1131b0 (also a back edge's target).
    call.store<uint32_t>(call.w(t0) + 4, call.w(v1));
    return;
other:
    if (call.r(v0) == 0)
        goto clear;
    {
        const bool any = call.r(a2) != 0;
        call.r(v1) = 2;
        if (any)
            goto mixed;
    }
clear:
    call.store<uint32_t>(call.w(t0) + 4, 0);
    return;
mixed:
    if (call.r(v0) == call.r(v1))
    {
        if (call.checkpoint(32, 0x1131b0))
            return;
        goto setState;
    }
    {
        const bool two = call.r(a2) == call.r(v1);
        call.r(v0) = 1;
        if (two)
        {
            if (call.checkpoint(32, 0x1131b0))
                return;
            goto setState;
        }
    }
    call.store<uint32_t>(call.w(t0) + 4, call.w(v0));
}
TTA_RESUMES(0x113118, 0x113138, 0x1131b0);

// Removes key a1 from an object's list of 12-byte entries (from +0x164, count a halfword at +0x1C4): the last entry is
// moved into its slot and the count drops.
TTA_ROUTINE(0x135410, "fn_135410", leaf, none)
{
    if (call.from == 0x135430)
        goto scan;
    call.r(v0) = l10Sx16(call.load<uint16_t>(call.w(a0) + 0x1C4));
    {
        const bool empty = call.r(v0) == 0;
        call.r(v1) = call.load<uint16_t>(call.w(a0) + 0x1C4);
        if (empty)
            return;
    }
    {
        const bool none = l10Sgn(call.r(v0)) <= 0;
        call.r(a3) = 0;
        if (none)
            return;
    }
    call.r(t0) = 0xC;
    call.r(a2) = Call::sx(call.w(a0) + 0x164);
scan:
    // 0x135430: the loop's head.
    for (;;)
    {
        call.r(v0) = l10Lw(call, call.w(a2));
        if (call.r(v0) != call.r(a1))
        {
            call.r(v0) = l10Sx16(call.load<uint16_t>(call.w(a0) + 0x1C4));
            call.r(a3) = Call::sx(call.w(a3) + 1);
            call.r(a2) = Call::sx(call.w(a2) + 0xC);
            call.r(v0) = l10Sgn(call.r(a3)) < l10Sgn(call.r(v0));
            const bool more = call.r(v0) != 0;
            call.r(v1) = call.load<uint16_t>(call.w(a0) + 0x1C4);
            if (!more)
                return;
            if (call.checkpoint(32, 0x135430))
                return;
            continue;
        }
        call.r(v0) = Call::sx(call.w(v1) << 16);
        call.r(a1) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 16));
        call.r(v1) = l10Sgn(call.r(a1)) < 2;
        if (call.r(v1) != 0)
        {
            call.r(v0) = call.load<uint16_t>(call.w(a0) + 0x1C4);
            goto drop;
        }
        call.r(v0) = Call::sx(call.w(a1) - 1);
        {
            const bool last = call.r(a3) == call.r(v0);
            call.mult(v1, call.w(a1), call.w(t0));
            if (last)
                goto reload;
        }
        call.r(v0) = Call::sx(call.w(v1) + call.w(a0));
        call.r(a1) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(v0) + 0x15F, call.r(a1));
        call.r(a1) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v0) + 0x158, call.r(a1));
        call.r(a3) = l10Lw(call, call.w(v0) + 0x160);
        bozo::sdl(call.ram, call.ctx, call.rt, call.w(a2) + 7, call.r(a1));
        bozo::sdr(call.ram, call.ctx, call.rt, call.w(a2), call.r(a1));
        call.store<uint32_t>(call.w(a2) + 8, call.w(a3));
    reload:
        call.r(v0) = call.load<uint16_t>(call.w(a0) + 0x1C4);
    drop:
        call.r(v0) = Call::sx(call.w(v0) - 1);
        call.store<uint16_t>(call.w(a0) + 0x1C4, static_cast<uint16_t>(call.w(v0)));
        return;
    }
}
TTA_RESUMES(0x135410, 0x135430);

// The entry with id a1 (its +0x2C) in either of two pointer lists of an object (a0 + 0x328, count at +0x324; a0 + 0xC4C,
// count at +0xC48); null for no object, a negative id or no match.
TTA_ROUTINE(0x151ff0, "fn_151ff0", leaf, v0)
{
    switch (call.from)
    {
    case 0x152008: goto found;
    case 0x152020: goto first;
    case 0x152050: goto second;
    default: break;
    }
    {
        const bool noObject = call.r(a0) == 0;
        call.r(a3) = Call::sx(call.w(a0) + 0x60);
        if (noObject)
            goto none;
    }
    if (l10Sgn(call.r(a1)) >= 0)
    {
        call.r(v0) = l10Lw(call, call.w(a3) + 0x2C4);
        goto list1;
    }
none:
    call.r(v0) = 0;
    return;
found:
    // 0x152008 (a back edge's target).
    call.r(v0) = call.r(v1);
    return;
list1:
    {
        const bool empty = l10Sgn(call.r(v0)) <= 0;
        call.r(a2) = 0;
        if (empty)
            goto list2;
    }
    call.r(t0) = call.r(v0);
    call.r(a0) = Call::sx(call.w(a0) + 0x328);
first:
    // 0x152020: the first loop's head.
    for (;;)
    {
        call.r(v1) = l10Lw(call, call.w(a0));
        call.r(v0) = l10Lw(call, call.w(v1) + 0x2C);
        const bool match = call.r(v0) == call.r(a1);
        call.r(a2) = Call::sx(call.w(a2) + 1);
        if (match)
        {
            if (call.checkpoint(32, 0x152008))
                return;
            goto found;
        }
        call.r(v0) = l10Sgn(call.r(a2)) < l10Sgn(call.r(t0));
        const bool more = call.r(v0) != 0;
        call.r(a0) = Call::sx(call.w(a0) + 4);
        if (!more)
            break;
        if (call.checkpoint(32, 0x152020))
            return;
    }
list2:
    call.r(v0) = l10Lw(call, call.w(a3) + 0xBE8);
    {
        const bool empty = l10Sgn(call.r(v0)) <= 0;
        call.r(a2) = 0;
        if (empty)
            goto none;
    }
    call.r(t0) = call.r(v0);
    call.r(a0) = Call::sx(call.w(a3) + 0xBEC);
second:
    // 0x152050: the second loop's head.
    for (;;)
    {
        call.r(v1) = l10Lw(call, call.w(a0));
        call.r(v0) = l10Lw(call, call.w(v1) + 0x2C);
        const bool match = call.r(v0) == call.r(a1);
        call.r(a2) = Call::sx(call.w(a2) + 1);
        if (match)
        {
            if (call.checkpoint(32, 0x152008))
                return;
            goto found;
        }
        call.r(v0) = l10Sgn(call.r(a2)) < l10Sgn(call.r(t0));
        const bool more = call.r(v0) != 0;
        call.r(a0) = Call::sx(call.w(a0) + 4);
        if (!more)
            break;
        if (call.checkpoint(32, 0x152050))
            return;
    }
    call.r(v0) = 0;
}
TTA_RESUMES(0x151ff0, 0x152008, 0x152020, 0x152050);

// Writes a 12-byte record at a0 (maybe unaligned): halfwords 0x207 and 12, then the words a1 and a2, built in a frame
// scratch and copied byte- and word-wise. Returns 12, its size.
TTA_ROUTINE(0x1e1a40, "fn_1e1a40", leaf, v0)
{
    call.r(sp) = Call::sx(call.sp() - 0x10);
    const uint32_t s = call.sp();
    call.r(v1) = 0xC;
    call.r(a3) = 0x207;
    call.store<uint32_t>(s + 4, call.w(a1));
    call.store<uint32_t>(s + 8, call.w(a2));
    call.r(v0) = 0xC;
    call.store<uint16_t>(s + 2, static_cast<uint16_t>(call.w(v1)));
    call.store<uint16_t>(s, static_cast<uint16_t>(call.w(a3)));
    call.r(v1) = l10Sx8(call.load<uint8_t>(s));
    call.r(a1) = l10Sx8(call.load<uint8_t>(s + 1));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(call.w(a0) + 1, static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = l10Sx8(call.load<uint8_t>(s + 2));
    call.r(a1) = l10Sx8(call.load<uint8_t>(s + 3));
    call.store<uint8_t>(call.w(a0) + 2, static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(call.w(a0) + 3, static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = bozo::lwl(call.ram, call.ctx, call.rt, s + 7, call.r(v1));
    call.r(v1) = bozo::lwr(call.ram, call.ctx, call.rt, s + 4, call.r(v1));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(a0) + 7, call.r(v1));
    bozo::swr(call.ram, call.ctx, call.rt, call.w(a0) + 4, call.r(v1));
    call.r(v1) = bozo::lwl(call.ram, call.ctx, call.rt, s + 0xB, call.r(v1));
    call.r(v1) = bozo::lwr(call.ram, call.ctx, call.rt, s + 8, call.r(v1));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(a0) + 0xB, call.r(v1));
    bozo::swr(call.ram, call.ctx, call.rt, call.w(a0) + 8, call.r(v1));
    call.r(sp) = Call::sx(s + 0x10);
}

// Sets or clears (a1) a flag of an object's word at +0: with bit 30 set, bit 12 on and bit 2 off (a1 set) or bit 2 on
// and bit 12 off; else bit 26 (on when a1 is 0), then the same bit 12 / bit 2 pair on the linked object at +0x84.
TTA_ROUTINE(0x245da8, "fn_245da8", leaf, none)
{
    call.r(v1) = l10Lw(call, call.w(a0));
    call.r(v0) = 0x40000000;
    call.r(v0) = call.r(v1) & call.r(v0);
    if (call.r(v0) == 0)
        goto plain;
    if (call.r(a1) == 0)
    {
        call.r(v1) = call.r(v1) | 0x4;
        call.r(v0) = 0xFFFFFFFFFFFFEFFFull;
        goto apply;
    }
    call.r(v1) = call.r(v1) | 0x1000;
    call.r(v0) = 0xFFFFFFFFFFFFFFFBull;
    goto apply;
plain:
    if (call.r(a1) == 0)
    {
        call.r(v0) = 0x4000000;
        call.r(v0) = call.r(v1) | call.r(v0);
    }
    else
    {
        call.r(v0) = 0xFFFFFFFFFBFFFFFFull;
        call.r(v0) = call.r(v1) & call.r(v0);
    }
    call.store<uint32_t>(call.w(a0), call.w(v0));
    call.r(a0) = l10Lw(call, call.w(a0) + 0x84);
    if (call.r(a0) == 0)
        return;
    call.r(v1) = l10Lw(call, call.w(a0));
    if (call.r(a1) == 0)
    {
        call.r(v0) = 0xFFFFFFFFFFFFEFFFull;
        call.r(v1) = call.r(v1) | 0x4;
    }
    else
    {
        call.r(v0) = 0xFFFFFFFFFFFFFFFBull;
        call.r(v1) = call.r(v1) | 0x1000;
    }
apply:
    call.r(v1) = call.r(v1) & call.r(v0);
    call.store<uint32_t>(call.w(a0), call.w(v1));
}

// Writes an 8-byte record at a0 (maybe unaligned): halfwords 0x101 and 8, then the float f12, built in a frame scratch
// and copied byte- and word-wise. Returns 8, its size.
TTA_ROUTINE(0x1e1580, "fn_1e1580", leaf, v0)
{
    call.r(sp) = Call::sx(call.sp() - 0x10);
    const uint32_t s = call.sp();
    call.r(v0) = 8;
    call.r(v1) = 0x101;
    call.store<uint32_t>(s + 4, call.fbits(12));
    call.store<uint16_t>(s + 2, static_cast<uint16_t>(call.w(v0)));
    call.store<uint16_t>(s, static_cast<uint16_t>(call.w(v1)));
    call.r(v1) = l10Sx8(call.load<uint8_t>(s));
    call.r(a1) = l10Sx8(call.load<uint8_t>(s + 1));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(call.w(a0) + 1, static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = l10Sx8(call.load<uint8_t>(s + 2));
    call.r(a1) = l10Sx8(call.load<uint8_t>(s + 3));
    call.store<uint8_t>(call.w(a0) + 2, static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(call.w(a0) + 3, static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = bozo::lwl(call.ram, call.ctx, call.rt, s + 7, call.r(v1));
    call.r(v1) = bozo::lwr(call.ram, call.ctx, call.rt, s + 4, call.r(v1));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(a0) + 7, call.r(v1));
    bozo::swr(call.ram, call.ctx, call.rt, call.w(a0) + 4, call.r(v1));
    call.r(sp) = Call::sx(s + 0x10);
}

// Whether the mask a2 meets an object's flags (+0x10) and entry a1 (0x38-byte entries from 0x3A9C50, word +0x2CCC);
// false when the object's halfword +0xC is set and it is not 1 or its +0x14 is not a1.
TTA_ROUTINE(0x1d7970, "fn_1d7970", leaf, v0)
{
    call.r(v1) = call.r(a0);
    call.r(a3) = call.r(a1);
    call.r(a0) = l10Sx16(call.load<uint16_t>(call.w(v1) + 0xC));
    call.r(t0) = call.r(a2);
    if (call.r(a0) != 0)
    {
        call.r(v0) = l10Lw(call, call.w(v1) + 0x14);
        if (call.r(v0) != call.r(a3))
        {
            call.r(v0) = 0;
            return;
        }
        call.r(v0) = 1;
        if (call.r(a0) != call.r(v0))
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(a1) = 0x38;
    call.r(a0) = 0x3B0000;
    call.mult(a1, call.w(a3), call.w(a1));
    call.r(a0) = 0x3A9C50;
    call.r(a2) = l10Lw(call, call.w(v1) + 0x10);
    call.r(a0) = Call::sx(call.w(a0) + call.w(a1));
    call.r(v1) = l10Lw(call, call.w(a0) + 0x2CCC);
    call.r(v1) = call.r(v1) & call.r(t0);
    call.r(a2) = call.r(a2) & call.r(v1);
    call.r(v0) = call.r(a2) != 0 ? 1 : 0;
}

// For a1 = 10: resets the state block of the object at a0's +0xC (+0xA14..+0xA2C: -1, 2, 15, zeros). Returns 0.
TTA_ROUTINE(0x23c1f0, "fn_23c1f0", leaf, v0)
{
    call.r(v0) = 0xA;
    if (call.r(a1) == call.r(v0))
    {
        call.r(a1) = l10Lw(call, call.w(a0) + 0xC);
        call.r(v0) = ~0ull;
        if (call.r(a1) != 0)
        {
            const uint32_t o = call.w(a1);
            call.r(a0) = 2;
            call.r(v1) = 0xF;
            call.store<uint16_t>(o + 0xA22, static_cast<uint16_t>(call.w(v0)));
            call.store<uint8_t>(o + 0xA2C, static_cast<uint8_t>(call.w(v1)));
            call.store<uint16_t>(o + 0xA1E, static_cast<uint16_t>(call.w(a0)));
            call.store<uint16_t>(o + 0xA24, 0);
            call.store<uint16_t>(o + 0xA20, 0);
            call.store<uint16_t>(o + 0xA26, 0);
            call.store<uint16_t>(o + 0xA1C, 0);
            call.store<uint32_t>(o + 0xA14, 0);
        }
    }
    call.r(v0) = 0;
}

// Activates slot (byte) a0 of the 0x28-byte table at 0x36AFF8: its byte +1 set, word +4 cleared, its float +0xC 1.0
// when the word +8 is clear else 0. Returns the slot.
TTA_ROUTINE(0x1c7468, "fn_1c7468", leaf, v0)
{
    call.r(v1) = 0x28;
    call.r(a0) = call.r(a0) & 0xFF;
    call.mult(a0, call.w(a0), call.w(v1));
    call.r(v0) = 0x36AFF8;
    call.r(a2) = 1;
    call.r(a3) = 0x36B004;
    call.fbits(0) = 0;
    call.r(v1) = Call::sx(call.w(a0) + call.w(v0));
    call.r(a1) = Call::sx(call.w(v0) + call.w(a0));
    call.store<uint8_t>(call.w(v1) + 1, static_cast<uint8_t>(call.w(a2)));
    call.r(v0) = call.r(a1);
    call.store<uint32_t>(call.w(a1) + 4, 0);
    call.r(v1) = l10Lw(call, call.w(v0) + 8);
    call.r(a0) = Call::sx(call.w(a0) + call.w(a3));
    if (call.r(v1) == 0)
    {
        call.r(at) = 0x3F800000;
        call.fbits(0) = 0x3F800000;
    }
    call.store<uint32_t>(call.w(a0), call.fbits(0));
}

// Linear interpolation in a table of floats at a0 sampled every 0.25 of f12.
TTA_ROUTINE(0x170e88, "fn_170e88", leaf, f0)
{
    R5900Context *const ctx = call.ctx;
    uint32_t *const f = &call.fbits(0);
    call.r(at) = 0x40800000;
    f[4] = 0x40800000;
    call.r(at) = 0x3E800000;
    f[3] = 0x3E800000;
    f[0] = bozo::fmul(ctx, f[12], f[4]);
    f[1] = bozo::ps2f::toInt(f[0]);
    call.r(v0) = Call::sx(f[1]);
    f[1] = call.w(v0);
    f[1] = bozo::ps2f::fromInt(f[1]);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
    f[1] = bozo::fmul(ctx, f[1], f[3]);
    f[2] = call.load<uint32_t>(call.w(v0));
    f[0] = call.load<uint32_t>(call.w(v0) + 4);
    f[12] = bozo::fsub(ctx, f[12], f[1]);
    f[0] = bozo::fsub(ctx, f[0], f[2]);
    f[12] = bozo::fmul(ctx, f[12], f[4]);
    f[0] = bozo::fmul(ctx, f[0], f[12]);
    f[0] = bozo::fadd(ctx, f[2], f[0]);
}

// Unlinks the node a1 {next, prev} from a list whose head is a0, and clears its links.
TTA_ROUTINE(0x1d7878, "fn_1d7878", leaf, none)
{
    call.r(v1) = l10Lw(call, call.w(a1) + 4);
    call.r(v0) = l10Lw(call, call.w(a1));
    if (call.r(v1) == 0)
    {
        call.store<uint32_t>(call.w(a0), call.w(v0));
        call.r(v0) = l10Lw(call, call.w(a1));
        if (call.r(v0) != 0)
        {
            call.store<uint32_t>(call.w(v0) + 4, 0);
            call.store<uint32_t>(call.w(a1) + 4, 0);
        }
        else
            call.store<uint32_t>(call.w(a1) + 4, 0);
        call.store<uint32_t>(call.w(a1), 0);
        return;
    }
    call.store<uint32_t>(call.w(v1), call.w(v0));
    call.r(v1) = l10Lw(call, call.w(a1));
    if (call.r(v1) == 0)
    {
        call.store<uint32_t>(call.w(a1) + 4, 0);
        call.store<uint32_t>(call.w(a1), 0);
        return;
    }
    call.r(v0) = l10Lw(call, call.w(a1) + 4);
    call.store<uint32_t>(call.w(v1) + 4, call.w(v0));
    call.store<uint32_t>(call.w(a1) + 4, 0);
    call.store<uint32_t>(call.w(a1), 0);
}

// The largest sum of the two floats at +0 and +4 over the list at *0x35BA94 (linked by +0x128), at least 0.
TTA_ROUTINE(0x1726e0, "fn_1726e0", leaf, f0)
{
    R5900Context *const ctx = call.ctx;
    uint32_t *const f = &call.fbits(0);
    if (call.from == 0)
    {
        call.r(v0) = 0x360000;
        f[2] = 0;
        call.r(v0) = l10Lw(call, 0x35BA94);
        if (call.r(v0) == 0)
        {
            f[0] = f[2];
            return;
        }
        f[1] = call.load<uint32_t>(call.w(v0));
    }
    // 0x1726f8: the loop's head.
    for (;;)
    {
        f[0] = call.load<uint32_t>(call.w(v0) + 4);
        f[1] = bozo::fadd(ctx, f[1], f[0]);
        bozo::fcompare(ctx, bozo::ps2f::lt(f[2], f[1]));
        if (bozo::fcond(ctx))
            f[2] = f[1];
        call.r(v0) = l10Lw(call, call.w(v0) + 0x128);
        if (call.r(v0) == 0)
            break;
        f[1] = call.load<uint32_t>(call.w(v0));
        if (call.checkpoint(32, 0x1726f8))
            return;
    }
    f[0] = f[2];
}
TTA_RESUMES(0x1726e0, 0x1726f8);

// A smooth falloff of |f12|: (1 - x)^4 * (4x + 1) for x = |f12| up to 1, else 0 (Wendland's kernel).
TTA_ROUTINE(0x1446b8, "fn_1446b8", leaf, f0)
{
    R5900Context *const ctx = call.ctx;
    uint32_t *const f = &call.fbits(0);
    f[2] = f[12] & 0x7FFFFFFFu;
    call.r(at) = 0x3F800000;
    f[3] = 0x3F800000;
    f[1] = 0;
    bozo::fcompare(ctx, bozo::ps2f::lt(f[3], f[2]));
    if (!bozo::fcond(ctx))
    {
        f[1] = bozo::fsub(ctx, f[3], f[2]);
        call.r(at) = 0x40800000;
        f[0] = 0x40800000;
        f[0] = bozo::fmul(ctx, f[2], f[0]);
        f[1] = bozo::fmul(ctx, f[1], f[1]);
        f[0] = bozo::fadd(ctx, f[0], f[3]);
        f[1] = bozo::fmul(ctx, f[1], f[1]);
        f[1] = bozo::fmul(ctx, f[1], f[0]);
    }
    f[0] = f[1];
}

// Unlinks the node a1 {next, prev} of a circular list (a self-linked node is left alone): its neighbours joined, it
// linked to itself. Returns the list's new first node when a1 was a0 (else a0); null when a1 was alone.
TTA_ROUTINE(0x1b8c68, "fn_1b8c68", leaf, v0)
{
    call.r(v1) = l10Lw(call, call.w(a1));
    call.r(a2) = call.r(a0);
    if (call.r(a1) == call.r(v1))
    {
        call.r(a2) = 0;
        call.r(v0) = call.r(a2);
        return;
    }
    call.r(a0) = l10Lw(call, call.w(a1) + 4);
    call.r(v0) = call.r(a1) ^ call.r(a2);
    if (call.r(v0) == 0)
        call.r(a2) = call.r(v1);
    call.store<uint32_t>(call.w(a0), call.w(v1));
    call.r(v1) = l10Lw(call, call.w(a1));
    call.r(v0) = l10Lw(call, call.w(a1) + 4);
    call.store<uint32_t>(call.w(v1) + 4, call.w(v0));
    call.store<uint32_t>(call.w(a1), call.w(a1));
    call.store<uint32_t>(call.w(a1) + 4, call.w(a1));
    call.r(v0) = call.r(a2);
}

// Copies a quadword to a1: entry (+4) of the table at a0 + 0x250 (16-byte entries, from index 1), or a0's +0x260
// when the index is 0.
TTA_ROUTINE(0x1741c0, "fn_1741c0", leaf, none)
{
    call.r(v0) = l10Lw(call, call.w(a0) + 4);
    if (call.r(v0) == 0)
        call.r(v0) = Call::sx(call.w(a0) + 0x260);
    else
    {
        call.r(v0) = Call::sx(call.w(v0) << 4);
        call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
        call.r(v0) = Call::sx(call.w(v0) + 0x250);
    }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[t0]);
}

// Entry (*0x35BA90) of the 300-byte table at 0x43A550, null from 180 on.
TTA_ROUTINE(0x1726b0, "fn_1726b0", leaf, v0)
{
    call.r(v0) = 0x360000;
    call.r(a0) = l10Lw(call, 0x35BA90);
    call.r(v1) = l10Sgn(call.r(a0)) < 180;
    const bool beyond = call.r(v1) == 0;
    call.r(v1) = 0x12C;
    if (beyond)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = 0x440000;
    call.mult(v1, call.w(a0), call.w(v1));
    call.r(v0) = 0x43A550;
    call.r(v0) = Call::sx(call.w(v1) + call.w(v0));
}

// Whether slot a1 of an object has bit 7 set in its flags (+0x310 + 4 * a1); then its float (+0x390 + 4 * a1) into *a2.
TTA_ROUTINE(0x174070, "fn_174070", leaf, v0)
{
    call.r(a3) = call.r(a0);
    call.r(a0) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a3) + call.w(a0));
    call.r(v0) = l10Lw(call, call.w(v1) + 0x310);
    call.r(v0) = call.r(v0) & 0x80;
    const bool set = call.r(v0) != 0;
    call.r(v0) = 1;
    if (!set)
    {
        call.r(v0) = 0;
        return;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x390);
    call.store<uint32_t>(call.w(a2), call.fbits(0));
}

// Word a0 of the 12-word table at 0x3D4940; -1 out of range.
TTA_ROUTINE(0x169328, "fn_169328", leaf, v0)
{
    call.r(v0) = call.r(a0) < 0xC;
    const bool beyond = call.r(v0) == 0;
    call.r(v0) = 0x3D0000;
    if (beyond)
    {
        call.r(v0) = ~0ull;
        return;
    }
    call.r(v1) = Call::sx(call.w(a0) << 2);
    call.r(v0) = 0x3D4940;
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = l10Lw(call, call.w(v1));
}

// Fills a record at a0: the float f12, zeros at +4 and +0x18, 0x400 (a3 set) or 0x800 at +8, a2 at +0x20, a1 at +0x1C.
TTA_ROUTINE(0x16c598, "fn_16c598", leaf, none)
{
    const uint32_t p = call.w(a0);
    call.store<uint32_t>(p, call.fbits(12));
    call.store<uint32_t>(p + 4, 0);
    call.store<uint32_t>(p + 0x18, 0);
    call.r(v0) = call.r(a3) == 0 ? 0x800 : 0x400;
    call.store<uint32_t>(p + 8, call.w(v0));
    call.store<uint32_t>(p + 0x20, call.w(a2));
    call.store<uint32_t>(p + 0x1C, call.w(a1));
}

// Initialises a record at a0: -1 at +0, byte 0 at +4, the byte a2 at +5, a1 at +8. Returns a0.
TTA_ROUTINE(0x17a498, "fn_17a498", leaf, v0)
{
    const uint32_t p = call.w(a0);
    call.r(v1) = ~0ull;
    call.store<uint32_t>(p + 8, call.w(a1));
    call.r(v0) = call.r(a0);
    call.store<uint8_t>(p + 5, static_cast<uint8_t>(call.w(a2)));
    call.store<uint32_t>(p, call.w(v1));
    call.store<uint8_t>(p + 4, 0);
}

// Fills a record at a0: the floats f12 and f13, a1 at +0x18, 4 at +8, a2 at +0x1C, 0 at +0x20.
TTA_ROUTINE(0x16c3b8, "fn_16c3b8", leaf, none)
{
    const uint32_t p = call.w(a0);
    call.r(v0) = 4;
    call.store<uint32_t>(p, call.fbits(12));
    call.store<uint32_t>(p + 4, call.fbits(13));
    call.store<uint32_t>(p + 0x18, call.w(a1));
    call.store<uint32_t>(p + 8, call.w(v0));
    call.store<uint32_t>(p + 0x1C, call.w(a2));
    call.store<uint32_t>(p + 0x20, 0);
}

// The word at 0x35BD0C when below 14 (unsigned), else -1.
TTA_ROUTINE(0x190de8, "fn_190de8", leaf, v0)
{
    call.r(a0) = 0x360000;
    call.r(a1) = ~0ull;
    call.r(v0) = l10Lw(call, 0x35BD0C);
    call.r(v1) = call.r(v0) < 0xE;
    if (call.r(v1) == 0)
        call.r(v0) = call.r(a1);
}

// Sets an object's byte +0x15 to a1 when it differs.
TTA_ROUTINE(0x15c448, "fn_15c448", leaf, none)
{
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 0x15);
    if (call.r(v0) != call.r(a1))
        call.store<uint8_t>(call.w(a0) + 0x15, static_cast<uint8_t>(call.w(a1)));
}

// Adds f12 to an object's float at +0x2DF4.
TTA_ROUTINE(0x154938, "fn_154938", leaf, none)
{
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x2DF4);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0x2DF4, call.fbits(0));
}

// Whether the word at 0x36DCC8 is non-zero.
TTA_ROUTINE(0x1d6c98, "fn_1d6c98", leaf, v0)
{
    call.r(v1) = 0x370000;
    call.r(v0) = l10Lw(call, 0x36DCC8);
    call.r(v0) = 0 < call.r(v0);
}

// Stores 16 at *a1; returns 0x160.
TTA_ROUTINE(0x232190, "fn_232190", leaf, v0)
{
    call.r(v1) = 0x10;
    call.r(v0) = 0x160;
    call.store<uint32_t>(call.w(a1), call.w(v1));
}

// The word at +4 of the record at a0's +4.
TTA_ROUTINE(0x117590, "fn_117590", leaf, v0)
{
    call.r(v1) = l10Lw(call, call.w(a0) + 4);
    call.r(v0) = l10Lw(call, call.w(v1) + 4);
}

// Clears an object's word at +0x34; returns 2.
TTA_ROUTINE(0x1ff708, "fn_1ff708", leaf, v0)
{
    call.store<uint32_t>(call.w(a0) + 0x34, 0);
    call.r(v0) = 2;
}

// Clears the words at +0x298 and +0x290 of the object at a1.
TTA_ROUTINE(0x15f4b0, "fn_15f4b0", leaf, none)
{
    call.store<uint32_t>(call.w(a1) + 0x298, 0);
    call.store<uint32_t>(call.w(a1) + 0x290, 0);
}

// An object's word at +0x1F20.
TTA_ROUTINE(0x1942a0, "fn_1942a0", leaf, v0)
{
    call.r(v0) = l10Lw(call, call.w(a0) + 0x1F20);
}

// An object's byte at +0x2D75.
TTA_ROUTINE(0x1475b8, "fn_1475b8", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 0x2D75);
}

// Sets an object's word at +0x20 to a1.
TTA_ROUTINE(0x1f19a0, "fn_1f19a0", leaf, none)
{
    call.store<uint32_t>(call.w(a0) + 0x20, call.w(a1));
}

// Does nothing.
TTA_ROUTINE(0x242b90, "fn_242b90", leaf, none)
{
}
