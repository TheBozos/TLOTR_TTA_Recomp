// Small leaf routines, the most called ones first (decomp/README.md, "Next": the probe counts). Not named yet where
// the subsystem is not understood: fn_ADDRESS. Each does exactly what the original does to memory and to every
// register it writes, temporaries included (the block after "Left as the original leaves them").
#include "tta/decomp/routine.h"
#include "tta/decomp/ps2float.h"

namespace
{
    using tta::decomp::Call;
    constexpr int v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, at = 1;
}

// (a0 & the high half of the word at 0x3BAD2C) != 0: a flag test against a mask kept in its upper 16 bits.
TTA_ROUTINE(0x117828, "fn_117828", leaf, v0)
{
    const uint64_t mask = Call::sx(call.load<uint32_t>(0x3BAD2C)) & 0xFFFFFFFFFFFF0000ull;
    const uint64_t hit = call.r(a0) & mask;
    call.ret(hit != 0);
    // Left as the original leaves them.
    call.r(v1) = mask;
    call.r(a1) = 0xFFFFFFFFFFFF0000ull;
}

// An object's state word (+0x174) is 2; false for no object.
TTA_ROUTINE(0x125f88, "fn_125f88", leaf, v0)
{
    if (call.r(a0) == 0)
    {
        call.ret(0);
        return;
    }
    call.ret(call.load<uint32_t>(call.w(a0) + 0x174) == 2);
}

// Returns its argument.
TTA_ROUTINE(0x139f98, "fn_139f98", leaf, v0)
{
    call.r(v0) = call.r(a0);
}

// The float at +0x4C0 of an object, times 59.94 (0x426FC28F: the NTSC field rate).
TTA_ROUTINE(0x13ec98, "fn_13ec98", leaf, f0)
{
    const uint32_t value = call.load<uint32_t>(call.w(a0) + 0x4C0);
    constexpr uint32_t kFieldRate = 0x426FC28Fu;
    uint32_t flags = 0;
    call.retBits(bozo::ps2f::mul(value, kFieldRate, flags));
    // Left as the original leaves them.
    call.fbits(1) = value;
    call.r(at) = kFieldRate;
}

// Copies four words (a vector) from a0 to a1, through f0 and f1.
TTA_ROUTINE(0x157450, "fn_157450", leaf, none)
{
    const uint32_t from = call.w(a0), to = call.w(a1);
    uint32_t w[4];
    for (int i = 0; i < 4; ++i)
        w[i] = call.load<uint32_t>(from + 4 * i);
    for (int i = 0; i < 4; ++i)
        call.store<uint32_t>(to + 4 * i, w[i]);
    // Left as the original leaves them.
    call.fbits(0) = w[2];
    call.fbits(1) = w[3];
}

// Copies a vector (four words) from a0 to the quadword at a1, through a stack slot and v0.
TTA_ROUTINE(0x157498, "fn_157498", leaf, none)
{
    const uint32_t from = call.w(a0), sp = call.sp() - 16;
    uint32_t w[4];
    for (int i = 0; i < 4; ++i)
        w[i] = call.load<uint32_t>(from + 4 * i);
    for (int i = 0; i < 4; ++i)
        call.store<uint32_t>(sp + 4 * i, w[i]);
    tta::decomp::sq(call.ram, call.w(a1), w);
    // Left as the original leaves them.
    call.leaveQuad(v0, w);
    for (int i = 0; i < 4; ++i)
        call.fbits(i) = w[i];
}

// Copies three words (a point) from a0 to the quadword at a1, w = 0, through a stack slot and v0.
TTA_ROUTINE(0x1574d0, "fn_1574d0", leaf, none)
{
    const uint32_t from = call.w(a0), sp = call.sp() - 16;
    const uint32_t w[4] = {call.load<uint32_t>(from), call.load<uint32_t>(from + 4), call.load<uint32_t>(from + 8), 0};
    for (int i = 0; i < 4; ++i)
        call.store<uint32_t>(sp + 4 * i, w[i]);
    tta::decomp::sq(call.ram, call.w(a1), w);
    // Left as the original leaves them.
    call.leaveQuad(v0, w);
    for (int i = 0; i < 3; ++i)
        call.fbits(i) = w[i];
}

