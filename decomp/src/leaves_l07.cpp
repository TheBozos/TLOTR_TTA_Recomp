// Batch l07: leaf routines (decomp/README.md). Each does exactly what the original does to memory and to every
// register it writes, temporaries included.
//
// Skipped:
//   0x1a9a88  runs a VU0 microprogram (bozo_vu0_callms)
//   0x1be428  reads COP0 Count (bozo_cop0_read)
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12,
                  sp = 29;

    inline int64_t l07_sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t l07_sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t l07_sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    // lw: a word sign-extended into a 64-bit register.
    inline uint64_t l07_lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
    // lq / sq / lqc2 / sqc2 as the input makes them.
    inline void l07_lq(const Call &call, uint32_t address, void *out) { bozo::load128(call.ram, call.ctx, call.rt, address, out); }
    inline void l07_sq(const Call &call, uint32_t address, const void *in) { bozo::store128(call.ram, call.ctx, call.rt, address, in); }
    inline bozo::vu0::Vec &l07_vf(const Call &call, int n) { return call.ctx->vu0_vf[n]; }
    constexpr uint32_t l07_kSign = 0x80000000u;
}

// Moves an object's record (one of four 0x80-byte slots from +0x4D0) to the input a1/a2: finds the slot already keyed
// a1's id (else takes the next one round-robin, +0x6D0), copies the pose a2 into it (the previous one kept at +0x10),
// scales it by the object's +0x6E0, and when the slot is active works out a rate from the object's 0x24-byte table.
TTA_ROUTINE(0x138f90, "fn_138f90", leaf, none)
{
    if (call.from == 0)
    {
        call.r(t0) = call.r(a0);
        call.r(v1) = 0x100000ull;
        call.r(v0) = l07_lw(call, call.w(t0));
        call.r(v0) = call.r(v0) & call.r(v1);
        call.r(a3) = 0;
        if (call.r(v0) == 0)
            return;
        call.r(v0) = l07_lw(call, call.w(t0) + 0x4D0);
        call.r(t1) = l07_lw(call, call.w(a1));
        call.r(a0) = 0;
        call.r(t3) = Call::sx(call.w(a2) + 0x10);
        call.r(t2) = Call::sx(call.w(t0) + 0x6E0);
        if (call.r(v0) == call.r(t1))
            goto found;
        call.r(a0) = Call::sx(call.w(a0) + 1);
    }
    // 0x138fc8: the loop's head.
    for (;;)
    {
        call.r(v0) = l07_sgn(call.r(a0)) < 4;
        {
            const bool past = call.r(v0) == 0;
            call.r(v0) = Call::sx(call.w(a0) << 7);
            if (past)
                goto chosen;
        }
        call.r(v0) = Call::sx(call.w(t0) + call.w(v0));
        call.r(v1) = l07_lw(call, call.w(v0) + 0x4D0);
        if (call.r(v1) == call.r(t1))
            break;
        call.r(a0) = Call::sx(call.w(a0) + 1);
        if (call.checkpoint(32, 0x138fc8))
            return;
    }
found:
    call.r(a3) = Call::sx(1);
chosen:
    call.r(v0) = Call::sx(call.w(a0) << 7);
    if (call.r(a3) != 0)
    {
        // The slot keyed a1's id: the previous pose kept, the new one in.
        call.r(v0) = Call::sx(call.w(v0) + 0x4D0);
        call.r(a3) = Call::sx(call.w(t0) + call.w(v0));
        const uint32_t slot = call.w(a3);
        call.fbits(0) = call.load<uint32_t>(slot + 0x34);
        call.r(a0) = Call::sx(slot + 0x70);
        l07_lq(call, slot + 0x60, &call.ctx->r[v0]);
        l07_lq(call, slot + 0x70, &call.ctx->r[v1]);
        call.fbits(1) = call.load<uint32_t>(slot + 0x30);
        call.store<uint32_t>(slot + 0x8, call.fbits(0));
        l07_sq(call, slot + 0x10, &call.ctx->r[v0]);
        l07_sq(call, slot + 0x20, &call.ctx->r[v1]);
        call.store<uint32_t>(slot + 0x4, call.fbits(1));
        call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0x10);
        call.store<uint32_t>(slot + 0x34, call.fbits(0));
        l07_lq(call, call.w(a2), &call.ctx->r[v0]);
        l07_sq(call, slot + 0x60, &call.ctx->r[v0]);
        l07_lq(call, call.w(a2) + 0x10, &call.ctx->r[v1]);
        l07_sq(call, slot + 0x70, &call.ctx->r[v1]);
        l07_lq(call, call.w(t3), &l07_vf(call, 9));
        l07_lq(call, call.w(t2), &l07_vf(call, 10));
        l07_lq(call, call.w(a0), &l07_vf(call, 11));
        bozo::vu0::mul(call.ctx, l07_vf(call, 11), l07_vf(call, 9), l07_vf(call, 10), 14);
        l07_sq(call, call.w(a0), &l07_vf(call, 11));
        call.fbits(0) = call.load<uint32_t>(call.w(t0) + 0x6D4);
        call.store<uint32_t>(slot + 0x30, call.fbits(0));
        call.r(v0) = call.load<uint8_t>(call.w(a1) + 0x14);
        call.store<uint8_t>(slot + 0x44, static_cast<uint8_t>(call.w(v0)));
        call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0x18);
        call.store<uint32_t>(slot + 0x48, call.fbits(0));
    }
    else
    {
        // A new slot: the round-robin one (+0x6D0), filled from a1 and a2.
        call.r(v0) = l07_lw(call, call.w(t0) + 0x6D0);
        call.r(v0) = Call::sx(call.w(v0) << 7);
        call.r(v0) = Call::sx(call.w(v0) + 0x4D0);
        call.r(a3) = Call::sx(call.w(t0) + call.w(v0));
        const uint32_t slot = call.w(a3);
        call.store<uint32_t>(slot, call.w(t1));
        call.r(a0) = Call::sx(slot + 0x70);
        call.fbits(0) = call.load<uint32_t>(call.w(t0) + 0x6D4);
        call.store<uint32_t>(slot + 0x4, call.fbits(0));
        call.fbits(1) = call.load<uint32_t>(call.w(a1) + 0x4);
        call.store<uint32_t>(slot + 0x3C, call.fbits(1));
        call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0x8);
        call.store<uint32_t>(slot + 0x40, call.fbits(0));
        call.fbits(1) = call.load<uint32_t>(call.w(a1) + 0xC);
        call.store<uint32_t>(slot + 0x38, call.fbits(1));
        call.fbits(2) = call.load<uint32_t>(call.w(t0) + 0x6D4);
        call.store<uint32_t>(slot + 0x30, call.fbits(2));
        call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0x10);
        call.fbits(1) = call.load<uint32_t>(call.w(a1) + 0x8);
        call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
        call.store<uint32_t>(slot + 0x34, call.fbits(0));
        call.r(v0) = call.load<uint8_t>(call.w(a1) + 0x14);
        call.store<uint32_t>(slot + 0x4C, 0);
        call.store<uint8_t>(slot + 0x44, static_cast<uint8_t>(call.w(v0)));
        call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0x18);
        call.store<uint32_t>(slot + 0x48, call.fbits(0));
        l07_lq(call, call.w(a2), &call.ctx->r[v0]);
        l07_sq(call, slot + 0x60, &call.ctx->r[v0]);
        l07_lq(call, call.w(a2) + 0x10, &call.ctx->r[v1]);
        l07_sq(call, slot + 0x70, &call.ctx->r[v1]);
        l07_lq(call, call.w(t3), &l07_vf(call, 9));
        l07_lq(call, call.w(t2), &l07_vf(call, 10));
        l07_lq(call, call.w(a0), &l07_vf(call, 11));
        bozo::vu0::mul(call.ctx, l07_vf(call, 11), l07_vf(call, 9), l07_vf(call, 10), 14);
        l07_sq(call, call.w(a0), &l07_vf(call, 11));
        l07_lq(call, slot + 0x60, &call.ctx->r[v0]);
        l07_lq(call, slot + 0x70, &call.ctx->r[v1]);
        call.fbits(0) = call.load<uint32_t>(slot + 0x34);
        l07_sq(call, slot + 0x20, &call.ctx->r[v1]);
        l07_sq(call, slot + 0x10, &call.ctx->r[v0]);
        call.store<uint32_t>(slot + 0x8, call.fbits(0));
        call.r(v0) = l07_lw(call, call.w(t0) + 0x6D0);
        call.r(v0) = Call::sx(call.w(v0) + 1);
        call.r(v1) = l07_sgn(call.r(v0)) < 4;
        call.store<uint32_t>(call.w(t0) + 0x6D0, call.w(v0));
        if (call.r(v1) == 0)
            call.store<uint32_t>(call.w(t0) + 0x6D0, 0);
    }
    // 0x13911c: an active slot gets its rate.
    call.r(v0) = call.load<uint8_t>(call.w(a3) + 0x44);
    if (call.r(v0) == 0)
        return;
    call.r(v1) = l07_sx16(call.load<uint16_t>(call.w(t0) + 0x1E));
    {
        const bool set = call.r(v1) != 0;
        call.r(v1) = Call::sx(call.w(v1) + 0xFFFFFFFFu);
        if (!set)
            call.r(v1) = Call::sx(3);
    }
    call.r(v0) = Call::sx(0x24);
    call.r(at) = 0x426F0000ull;
    call.r(at) = call.r(at) | 0xC28Full; // 59.94
    call.fbits(3) = call.w(at);
    call.mult(a0, call.w(v1), call.w(v0));
    call.r(v0) = Call::sx(call.w(a0) + call.w(t0));
    call.r(v0) = Call::sx(call.w(v0) + 0x2C);
    call.r(v1) = l07_lw(call, call.w(v0) + 0x8);
    call.store<uint32_t>(call.w(a3) + 0x50, call.w(v1));
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x4);
    call.fbits(2) = call.load<uint32_t>(call.w(t0) + 0x10);
    call.fbits(1) = call.load<uint32_t>(call.w(t0) + 0x6D4);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(3));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.store<uint32_t>(call.w(a3) + 0x4C, call.fbits(1));
}
TTA_RESUMES(0x138f90, 0x138fc8);

