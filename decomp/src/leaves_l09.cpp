// Small leaf routines, batch l09. Not named yet where the subsystem is not understood: fn_ADDRESS. Each does exactly
// what the original does to memory and to every register it writes, temporaries included.
//
// Skipped (not expressible with the Call helpers):
//   0x1a4c78  runs a VU0 microprogram (vcallms 0xF10)
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, sp = 29;
    inline int64_t l09Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t l09Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t l09Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    inline void l09Lq(const Call &call, uint32_t address, int vf)
    {
        bozo::load128(call.ram, call.ctx, call.rt, address, &call.ctx->vu0_vf[vf]);
    }
    inline void l09Sq(const Call &call, uint32_t address, int vf)
    {
        bozo::store128(call.ram, call.ctx, call.rt, address, &call.ctx->vu0_vf[vf]);
    }
}

// Starts an entry of the record at 0x3F2A48 (0x678-byte entries, index *0x3F3738, guarded by *0x3F373C > 0) from
// slot a0 of the table at its +0x624 (0x20-byte slots, count at +4); 0 when started, else a status code (1 busy, 2 no
// entry, 4 bad slot, 6 empty slot, 3 when the entry has no table).
TTA_ROUTINE(0x1d6248, "fn_1d6248", leaf, v0)
{
    if (call.from == 0x1d6258)
        goto noEntry;
    call.r(v0) = 0x3F0000;
    call.r(v1) = Call::sx(call.load<uint32_t>(0x3F373C));
    {
        const bool c = l09Sgn(call.r(v1)) > 0;
        call.r(v0) = 0x3F0000;
        if (c)
            goto active;
    }
noEntry:
    call.r(v0) = 2;
    return;
active:
    call.r(a3) = Call::sx(call.load<uint32_t>(0x3F3738));
    call.r(v1) = call.r(a3) < 2 ? 1 : 0;
    {
        const bool c = call.r(v1) == 0;
        call.r(v1) = 0x678;
        if (c)
        {
            if (call.checkpoint(32, 0x1d6258))
                return;
            goto noEntry;
        }
    }
    call.r(v0) = 0x3F0000;
    call.r(v1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a3), call.w(v1));
    call.r(v0) = 0x3F2A48;
    call.r(a3) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x624));
    {
        const bool c = call.r(v1) == 0;
        call.r(v0) = 3;
        if (c)
            return;
    }
    if (l09Sgn(call.r(a0)) >= 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
        call.r(v0) = l09Sgn(call.r(a0)) < l09Sgn(call.r(v0)) ? 1 : 0;
        const bool c = call.r(v0) != 0;
        call.r(v0) = Call::sx(call.w(a0) << 5);
        if (c)
            goto inRange;
    }
    call.r(v0) = 4;
    return;
inRange:
    call.r(v0) = Call::sx(call.w(v0) + 8);
    call.r(t1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(t1) + 8));
    {
        const bool c = call.r(v1) != 0;
        call.r(v0) = 0x3F0000;
        if (!c)
        {
            call.r(v0) = 6;
            return;
        }
    }
    call.r(v1) = call.load<uint8_t>(0x3F3740);
    if (call.r(v1) != 0)
        goto busy;
    call.r(v0) = call.load<uint8_t>(call.w(a3) + 0x10);
    if (call.r(v0) == 0)
        goto busy;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x670));
    call.r(v0) = call.r(v0) & 1;
    if (call.r(v0) == 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t1) + 4));
        goto start;
    }
busy:
    call.r(v0) = 1;
    return;
start:
    call.store<uint32_t>(call.w(a3) + 8, call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(t1) + 8));
    {
        const bool c = l09Sgn(call.r(v1)) >= 0;
        call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v1)) >> 16));
        if (!c)
        {
            call.r(v0) = 0xFFFF;
            call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
            call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v1)) >> 16));
        }
    }
    call.store<uint32_t>(call.w(a3) + 0x668, call.w(a1));
    call.r(v1) = 1;
    call.store<uint32_t>(call.w(a3) + 0x14, call.w(v0));
    call.store<uint32_t>(call.w(a3) + 0x66C, call.w(a2));
    call.r(t0) = 0x120000;
    call.store<uint32_t>(call.w(a3) + 0x670, call.w(v1));
    call.r(a0) = 2;
    call.store<uint32_t>(call.w(a3) + 0x18, 0);
    call.store<uint8_t>(call.w(a3) + 0x11, 0);
    call.store<uint8_t>(call.w(a3) + 0x10, 0);
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t1) + 0xC));
    {
        const bool c = call.r(v0) == call.r(a0);
        call.r(t0) = 0x12C000;
        if (!c)
            call.r(t0) = Call::sx(call.load<uint32_t>(call.w(t1) + 8));
    }
    call.r(a1) = 0x4B0;
    call.r(a0) = 0x70000;
    call.r(a1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(t0), call.w(a1));
    call.r(a0) = 0x7D000;
    call.r(a2) = 0x3C0000;
    call.r(v0) = 0;
    call.r(v1) = Call::sx(call.load<uint32_t>(0x3BA714));
    bozo::div(call.ctx->hi, call.ctx->lo, call.w(a1), call.w(a0));
    call.r(v1) = Call::sx(call.w(v1) + 0xF0);
    call.r(a1) = call.ctx->lo;
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.store<uint32_t>(call.w(a3) + 0x674, call.w(v1));
}
TTA_RESUMES(0x1d6248, 0x1d6258);

