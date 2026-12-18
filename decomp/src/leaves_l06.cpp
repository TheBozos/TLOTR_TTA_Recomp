// Small leaf routines, batch l06. Same rules as leaves.cpp: each does exactly what the original does to memory and to
// every register it writes, temporaries included.
//
// Skipped:
//   0x210d10  runs a VU0 microprogram (bozo_vu0_callms) on one path
//   0x1d88d0  reads COP0 (the Count register)
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12,
                  t5 = 13, sp = 29;
    inline int64_t l06Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t l06Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
}

// Unpacks a0 (a3 points): each point a2 gets a byte delta (1/1024 per unit, from the byte stream at a0) added on the
// axes a 2-bit mode per point (in the doubleword bitmap at t0) selects: 0 all three, 1 x only, 2 y only, 3 y and z.
// The result into a1.
TTA_ROUTINE(0x13ae70, "fn_13ae70", leaf, none)
{
    // One axis: f1 = the source float + byte v0 * f2 (the next byte taken).
    auto step = [&](uint32_t offset) {
        call.fbits(1) = call.load<uint32_t>(call.w(a2) + offset);
        call.r(t1) = Call::sx(call.w(t1) + 1);
        call.fbits(0) = call.w(v0);
        call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
        call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
        call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    };
    if (call.from == 0x13ae90)
        goto head;
    call.r(t1) = call.r(a0);
    call.r(t2) = 0;
    if (l06Sgn(call.r(a3)) <= 0)
        return;
    call.r(at) = 0x3a800000ull;
    call.fbits(2) = 0x3a800000u;
    call.r(t5) = 3;
    call.r(t4) = 1;
    call.r(t3) = 2;
head:
    // 0x13ae90: the loop's head.
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(t2)) >> 5));
    call.r(a0) = call.r(t2) & 0x1f;
    call.r(v0) = Call::sx(call.w(v0) << 3);
    call.r(a0) = Call::sx(call.w(a0) << 1);
    call.r(v0) = Call::sx(call.w(v0) + call.w(t0));
    call.r(v1) = call.load<uint64_t>(call.w(v0));
    call.r(v1) = call.r(v1) >> (call.w(a0) & 63u);
    call.r(v1) = call.r(v1) & 0x3;
    if (call.r(v1) == call.r(t4))
    {
        call.r(v0) = call.load<uint8_t>(call.w(t1));
        goto modeX;
    }
    if (call.r(v1) == 0)
    {
        call.r(v0) = call.load<uint8_t>(call.w(t1));
        goto modeAll;
    }
    if (call.r(v1) == call.r(t3))
    {
        call.fbits(0) = call.load<uint32_t>(call.w(a2));
        goto modeY;
    }
    if (call.r(v1) == call.r(t5))
    {
        call.fbits(0) = call.load<uint32_t>(call.w(a2));
        goto modeYZ;
    }
    call.r(v0) = call.load<uint8_t>(call.w(t1));
    goto modeAll;
modeX:
    // 0x13aed8
    step(0);
    call.store<uint32_t>(call.w(a1), call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(a2) + 4);
    call.store<uint32_t>(call.w(a1) + 4, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(a2) + 8);
    goto storeZ;
modeY:
    // 0x13af08
    call.store<uint32_t>(call.w(a1), call.fbits(0));
    call.r(v0) = call.load<uint8_t>(call.w(t1));
    step(4);
    call.store<uint32_t>(call.w(a1) + 4, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(a2) + 8);
    call.store<uint32_t>(call.w(a1) + 8, call.fbits(0));
    goto next;
modeYZ:
    // 0x13af3c
    call.store<uint32_t>(call.w(a1), call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(a2) + 4);
    goto storeY;
modeAll:
    // 0x13af48
    step(0);
    call.store<uint32_t>(call.w(a1), call.fbits(1));
    call.r(v0) = call.load<uint8_t>(call.w(t1));
    step(4);
storeY:
    // 0x13af88
    call.store<uint32_t>(call.w(a1) + 4, call.fbits(1));
    call.r(v0) = call.load<uint8_t>(call.w(t1));
    step(8);
storeZ:
    // 0x13afac
    call.store<uint32_t>(call.w(a1) + 8, call.fbits(1));
next:
    // 0x13afb0
    call.r(t2) = Call::sx(call.w(t2) + 1);
    call.r(a2) = Call::sx(call.w(a2) + 0xc);
    call.r(v0) = l06Sgn(call.r(t2)) < l06Sgn(call.r(a3)) ? 1u : 0u;
    call.r(a1) = Call::sx(call.w(a1) + 0xc);
    if (call.r(v0) != 0)
    {
        if (call.checkpoint(32, 0x13ae90))
            return;
        goto head;
    }
}
TTA_RESUMES(0x13ae70, 0x13ae90);