// Steps a set of a0's channels (count at +4): each channel's time (+0x160 + 4i) gains its count (+0x4C + 4i) / 59.94,
// scaled by +0x18C + 4i when the flag at +0x184 + i is set, and their sum goes to +0x180 (clamped below by f12); each
// channel's vector (+0x260 + 16i) is the base (+0x1E0, set from a1) plus a2 times the length of +0x90 + 16i.
// When the byte at a0 is clear, a1 just goes to +0x260.
TTA_ROUTINE(0x173960, "fn_173960", leaf, none)
{
    if (call.from == 0)
    {
        call.r(v0) = call.load<uint8_t>(call.w(a0));
        call.r(v1) = Call::sx(call.w(a0) + 0x1E0);
        if (call.r(v0) == 0)
        {
            call.r(v0) = Call::sx(call.w(a0) + 0x260);
            l07_lq(call, call.w(a1), &call.ctx->r[t0]);
            l07_sq(call, call.w(v0), &call.ctx->r[t0]);
            return;
        }
        call.store<uint32_t>(call.w(a0) + 0x180, 0);
        l07_lq(call, call.w(a1), &call.ctx->r[t0]);
        l07_sq(call, call.w(v1), &call.ctx->r[t0]);
        call.r(v0) = l07_lw(call, call.w(a0) + 0x4);
        call.r(a3) = 0;
        if (l07_sgn(call.r(v0)) <= 0)
            goto tail;
        call.r(at) = 0x426F0000ull;
        call.r(at) = call.r(at) | 0xC28Full; // 59.94
        call.fbits(2) = call.w(at);
        call.r(t3) = call.r(v1);
        call.r(t4) = Call::sx(call.w(a0) + 0x184);
        call.r(t2) = Call::sx(call.w(a0) + 0x260);
        call.r(t1) = Call::sx(call.w(a0) + 0x90);
        call.r(a1) = Call::sx(call.w(a0) + 0x160);
    }
    // 0x1739a8: the loop's head.
    for (;;)
    {
        call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0xFFFFFEECu);
        call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
        call.fbits(1) = call.load<uint32_t>(call.w(a1));
        call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(2));
        call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
        call.store<uint32_t>(call.w(a1), call.fbits(1));
        // The length of the vector at t1: the square root of x*x + y*y + z*z.
        l07_lq(call, call.w(t1), &l07_vf(call, 9));
        bozo::vu0::add(call.ctx, l07_vf(call, 31), l07_vf(call, 0), bozo::vu0::bc(l07_vf(call, 0), 3), 8);
        bozo::vu0::mul(call.ctx, l07_vf(call, 9), l07_vf(call, 9), l07_vf(call, 9), 14);
        bozo::vu0::add(call.ctx, call.ctx->vu0_acc, l07_vf(call, 9), bozo::vu0::bc(l07_vf(call, 9), 1), 8);
        bozo::vu0::madd(call.ctx, l07_vf(call, 9), call.ctx->vu0_acc, l07_vf(call, 31), bozo::vu0::bc(l07_vf(call, 9), 2), 8);
        std::memcpy(&call.ctx->r[t0], &l07_vf(call, 9), 16);
        call.fbits(0) = call.w(t0);
        call.fbits(0) = bozo::fsqrt(call.ctx, call.fbits(0));
        l07_lq(call, call.w(t3), &l07_vf(call, 9));
        l07_lq(call, call.w(a2), &l07_vf(call, 10));
        l07_lq(call, call.w(t2), &l07_vf(call, 12));
        call.r(t0) = Call::sx(call.fbits(0));
        std::memcpy(&l07_vf(call, 11), &call.ctx->r[t0], 16);
        bozo::vu0::add(call.ctx, call.ctx->vu0_acc, l07_vf(call, 9), bozo::vu0::bc(l07_vf(call, 0), 0), 14);
        bozo::vu0::madd(call.ctx, l07_vf(call, 12), call.ctx->vu0_acc, l07_vf(call, 10), bozo::vu0::bc(l07_vf(call, 11), 0), 14);
        l07_sq(call, call.w(t2), &l07_vf(call, 12));
        call.r(v0) = Call::sx(call.w(t4) + call.w(a3));
        call.r(v1) = call.load<uint8_t>(call.w(v0));
        if (call.r(v1) == 0)
            call.fbits(1) = call.load<uint32_t>(call.w(a1));
        else
        {
            call.fbits(0) = call.load<uint32_t>(call.w(a1));
            call.fbits(1) = call.load<uint32_t>(call.w(a1) + 0x2C);
            call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
            call.store<uint32_t>(call.w(a1), call.fbits(0));
            call.fbits(1) = call.load<uint32_t>(call.w(a1));
        }
        call.r(a3) = Call::sx(call.w(a3) + 1);
        call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x180);
        call.r(t2) = Call::sx(call.w(t2) + 0x10);
        call.r(v0) = l07_lw(call, call.w(a0) + 0x4);
        call.r(t3) = Call::sx(call.w(t3) + 0x10);
        call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
        call.r(t1) = Call::sx(call.w(t1) + 0x10);
        call.r(v0) = l07_sgn(call.r(a3)) < l07_sgn(call.r(v0));
        call.r(a1) = Call::sx(call.w(a1) + 4);
        call.store<uint32_t>(call.w(a0) + 0x180, call.fbits(0));
        if (call.r(v0) == 0)
            break;
        if (call.checkpoint(32, 0x1739a8))
            return;
    }