// An object's offset point (+0xD0, from its +0x74 record of kind 1, else the object) through its matrix (+0x10) into
// +0x620, its length into +0x7C and its direction (zero when too short) into +0x60.
TTA_ROUTINE(0x1324f8, "fn_1324f8", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    call.r(a2) = call.r(a0);
    call.r(sp) = Call::sx(call.sp() - 0x10);
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x74));
    call.r(a0) = 0;
    if (call.r(a1) != 0)
    {
        call.r(v1) = l09Sx8(call.load<uint8_t>(call.w(a1)));
        call.r(v0) = 1;
        if (call.r(v1) == call.r(v0))
            call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a1) + 4));
    }
    call.r(a0) = Call::sx(call.w(a0) + 0xD0);
    call.r(v1) = call.r(sp);
    call.r(v0) = Call::sx(call.w(a2) + 0x10);
    l09Lq(call, call.w(v0), 1);
    l09Lq(call, call.w(v0) + 0x10, 2);
    l09Lq(call, call.w(v0) + 0x20, 3);
    l09Lq(call, call.w(v0) + 0x30, 4);
    l09Lq(call, call.w(a0), 9);
    l09Lq(call, call.w(v1), 10);
    bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[9], 0), 14);
    bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[9], 1), 14);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[3], bozo::vu0::bc(vf[9], 2), 14);
    l09Sq(call, call.w(v1), 10);
    call.r(v0) = call.load<uint64_t>(call.sp());
    call.r(a0) = call.r(sp);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.sp() + 8));
    call.store<uint64_t>(call.w(a2) + 0x620, call.r(v0));
    call.store<uint32_t>(call.w(a2) + 0x628, call.w(v1));
    l09Lq(call, call.sp(), 9);
    l09Lq(call, call.sp(), 11);
    bozo::vu0::add(call.ctx, vf[12], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[10], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[12], bozo::vu0::bc(vf[10], 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, vf[0].u[3], vf[10].u[0]);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(1) = call.w(t0);
    call.fbits(1) = bozo::fsqrt(call.ctx, call.fbits(1));
    bozo::vu0::mul(call.ctx, vf[11], vf[9], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
    l09Sq(call, call.sp(), 11);
    call.r(at) = 0x30800000;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(v0) = call.load<uint64_t>(call.sp());
        if (!c)
        {
            call.store<uint64_t>(call.w(a0), 0);
            call.store<uint32_t>(call.w(a0) + 8, 0);
            call.r(v0) = call.load<uint64_t>(call.sp());
        }
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.sp() + 8));
    call.store<uint32_t>(call.w(a2) + 0x7C, call.fbits(1));
    call.store<uint64_t>(call.w(a2) + 0x60, call.r(v0));
    call.store<uint32_t>(call.w(a2) + 0x68, call.w(v1));
    call.r(sp) = Call::sx(call.sp() + 0x10);
}