// For each of a2's +0x4C entries (0x40-byte records at a2 + 0x48): the dot of its position with the vector at 0x3A7B50
// (VU0), below the limit at 0x3A7B60 and 0x3A7B64 sets its +0x28 to 100.0 or +0x2C = 0, +0x24 = 1.0. A record whose
// owner (a1's table, +0x28) has nothing at +0x18 and +0x20 gets its +0x10 cleared first.
TTA_ROUTINE(0x1a4140, "fn_1a4140", leaf, none)
{
    if (call.from == 0x1a4180)
        goto head;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x4c));
    call.r(t0) = 0;
    if (l06Sgn(call.r(v0)) <= 0)
        return;
    call.r(v0) = 0x3a0000;
    call.r(a0) = 0x3a0000;
    call.r(v1) = 0x3a0000;
    call.fbits(2) = call.load<uint32_t>(0x3a7b60);
    call.fbits(1) = call.load<uint32_t>(0x3a7b64);
    call.r(t2) = 0x3a7b50;
    call.r(at) = 0x3f800000ull;
    call.fbits(4) = 0x3f800000u;
    bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[5], call.ctx->vu0_vf[0], call.ctx->vu0_vf[0], 15);
    call.r(at) = 0x42c80000ull;
    call.fbits(3) = 0x42c80000u;
    call.r(t1) = 0;
head:
    // 0x1a4180: the loop's head.
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(a0) = Call::sx(call.w(t0) << 6);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x48));
    call.r(v0) = Call::sx(call.w(v0) + call.w(t1));
    call.r(a3) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x28));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x18));
    {
        const bool c = call.r(v0) != 0;
        call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
        if (c)
            call.r(v0) = 0;
        else
            call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x20));
    }
    if (call.r(v0) == 0)
        bozo::store128(call.ram, call.ctx, call.rt, call.w(v1) + 0x10, &call.ctx->vu0_vf[5]);
    // 0x1a41b4
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &call.ctx->vu0_vf[3]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(t2), &call.ctx->vu0_vf[1]);
    {
        auto &vf = call.ctx->vu0_vf;
        bozo::vu0::mul(call.ctx, vf[2], vf[3], vf[1], 14);
        bozo::vu0::add(call.ctx, vf[4], vf[0], bozo::vu0::bc(vf[0], 3), 8);
        bozo::vu0::add(call.ctx, call.ctx->vu0_acc, vf[2], bozo::vu0::bc(vf[2], 1), 8);
        bozo::vu0::madd(call.ctx, vf[2], call.ctx->vu0_acc, vf[4], bozo::vu0::bc(vf[2], 2), 8);
        std::memcpy(&call.ctx->r[v0], &vf[2], 16);
    }
    call.fbits(0) = call.w(v0);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(2)));
    if (!bozo::fcond(call.ctx))
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x4c));
        goto next;
    }
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
    {
        call.store<uint32_t>(call.w(v1) + 0x28, call.fbits(3));
    }
    else
    {
        call.store<uint32_t>(call.w(v1) + 0x2c, 0);
        call.store<uint32_t>(call.w(v1) + 0x24, call.fbits(4));
    }
    // 0x1a4200
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x4c));
next:
    // 0x1a4204
    call.r(t0) = Call::sx(call.w(t0) + 1);
    call.r(v0) = l06Sgn(call.r(t0)) < l06Sgn(call.r(v0)) ? 1u : 0u;
    call.r(t1) = Call::sx(call.w(t1) + 0x30);
    if (call.r(v0) != 0)
    {
        if (call.checkpoint(32, 0x1a4180))
            return;
        goto head;
    }
}
TTA_RESUMES(0x1a4140, 0x1a4180);

