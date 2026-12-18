// Small leaf routines, batch b1. Not named yet where the subsystem is not understood: fn_ADDRESS. Each does exactly
// what the original does to memory and to every register it writes, temporaries included (the block after "Left as
// the original leaves them").
//
// Skipped (not expressible with the Call helpers):
//   0x2717f0  a strcmp built on ldl/ldr and the MMI op pceqb (128-bit compares).
#include "tta/decomp/routine.h"

namespace
{
    using tta::decomp::Call;
    constexpr int v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, sp = 29;
    inline int64_t b1_sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t b1_sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
}

// Copies twelve quadwords from the object **0x36F350 into the draw state *0x36F850 (+0x2C0..+0x370, alternating from
// its +0x460.. and +0x4C0.. rows) and clears bit 19 of the draw state's doubleword at +0x758.
TTA_ROUTINE(0x212f48, "fn_212f48", leaf, none)
{
    constexpr uint32_t kDrawState = 0x36F850;
    const uint32_t src = call.load<uint32_t>(call.load<uint32_t>(0x36F350));
    uint32_t q[4] = {};
    for (uint32_t i = 0; i < 6; ++i)
    {
        uint32_t ds = call.load<uint32_t>(kDrawState);
        tta::decomp::lq(call.ram, src + 0x460 + 0x10 * i, q);
        tta::decomp::sq(call.ram, ds + 0x2C0 + 0x20 * i, q);
        ds = call.load<uint32_t>(kDrawState);
        tta::decomp::lq(call.ram, src + 0x4C0 + 0x10 * i, q);
        tta::decomp::sq(call.ram, ds + 0x2D0 + 0x20 * i, q);
    }
    const uint32_t ds = call.load<uint32_t>(kDrawState);
    constexpr uint64_t kMask = 0xFFFFFFFFFFF7FFFFull;
    const uint64_t flags = call.load<uint64_t>(ds + 0x758) & kMask;
    call.store<uint64_t>(ds + 0x758, flags);
    // Left as the original leaves them.
    call.r(v0) = flags;
    call.r(v1) = kMask;
    call.r(a0) = Call::sx(ds);
    call.r(a1) = Call::sx(src + 0x4B0);
    call.r(a2) = 0x370000;
    call.r(a3) = Call::sx(src + 0x510);
    call.leaveQuad(t0, q);
}

// Entry a1 (a byte) of the first entry of a0's node (+0xC -> +0x14): a list has its 16-bit count at *list and its
// entries at *(list + 8); null when out of range.
TTA_ROUTINE(0x1a6df8, "fn_1a6df8", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xC));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x14));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = b1_sx16(call.load<uint16_t>(call.w(v1)));
    const bool any = b1_sgn(call.r(v0)) > 0;
    call.r(a1) &= 0xFF;
    if (any)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v0)));
    }
    else
        call.r(v0) = 0;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x14));
    if (b1_sgn(call.r(a1)) < 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = b1_sx16(call.load<uint16_t>(call.w(v1)));
    call.r(v0) = b1_sgn(call.r(a1)) < b1_sgn(call.r(v0));
    if (call.r(v0) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
    call.r(v0) = Call::sx(call.w(a1) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v0)));
}

// The byte at +0x11 of an object is 2.
TTA_ROUTINE(0x15ed40, "fn_15ed40", leaf, v0)
{
    call.ret(call.load<uint8_t>(call.w(a0) + 0x11) == 2);
}

// The word at a0 is not -1.
TTA_ROUTINE(0x179590, "fn_179590", leaf, v0)
{
    call.ret(call.load<uint32_t>(call.w(a0)) != 0xFFFFFFFFu);
}

// Clears three words (a vector) at a0; returns a0.
TTA_ROUTINE(0x18dfc0, "fn_18dfc0", leaf, v0)
{
    const uint32_t p = call.w(a0);
    call.r(v0) = call.r(a0);
    call.store<uint32_t>(p, 0);
    call.store<uint32_t>(p + 4, 0);
    call.store<uint32_t>(p + 8, 0);
}

// Returns 1.
TTA_ROUTINE(0x160f10, "fn_160f10", leaf, v0)
{
    call.ret(1);
}