// Writes a 0x14-byte header at a0 (byte-wise, unaligned): halfwords 0x801 and 0x14, a1, a2 != 0, the float f12 and
// a3 != 0. Returns its size.
TTA_ROUTINE(0x1e1fd8, "fn_1e1fd8", leaf, v0)
{
    call.r(sp) = Call::sx(call.sp() - 0x10);
    call.r(v0) = 0x14;
    call.r(v1) = 0x801;
    call.store<uint32_t>(call.sp() + 0xC, call.fbits(12));
    call.store<uint32_t>(call.sp() + 4, call.w(a1));
    call.store<uint16_t>(call.sp() + 2, static_cast<uint16_t>(call.w(v0)));
    call.store<uint16_t>(call.sp(), static_cast<uint16_t>(call.w(v1)));
    call.r(v0) = l09Sx8(call.load<uint8_t>(call.sp()));
    call.r(v1) = l09Sx8(call.load<uint8_t>(call.sp() + 1));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(v0)));
    call.store<uint8_t>(call.w(a0) + 1, static_cast<uint8_t>(call.w(v1)));
    call.r(v0) = l09Sx8(call.load<uint8_t>(call.sp() + 2));
    call.r(v1) = l09Sx8(call.load<uint8_t>(call.sp() + 3));
    call.store<uint8_t>(call.w(a0) + 2, static_cast<uint8_t>(call.w(v0)));
    call.store<uint8_t>(call.w(a0) + 3, static_cast<uint8_t>(call.w(v1)));
    call.r(v0) = bozo::lwl(call.ram, call.ctx, call.rt, call.sp() + 7, call.r(v0));
    call.r(v0) = bozo::lwr(call.ram, call.ctx, call.rt, call.sp() + 4, call.r(v0));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(a0) + 7, call.r(v0));
    bozo::swr(call.ram, call.ctx, call.rt, call.w(a0) + 4, call.r(v0));
    {
        const bool c = call.r(a2) == 0;
        call.r(v0) = 1;
        if (c)
            call.store<uint32_t>(call.sp() + 8, 0);
        else
            call.store<uint32_t>(call.sp() + 8, call.w(v0));
    }
    call.r(v0) = bozo::lwl(call.ram, call.ctx, call.rt, call.sp() + 0xB, call.r(v0));
    call.r(v0) = bozo::lwr(call.ram, call.ctx, call.rt, call.sp() + 8, call.r(v0));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(a0) + 0xB, call.r(v0));
    bozo::swr(call.ram, call.ctx, call.rt, call.w(a0) + 8, call.r(v0));
    call.r(v1) = 0 < call.r(a3) ? 1 : 0;
    call.r(a3) = bozo::lwl(call.ram, call.ctx, call.rt, call.sp() + 0xF, call.r(a3));
    call.r(a3) = bozo::lwr(call.ram, call.ctx, call.rt, call.sp() + 0xC, call.r(a3));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(a0) + 0xF, call.r(a3));
    bozo::swr(call.ram, call.ctx, call.rt, call.w(a0) + 0xC, call.r(a3));
    call.store<uint32_t>(call.sp() + 8, call.w(v1));
    call.r(v0) = 0x14;
    call.r(a2) = bozo::lwl(call.ram, call.ctx, call.rt, call.sp() + 0xB, call.r(a2));
    call.r(a2) = bozo::lwr(call.ram, call.ctx, call.rt, call.sp() + 8, call.r(a2));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(a0) + 0x13, call.r(a2));
    bozo::swr(call.ram, call.ctx, call.rt, call.w(a0) + 0x10, call.r(a2));
    call.r(sp) = Call::sx(call.sp() + 0x10);
}

// Two weighted sums over the bytes of a string (up to 6 each): byte table 0x378898 indexed by the character, times
// the word table at 0x3789C0; the first sum in the low word of the result, the second in the high word.
TTA_ROUTINE(0x26ce88, "fn_26ce88", leaf, v0)
{
    switch (call.from)
    {
    case 0x26cea8: goto first;
    case 0x26cef0: goto second;
    default: break;
    }
    call.r(v0) = 0x380000;
    call.r(v1) = 0x380000;
    call.r(t1) = 0x378898;
    call.r(a1) = call.r(a0);
    call.r(a3) = 0x3789C0;
    call.r(t3) = 0;
    call.r(t0) = 0;
    call.r(a2) = 0;
first:
    for (;;)
    {
        call.r(v0) = l09Sx8(call.load<uint8_t>(call.w(a1)));
        {
            const bool c = call.r(v0) == 0;
            call.r(a2) = Call::sx(call.w(a2) + 1);
            if (c)
                goto done;
        }
        call.r(v0) = Call::sx(call.w(v0) + call.w(t1));
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a3)));
        call.r(v1) = call.load<uint8_t>(call.w(v0));
        call.r(a1) = Call::sx(call.w(a1) + 1);
        call.r(a3) = Call::sx(call.w(a3) + 4);
        call.r(t2) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(a0));
        call.r(v0) = l09Sgn(call.r(a2)) < 6 ? 1 : 0;
        const bool c = call.r(v0) != 0;
        call.r(t3) = Call::sx(call.w(t2) + call.w(t3));
        if (!c)
            break;
        if (call.checkpoint(32, 0x26cea8))
            return;
    }
    call.r(v0) = 0x380000;
    call.r(v1) = 0x380000;
    call.r(t1) = 0x378898;
    call.r(a3) = 0x3789C0;
    call.r(a2) = 0;
second:
    for (;;)
    {
        call.r(v0) = l09Sx8(call.load<uint8_t>(call.w(a1)));
        {
            const bool c = call.r(v0) == 0;
            call.r(a2) = Call::sx(call.w(a2) + 1);
            if (c)
                goto done;
        }
        call.r(v0) = Call::sx(call.w(v0) + call.w(t1));
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a3)));
        call.r(v1) = call.load<uint8_t>(call.w(v0));
        call.r(a1) = Call::sx(call.w(a1) + 1);
        call.r(a3) = Call::sx(call.w(a3) + 4);
        call.r(t2) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(a0));
        call.r(v0) = l09Sgn(call.r(a2)) < 6 ? 1 : 0;
        const bool c = call.r(v0) != 0;
        call.r(t0) = Call::sx(call.w(t2) + call.w(t0));
        if (!c)
            break;
        if (call.checkpoint(32, 0x26cef0))
            return;
    }