// Fills the draw state (*0x36F850) +0x570..+0x584 from the camera (**0x36F350: its two records at +0x14 and +0x18, its
// +0x524..+0x52C) and clears bit 43 of its doubleword at +0x758.
TTA_ROUTINE(0x213068, "fn_213068", leaf, none)
{
    call.r(v0) = 0x370000;
    call.r(v1) = 0x370000;
    call.r(a1) = Call::sx(call.load<uint32_t>(0x36f350));
    call.r(a3) = ((0xffffffffbfff0000ull | 0xffffull) << 13) | 0x1fffull;
    call.r(a2) = Call::sx(call.load<uint32_t>(0x36f850));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(at) = 0x3f000000ull;
    call.fbits(5) = 0x3f000000u;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x14));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x18));
    call.fbits(1) = call.load<uint32_t>(call.w(v0) + 0x10);
    call.fbits(2) = call.load<uint32_t>(call.w(v1) + 0x10);
    call.fbits(3) = call.load<uint32_t>(call.w(v1) + 0x14);
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x14);
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(2));
    call.r(at) = 0x45000000ull;
    call.fbits(4) = 0x45000000u;
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(3));
    call.r(a1) = call.load<uint64_t>(call.w(a2) + 0x758);
    call.r(a1) = call.r(a1) & call.r(a3);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(1));
    call.store<uint32_t>(call.w(a2) + 0x570, call.fbits(0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x14));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x18));
    call.fbits(1) = call.load<uint32_t>(call.w(v0) + 0xc);
    call.fbits(3) = call.load<uint32_t>(call.w(v1) + 0xc);
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x8);
    call.fbits(2) = call.load<uint32_t>(call.w(v1) + 0x8);
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(3));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(1));
    call.store<uint32_t>(call.w(a2) + 0x574, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x524);
    call.store<uint32_t>(call.w(a2) + 0x578, call.fbits(1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x14));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x18));
    call.fbits(1) = call.load<uint32_t>(call.w(v0) + 0x8);
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x8);
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(0));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(5));
    call.store<uint32_t>(call.w(a2) + 0x57c, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x528);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(4));
    call.store<uint32_t>(call.w(a2) + 0x580, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x52c);
    call.store<uint64_t>(call.w(a2) + 0x758, call.r(a1));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(4));
    call.store<uint32_t>(call.w(a2) + 0x584, call.fbits(1));
}

// Appends a 0x24-byte record to a0's list (count, a 16-bit at +0x1E; records from +0x20): {+0xC, f12, +0x18, the 16
// bytes at a1 (when given) and a flag, f13}; the count steps on modulo 4.
TTA_ROUTINE(0x13f498, "fn_13f498", leaf, none)
{
    call.r(a2) = call.r(a0);
    call.r(v1) = 0x24;
    call.r(v0) = l06Sx16(call.load<uint16_t>(call.w(a2) + 0x1e));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0xc));
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + 0x20);
    call.r(v1) = Call::sx(call.w(a2) + call.w(v0));
    call.store<uint32_t>(call.w(v1), call.w(a0));
    call.store<uint32_t>(call.w(v1) + 4, call.fbits(12));
    call.fbits(0) = call.load<uint32_t>(call.w(a2) + 0x18);
    call.store<uint32_t>(call.w(v1) + 8, call.fbits(0));
    if (call.r(a1) != 0)
    {
        call.r(v0) = 1;
        call.r(a0) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(a1) + 0x7, call.r(a0));
        call.r(a0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1), call.r(a0));
        call.r(a3) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(a1) + 0xf, call.r(a3));
        call.r(a3) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1) + 0x8, call.r(a3));
        bozo::sdl(call.ram, call.ctx, call.rt, call.w(v1) + 0x13, call.r(a0));
        bozo::sdr(call.ram, call.ctx, call.rt, call.w(v1) + 0xc, call.r(a0));
        bozo::sdl(call.ram, call.ctx, call.rt, call.w(v1) + 0x1b, call.r(a3));
        bozo::sdr(call.ram, call.ctx, call.rt, call.w(v1) + 0x14, call.r(a3));
        call.store<uint32_t>(call.w(v1) + 0x20, call.w(v0));
    }
    else
    {
        call.store<uint32_t>(call.w(v1) + 0x20, 0);
    }
    call.store<uint32_t>(call.w(v1) + 0x1c, call.fbits(13));
    call.r(a0) = Call::sx(0xffffffffu);
    call.r(v1) = call.load<uint16_t>(call.w(a2) + 0x1e);
    call.r(v1) = Call::sx(call.w(v1) + 1);
    call.r(v1) = Call::sx(call.w(v1) << 16);
    call.r(v1) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v1)) >> 16));
    call.r(a0) = l06Sgn(call.r(a0)) < l06Sgn(call.r(v1)) ? 1u : 0u;
    call.r(v0) = Call::sx(call.w(v1) + 3);
    if (call.r(a0) != 0)
        call.r(v0) = call.r(v1);
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 2));
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v1) = Call::sx(call.w(v1) - call.w(v0));
    call.store<uint16_t>(call.w(a2) + 0x1e, static_cast<uint16_t>(call.w(v1)));
}