// The entry of the table at 0x3D4698 (count at +4, 0xC4-byte entries at +8) whose first word is a0; null if none.
TTA_ROUTINE(0x166050, "fn_166050", leaf, v0)
{
    constexpr uint32_t kTable = 0x3D4698, kStride = 0xC4;
    if (call.from == 0)
    {
        call.r(a1) = 0;
        call.r(a2) = Call::sx(call.load<uint32_t>(kTable + 4));
        call.r(v1) = Call::sx(call.load<uint32_t>(kTable + 8));
        if (static_cast<int64_t>(call.r(a2)) <= 0)
        {
            call.ret(0);
            return;
        }
    }
    // 0x166068: the loop's head (its back edge has the original's checkpoint).
    for (;;)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
        call.r(a1) = Call::sx(call.w(a1) + 1);
        if (call.r(v0) == call.r(a0))
        {
            call.r(v0) = call.r(v1);
            return;
        }
        call.r(v0) = static_cast<int64_t>(call.r(a1)) < static_cast<int64_t>(call.r(a2));
        call.r(v1) = Call::sx(call.w(v1) + kStride);
        if (!call.r(v0))
        {
            call.ret(0);
            return;
        }
        if (call.checkpoint(32, 0x166068))
            return;
    }
}
TTA_RESUMES(0x166050, 0x166068);

// The index in [a1, a2) of the 0x20-byte entry (from a0 + 0xB9C) whose word at +8 is a3; -1 if none.
TTA_ROUTINE(0x193110, "fn_193110", leaf, v0)
{
    if (call.from == 0)
    {
        const bool any = static_cast<int64_t>(call.r(a1)) < static_cast<int64_t>(call.r(a2));
        call.r(v0) = Call::sx(call.w(a1) << 5);
        if (!any)
        {
            call.ret(0xFFFFFFFFu);
            return;
        }
        call.r(v0) = Call::sx(call.w(v0) + 0xB9C);
        call.r(a0) = Call::sx(call.w(v0) + call.w(a0));
    }
    // 0x193128: the loop's head.
    for (;;)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
        if (call.r(a3) == call.r(v0))
        {
            call.r(v0) = call.r(a1);
            return;
        }
        call.r(a1) = Call::sx(call.w(a1) + 1);
        call.r(v0) = static_cast<int64_t>(call.r(a1)) < static_cast<int64_t>(call.r(a2));
        call.r(a0) = Call::sx(call.w(a0) + 0x20);
        if (!call.r(v0))
        {
            call.ret(0xFFFFFFFFu);
            return;
        }
        if (call.checkpoint(32, 0x193128))
            return;
    }
}
TTA_RESUMES(0x193110, 0x193128);

// The first word of entry a0 of the 0x1C-byte table at 0x3DFF00.
TTA_ROUTINE(0x1aacb8, "fn_1aacb8", leaf, v0)
{
    constexpr uint32_t kTable = 0x3DFF00, kStride = 0x1C;
    call.mult(a0, call.w(a0), kStride);
    call.r(a0) = Call::sx(call.w(a0) + kTable);
    call.ret(call.load<uint32_t>(call.w(a0)));
    // Left as the original leaves them.
    call.r(v1) = kStride;
}

// The word at +4 of entry a0 of the same table when its byte at +8 is set, else 0.
TTA_ROUTINE(0x1aacd8, "fn_1aacd8", leaf, v0)
{
    constexpr uint32_t kTable = 0x3DFF00, kStride = 0x1C;
    call.mult(a0, call.w(a0), kStride);
    call.r(a0) = Call::sx(call.w(a0) + kTable);
    call.r(v1) = call.load<uint8_t>(call.w(a0) + 8);
    call.ret(call.r(v1) ? call.load<uint32_t>(call.w(a0) + 4) : 0);
}