done:
    call.r(v0) = call.r(t3) << 32;
    call.r(v1) = call.r(t0) << 32;
    call.r(v0) = call.r(v0) >> 32;
    call.r(v0) = call.r(v1) | call.r(v0);
}
TTA_RESUMES(0x26ce88, 0x26cea8, 0x26cef0);

// An animation's phase: for a negative time (a1 +0x18) the fraction of +0x10 / +0x18 (or -time when the time is -1)
// times a weight from the object's tables; else +0x10 when the time is 0, or time - 1.
TTA_ROUTINE(0x13f578, "fn_13f578", leaf, f0)
{
    call.fbits(0) = 0;
    call.fbits(1) = call.load<uint32_t>(call.w(a1) + 0x18);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(a2) = call.r(a0);
        if (c)
        {
            bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
            if (bozo::fcond(call.ctx))
            {
                call.fbits(0) = call.load<uint32_t>(call.w(a2) + 0x10);
                return;
            }
            call.r(at) = 0x3F800000;
            call.fbits(0) = call.w(at);
            call.fbits(0) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(0));
            return;
        }
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a2) + 4));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x14));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x24));
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(at) = 0xFFFFFFFFBF800000ull;
    call.fbits(0) = call.w(at);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x1C8));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0)));
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 8));
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.fbits(2) = call.load<uint32_t>(call.w(v0));
        if (c)
        {
            call.fbits(0) = call.fbits(1) ^ 0x80000000u;
            call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
            return;
        }
    }
    call.fbits(1) = call.load<uint32_t>(call.w(a2) + 0x18);
    call.fbits(0) = call.load<uint32_t>(call.w(a2) + 0x10);
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v0) = Call::sx(call.fbits(8));
    call.fbits(1) = call.w(v0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
}

// The first entry of a pointer list (count at +4, array at +8) whose 128-bit key (two doublewords) equals *a1;
// null when none.
TTA_ROUTINE(0x1a95f0, "fn_1a95f0", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 4));
        {
            const bool c = l09Sgn(call.r(v1)) <= 0;
            call.r(a3) = 0;
            if (c)
            {
                call.r(v0) = 0;
                return;
            }
        }
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
        call.r(t1) = call.r(v1);
        call.r(t0) = call.load<uint64_t>(call.w(a1));
        call.r(t3) = 1;
        call.r(t2) = 0xFFFFFFFFFFFFFFFFull;
    }
    // 0x1a9610: the loop's head.
    for (;;)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
        call.r(v0) = call.load<uint64_t>(call.w(v1));
        {
            const bool c = call.r(v0) != call.r(t0);
            call.r(v0) = call.r(v0) < call.r(t0) ? 1 : 0;
            if (c)
            {
                call.r(v1) = 1;
                if (call.r(v0) != 0)
                    call.r(v1) = call.r(t2);
                goto compared;
            }
        }
        call.r(a2) = call.load<uint64_t>(call.w(v1) + 8);
        call.r(v1) = call.load<uint64_t>(call.w(a1) + 8);
        call.r(v0) = call.r(a2) < call.r(v1) ? 1 : 0;
        {
            const bool c = call.r(v0) == 0;
            call.r(v0) = call.r(v1) < call.r(a2) ? 1 : 0;
            if (c)
            {
                call.r(v1) = call.r(t3);
                if (call.r(v0) == 0)
                    call.r(v1) = 0;
            }
            else
                call.r(v1) = 0xFFFFFFFFFFFFFFFFull;
        }
    compared:
        {
            const bool c = call.r(v1) != 0;
            call.r(a3) = Call::sx(call.w(a3) + 1);
            if (!c)
            {
                call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
                return;
            }
        }
        call.r(v0) = l09Sgn(call.r(a3)) < l09Sgn(call.r(t1)) ? 1 : 0;
        const bool c = call.r(v0) != 0;
        call.r(a0) = Call::sx(call.w(a0) + 4);
        if (!c)
            break;
        if (call.checkpoint(32, 0x1a9610))
            return;
    }
    call.r(v0) = 0;
}
TTA_RESUMES(0x1a95f0, 0x1a9610);