// Releases a reference: a0's 16-bit count (+0x14) steps down; at zero, when a0 is the top slot (+0x16) recorded at
// 0x37812C, the top moves down past the free 0x20-byte slots of 0x40E540 (count +0x14 <= 0).
TTA_ROUTINE(0x2485d8, "fn_2485d8", leaf, none)
{
    if (call.from == 0x248638)
        goto head;
    if (call.r(a0) == 0)
        return;
    call.r(v0) = call.load<uint16_t>(call.w(a0) + 0x14);
    call.r(v0) = Call::sx(call.w(v0) - 1);
    call.r(v1) = Call::sx(call.w(v0) << 16);
    call.store<uint16_t>(call.w(a0) + 0x14, static_cast<uint16_t>(call.w(v0)));
    if (l06Sgn(call.r(v1)) > 0)
        return;
    call.r(a1) = 0x380000;
    call.r(v1) = l06Sx16(call.load<uint16_t>(call.w(a0) + 0x16));
    call.r(v0) = Call::sx(call.load<uint32_t>(0x37812c));
    call.r(a0) = Call::sx(call.w(v1) - 1);
    if (call.r(v1) != call.r(v0))
        return;
    call.store<uint32_t>(0x37812c, call.w(a0));
    if (l06Sgn(call.r(a0)) < 0)
        return;
    call.r(v0) = 0x410000;
    call.r(v1) = Call::sx(call.w(a0) << 5);
    call.r(a2) = 0x40e540;
    call.r(v1) = Call::sx(call.w(v1) + call.w(a2));
    call.r(v0) = l06Sx16(call.load<uint16_t>(call.w(v1) + 0x14));
    call.r(a3) = call.r(a1);
    if (l06Sgn(call.r(v0)) > 0)
        return;
    call.r(a1) = call.r(a2);
    call.r(a0) = Call::sx(call.w(a0) - 1);
head:
    // 0x248638: the loop's head.
    {
        const bool done = l06Sgn(call.r(a0)) < 0;
        call.r(v0) = Call::sx(call.w(a0) << 5);
        if (!done)
        {
            call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
            call.r(v1) = l06Sx16(call.load<uint16_t>(call.w(v0) + 0x14));
            if (l06Sgn(call.r(v1)) <= 0)
            {
                call.r(a0) = Call::sx(call.w(a0) - 1);
                if (call.checkpoint(32, 0x248638))
                    return;
                goto head;
            }
        }
    }
    // 0x248650
    call.store<uint32_t>(call.w(a3) + 0xffff812cu, call.w(a0));
}
TTA_RESUMES(0x2485d8, 0x248638);

// Field a0 (0x20-byte entries, +8) of the record of slot a1 (-1: the current one at 0x3F3738) in the 0x678-byte table
// at 0x3F2A48 (its +0x624 list, count at +4); 0 when out of range or when the table is empty (0x3F373C).
TTA_ROUTINE(0x1d5f48, "fn_1d5f48", leaf, v0)
{
    if (call.from == 0x1d5f6c)
        goto zero;
    {
        call.r(v0) = Call::sx(0xffffffffu);
        const bool c = call.r(a1) != call.r(v0);
        call.r(v0) = 0x3f0000;
        if (!c)
        {
            call.r(v0) = 0x3f0000;
            call.r(a1) = Call::sx(call.load<uint32_t>(0x3f3738));
            call.r(v0) = 0x3f0000;
        }
    }
    // 0x1d5f60
    call.r(v1) = Call::sx(call.load<uint32_t>(0x3f373c));
    {
        const bool c = l06Sgn(call.r(v1)) > 0;
        call.r(v0) = call.r(a1) < 0x2ull ? 1u : 0u;
        if (!c)
            goto zero;
    }
    // 0x1d5f74
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = 0x678;
        if (c)
            goto back;
    }
    call.r(v0) = 0x3f0000;
    call.r(v1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a1), call.w(v1));
    call.r(v0) = 0x3f2a48;
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x624));
    if (call.r(a1) == 0)
        goto back;
    if (l06Sgn(call.r(a0)) < 0)
        goto back;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 4));
    call.r(v0) = l06Sgn(call.r(a0)) < l06Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = Call::sx(call.w(a0) << 5);
        if (c)
            goto back;
    }
    call.r(v1) = Call::sx(call.w(a1) + call.w(v1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 8));
    return;
back:
    // A branch back to 0x1d5f6c (its checkpoint).
    if (call.checkpoint(32, 0x1d5f6c))
        return;
zero:
    // 0x1d5f6c
    call.r(v0) = 0;
}
TTA_RESUMES(0x1d5f48, 0x1d5f6c);