tail:
    call.fbits(0) = 0;
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(12)));
    if (!bozo::fcond(call.ctx))
        return;
    call.store<uint32_t>(call.w(a0) + 0x180, call.fbits(12));
}
TTA_RESUMES(0x173960, 0x1739a8);

// Fills the unset fields of a0 from the record a1 (when there is one): the bytes and halves at +0xD..+0x1A, each
// group only while its key field (+0xC's middle bytes, +0xF, +0x10, +0x12) is still zero.
TTA_ROUTINE(0x174798, "fn_174798", leaf, none)
{
    const uint32_t to = call.w(a0), from = call.w(a1);
    call.r(v0) = 0xFF0000ull;
    if (call.r(a1) == 0)
        return;
    call.r(v1) = l07_lw(call, to + 0xC);
    call.r(v0) = call.r(v0) | 0xFF00ull;
    call.r(v1) = call.r(v1) & call.r(v0);
    if (call.r(v1) == 0)
    {
        call.r(v0) = call.load<uint8_t>(from + 0x3);
        call.store<uint8_t>(to + 0xD, static_cast<uint8_t>(call.w(v0)));
        call.r(v1) = call.load<uint8_t>(from + 0x8);
        call.store<uint8_t>(to + 0xE, static_cast<uint8_t>(call.w(v1)));
        call.r(v0) = call.load<uint16_t>(from + 0xC);
        call.store<uint16_t>(to + 0x14, static_cast<uint16_t>(call.w(v0)));
    }
    call.r(v0) = l07_sx8(call.load<uint8_t>(to + 0xF));
    if (call.r(v0) == 0)
    {
        call.r(v0) = call.load<uint8_t>(from + 0x9);
        call.store<uint8_t>(to + 0xF, static_cast<uint8_t>(call.w(v0)));
        call.r(v1) = call.load<uint16_t>(from + 0xE);
        call.store<uint16_t>(to + 0x16, static_cast<uint16_t>(call.w(v1)));
    }
    call.r(v0) = l07_sx16(call.load<uint16_t>(to + 0x10));
    if (call.r(v0) == 0)
    {
        call.r(v0) = call.load<uint8_t>(from + 0xA);
        call.r(v0) = Call::sx(call.w(v0) << 24);
        call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 24));
        call.store<uint16_t>(to + 0x10, static_cast<uint16_t>(call.w(v0)));
        call.r(v1) = call.load<uint16_t>(from + 0x10);
        call.store<uint16_t>(to + 0x18, static_cast<uint16_t>(call.w(v1)));
    }
    call.r(v0) = l07_sx16(call.load<uint16_t>(to + 0x12));
    if (call.r(v0) != 0)
        return;
    call.r(v0) = call.load<uint8_t>(from + 0xB);
    call.r(v0) = Call::sx(call.w(v0) << 24);
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 24));
    call.store<uint16_t>(to + 0x12, static_cast<uint16_t>(call.w(v0)));
    call.r(v1) = call.load<uint16_t>(from + 0x12);
    call.store<uint16_t>(to + 0x1A, static_cast<uint16_t>(call.w(v1)));
}