// a0 <= a1 < the word at a0 + 4 (unsigned): an address inside a block whose end is at +4.
TTA_ROUTINE(0x1ba6f8, "fn_1ba6f8", leaf, v0)
{
    if (call.r(a1) < call.r(a0))
    {
        call.r(v1) = 0;
        call.r(v0) = 0;
        return;
    }
    const uint64_t end = Call::sx(call.load<uint32_t>(call.w(a0) + 4));
    call.r(v1) = call.r(a1) < end;
    call.r(v0) = call.r(v1);
}

// The float at 0x35FCD8.
TTA_ROUTINE(0x1c4240, "fn_1c4240", leaf, f0)
{
    call.retBits(call.load<uint32_t>(0x35FCD8));
    // Left as the original leaves them.
    call.r(v0) = 0x360000;
}

// Does nothing.
TTA_ROUTINE(0x1c8450, "fn_1c8450", leaf, none)
{
}

// Sets byte a0 of the flags at 0x3EF8C0.
TTA_ROUTINE(0x1c9978, "fn_1c9978", leaf, none)
{
    call.r(a0) = Call::sx(call.w(a0) + 0x3EF8C0);
    call.store<uint8_t>(call.w(a0), 1);
    // Left as the original leaves them.
    call.r(v0) = 0x3EF8C0;
    call.r(v1) = 1;
}

// Sets two words of the draw state (*0x36F850: +0x2770 the 15-bit value a1, its bit 15 set when a0 is; +0x2774 a2)
// and bit 34 of its doubleword at +0x730.
TTA_ROUTINE(0x2132e8, "fn_2132e8", leaf, none)
{
    const uint32_t ds = call.load<uint32_t>(0x36F850);
    const uint64_t value = call.r(a1) & 0x7FFF;
    const uint64_t bit = 0x8000ull << 19;
    const uint64_t flags = call.load<uint64_t>(ds + 0x730) | bit;
    const uint64_t stored = call.r(a0) == 0 ? value : (value | 0x8000);
    call.store<uint32_t>(ds + 0x2774, call.w(a2));
    call.store<uint32_t>(ds + 0x2770, static_cast<uint32_t>(stored));
    call.store<uint64_t>(ds + 0x730, flags);
    // Left as the original leaves them.
    call.r(a1) = value;
    call.r(a3) = Call::sx(ds);
    call.r(t0) = bit;
    call.r(v0) = stored;
    call.r(v1) = flags;
}

// The word at 0x3B5BF8.
TTA_ROUTINE(0x216308, "fn_216308", leaf, v0)
{
    call.ret(call.load<uint32_t>(0x3B5BF8));
    // Left as the original leaves them.
    call.r(v1) = 0x3B0000;
}

// Clears the word at 0x3779F4; returns its argument.
TTA_ROUTINE(0x21d1a0, "fn_21d1a0", leaf, v0)
{
    call.store<uint32_t>(0x3779F4, 0);
    call.r(v0) = call.r(a0);
    // Left as the original leaves them.
    call.r(v1) = 0x370000;
}

// ---- Batch 2 -------------------------------------------------------------------------------------------------------

namespace
{
    constexpr int t1 = 9;
    inline int64_t sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
}

// A binary search of a sorted key table (+0x28, count at +8) for a1; the record a0 + 0x2C + index * (+0x10), or null.
TTA_ROUTINE(0x164808, "fn_164808", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(t0) = call.r(a0);
        call.r(a2) = Call::sx(call.load<uint32_t>(call.w(t0) + 8));
        call.r(a3) = 0;
        if (sgn(call.r(a2)) <= 0)
            goto found;
        call.r(t1) = Call::sx(call.load<uint32_t>(call.w(t0) + 0x28));
        call.r(v0) = Call::sx(call.w(a3) + call.w(a2));
    }
    // 0x164820: the loop's head.
    for (;;)
    {
        call.r(a0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 1));
        call.r(v1) = Call::sx(Call::sx(call.w(a0) << 2) + call.w(t1));
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
        call.r(v0) = sgn(call.r(v0)) < sgn(call.r(a1));
        if (call.r(v0))
            call.r(a3) = Call::sx(call.w(a0) + 1);
        else
            call.r(a2) = call.r(a0);
        const bool more = sgn(call.r(a3)) < sgn(call.r(a2));
        call.r(v0) = Call::sx(call.w(a3) + call.w(a2));
        if (!more)
            break;
        if (call.checkpoint(32, 0x164820))
            return;
    }