// Takes the next 0x8C-byte entry of a0's current block (+0x19E4: up to 8 counted at +0x8C, entries from +0x90; past
// that the block's +0x464) into a0 + 0x19E8 and initialises it (vtable 0x3852C0, bytes +4 and +0x44 cleared).
TTA_ROUTINE(0x1eff00, "fn_1eff00", leaf, v0)
{
    call.r(a1) = call.r(a0);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x19e4));
    if (call.r(a0) != 0)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x8c));
        call.r(v0) = l06Sgn(call.r(v1)) < 8 ? 1u : 0u;
        if (call.r(v0) == 0)
        {
            call.r(v0) = Call::sx(call.w(a0) + 0x464);
            call.store<uint32_t>(call.w(a1) + 0x19e8, call.w(v0));
        }
        else
        {
            call.r(v0) = 0x8c;
            call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(v0));
            call.r(v0) = Call::sx(call.w(v0) + 0x90);
            call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
            call.store<uint32_t>(call.w(a1) + 0x19e8, call.w(v0));
            call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x8c));
            call.r(v1) = Call::sx(call.w(v1) + 1);
            call.store<uint32_t>(call.w(a0) + 0x8c, call.w(v1));
        }
        // 0x1eff48
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x19e8));
        call.r(v0) = 0x3852c0;
        call.store<uint32_t>(call.w(a0), call.w(v0));
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x19e8));
        call.store<uint8_t>(call.w(v1) + 4, 0);
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x19e8));
        call.store<uint8_t>(call.w(v0) + 0x44, 0);
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x19e8));
}

// For kind a1 = 11: a0's +0xC object's +0x94 when the 128-bit key at a3 equals the one at its +0xA0 record; else 0.
TTA_ROUTINE(0x240198, "fn_240198", leaf, v0)
{
    call.r(v0) = 0xb;
    if (call.r(a1) != call.r(v0))
        goto none;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xc));
    if (call.r(a0) == 0)
        goto none;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xa0));
    call.r(a1) = call.load<uint64_t>(call.w(a3));
    call.r(v1) = call.load<uint64_t>(call.w(v0));
    {
        const bool c = call.r(a1) != call.r(v1);
        call.r(v1) = call.r(a1) < call.r(v1) ? 1u : 0u;
        if (c)
        {
            // 0x2401e8
            call.r(a3) = 1;
            call.r(v0) = Call::sx(0xffffffffu);
            if (call.r(v1) != 0)
                call.r(a3) = call.r(v0);
            goto compared;
        }
    }
    call.r(a3) = call.load<uint64_t>(call.w(a3) + 8);
    call.r(v1) = call.load<uint64_t>(call.w(v0) + 8);
    call.r(v0) = call.r(a3) < call.r(v1) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = call.r(v1) < call.r(a3) ? 1u : 0u;
        if (c)
            call.r(a3) = call.r(v0);
        else
            call.r(a3) = Call::sx(0xffffffffu);
    }
compared:
    // 0x2401f4
    if (call.r(a3) != 0)
        goto none;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x94));
    return;
none:
    call.r(v0) = 0;
}

// Takes the next of four 0x4F0-byte blocks of a0 (from +0x618, the index at +0x19E0 wrapping) into +0x19E4 and clears
// its first word, bytes +4 and +0x44 and count +0x8C. Returns it.
TTA_ROUTINE(0x1efea8, "fn_1efea8", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x19e0));
    call.r(v1) = 0x4f0;
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + 0x618);
    call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
    call.store<uint32_t>(call.w(a0) + 0x19e4, call.w(v0));
    call.store<uint32_t>(call.w(v0), 0);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x19e4));
    call.store<uint8_t>(call.w(v1) + 4, 0);
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x19e4));
    call.store<uint8_t>(call.w(v0) + 0x44, 0);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x19e4));
    call.store<uint32_t>(call.w(v1) + 0x8c, 0);
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x19e0));
    call.r(v0) = Call::sx(call.w(v0) + 1);
    call.r(v1) = l06Sgn(call.r(v0)) < 4 ? 1u : 0u;
    call.store<uint32_t>(call.w(a0) + 0x19e0, call.w(v0));
    if (call.r(v1) == 0)
        call.store<uint32_t>(call.w(a0) + 0x19e0, 0);
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x19e4));
}

// The index of the last used 12-byte entry (first word set) of the table *0x35F400 (entries at +0, count at +4); -1 if
// none.
TTA_ROUTINE(0x1bde80, "fn_1bde80", leaf, v0)
{
    if (call.from == 0x1bdea8)
        goto head;
    call.r(v0) = 0x360000;
    call.r(v1) = Call::sx(call.load<uint32_t>(0x35f400));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
    call.r(a0) = Call::sx(call.w(v0) - 1);
    {
        const bool c = l06Sgn(call.r(a0)) < 0;
        call.r(a1) = Call::sx(call.load<uint32_t>(call.w(v1)));
        if (c)
            goto none;
    }
    call.r(v0) = 0xc;
    call.r(a2) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v0));
    call.r(v1) = Call::sx(call.w(a2) + call.w(a1));