// Whether the point (f12, f13) lies inside rectangle +0xB8 of an object (0x48-byte entries from +0x70: flag byte,
// then min x +0x24, max x +0x28, min y +0x2C, max y +0x30); 0 when the entry is off.
TTA_ROUTINE(0x1e7248, "fn_1e7248", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xB8));
    call.r(v1) = 0x48;
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + 0x70);
    call.r(a0) = Call::sx(call.w(a0) + call.w(v0));
    call.r(v1) = call.load<uint8_t>(call.w(a0));
    if (call.r(v1) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x24);
    call.fbits(1) = 0;
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(12)));
    call.r(v0) = 0;
    if (!bozo::fcond(call.ctx))
        return;
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x28);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(12), call.fbits(0)));
    if (!bozo::fcond(call.ctx))
        return;
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x2C);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(13)));
    if (!bozo::fcond(call.ctx))
        return;
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x30);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(13), call.fbits(0)));
    if (bozo::fcond(call.ctx))
        call.r(v0) = 1;
}

// Writes an 8-byte header at a0 (byte-wise, unaligned): halfwords 0x208 and 8, then a1. Returns its size.
TTA_ROUTINE(0x1e1aa8, "fn_1e1aa8", leaf, v0)
{
    call.r(sp) = Call::sx(call.sp() - 0x10);
    call.r(v0) = 8;
    call.r(v1) = 0x208;
    call.store<uint16_t>(call.sp() + 2, static_cast<uint16_t>(call.w(v0)));
    call.store<uint32_t>(call.sp() + 4, call.w(a1));
    call.store<uint16_t>(call.sp(), static_cast<uint16_t>(call.w(v1)));
    call.r(v1) = l09Sx8(call.load<uint8_t>(call.sp()));
    call.r(a1) = l09Sx8(call.load<uint8_t>(call.sp() + 1));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(call.w(a0) + 1, static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = l09Sx8(call.load<uint8_t>(call.sp() + 2));
    call.r(a1) = l09Sx8(call.load<uint8_t>(call.sp() + 3));
    call.store<uint8_t>(call.w(a0) + 2, static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(call.w(a0) + 3, static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = bozo::lwl(call.ram, call.ctx, call.rt, call.sp() + 7, call.r(v1));
    call.r(v1) = bozo::lwr(call.ram, call.ctx, call.rt, call.sp() + 4, call.r(v1));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(a0) + 7, call.r(v1));
    bozo::swr(call.ram, call.ctx, call.rt, call.w(a0) + 4, call.r(v1));
    call.r(sp) = Call::sx(call.sp() + 0x10);
}

// Resets each 0x130-byte entry of an object's list (+0x2B0, count at +0x2B4): flag +0x12C set, +0x118 = +0x114,
// +0x11C and +0x124 cleared, +0x128 = 0.125. Returns 2.
TTA_ROUTINE(0x1ed780, "fn_1ed780", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v1) = Call::sx(call.w(a0) + 0x2B0);
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
        {
            const bool c = l09Sgn(call.r(v0)) <= 0;
            call.r(a1) = 0;
            if (c)
            {
                call.r(v0) = 2;
                return;
            }
        }
        call.r(at) = 0x3E000000;
        call.fbits(1) = call.w(at);
        call.r(a3) = call.r(v1);
        call.r(t0) = 1;
        call.r(a2) = 0;
    }
    // 0x1ed7a8: the loop's head.
    for (;;)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x2B0));
        call.r(a1) = Call::sx(call.w(a1) + 1);
        call.r(v0) = Call::sx(call.w(v0) + call.w(a2));
        call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x114);
        call.store<uint8_t>(call.w(v0) + 0x12C, static_cast<uint8_t>(call.w(t0)));
        call.store<uint32_t>(call.w(v0) + 0x118, call.fbits(0));
        call.store<uint32_t>(call.w(v0) + 0x11C, 0);
        call.store<uint32_t>(call.w(v0) + 0x124, 0);
        call.store<uint32_t>(call.w(v0) + 0x128, call.fbits(1));
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a3) + 4));
        call.r(v1) = l09Sgn(call.r(a1)) < l09Sgn(call.r(v1)) ? 1 : 0;
        const bool c = call.r(v1) != 0;
        call.r(a2) = Call::sx(call.w(a2) + 0x130);
        if (!c)
            break;
        if (call.checkpoint(32, 0x1ed7a8))
            return;
    }
    call.r(v0) = 2;
}
TTA_RESUMES(0x1ed780, 0x1ed7a8);

// Sets up a segment at a0: start (*a1) at +0, end (*a2) at +0x20, end + start at +0x10 (VU0), a3 at +0x30, the
// radius f12 at +0x34 and its square at +0x38, flag +0x3C and +0x40 cleared.
TTA_ROUTINE(0x1551d0, "fn_1551d0", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 8));
    call.r(t0) = Call::sx(call.w(a0) + 0x20);
    call.r(v1) = call.load<uint64_t>(call.w(a1));
    call.store<uint32_t>(call.w(a0) + 8, call.w(v0));
    call.r(a1) = Call::sx(call.w(a0) + 0x10);
    call.store<uint64_t>(call.w(a0), call.r(v1));
    call.r(v0) = call.load<uint64_t>(call.w(a2));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a2) + 8));
    call.store<uint64_t>(call.w(a0) + 0x20, call.r(v0));
    call.store<uint32_t>(call.w(t0) + 8, call.w(v1));
    l09Lq(call, call.w(t0), 9);
    l09Lq(call, call.w(a0), 10);
    l09Lq(call, call.w(a1), 11);
    bozo::vu0::add(call.ctx, vf[11], vf[9], vf[10], 14);
    l09Sq(call, call.w(a1), 11);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0x30, call.w(a3));
    call.store<uint8_t>(call.w(a0) + 0x3C, 0);
    call.store<uint32_t>(call.w(a0) + 0x34, call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0x38, call.fbits(0));
    call.store<uint32_t>(call.w(a0) + 0x40, 0);
}