found:
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t0) + 0x28));
    call.r(v1) = Call::sx(Call::sx(call.w(a3) << 2) + call.w(v0));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    if (call.r(a1) != call.r(a0))
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t0) + 0x10));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(t0) + 0x2C));
    call.mult(v0, call.w(v0), call.w(a3));
    call.r(v0) = Call::sx(call.w(v1) + call.w(v0));
}
TTA_RESUMES(0x164808, 0x164820);

// A weak handle {object, id}: the object while its id (+0x80) still matches; a stale handle is cleared, null returned.
TTA_ROUTINE(0x176398, "fn_176398", leaf, v0)
{
    const uint32_t handle = call.w(a1);
    uint64_t object = 0;
    if (handle)
    {
        object = Call::sx(call.load<uint32_t>(handle));
        if (object)
        {
            call.r(v1) = Call::sx(call.load<uint32_t>(static_cast<uint32_t>(object) + 0x80));
            if (call.r(v1) != Call::sx(call.load<uint32_t>(handle + 4)))
            {
                call.store<uint32_t>(handle, 0);
                object = 0;
            }
        }
    }
    call.r(a0) = object;
    call.r(v0) = object;
}

// Element a1 of an array (count at +0, stride at +4, data at +0x10); null out of range, or when a2 is set and the
// element's word at +0x40 is -1 (a free slot).
TTA_ROUTINE(0x179a80, "fn_179a80", leaf, v0)
{
    const uint32_t array = call.w(a0);
    if (sgn(call.r(a1)) < 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(array));
    if (!(sgn(call.r(a1)) < sgn(call.r(v0))))
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(array + 4));
    call.r(v1) = Call::sx(call.load<uint32_t>(array + 0x10));
    call.mult(v0, call.w(a1), call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    if (call.r(v1) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    if (call.r(a2) != 0)
    {
        call.r(v0) = ~Call::sx(call.load<uint32_t>(call.w(v1) + 0x40));
        if (call.r(v0) == 0)
            return;
    }
    call.r(v0) = call.r(v1);
}

// The record of slot a1 (0x20-byte slots from a0 + 0xB9C, count at +8): entry (slot's word) of the 0x1EC-byte records
// at a0 + 0x14 (count at +4); null when either index is out of range.
TTA_ROUTINE(0x192ea0, "fn_192ea0", leaf, v0)
{
    call.r(a2) = call.r(a0);
    const uint32_t base = call.w(a2);
    call.r(v0) = 0;
    if (sgn(call.r(a1)) >= 0)
        call.r(v0) = sgn(call.r(a1)) < sgn(Call::sx(call.load<uint32_t>(base + 8)));
    call.r(v0) &= 0xFF;
    call.r(v1) = Call::sx(call.w(a1) << 5);
    if (call.r(v0) == 0)
        return;
    call.r(v0) = Call::sx(call.w(v1) + base);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v0) + 0xB9C));
    call.r(a1) = 0;
    if (sgn(call.r(a0)) >= 0)
    {
        call.r(v0) = sgn(call.r(a0)) < sgn(Call::sx(call.load<uint32_t>(base + 4)));
        call.r(a1) = call.r(v0);
    }
    call.r(v0) = call.r(a1) & 0xFF;
    call.r(v1) = Call::sx(call.w(v1) + base);
    if (call.r(v0) == 0)
        return;
    call.r(a0) = 0x1EC;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xB9C));
    call.mult(v0, call.w(v0), 0x1EC);
    call.r(v0) = Call::sx(base + Call::sx(call.w(v0) + 0x14));
}