head:
    // 0x1bdea8: the loop's head.
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    if (call.r(v0) == 0)
    {
        call.r(v0) = call.r(a0);
        return;
    }
    call.r(a0) = Call::sx(call.w(a0) - 1);
    {
        const bool c = l06Sgn(call.r(a0)) >= 0;
        call.r(v1) = Call::sx(call.w(v1) + 0xfffffff4u);
        if (c)
        {
            if (call.checkpoint(32, 0x1bdea8))
                return;
            goto head;
        }
    }
none:
    call.r(v0) = Call::sx(0xffffffffu);
}
TTA_RESUMES(0x1bde80, 0x1bdea8);

// Sets a0's timer (+0x38 = a1, +0x68 = 30) and the values from its base +0x54 and step +0x58: +0x6C = base - step,
// +0x70 = base + (+0x48) * step, +0x60 = base - a1 * step.
TTA_ROUTINE(0x1f3008, "fn_1f3008", leaf, none)
{
    call.fbits(4) = call.w(a1);
    call.fbits(4) = bozo::ps2f::fromInt(call.fbits(4));
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x58);
    call.fbits(3) = 0;
    call.r(v0) = 0x1e;
    call.fbits(2) = call.load<uint32_t>(call.w(a0) + 0x48);
    call.fbits(2) = bozo::ps2f::fromInt(call.fbits(2));
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x54);
    call.fbits(3) = bozo::fsub(call.ctx, call.fbits(3), call.fbits(4));
    call.store<uint32_t>(call.w(a0) + 0x68, call.w(v0));
    call.fbits(4) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(call.w(a0) + 0x38, call.w(a1));
    call.fbits(2) = bozo::fmul(call.ctx, call.fbits(2), call.fbits(0));
    call.fbits(3) = bozo::fmul(call.ctx, call.fbits(3), call.fbits(0));
    call.store<uint32_t>(call.w(a0) + 0x6c, call.fbits(4));
    call.fbits(2) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(2));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(3));
    call.store<uint32_t>(call.w(a0) + 0x70, call.fbits(2));
    call.store<uint32_t>(call.w(a0) + 0x60, call.fbits(1));
}

// Entry a0 of the word table at 0x4264F0 when 0x35BA88 is set and a0 is below the count at 0x3A1714; else 0.
TTA_ROUTINE(0x16d5b0, "fn_16d5b0", leaf, v0)
{
    if (call.from == 0x16d5c0)
        goto zero;
    call.r(v1) = 0x360000;
    call.r(v0) = Call::sx(call.load<uint32_t>(0x35ba88));
    if (call.r(v0) == 0)
        goto zero;
    // 0x16d5c8
    {
        const bool c = l06Sgn(call.r(a0)) < 0;
        call.r(v1) = 0x3a0000;
        if (c)
            goto back;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(0x3a1714));
    call.r(v0) = l06Sgn(call.r(a0)) < l06Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = 0x420000;
        if (c)
            goto back;
    }
    call.r(v0) = Call::sx(call.w(a0) << 2);
    call.r(v1) = 0x4264d0;
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x20));
    return;
back:
    // A branch back to 0x16d5c0 (its checkpoint).
    if (call.checkpoint(32, 0x16d5c0))
        return;
zero:
    // 0x16d5c0
    call.r(v0) = 0;
}
TTA_RESUMES(0x16d5b0, 0x16d5c0);

// The index of the 0x18-byte entry (from a0 + 4, its key at +0xC, count at a0 + 0x304) whose key is a1; -1 if none.
TTA_ROUTINE(0x180718, "fn_180718", leaf, v0)
{
    if (call.from == 0x180730)
        goto head;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x304));
    {
        const bool c = l06Sgn(call.r(v0)) <= 0;
        call.r(v1) = 0;
        if (c)
            goto none;
    }
    call.r(a2) = call.r(v0);
    call.r(a0) = Call::sx(call.w(a0) + 4);
head:
    // 0x180730: the loop's head.
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xc));
    if (call.r(v0) == call.r(a1))
    {
        call.r(v0) = call.r(v1);
        return;
    }
    call.r(v1) = Call::sx(call.w(v1) + 1);
    call.r(v0) = l06Sgn(call.r(v1)) < l06Sgn(call.r(a2)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a0) = Call::sx(call.w(a0) + 0x18);
        if (c)
        {
            if (call.checkpoint(32, 0x180730))
                return;
            goto head;
        }
    }