// Sets bit a2 (or a2 - 16 when a1 is 2) of a0 when a1 is 1 and a2 < 16 or a1 is 2 and a2 - 16 < 16; returns a0.
TTA_ROUTINE(0x17f830, "fn_17f830", leaf, v0)
{
    call.r(v0) = call.r(a2) < 0x10 ? 1 : 0;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 1;
        if (!c)
        {
            const bool c2 = call.r(a1) == call.r(v0);
            call.r(a3) = Call::sx(call.w(a2) - 0x10);
            if (c2)
                goto set;
        }
    }
    call.r(v0) = Call::sx(call.w(a2) - 0x10);
    call.r(a3) = call.r(v0);
    call.r(v0) = call.r(v0) < 0x10 ? 1 : 0;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 2;
        if (c)
            goto out;
    }
    if (call.r(a1) != call.r(v0))
        goto out;
set:
    call.r(v1) = call.r(a1) ^ 2;
    call.r(v0) = 1;
    if (call.r(v1) == 0)
        call.r(a2) = call.r(a3);
    call.r(v0) = Call::sx(call.w(v0) << (call.w(a2) & 31u));
    call.r(a0) = call.r(a0) | call.r(v0);
out:
    call.r(v0) = call.r(a0);
}

// Element (index table +0x24 [ (int16 +0x14) + a1 ]) of a 12-byte array (+0x10) of an object's +0x1C record; null
// when it has none.
TTA_ROUTINE(0x174838, "fn_174838", leaf, v0)
{
    call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x1C));
    {
        const bool c = call.r(a2) == 0;
        call.r(a3) = call.r(a1);
        if (c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(v1) = l09Sx16(call.load<uint16_t>(call.w(a0) + 0x14));
    call.r(a1) = 0xC;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x24));
    call.r(v1) = Call::sx(call.w(v1) + call.w(a3));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x10));
    call.r(v1) = Call::sx(call.w(v1) << 1);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = l09Sx16(call.load<uint16_t>(call.w(v1)));
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(a1));
    call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
}

// Clears word +0xC of each 0x14-byte entry of an object's list (+0x2A4, count at +0x2A8).
TTA_ROUTINE(0x1e9940, "fn_1e9940", leaf, none)
{
    if (call.from == 0)
    {
        call.r(a1) = Call::sx(call.w(a0) + 0x2A4);
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 4));
        {
            const bool c = l09Sgn(call.r(v0)) <= 0;
            call.r(v1) = 0;
            if (c)
                return;
        }
        call.r(a2) = call.r(a1);
        call.r(a1) = 0;
    }
    // 0x1e9958: the loop's head.
    for (;;)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x2A4));
        call.r(v1) = Call::sx(call.w(v1) + 1);
        call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
        call.store<uint32_t>(call.w(v0) + 0xC, 0);
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 4));
        call.r(v0) = l09Sgn(call.r(v1)) < l09Sgn(call.r(v0)) ? 1 : 0;
        const bool c = call.r(v0) != 0;
        call.r(a1) = Call::sx(call.w(a1) + 0x14);
        if (!c)
            break;
        if (call.checkpoint(32, 0x1e9958))
            return;
    }
}
TTA_RESUMES(0x1e9940, 0x1e9958);

// Classifies the block *a0 (a pointer, 0 when below 0x200) by its word +8: 1 for "----" (0x2D2D2D2D), 3 for
// "txe@" (0x40657874), else 2.
TTA_ROUTINE(0x1daa30, "fn_1daa30", leaf, v0)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = call.r(v1) < 0x200 ? 1 : 0;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0x2D2D0000;
        if (!c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(v1) + 8));
    call.r(v0) = 0x2D2D2D2D;
    {
        const bool c = call.r(a1) == call.r(v0);
        call.r(v1) = 0x40650000;
        if (c)
        {
            call.r(v0) = 1;
            return;
        }
    }
    call.r(a0) = 3;
    call.r(v1) = 0x40657874;
    call.r(v0) = 2;
    call.r(v1) = call.r(a1) ^ call.r(v1);
    if (call.r(v1) == 0)
        call.r(v0) = call.r(a0);
}