// The body of the object at +0x1C by its kind (+0x10): kind 0 at +0x20, kinds 1 and 2 at +0x70, else null.
TTA_ROUTINE(0x1b6078, "fn_1b6078", leaf, v0)
{
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x1C));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x10));
    const int64_t kind = sgn(call.r(v1));
    if (kind == 1 || kind == 2)
        call.r(v0) = Call::sx(call.w(a0) + 0x70);
    else if (kind == 0)
        call.r(v0) = Call::sx(call.w(a0) + 0x20);
    else
        call.r(v0) = 0;
}

// The game's random numbers: a lagged Fibonacci generator over 20 words at 0x3E96B8, its index at 0x3E9708.
// table[i - 1] += table[i + 2] (both mod 20); the index steps back. Returns the new word.
TTA_ROUTINE(0x1ba9c8, "fn_1ba9c8", leaf, v0)
{
    constexpr uint32_t kIndex = 0x3E9708, kTable = 0x3E96B8;
    const uint32_t index = call.load<uint32_t>(kIndex);
    uint32_t to = index - 1, from = index + 2;
    if (static_cast<int32_t>(to) < 0)
        to = 19;
    else if (!(static_cast<int32_t>(from) < 20))
        from = index - 18;
    const uint32_t fromWord = call.load<uint32_t>(kTable + from * 4);
    const uint32_t sum = call.load<uint32_t>(kTable + to * 4) + fromWord;
    call.store<uint32_t>(kIndex, to);
    call.store<uint32_t>(kTable + to * 4, sum);
    call.r(v0) = Call::sx(sum);
    // Left as the original leaves them.
    call.r(v1) = kTable;
    call.r(a0) = Call::sx(kTable + to * 4);
    call.r(a1) = Call::sx(fromWord);
    call.r(a2) = Call::sx(to);
    call.r(a3) = 0x3F0000;
}

// The word after the entry of kind 3 in an object's list (object +0x14 -> +0x10 -> +0x30: count at +0x20, entries at
// +0x24), the count - 1 into *a1; 0 and *a1 = 0 when there is none.
TTA_ROUTINE(0x21a6b0, "fn_21a6b0", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x14));
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x10));
        call.r(a3) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x30));
        call.r(a0) = 0;
        if (call.r(a3) == 0)
            goto none;
        call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x20));
        call.r(t0) = call.r(a2);
        if (sgn(call.r(a2)) <= 0)
            goto none;
        call.r(t1) = 3;
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x24));
    }
    // 0x21a6d8: the loop's head.
    for (;;)
    {
        call.r(v1) = Call::sx(Call::sx(call.w(a0) << 2) + call.w(v0));
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1)));
        call.r(v0) = call.load<uint8_t>(call.w(v1));
        const bool other = call.r(v0) != call.r(t1);
        call.r(a0) = Call::sx(call.w(a0) + 1);
        if (!other)
        {
            call.r(v0) = Call::sx(call.w(a2) - 1);
            call.store<uint32_t>(call.w(a1), call.w(v0));
            call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
            return;
        }
        call.r(a2) = call.r(t0);
        call.r(v0) = sgn(call.r(a0)) < sgn(call.r(a2));
        if (!call.r(v0))
            break;
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x24));
        if (call.checkpoint(32, 0x21a6d8))
            return;
    }
none:
    call.store<uint32_t>(call.w(a1), 0);
    call.r(v0) = 0;
}
TTA_RESUMES(0x21a6b0, 0x21a6d8);