none:
    call.r(v0) = Call::sx(0xffffffffu);
}
TTA_RESUMES(0x180718, 0x180730);

// The 0x20-byte record (from the +0x1C object's +0x1C) that index (a0's 16-bit +0x18) + a1 of the object's 16-bit
// table (+0x2C) names; null without an object.
TTA_ROUTINE(0x1748b8, "fn_1748b8", leaf, v0)
{
    call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x1c));
    if (call.r(a2) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v1) = l06Sx16(call.load<uint16_t>(call.w(a0) + 0x18));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x2c));
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x1c));
    call.r(v1) = Call::sx(call.w(v1) << 1);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = l06Sx16(call.load<uint16_t>(call.w(v1)));
    call.r(v0) = Call::sx(call.w(v0) << 5);
    call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
}

// Copies four points of the 12-byte table at 0x3BAC1C to 0x3BAC4C, permuted (x, z, y -> words -4, +4, +0).
TTA_ROUTINE(0x1dd548, "fn_1dd548", leaf, none)
{
    if (call.from == 0x1dd558)
        goto head;
    call.r(v0) = 0x3c0000;
    call.r(v1) = 3;
    call.r(v0) = 0x3bac10;
    call.r(v0) = 0x3bac50;
head:
    // 0x1dd558: the loop's head.
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0xffffffccu);
    call.r(v1) = Call::sx(call.w(v1) - 1);
    call.fbits(1) = call.load<uint32_t>(call.w(v0) + 0xffffffd4u);
    call.fbits(2) = call.load<uint32_t>(call.w(v0) + 0xffffffd0u);
    call.store<uint32_t>(call.w(v0) + 0xfffffffcu, call.fbits(0));
    call.store<uint32_t>(call.w(v0) + 4, call.fbits(1));
    call.store<uint32_t>(call.w(v0), call.fbits(2));
    {
        const bool c = l06Sgn(call.r(v1)) >= 0;
        call.r(v0) = Call::sx(call.w(v0) + 0xc);
        if (c)
        {
            if (call.checkpoint(32, 0x1dd558))
                return;
            goto head;
        }
    }
}
TTA_RESUMES(0x1dd548, 0x1dd558);

// Resets a0: byte +0x54 = a1, +0 = 1.0, +8 = +0x30 = 0, the quadword +0x40 = (0, 1.0, 0, 0) (built on the stack).
TTA_ROUTINE(0x1a0a00, "fn_1a0a00", leaf, none)
{
    call.r(at) = 0x3f800000ull;
    call.fbits(0) = 0x3f800000u;
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.store<uint32_t>(call.w(sp), 0);
    call.store<uint32_t>(call.w(sp) + 4, call.fbits(0));
    call.store<uint32_t>(call.w(sp) + 8, 0);
    call.store<uint32_t>(call.w(sp) + 0xc, 0);
    call.store<uint8_t>(call.w(a0) + 0x54, static_cast<uint8_t>(call.w(a1)));
    call.store<uint32_t>(call.w(a0), call.fbits(0));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &call.ctx->r[v0]);
    call.store<uint32_t>(call.w(a0) + 8, 0);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a0) + 0x40, &call.ctx->r[v0]);
    call.store<uint32_t>(call.w(a0) + 0x30, 0);
    call.r(sp) = Call::sx(call.w(sp) + 0x10);
}

// When a0's byte +0xF0 is set, copies its vector +0x20 to +0x30.
TTA_ROUTINE(0x150f90, "fn_150f90", leaf, none)
{
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 0xf0);
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(a0) + 0x20);
        if (c)
            return;
    }
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0x20);
    call.r(v1) = Call::sx(call.w(a0) + 0x30);
    call.store<uint32_t>(call.w(a0) + 0x30, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 4);
    call.store<uint32_t>(call.w(v1) + 4, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>(call.w(v0) + 8);
    call.store<uint32_t>(call.w(v1) + 8, call.fbits(1));
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0xc);
    call.store<uint32_t>(call.w(v1) + 0xc, call.fbits(0));
}

// a0's +4 <= a1 < a0's +8 (unsigned): an address inside a block.
TTA_ROUTINE(0x1b9020, "fn_1b9020", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 4));
    call.r(v0) = call.r(a1) < call.r(v0) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0;
        if (c)
            return;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
    call.r(v1) = call.r(a1) < call.r(v1) ? 1u : 0u;
    {
        const bool c = call.r(v1) != 0;
        call.r(v0) = 1;
        if (c)
            return;
    }
    call.r(v0) = 0;
}