// A string's 8-bit checksum: (sum of its bytes & 0xFF) ^ (xor of its bytes).
TTA_ROUTINE(0x136760, "fn_136760", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v0) = l09Sx8(call.load<uint8_t>(call.w(a0)));
        call.r(a2) = 0;
        call.r(a3) = 0;
        const bool c = call.r(v0) == 0;
        call.r(a1) = call.load<uint8_t>(call.w(a0));
        if (c)
            goto done;
    }
    // 0x136778: the loop's head.
    for (;;)
    {
        call.r(a0) = Call::sx(call.w(a0) + 1);
        call.r(v0) = Call::sx(call.w(a2) + call.w(a1));
        call.r(a3) = call.r(a1) ^ call.r(a3);
        call.r(v1) = l09Sx8(call.load<uint8_t>(call.w(a0)));
        call.r(a2) = call.r(v0) & 0xFF;
        const bool c = call.r(v1) != 0;
        call.r(a1) = call.load<uint8_t>(call.w(a0));
        if (!c)
            break;
        if (call.checkpoint(32, 0x136778))
            return;
    }
done:
    call.r(v0) = call.r(a2) ^ call.r(a3);
}
TTA_RESUMES(0x136760, 0x136778);

// Mode a0: 0 returns 0x170; 1 copies the float +0xE0 of (**a1)+8 into (*a1)+4 and returns 1; else returns as is.
TTA_ROUTINE(0x22f588, "fn_22f588", leaf, v0)
{
    {
        const bool c = call.r(a0) == 0;
        call.r(v0) = 1;
        if (c)
        {
            call.r(v0) = 0x170;
            return;
        }
    }
    {
        const bool c = call.r(a0) == call.r(v0);
        call.r(v0) = 0;
        if (!c)
            return;
    }
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(v0) = 1;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v1) + 8));
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0xE0);
    call.store<uint32_t>(call.w(a1) + 4, call.fbits(0));
}

// Appends a2 to the list of 1 KB block a1 of a0 (count at +4, items from +8), marks the block used (+0) and records
// its index at +0x28.
TTA_ROUTINE(0x16c288, "fn_16c288", leaf, none)
{
    call.r(t1) = Call::sx(call.w(a1) << 10);
    call.r(t0) = 1;
    call.r(a3) = Call::sx(call.w(a0) + call.w(t1));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a3) + 4));
    call.store<uint8_t>(call.w(a3), static_cast<uint8_t>(call.w(t0)));
    call.r(v0) = Call::sx(call.w(v1) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(t1));
    call.r(v1) = Call::sx(call.w(v1) + 1);
    call.r(a0) = Call::sx(call.w(a0) + call.w(v0));
    call.store<uint32_t>(call.w(a0) + 8, call.w(a2));
    call.store<uint32_t>(call.w(a3) + 0x28, call.w(a1));
    call.store<uint32_t>(call.w(a3) + 4, call.w(v1));
}

// Appends {a1, a2, a3, f12} to a list of up to 8 16-byte entries (count at +0, entries from +4).
TTA_ROUTINE(0x16b850, "fn_16b850", leaf, none)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = l09Sgn(call.r(v1)) < 8 ? 1 : 0;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(v1) << 4);
        if (c)
            return;
    }
    call.r(v1) = Call::sx(call.w(v1) + 1);
    call.r(v0) = Call::sx(call.w(v0) + 4);
    call.store<uint32_t>(call.w(a0), call.w(v1));
    call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
    call.store<uint32_t>(call.w(v0) + 0xC, call.fbits(12));
    call.store<uint32_t>(call.w(v0), call.w(a1));
    call.store<uint32_t>(call.w(v0) + 4, call.w(a2));
    call.store<uint32_t>(call.w(v0) + 8, call.w(a3));
}

// When word a1 of the flags at +0x310 has bit 5 or 8, copies the float a1 of +0x370 into *a2 and returns 1; else 0.
TTA_ROUTINE(0x174040, "fn_174040", leaf, v0)
{
    call.r(a3) = call.r(a0);
    call.r(a0) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a3) + call.w(a0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x310));
    call.r(v0) = call.r(v0) & 0x120;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 1;
        if (!c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x370);
    call.store<uint32_t>(call.w(a2), call.fbits(0));
}

// Whether a1's +0xC0 record is tagged "Exam" (0x6D617845 at +4).
TTA_ROUTINE(0x163e60, "fn_163e60", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0xC0));
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = 0x6D610000;
        if (c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v0) + 4));
    call.r(v1) = 0x6D617845;
    {
        const bool c = call.r(a0) == call.r(v1);
        call.r(v0) = 1;
        if (c)
            return;
    }
    call.r(v0) = 0;
}