// A VU1 packet's head at a0: a DMA tag (count 0, id 3 in its top byte... 0x60) then VIF codes MSCAL 0x32 and FLUSH.
// Returns the address after it. (A VIF packet for the game's VU1 program: it reaches no GS register itself.)
TTA_ROUTINE(0x21d898, "fn_21d898", leaf, v0)
{
    const uint32_t p = call.w(a0);
    call.store<uint8_t>(p + 3, 0x60);
    call.store<uint32_t>(p + 8, 0x14000032);
    call.store<uint32_t>(p + 0xC, 0x11000000);
    call.store<uint16_t>(p, 0);
    call.store<uint8_t>(p + 2, 0);
    call.store<uint32_t>(p + 4, 0);
    call.r(v0) = Call::sx(p + 0x10);
    // Left as the original leaves them.
    call.r(v1) = 0x14000032;
    call.r(a1) = 0x11000000;
    call.r(a2) = 0x14000000;
}

// Sets bit 15 of the doubleword at (*0x377E58)+0x30 when either word +0x18 or +0x1C of that record is set.
TTA_ROUTINE(0x228eb0, "fn_228eb0", leaf, none)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(0x377E58));
    const uint32_t rec = call.w(v1);
    call.r(a0) = 0;
    call.r(v0) = Call::sx(call.load<uint32_t>(rec + 0x18));
    if (call.r(v0) == 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(rec + 0x1C));
        if (call.r(v0) == 0)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(a0) = Call::sx(call.load<uint32_t>(rec + 0x30));
    call.r(v1) = 0x8000;
    call.r(v0) = call.load<uint64_t>(call.w(a0)) | 0x8000;
    call.store<uint64_t>(call.w(a0), call.r(v0));
}

// Scans a tagged byte string (the object's +8) for tag a1 (tags below 13, each followed by one byte); returns the
// string's address plus that byte, or 0.
TTA_ROUTINE(0x248038, "fn_248038", leaf, v0)
{
    if (call.from == 0)
    {
        if (call.r(a0) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
        call.r(v1) = call.r(a0);
        if (call.r(a0) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(a2) = call.load<uint8_t>(call.w(v1));
        goto test;
    }
    // 0x248058: the loop's head.
    for (;;)
    {
        if (call.r(a2) == call.r(a1))
        {
            call.r(v0) = call.load<uint8_t>(call.w(v1));
            call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
            return;
        }
        call.r(v1) = Call::sx(call.w(v1) + 1);
        call.r(a2) = call.load<uint8_t>(call.w(v1));
    test:
        call.r(v0) = call.r(a2) < 13;
        call.r(v1) = Call::sx(call.w(v1) + 1);
        if (!call.r(v0))
            return;
        if (call.checkpoint(32, 0x248058))
            return;
    }
}
TTA_RESUMES(0x248038, 0x248058);

// Sets bit 13 of an object's flags (+0) when its target (+0x18) changed id (+0x80 against +0xD4), or when the target's
// +0x74 record is of kind 1 and its owner (+4) has nothing at +0xE0. Only when +0x8C is set.
TTA_ROUTINE(0x24cff0, "fn_24cff0", leaf, none)
{
    const uint32_t object = call.w(a0);
    call.r(a1) = Call::sx(call.load<uint32_t>(object + 0x18));
    if (call.r(a1) == 0)
        return;
    call.r(v0) = Call::sx(call.load<uint32_t>(object + 0x8C));
    if (call.r(v0) == 0)
        return;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x80));
    call.r(v0) = Call::sx(call.load<uint32_t>(object + 0xD4));
    if (call.r(v1) == call.r(v0))
    {
        call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x74));
        call.r(v0) = 1;
        if (call.r(a1) == 0)
            return;
        call.r(v1) = sx8(call.load<uint8_t>(call.w(a1)));
        if (call.r(v1) != 1)
            return;
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 4));
        if (call.r(v0) == 0)
            call.r(v0) = 0;
        else
            call.r(v0) = call.load<uint32_t>(call.w(v0) + 0xE0) != 0;
        if (call.r(v0) != 0)
            return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(object)) | 0x2000;
    call.store<uint32_t>(object, call.w(v0));
}