// The singleton at 0x3A20E0, set up on first use (vtable 0x37FFD8, its flag 0x3A20E4).
TTA_ROUTINE(0x164360, "fn_164360", leaf, v0)
{
    call.r(a1) = 0x3a0000;
    call.r(v0) = Call::sx(call.load<uint32_t>(0x3a20e4));
    {
        const bool c = call.r(v0) != 0;
        call.r(a0) = 0x3a0000;
        if (!c)
        {
            call.r(v0) = 0x380000;
            call.r(v1) = 1;
            call.r(v0) = 0x37ffd8;
            call.store<uint32_t>(0x3a20e4, call.w(v1));
            call.store<uint32_t>(0x3a20e0, call.w(v0));
        }
    }
    call.r(v0) = 0x3a20e0;
}

// The squared distance in x and z between the points a0 and a1.
TTA_ROUTINE(0x130a30, "fn_130a30", leaf, f0)
{
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 8);
    call.fbits(3) = call.load<uint32_t>(call.w(a1) + 8);
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    call.fbits(2) = call.load<uint32_t>(call.w(a1));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(3));
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(1));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
}

// Counts down a0's +0x60 doing nothing (an emptied loop).
TTA_ROUTINE(0x1a3fb0, "fn_1a3fb0", leaf, none)
{
    if (call.from != 0x1a3fb8)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x60));
        call.r(v0) = Call::sx(call.w(v0) - 1);
    }
    // 0x1a3fb8: the loop's head.
    for (;;)
    {
        const bool c = l06Sgn(call.r(v0)) >= 0;
        call.r(v0) = Call::sx(call.w(v0) - 1);
        if (!c)
            return;
        if (call.checkpoint(32, 0x1a3fb8))
            return;
    }
}
TTA_RESUMES(0x1a3fb0, 0x1a3fb8);

// Entry a0 of the 0x38-byte table at 0x3AC8E8.
TTA_ROUTINE(0x1d7860, "fn_1d7860", leaf, v0)
{
    call.r(v1) = 0x38;
    call.r(v0) = 0x3b0000;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v1));
    call.r(v0) = 0x3ac8e8;
    call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
}

// Copies the quadword at a0 to 0x3EF7C0.
TTA_ROUTINE(0x1c6040, "fn_1c6040", leaf, none)
{
    call.r(v0) = 0x3f0000;
    call.r(v0) = 0x3ef7c0;
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
}

// A 64-bit handle: a0's id (+0x80) in the high word, a1's low word in the low one.
TTA_ROUTINE(0x2450a0, "fn_2450a0", leaf, v0)
{
    call.r(v0) = call.load<uint32_t>(call.w(a0) + 0x80);
    call.r(a1) = call.r(a1) << 32;
    call.r(a1) = call.r(a1) >> 32;
    call.r(v0) = call.r(v0) << 32;
    call.r(v0) = call.r(v0) | call.r(a1);
}

// a0's +8 is -1.
TTA_ROUTINE(0x17e298, "fn_17e298", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
    call.r(v0) = ~call.r(v0);
    call.r(v0) = call.r(v0) < 1 ? 1u : 0u;
}

// *a1 = 16; returns 0x1B0 (a size query).
TTA_ROUTINE(0x233ed8, "fn_233ed8", leaf, v0)
{
    call.r(v1) = 0x10;
    call.r(v0) = 0x1b0;
    call.store<uint32_t>(call.w(a1), call.w(v1));
}

// Clears a0's byte +0x35; returns 2.
TTA_ROUTINE(0x1eda28, "fn_1eda28", leaf, v0)
{
    call.store<uint8_t>(call.w(a0) + 0x35, 0);
    call.r(v0) = 2;
}

// 0 when a0 is set, else 0x14.
TTA_ROUTINE(0x242b30, "fn_242b30", leaf, v0)
{
    call.r(v0) = 0x14;
    if (call.r(a0) != 0)
        call.r(v0) = 0;
}

// The integer at a0 as a float.
TTA_ROUTINE(0x139f80, "fn_139f80", leaf, f0)
{
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
}

// The float at 0x35FC88.
TTA_ROUTINE(0x1c22e8, "fn_1c22e8", leaf, f0)
{
    call.r(v0) = 0x360000;
    call.fbits(0) = call.load<uint32_t>(0x35fc88);
}

// The word at a0 + 8.
TTA_ROUTINE(0x117520, "fn_117520", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
}

// Sets a0's +0x8C to a1.
TTA_ROUTINE(0x1f1d00, "fn_1f1d00", leaf, none)
{
    call.store<uint32_t>(call.w(a0) + 0x8c, call.w(a1));
}

// Clears the word at a0.
TTA_ROUTINE(0x1968f8, "fn_1968f8", leaf, none)
{
    call.store<uint32_t>(call.w(a0), 0);
}