// A frame from two vectors (VU0): a2 = normalize(a1 x a0) (zeroed when too short), a2 + 0x10 = a0 x a2, a2 + 0x20 = a0.
TTA_ROUTINE(0x1b9a80, "fn_1b9a80", leaf, none)
{
    l07_lq(call, call.w(a1), &l07_vf(call, 9));
    l07_lq(call, call.w(a0), &l07_vf(call, 10));
    bozo::vu0::sub(call.ctx, l07_vf(call, 11), l07_vf(call, 11), l07_vf(call, 11), 1);
    bozo::vu0::opmula(call.ctx, call.ctx->vu0_acc, l07_vf(call, 9), l07_vf(call, 10));
    bozo::vu0::opmsub(call.ctx, l07_vf(call, 11), call.ctx->vu0_acc, l07_vf(call, 10), l07_vf(call, 9));
    l07_sq(call, call.w(a2), &l07_vf(call, 11));
    l07_lq(call, call.w(a2), &l07_vf(call, 9));
    l07_lq(call, call.w(a2), &l07_vf(call, 11));
    bozo::vu0::add(call.ctx, l07_vf(call, 12), l07_vf(call, 0), bozo::vu0::bc(l07_vf(call, 0), 3), 8);
    bozo::vu0::mul(call.ctx, l07_vf(call, 10), l07_vf(call, 9), l07_vf(call, 9), 14);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, l07_vf(call, 10), bozo::vu0::bc(l07_vf(call, 10), 1), 8);
    bozo::vu0::madd(call.ctx, l07_vf(call, 10), call.ctx->vu0_acc, l07_vf(call, 12), bozo::vu0::bc(l07_vf(call, 10), 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, l07_vf(call, 0).u[3], l07_vf(call, 10).u[0]);
    std::memcpy(&call.ctx->r[t0], &l07_vf(call, 10), 16);
    call.fbits(1) = call.w(t0);
    bozo::vu0::mul(call.ctx, l07_vf(call, 11), l07_vf(call, 9), bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
    l07_sq(call, call.w(a2), &l07_vf(call, 11));
    call.r(at) = 0x30800000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    const bool tooShort = bozo::fcond(call.ctx);
    call.r(v0) = Call::sx(call.w(a2) + 0x10);
    if (tooShort)
    {
        call.store<uint64_t>(call.w(a2), 0);
        call.store<uint32_t>(call.w(a2) + 0x8, 0);
        call.r(v0) = Call::sx(call.w(a2) + 0x10);
    }
    l07_lq(call, call.w(a0), &l07_vf(call, 9));
    l07_lq(call, call.w(a2), &l07_vf(call, 10));
    bozo::vu0::sub(call.ctx, l07_vf(call, 11), l07_vf(call, 11), l07_vf(call, 11), 1);
    bozo::vu0::opmula(call.ctx, call.ctx->vu0_acc, l07_vf(call, 9), l07_vf(call, 10));
    bozo::vu0::opmsub(call.ctx, l07_vf(call, 11), call.ctx->vu0_acc, l07_vf(call, 10), l07_vf(call, 9));
    l07_sq(call, call.w(v0), &l07_vf(call, 11));
    call.r(v1) = l07_lw(call, call.w(a0) + 0x8);
    call.r(v0) = call.load<uint64_t>(call.w(a0));
    call.store<uint32_t>(call.w(a2) + 0x28, call.w(v1));
    call.store<uint64_t>(call.w(a2) + 0x20, call.r(v0));
    call.store<uint32_t>(call.w(a2) + 0x2C, 0);
}

// Keeps the nearest of the candidate points (a1 +0x50..+0x58) to (f12, f13, f14), the height difference weighted 20:
// the first five go to a list at a0 + 0xC0 (0x18-byte entries, count at +0xBC) and return 1; after that only a nearer
// one than the best (+0xC8) replaces it (+0xC0, +0xC4) and returns 1, else 0.
TTA_ROUTINE(0x1e73b0, "fn_1e73b0", leaf, v0)
{
    call.fbits(2) = call.load<uint32_t>(call.w(a1) + 0x58);
    call.fbits(3) = call.load<uint32_t>(call.w(a1) + 0x50);
    call.fbits(0) = call.load<uint32_t>(call.w(a1) + 0x54);
    call.fbits(14) = bozo::fsub(call.ctx, call.fbits(2), call.fbits(14));
    call.fbits(12) = bozo::fsub(call.ctx, call.fbits(3), call.fbits(12));
    call.r(at) = 0x41A00000ull; // 20
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(13));
    call.r(a1) = l07_lw(call, call.w(a0) + 0xBC);
    call.fbits(14) = bozo::fmul(call.ctx, call.fbits(14), call.fbits(14));
    call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(12));
    call.r(v0) = call.r(a1) < 0x5ull;
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(0));
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(14));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(0));
    if (call.r(v0) != 0)
    {
        call.r(v1) = Call::sx(0x18);
        call.r(v0) = Call::sx(call.w(a1) + 1);
        call.mult(v1, call.w(a1), call.w(v1));
        call.store<uint32_t>(call.w(a0) + 0xBC, call.w(v0));
        call.r(v0) = Call::sx(1);
        call.r(v1) = Call::sx(call.w(v1) + 0xC0);
        call.r(v1) = Call::sx(call.w(a0) + call.w(v1));
        call.store<uint32_t>(call.w(v1) + 0x4, call.fbits(2));
        call.store<uint32_t>(call.w(v1) + 0x8, call.fbits(12));
        call.store<uint32_t>(call.w(v1), call.fbits(3));
        return;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0xC8);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(0)));
    if (!bozo::fcond(call.ctx))
    {
        call.r(v0) = 0;
        return;
    }
    call.store<uint32_t>(call.w(a0) + 0xC4, call.fbits(2));
    call.r(v0) = Call::sx(1);
    call.store<uint32_t>(call.w(a0) + 0xC8, call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0xC0, call.fbits(3));
}