// Copies two quadwords (32 bytes) from a0 to a1, through v0 and v1, when neither is null.
TTA_ROUTINE(0x138810, "fn_138810", leaf, none)
{
    if (call.r(a1) == 0 || call.r(a0) == 0)
        return;
    const uint32_t from = call.w(a0), to = call.w(a1);
    uint32_t q0[4], q1[4];
    tta::decomp::lq(call.ram, from, q0);
    tta::decomp::sq(call.ram, to, q0);
    tta::decomp::lq(call.ram, from + 0x10, q1);
    tta::decomp::sq(call.ram, to + 0x10, q1);
    // Left as the original leaves them.
    call.leaveQuad(v0, q0);
    call.leaveQuad(v1, q1);
}

// By the kind word at a0: kind 0 the word at *(a0 + 4), kind 4 the word after it, any other kind itself.
TTA_ROUTINE(0x25bae8, "fn_25bae8", leaf, v0)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
    if (call.r(v1) == 0)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 4));
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
        return;
    }
    if (call.r(v1) == 4)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 4));
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
        return;
    }
    call.r(v0) = call.r(v1);
}

// The word at +4 of the record *0x378140: kept to its bit 0 when a0's bit 0 is set, else cleared.
TTA_ROUTINE(0x249ab0, "fn_249ab0", leaf, none)
{
    constexpr uint32_t kRecord = 0x378140;
    call.r(a0) &= 1;
    call.r(v0) = 0x380000;
    if (call.r(a0) == 0)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(kRecord));
        call.store<uint32_t>(call.w(v1) + 4, 0);
        return;
    }
    call.r(a0) = Call::sx(call.load<uint32_t>(kRecord));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 4)) & 1;
    call.store<uint32_t>(call.w(a0) + 4, call.w(v1));
}

// The first word of the list at 0x3A5B44 (count at 0x3A5B40, at most one copied) through a stack slot; 0 if empty.
TTA_ROUTINE(0x15ec00, "fn_15ec00", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(sp) = Call::sx(call.sp() - 16);
        call.store<uint32_t>(call.sp(), 0);
        call.r(a1) = 0x3A5A20;
        call.r(v1) = 1;
        call.r(a0) = Call::sx(call.load<uint32_t>(0x3A5B40));
        call.r(v0) = b1_sgn(call.r(v1)) < b1_sgn(call.r(a0));
        if (call.r(v0) != 0)
            call.r(a0) = call.r(v1);
        const bool empty = b1_sgn(call.r(a0)) <= 0;
        call.r(v0) = Call::sx(call.load<uint32_t>(call.sp()));
        if (empty)
        {
            call.r(sp) = Call::sx(call.sp() + 16);
            return;
        }
        call.r(a1) = 0x3A5B44;
        call.r(v1) = call.r(sp);
    }
    // 0x15ec30: the loop's head.
    for (;;)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1)));
        call.r(a0) = Call::sx(call.w(a0) - 1);
        call.r(a1) = Call::sx(call.w(a1) + 4);
        call.store<uint32_t>(call.w(v1), call.w(v0));
        const bool more = call.r(a0) != 0;
        call.r(v1) = Call::sx(call.w(v1) + 4);
        if (!more)
            break;
        if (call.checkpoint(32, 0x15ec30))
            return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.sp()));
    call.r(sp) = Call::sx(call.sp() + 16);
}
TTA_RESUMES(0x15ec00, 0x15ec30);

// Does nothing.
TTA_ROUTINE(0x2289e0, "fn_2289e0", leaf, none)
{
}

// The byte at +8 of entry a0 of the 0x1C-byte table at 0x3DFF00 (its in-use flag).
TTA_ROUTINE(0x1aad08, "fn_1aad08", leaf, v0)
{
    constexpr uint32_t kTable = 0x3DFF00, kStride = 0x1C;
    call.mult(a0, call.w(a0), kStride);
    call.r(a0) = Call::sx(call.w(a0) + kTable);
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 8);
    // Left as the original leaves them.
    call.r(v1) = kStride;
}

// Does nothing.
TTA_ROUTINE(0x121918, "fn_121918", leaf, none)
{
}