// An angle from a step index: a0 * pi/9 (0.34906585) - pi.
TTA_ROUTINE(0x143fd8, "fn_143fd8", leaf, f0)
{
    call.fbits(0) = call.w(a0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.r(at) = 0x3EB2B8C2;
    call.fbits(1) = call.w(at);
    call.r(at) = 0x40490FDB;
    call.fbits(2) = call.w(at);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(2));
}

// Sets (a1 != 0) or clears bit 2 of byte +5.
TTA_ROUTINE(0x191de8, "fn_191de8", leaf, none)
{
    const bool c = call.r(a1) == 0;
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 5);
    if (c)
        call.r(v0) = call.r(v0) & 0xFB;
    else
        call.r(v0) = call.r(v0) | 4;
    call.store<uint8_t>(call.w(a0) + 5, static_cast<uint8_t>(call.w(v0)));
}

// Clears an object's fields +0 (byte), +4, +0x7E (byte), +8 and +0x7C (halfword).
TTA_ROUTINE(0x1174c0, "fn_1174c0", leaf, none)
{
    call.store<uint8_t>(call.w(a0), 0);
    call.store<uint32_t>(call.w(a0) + 4, 0);
    call.store<uint8_t>(call.w(a0) + 0x7E, 0);
    call.store<uint32_t>(call.w(a0) + 8, 0);
    call.store<uint16_t>(call.w(a0) + 0x7C, 0);
}

// A constructor: vtable 0x3822D0, a1 at +4, a2 at +8; returns the object.
TTA_ROUTINE(0x181488, "fn_181488", leaf, v0)
{
    call.r(v0) = 0x380000;
    call.store<uint32_t>(call.w(a0) + 4, call.w(a1));
    call.r(v0) = 0x3822D0;
    call.store<uint32_t>(call.w(a0) + 8, call.w(a2));
    call.store<uint32_t>(call.w(a0), call.w(v0));
    call.r(v0) = call.r(a0);
}

// A constructor: vtable 0x3822B8, a1 at +4; returns the object.
TTA_ROUTINE(0x1814e8, "fn_1814e8", leaf, v0)
{
    call.r(v1) = 0x380000;
    call.r(v0) = call.r(a0);
    call.r(v1) = 0x3822B8;
    call.store<uint32_t>(call.w(v0) + 4, call.w(a1));
    call.store<uint32_t>(call.w(v0), call.w(v1));
}

// Clears +8 and the bytes +0xC and +0xD.
TTA_ROUTINE(0x16b750, "fn_16b750", leaf, none)
{
    call.store<uint32_t>(call.w(a0) + 8, 0);
    call.store<uint8_t>(call.w(a0) + 0xC, 0);
    call.store<uint8_t>(call.w(a0) + 0xD, 0);
}

// Sets bit 1 of the flags at +0xA04.
TTA_ROUTINE(0x23aa68, "fn_23aa68", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xA04));
    call.r(v0) = call.r(v0) | 2;
    call.store<uint32_t>(call.w(a0) + 0xA04, call.w(v0));
}

// *a1 = 0x10; returns 0xB0 (sizes of something).
TTA_ROUTINE(0x240188, "fn_240188", leaf, v0)
{
    call.r(v1) = 0x10;
    call.r(v0) = 0xB0;
    call.store<uint32_t>(call.w(a1), call.w(v1));
}

// Stores a1 at +0 and the halfword a2 at +4.
TTA_ROUTINE(0x14b020, "fn_14b020", leaf, none)
{
    call.store<uint16_t>(call.w(a0) + 4, static_cast<uint16_t>(call.w(a2)));
    call.store<uint32_t>(call.w(a0), call.w(a1));
}

// 0x68 when a0 is 0, else 0.
TTA_ROUTINE(0x244288, "fn_244288", leaf, v0)
{
    call.r(v0) = 0x68;
    if (call.r(a0) != 0)
        call.r(v0) = 0;
}

// Stores a2 at +0x3F4 and a1 at +0x3F0.
TTA_ROUTINE(0x173fc8, "fn_173fc8", leaf, none)
{
    call.store<uint32_t>(call.w(a0) + 0x3F4, call.w(a2));
    call.store<uint32_t>(call.w(a0) + 0x3F0, call.w(a1));
}

// Stores the byte a1 at +0x389.
TTA_ROUTINE(0x17a6f8, "fn_17a6f8", leaf, none)
{
    call.store<uint8_t>(call.w(a0) + 0x389, static_cast<uint8_t>(call.w(a1)));
}

// The halfword at +0xA.
TTA_ROUTINE(0x1ba718, "fn_1ba718", leaf, v0)
{
    call.r(v0) = call.load<uint16_t>(call.w(a0) + 0xA);
}

// Returns 0.
TTA_ROUTINE(0x15e1e8, "fn_15e1e8", leaf, v0)
{
    call.r(v0) = 0;
}

// Does nothing.
TTA_ROUTINE(0x161a28, "fn_161a28", leaf, none)
{
}