// Writes a 12-byte packet header at a0 (unaligned): kind 0x701 (t0 set) or 0x702, length 12, bytes a1 and a3, word
// a2; built in a stack slot first.
TTA_ROUTINE(0x1e1f00, "fn_1e1f00", leaf, none)
{
    call.r(v0) = Call::sx(0x701);
    call.r(v1) = Call::sx(0x702);
    if (call.r(t0) != 0)
        call.r(v1) = call.r(v0);
    call.r(sp) = Call::sx(call.w(sp) + 0xFFFFFFF0u);
    call.r(a1) = call.r(a1) & 0xFFull;
    call.r(a3) = call.r(a3) & 0xFFull;
    call.r(v0) = Call::sx(0xC);
    const uint32_t s = call.w(sp), p = call.w(a0);
    call.store<uint8_t>(s + 0x4, static_cast<uint8_t>(call.w(a1)));
    call.store<uint16_t>(s + 0x2, static_cast<uint16_t>(call.w(v0)));
    call.store<uint8_t>(s + 0x5, static_cast<uint8_t>(call.w(a3)));
    call.store<uint32_t>(s + 0x8, call.w(a2));
    call.store<uint16_t>(s, static_cast<uint16_t>(call.w(v1)));
    call.r(v1) = l07_sx8(call.load<uint8_t>(s));
    call.r(a2) = l07_sx8(call.load<uint8_t>(s + 0x1));
    call.store<uint8_t>(p, static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(p + 0x1, static_cast<uint8_t>(call.w(a2)));
    call.r(v1) = l07_sx8(call.load<uint8_t>(s + 0x2));
    call.r(a2) = l07_sx8(call.load<uint8_t>(s + 0x3));
    call.store<uint8_t>(p + 0x2, static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(p + 0x3, static_cast<uint8_t>(call.w(a2)));
    call.store<uint8_t>(p + 0x4, static_cast<uint8_t>(call.w(a1)));
    call.store<uint8_t>(p + 0x5, static_cast<uint8_t>(call.w(a3)));
    call.r(v1) = bozo::lwl(call.ram, call.ctx, call.rt, s + 0xB, call.r(v1));
    call.r(v1) = bozo::lwr(call.ram, call.ctx, call.rt, s + 0x8, call.r(v1));
    bozo::swl(call.ram, call.ctx, call.rt, p + 0xB, call.r(v1));
    bozo::swr(call.ram, call.ctx, call.rt, p + 0x8, call.r(v1));
    call.r(sp) = Call::sx(call.w(sp) + 0x10);
}

// The point of a1 into the quadword a2: +0xC0 when only +4 is set, +0xE0 when only +8 is, else halfway between them.
TTA_ROUTINE(0x153600, "fn_153600", leaf, none)
{
    const uint32_t o = call.w(a1);
    call.r(v0) = l07_lw(call, o + 0x4);
    const bool first = call.r(v0) != 0;
    call.r(v0) = l07_lw(call, o + 0x8);
    call.r(v1) = Call::sx(o + 0xE0);
    if (first ? call.r(v0) == 0 : call.r(v0) != 0)
    {
        call.r(v0) = Call::sx(o + (first ? 0xC0 : 0xE0));
        l07_lq(call, call.w(v0), &call.ctx->r[t0]);
        l07_sq(call, call.w(a2), &call.ctx->r[t0]);
        return;
    }
    call.r(v0) = Call::sx(o + 0xC0);
    call.r(at) = 0x3F000000ull; // 0.5
    call.fbits(0) = call.w(at);
    l07_lq(call, call.w(v0), &l07_vf(call, 9));
    l07_lq(call, call.w(v1), &l07_vf(call, 10));
    call.r(t0) = Call::sx(call.fbits(0));
    bozo::vu0::sub(call.ctx, l07_vf(call, 10), l07_vf(call, 10), l07_vf(call, 9), 15);
    std::memcpy(&l07_vf(call, 11), &call.ctx->r[t0], 16);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, l07_vf(call, 9), bozo::vu0::bc(l07_vf(call, 0), 0), 15);
    bozo::vu0::madd(call.ctx, l07_vf(call, 12), call.ctx->vu0_acc, l07_vf(call, 10), bozo::vu0::bc(l07_vf(call, 11), 0), 15);
    l07_sq(call, call.w(a2), &l07_vf(call, 12));
}

// f12 wrapped into a period of f13 centred on zero: f12 - f13 * trunc((f12 +- f13/2) / f13) outside [-f13/2, f13/2].
TTA_ROUTINE(0x1ba060, "fn_1ba060", leaf, f0)
{
    call.r(at) = 0x3F000000ull; // 0.5
    call.fbits(0) = call.w(at);
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(0));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(12)));
    if (bozo::fcond(call.ctx))
    {
        call.fbits(0) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(1));
    }
    else
    {
        call.fbits(0) = call.fbits(1) ^ l07_kSign;
        bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(12), call.fbits(0)));
        if (!bozo::fcond(call.ctx))
        {
            call.fbits(0) = call.fbits(12);
            return;
        }
        call.fbits(0) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(1));
    }
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(0), call.fbits(13));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v0) = Call::sx(call.fbits(8));
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(13), call.fbits(0));
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(0));
}

// Steps eleven (value, speed) pairs at 0x36DA80: value += speed, the speed reversed when the value would reach 1 or
// fall to 0 (bouncing in [0, 1]).
TTA_ROUTINE(0x1d2808, "fn_1d2808", leaf, none)
{
    if (call.from == 0)
    {
        call.r(v0) = 0x370000ull;
        call.r(at) = 0x3F800000ull; // 1
        call.fbits(3) = call.w(at);
        call.r(v1) = Call::sx(call.w(v0) + 0xFFFFDA80u); // 0x36DA80
        call.fbits(2) = 0;
        call.r(a0) = Call::sx(call.w(v1) + 0x58);
        call.fbits(0) = call.load<uint32_t>(call.w(v1));
    }
    // 0x1d2828: the loop's head.
    for (;;)
    {
        const uint32_t p = call.w(v1);
        call.fbits(1) = call.load<uint32_t>(p + 0x4);
        call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
        bool reverse;
        bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(3), call.fbits(0)));
        if (bozo::fcond(call.ctx))
            reverse = true;
        else
        {
            bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(0), call.fbits(2)));
            reverse = bozo::fcond(call.ctx);
        }
        if (reverse)
        {
            call.fbits(0) = call.fbits(1) ^ l07_kSign;
            call.store<uint32_t>(p + 0x4, call.fbits(0));
            call.fbits(0) = call.load<uint32_t>(p);
            call.fbits(1) = call.load<uint32_t>(p + 0x4);
        }
        else
            call.fbits(0) = call.load<uint32_t>(p);
        call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(1));
        call.store<uint32_t>(p, call.fbits(0));
        call.r(v1) = Call::sx(call.w(v1) + 0x8);
        call.r(v0) = l07_sgn(call.r(v1)) < l07_sgn(call.r(a0));
        if (call.r(v0) == 0)
            return;
        call.fbits(0) = call.load<uint32_t>(call.w(v1));
        if (call.checkpoint(32, 0x1d2828))
            return;
    }
}
TTA_RESUMES(0x1d2808, 0x1d2828);