// The words at +0x20 and +0x24 of an object differ.
TTA_ROUTINE(0x19a430, "fn_19a430", leaf, v0)
{
    const uint32_t b = call.load<uint32_t>(call.w(a0) + 0x24);
    const uint32_t a = call.load<uint32_t>(call.w(a0) + 0x20);
    call.ret(a != b);
    // Left as the original leaves them.
    call.r(v1) = Call::sx(b);
}

// The word at +0x60 of an object, shifted right by 10 (its upper bits).
TTA_ROUTINE(0x251cc8, "fn_251cc8", leaf, v0)
{
    call.ret(call.load<uint32_t>(call.w(a0) + 0x60) >> 10);
}

// A VU1 packet's head at a0: a DMA tag (0x60 in its top byte) then VIF codes MSCAL 2 and FLUSH. Returns the address
// after it.
TTA_ROUTINE(0x21d8d8, "fn_21d8d8", leaf, v0)
{
    const uint32_t p = call.w(a0);
    call.store<uint8_t>(p + 3, 0x60);
    call.store<uint32_t>(p + 8, 0x14000002);
    call.store<uint32_t>(p + 0xC, 0x11000000);
    call.store<uint16_t>(p, 0);
    call.store<uint8_t>(p + 2, 0);
    call.store<uint32_t>(p + 4, 0);
    call.r(v0) = Call::sx(p + 0x10);
    // Left as the original leaves them.
    call.r(v1) = 0x14000002;
    call.r(a1) = 0x11000000;
    call.r(a2) = 0x14000000;
}

// A constructor: {vtable 0x382318, a1, a2} at a0; returns a0.
TTA_ROUTINE(0x17dfc0, "fn_17dfc0", leaf, v0)
{
    const uint32_t p = call.w(a0);
    call.store<uint32_t>(p + 4, call.w(a1));
    call.store<uint32_t>(p + 8, call.w(a2));
    call.store<uint32_t>(p, 0x382318);
    call.r(v0) = call.r(a0);
}

// The word at 0x35D588.
TTA_ROUTINE(0x1a9360, "fn_1a9360", leaf, v0)
{
    call.ret(call.load<uint32_t>(0x35D588));
    // Left as the original leaves them.
    call.r(v1) = 0x360000;
}

// Returns its argument.
TTA_ROUTINE(0x148318, "fn_148318", leaf, v0)
{
    call.r(v0) = call.r(a0);
}

// (word +0 - word +0x10) / 8 (arithmetic shift): the count of 8-byte items between a base and a cursor.
TTA_ROUTINE(0x250f30, "fn_250f30", leaf, v0)
{
    const uint32_t base = call.load<uint32_t>(call.w(a0) + 0x10);
    const uint32_t cur = call.load<uint32_t>(call.w(a0));
    call.ret(static_cast<uint32_t>(static_cast<int32_t>(cur - base) >> 3));
    // Left as the original leaves them.
    call.r(v1) = Call::sx(base);
}

// True when the word at a0 is not negative, else whether the halfword at +4 is in [7, 13].
TTA_ROUTINE(0x151d90, "fn_151d90", leaf, v0)
{
    if (b1_sgn(Call::sx(call.load<uint32_t>(call.w(a0)))) >= 0)
    {
        call.ret(1);
        return;
    }
    call.r(a0) = call.load<uint16_t>(call.w(a0) + 4);
    call.ret(call.r(a0) >= 7 && call.r(a0) <= 13);
}

// Does nothing.
TTA_ROUTINE(0x245d80, "fn_245d80", leaf, none)
{
}

// In the record *0x36F870: +0x84 = +0x80 + +0x8C * 192000, +0x88 = 0.
TTA_ROUTINE(0x2188e0, "fn_2188e0", leaf, none)
{
    constexpr uint32_t kScale = 0x2EE00;
    call.r(a1) = Call::sx(call.load<uint32_t>(0x36F870));
    const uint32_t rec = call.w(a1);
    const uint32_t step = call.load<uint32_t>(rec + 0x8C);
    call.r(v1) = Call::sx(call.load<uint32_t>(rec + 0x80));
    call.mult(v0, step, kScale);
    call.store<uint32_t>(rec + 0x88, 0);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.store<uint32_t>(rec + 0x84, call.w(v1));
    // Left as the original leaves them.
    call.r(a0) = kScale;
}