// Whether any of an object's flags (count at +4, bytes from +0x1AC) is clear; 0 when the byte at +0 is clear.
TTA_ROUTINE(0x174170, "fn_174170", leaf, v0)
{
    switch (call.from)
    {
    case 0x174184: goto clear;
    case 0x1741a0: goto loop;
    default: break;
    }
    call.r(v0) = call.load<uint8_t>(call.w(a0));
    if (call.r(v0) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = l07_lw(call, call.w(a0) + 0x4);
    call.r(a1) = 0;
    if (l07_sgn(call.r(v0)) <= 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(a0) = Call::sx(call.w(a0) + 0x1AC);
    call.r(a2) = call.r(v0);
    call.r(v0) = Call::sx(call.w(a0) + call.w(a1));
loop:
    // 0x1741a0: the loop's head.
    for (;;)
    {
        call.r(v1) = call.load<uint8_t>(call.w(v0));
        call.r(a1) = Call::sx(call.w(a1) + 1);
        if (call.r(v1) == 0)
        {
            if (call.checkpoint(32, 0x174184))
                return;
            goto clear;
        }
        call.r(v0) = l07_sgn(call.r(a1)) < l07_sgn(call.r(a2));
        const bool more = call.r(v0) != 0;
        call.r(v0) = Call::sx(call.w(a0) + call.w(a1));
        if (!more)
            break;
        if (call.checkpoint(32, 0x1741a0))
            return;
    }
    call.r(v0) = 0;
    return;
clear:
    call.r(v0) = Call::sx(1);
}
TTA_RESUMES(0x174170, 0x174184, 0x1741a0);

// Resets a0: +0 and +0xA4 cleared, four 0x28-byte entries from +4 ({0, -1, 0, buffer, 0, 0, 0}), their buffers from
// +0xB0 a1 * 32 bytes apart.
TTA_ROUTINE(0x13ac30, "fn_13ac30", leaf, none)
{
    if (call.from == 0)
    {
        call.store<uint32_t>(call.w(a0), 0);
        call.r(v0) = Call::sx(call.w(a0) + 0x10);
        call.store<uint32_t>(call.w(a0) + 0xA4, 0);
        call.r(a1) = Call::sx(call.w(a1) << 5);
        call.r(a0) = Call::sx(call.w(a0) + 0xB0);
        call.r(a2) = Call::sx(0xFFFFFFFFu);
        call.r(v1) = Call::sx(3);
    }
    // 0x13ac50: the loop's head.
    for (;;)
    {
        const uint32_t e = call.w(v0);
        call.store<uint32_t>(e, call.w(a0));
        call.r(v1) = Call::sx(call.w(v1) + 0xFFFFFFFFu);
        call.store<uint32_t>(e + 0xFFFFFFF4u, 0);
        call.r(a0) = Call::sx(call.w(a0) + call.w(a1));
        call.store<uint32_t>(e + 0xFFFFFFF8u, call.w(a2));
        call.store<uint32_t>(e + 0xFFFFFFFCu, 0);
        call.store<uint32_t>(e + 0x4, 0);
        call.store<uint32_t>(e + 0x8, 0);
        call.store<uint32_t>(e + 0xC, 0);
        const bool more = l07_sgn(call.r(v1)) >= 0;
        call.r(v0) = Call::sx(call.w(v0) + 0x28);
        if (!more)
            return;
        if (call.checkpoint(32, 0x13ac50))
            return;
    }
}
TTA_RESUMES(0x13ac30, 0x13ac50);

// Allocates a cleared 12-byte node: from the free list at 0x3DF960, else the next of the pool at 0x3DE1F0 (count at
// 0x3DF964). Its first word is cleared.
TTA_ROUTINE(0x1a5258, "fn_1a5258", leaf, v0)
{
    call.r(v1) = 0x3E0000ull;
    call.r(v0) = l07_lw(call, 0x3DF960);
    call.r(a0) = call.r(v0);
    if (call.r(v0) != 0)
    {
        call.r(v0) = l07_lw(call, call.w(a0));
        call.store<uint32_t>(0x3DF960, call.w(v0));
    }
    else
    {
        call.r(a1) = 0x3E0000ull;
        call.r(a0) = Call::sx(0xC);
        call.r(v0) = l07_lw(call, 0x3DF964);
        call.r(v1) = 0x3E0000ull;
        call.r(v1) = Call::sx(call.w(v1) + 0xFFFFE1F0u); // 0x3DE1F0
        call.mult(a0, call.w(v0), call.w(a0));
        call.r(v0) = Call::sx(call.w(v0) + 1);
        call.store<uint32_t>(0x3DF964, call.w(v0));
        call.r(a0) = Call::sx(call.w(a0) + call.w(v1));
    }
    call.r(v0) = call.r(a0);
    call.store<uint32_t>(call.w(a0), 0);
}

// The entry of the table at 0x3D48C0 (count at +4, 0x50-byte entries at +8) whose first word is a0; null if none.
TTA_ROUTINE(0x1689a0, "fn_1689a0", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v0) = 0x3D0000ull;
        call.r(a1) = 0;
        call.r(v0) = Call::sx(call.w(v0) + 0x48C0);
        call.r(a2) = l07_lw(call, call.w(v0) + 0x4);
        call.r(v1) = l07_lw(call, call.w(v0) + 0x8);
        if (l07_sgn(call.r(a2)) <= 0)
        {
            call.r(v0) = 0;
            return;
        }
    }
    // 0x1689b8: the loop's head.
    for (;;)
    {
        call.r(v0) = l07_lw(call, call.w(v1));
        const bool other = call.r(v0) != call.r(a0);
        call.r(a1) = Call::sx(call.w(a1) + 1);
        if (!other)
        {
            call.r(v0) = call.r(v1);
            return;
        }
        call.r(v0) = l07_sgn(call.r(a1)) < l07_sgn(call.r(a2));
        const bool more = call.r(v0) != 0;
        call.r(v1) = Call::sx(call.w(v1) + 0x50);
        if (!more)
        {
            call.r(v0) = 0;
            return;
        }
        if (call.checkpoint(32, 0x1689b8))
            return;
    }
}
TTA_RESUMES(0x1689a0, 0x1689b8);

// Whether a0 is below the key (+0x18) of some record in the list at *0x3A9C58 (linked through +0).
TTA_ROUTINE(0x1da398, "fn_1da398", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v0) = 0x3B0000ull;
        call.r(v1) = l07_lw(call, 0x3A9C58);
        if (call.r(v1) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(v0) = l07_lw(call, call.w(v1) + 0x18);
    }
    // 0x1da3b0: the loop's head.
    for (;;)
    {
        call.r(v0) = l07_sgn(call.r(a0)) < l07_sgn(call.r(v0));
        if (call.r(v0) == 0)
        {
            call.r(v0) = Call::sx(1);
            return;
        }
        call.r(v1) = l07_lw(call, call.w(v1));
        if (call.r(v1) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(v0) = l07_lw(call, call.w(v1) + 0x18);
        if (call.checkpoint(32, 0x1da3b0))
            return;
    }
}
TTA_RESUMES(0x1da398, 0x1da3b0);

// Resets a0: {0, -1, -1} then sixteen 12-byte entries {0, -1, -1}.
TTA_ROUTINE(0x17d4b0, "fn_17d4b0", leaf, none)
{
    if (call.from == 0)
    {
        call.r(v0) = Call::sx(0xFFFFFFFFu);
        call.store<uint32_t>(call.w(a0), 0);
        call.store<uint32_t>(call.w(a0) + 0x8, call.w(v0));
        call.r(v1) = Call::sx(call.w(a0) + 0xC);
        call.store<uint32_t>(call.w(a0) + 0x4, call.w(v0));
        call.r(a1) = Call::sx(0xFFFFFFFFu);
        call.r(v0) = Call::sx(0xF);
    }
    // 0x17d4d0: the loop's head.
    for (;;)
    {
        const uint32_t e = call.w(v1);
        call.store<uint32_t>(e + 0x4, call.w(a1));
        call.r(v0) = Call::sx(call.w(v0) + 0xFFFFFFFFu);
        call.store<uint32_t>(e + 0x8, call.w(a1));
        call.store<uint32_t>(e, 0);
        const bool more = l07_sgn(call.r(v0)) >= 0;
        call.r(v1) = Call::sx(call.w(v1) + 0xC);
        if (!more)
            return;
        if (call.checkpoint(32, 0x17d4d0))
            return;
    }
}
TTA_RESUMES(0x17d4b0, 0x17d4d0);

// The byte at +0xC3 of an object's +0xAA0 record when the object has bit 27 of +0x98 set; else 0.
TTA_ROUTINE(0x187d68, "fn_187d68", leaf, v0)
{
    call.r(v1) = 0;
    call.r(v0) = 0;
    if (call.r(a0) != 0)
    {
        call.r(v0) = l07_lw(call, call.w(a0) + 0x98);
        call.r(v0) = Call::sx(call.w(v0) >> 27);
        call.r(v0) = call.r(v0) & 0x1ull;
        if (call.r(v0) == 0)
            call.r(a0) = 0;
        call.r(v0) = call.r(a0);
    }
    if (call.r(v0) != 0)
    {
        call.r(v0) = l07_lw(call, call.w(v0) + 0xAA0);
        call.r(v1) = call.load<uint8_t>(call.w(v0) + 0xC3);
    }
    call.r(v0) = call.r(v1);
}

// The sector (of 18) of the angle f12: trunc((f12 + pi) * 18 / 2pi).
TTA_ROUTINE(0x143f98, "fn_143f98", leaf, v0)
{
    call.r(at) = 0x40490000ull;
    call.r(at) = call.r(at) | 0xFDBull; // pi
    call.fbits(0) = call.w(at);
    call.r(at) = 0x41900000ull; // 18
    call.fbits(2) = call.w(at);
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(0));
    call.r(at) = 0x40C90000ull;
    call.r(at) = call.r(at) | 0xFDBull; // 2pi
    call.fbits(1) = call.w(at);
    call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(2));
    call.fbits(12) = bozo::fdiv(call.ctx, call.fbits(12), call.fbits(1));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(12));
    call.r(v0) = Call::sx(call.fbits(8));
}

// Resets eight {0, 1} pairs at a0 + 0x3D4 and clears +0x414.
TTA_ROUTINE(0x1130e8, "fn_1130e8", leaf, none)
{
    if (call.from == 0)
    {
        call.r(a1) = Call::sx(1);
        call.r(v0) = Call::sx(call.w(a0) + 0x3D8);
        call.r(v1) = Call::sx(7);
    }
    // 0x1130f8: the loop's head.
    for (;;)
    {
        call.store<uint32_t>(call.w(v0) + 0xFFFFFFFCu, 0);
        call.r(v1) = Call::sx(call.w(v1) + 0xFFFFFFFFu);
        call.store<uint32_t>(call.w(v0), call.w(a1));
        const bool more = l07_sgn(call.r(v1)) >= 0;
        call.r(v0) = Call::sx(call.w(v0) + 0x8);
        if (!more)
            break;
        if (call.checkpoint(32, 0x1130f8))
            return;
    }
    call.store<uint32_t>(call.w(a0) + 0x414, 0);
}
TTA_RESUMES(0x1130e8, 0x1130f8);