// Does nothing.
TTA_ROUTINE(0x215610, "fn_215610", leaf, none)
{
}

// The byte at 0x3F5F67.
TTA_ROUTINE(0x20eab8, "fn_20eab8", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(0x3F5F67);
    // Left as the original leaves them.
    call.r(v1) = 0x3F0000;
}

// Whether any of the 0xF8-byte entries at 0x3F4644 (count at 0x3F4640) has a positive word at +0x14.
TTA_ROUTINE(0x1dd308, "fn_1dd308", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v1) = 0x3F0000;
        call.r(v0) = Call::sx(call.load<uint32_t>(0x3F4640));
        call.r(a0) = 0;
        if (b1_sgn(call.r(v0)) <= 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(v0) = 0x3F4644;
        call.r(a1) = Call::sx(call.load<uint32_t>(0x3F4640));
        call.r(v1) = 0x3F4658;
    }
    // 0x1dd328: the loop's head.
    for (;;)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
        const bool skip = b1_sgn(call.r(v0)) <= 0;
        call.r(a0) = Call::sx(call.w(a0) + 1);
        if (!skip)
        {
            call.r(v0) = 1;
            return;
        }
        call.r(v0) = b1_sgn(call.r(a0)) < b1_sgn(call.r(a1));
        call.r(v1) = Call::sx(call.w(v1) + 0xF8);
        if (call.r(v0) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        if (call.checkpoint(32, 0x1dd328))
            return;
    }
}
TTA_RESUMES(0x1dd308, 0x1dd328);

// Bit 2 of the word at 0x3EEF70 (a flag test).
TTA_ROUTINE(0x1c2960, "fn_1c2960", leaf, v0)
{
    call.ret((call.load<uint32_t>(0x3EEF70) >> 2) & 1);
    // Left as the original leaves them.
    call.r(v1) = 0x3F0000;
}

// Does nothing.
TTA_ROUTINE(0x1b75a8, "fn_1b75a8", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x1aabb0, "fn_1aabb0", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x17e368, "fn_17e368", leaf, none)
{
}

// The byte at 0x3A4BB0.
TTA_ROUTINE(0x15bef0, "fn_15bef0", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(0x3A4BB0);
    // Left as the original leaves them.
    call.r(v1) = 0x3A0000;
}

// Does nothing.
TTA_ROUTINE(0x144f48, "fn_144f48", leaf, none)
{
}

// The object itself when bit 30 of its flags (+0) is set, else the word at its +0x84.
TTA_ROUTINE(0x245e40, "fn_245e40", leaf, v0)
{
    const uint32_t flags = call.load<uint32_t>(call.w(a0));
    call.r(v1) = 0x40000000;
    if (flags & 0x40000000u)
        call.r(v0) = call.r(a0);
    else
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x84));
}

// Through the weak handle {object, id} at a0 + 0xC: false when the handle is stale, else whether the live object's word
// at +0x9C is positive (false for no object).
TTA_ROUTINE(0x17fcc0, "fn_17fcc0", leaf, v0)
{
    call.r(a1) = Call::sx(call.w(a0) + 0xC);
    if (call.r(a1) == 0)
        call.r(v0) = 1;
    else
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xC));
        if (call.r(v0) == 0)
            call.r(v0) = 1;
        else
        {
            call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x80));
            call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 4));
            call.r(v0) = call.r(v1) == call.r(v0) ? 1 : 0;
        }
    }
    call.r(v0) &= 0xFF;
    call.r(v1) = Call::sx(call.w(a0) + 0xC);
    if (call.r(v0) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = 0;
    if (call.r(v1) != 0)
    {
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xC));
        if (call.r(a0) != 0)
        {
            call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x80));
            call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
            call.r(v0) ^= call.r(v1);
            if (call.r(v0) != 0)
                call.r(a0) = 0;
            call.r(v0) = call.r(a0);
        }
    }
    if (call.r(v0) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x9C));
    call.r(v0) = 0 < b1_sgn(call.r(v0));
}