// Sets up a0 for the 16-bit id a1 (none for 0): {0, 1, a1, 1, a2} at +0, +4, +6, +8, +0xC.
TTA_ROUTINE(0x1dd950, "fn_1dd950", leaf, none)
{
    call.r(a1) = call.r(a1) & 0xFFFFull;
    call.r(v0) = Call::sx(1);
    if (call.r(a1) == 0)
        return;
    const uint32_t p = call.w(a0);
    call.store<uint16_t>(p + 0x6, static_cast<uint16_t>(call.w(a1)));
    call.store<uint16_t>(p + 0x8, static_cast<uint16_t>(call.w(v0)));
    call.store<uint32_t>(p + 0xC, call.w(a2));
    call.store<uint32_t>(p, 0);
    call.store<uint16_t>(p + 0x4, static_cast<uint16_t>(call.w(v0)));
}

// Clears the two bytes at a0 (the second first).
TTA_ROUTINE(0x15c920, "fn_15c920", leaf, none)
{
    if (call.from == 0)
    {
        call.r(a0) = Call::sx(call.w(a0) + 1);
        call.r(v0) = Call::sx(1);
    }
    // 0x15c928: the loop's head.
    for (;;)
    {
        call.store<uint8_t>(call.w(a0), 0);
        call.r(v0) = Call::sx(call.w(v0) + 0xFFFFFFFFu);
        const bool more = l07_sgn(call.r(v0)) >= 0;
        call.r(a0) = Call::sx(call.w(a0) + 0xFFFFFFFFu);
        if (!more)
            return;
        if (call.checkpoint(32, 0x15c928))
            return;
    }
}
TTA_RESUMES(0x15c920, 0x15c928);

// Sets up a0: {f12, f13, 8, -, -, a2, 0, 0, a1} at +0 .. +0x20.
TTA_ROUTINE(0x16c3d8, "fn_16c3d8", leaf, none)
{
    const uint32_t p = call.w(a0);
    call.r(v0) = Call::sx(0x8);
    call.store<uint32_t>(p + 0x14, call.w(a2));
    call.store<uint32_t>(p, call.fbits(12));
    call.store<uint32_t>(p + 0x4, call.fbits(13));
    call.store<uint32_t>(p + 0x8, call.w(v0));
    call.store<uint32_t>(p + 0x20, call.w(a1));
    call.store<uint32_t>(p + 0x18, 0);
    call.store<uint32_t>(p + 0x1C, 0);
}

// Sets bit 0 of a0's flags (+0x84) and copies its +0xA0 record's float at +0x30 to +0xA4.
TTA_ROUTINE(0x244380, "fn_244380", leaf, none)
{
    const uint32_t p = call.w(a0);
    call.r(v1) = l07_lw(call, p + 0xA0);
    call.r(v0) = l07_lw(call, p + 0x84);
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x30);
    call.r(v0) = call.r(v0) | 0x1ull;
    call.store<uint32_t>(p + 0x84, call.w(v0));
    call.store<uint32_t>(p + 0xA4, call.fbits(0));
}

// The byte at +4 of an object's +0x1D8 record; 1 when there is none.
TTA_ROUTINE(0x17cfa8, "fn_17cfa8", leaf, v0)
{
    call.r(v1) = l07_lw(call, call.w(a0) + 0x1D8);
    call.r(v0) = Call::sx(1);
    if (call.r(v1) != 0)
        call.r(v0) = call.load<uint8_t>(call.w(v1) + 0x4);
}

// Points a1 at the record a0 (+0xA0), clears +0xA4, copies a0's float at +0x2C to +0xA8; returns a1.
TTA_ROUTINE(0x244340, "fn_244340", leaf, v0)
{
    const uint32_t p = call.w(a1);
    call.store<uint32_t>(p + 0xA0, call.w(a0));
    call.r(v0) = call.r(a1);
    call.store<uint32_t>(p + 0xA4, 0);
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x2C);
    call.store<uint32_t>(p + 0xA8, call.fbits(0));
}

// Increments the word at +0x4A0.
TTA_ROUTINE(0x180fa8, "fn_180fa8", leaf, none)
{
    call.r(v0) = l07_lw(call, call.w(a0) + 0x4A0);
    call.r(v0) = Call::sx(call.w(v0) + 1);
    call.store<uint32_t>(call.w(a0) + 0x4A0, call.w(v0));
}

// Clears the word at 0x4223C0 and the byte at a0 + 0x40B8.
TTA_ROUTINE(0x16b918, "fn_16b918", leaf, none)
{
    call.r(v0) = 0x420000ull;
    call.store<uint32_t>(0x4223C0, 0);
    call.store<uint8_t>(call.w(a0) + 0x40B8, 0);
}

// The byte at +0x11 is not 2.
TTA_ROUTINE(0x15ed50, "fn_15ed50", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 0x11);
    call.r(v0) = call.r(v0) ^ 0x2ull;
    call.r(v0) = 0 < call.r(v0);
}

// The word at +0x30 is set.
TTA_ROUTINE(0x1a0d28, "fn_1a0d28", leaf, v0)
{
    call.r(v0) = l07_lw(call, call.w(a0) + 0x30);
    call.r(v0) = 0 < call.r(v0);
}

// 0xB8 for a0 = 0, else 0.
TTA_ROUTINE(0x232180, "fn_232180", leaf, v0)
{
    call.r(v0) = Call::sx(0xB8);
    if (call.r(a0) != 0)
        call.r(v0) = 0;
}

// The byte at 0x35B680.
TTA_ROUTINE(0x1439e0, "fn_1439e0", leaf, v0)
{
    call.r(v1) = 0x360000ull;
    call.r(v0) = call.load<uint8_t>(0x35B680);
}

// The word at +0x1288.
TTA_ROUTINE(0x194130, "fn_194130", leaf, v0)
{
    call.r(v0) = l07_lw(call, call.w(a0) + 0x1288);
}

// The byte at +0x2D76.
TTA_ROUTINE(0x147920, "fn_147920", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 0x2D76);
}

// Sets the word at +0x40 to a1.
TTA_ROUTINE(0x1f1cf8, "fn_1f1cf8", leaf, none)
{
    call.store<uint32_t>(call.w(a0) + 0x40, call.w(a1));
}

// Does nothing.
TTA_ROUTINE(0x172d98, "fn_172d98", leaf, none)
{
}
