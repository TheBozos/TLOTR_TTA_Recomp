// Small leaf routines, batch 3. Not named yet where the subsystem is not understood: fn_ADDRESS. Each does exactly
// what the original does to memory and to every register it writes, temporaries included (the block after "Left as
// the original leaves them").
//
// Skipped (not expressible with the Call helpers):
//   0x271954  strlen over 128-bit MMI ops (pceqb, pcpyud, plzcw, prot3w, ldl/ldr)
#include "tta/decomp/routine.h"

namespace
{
    using tta::decomp::Call;
    constexpr int v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11;
    inline int64_t b3Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t b3Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t b3Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
}

// The byte at 0x3E9C08 + (signed byte) a0: a table lookup by a signed 8-bit index.
TTA_ROUTINE(0x1bd350, "fn_1bd350", leaf, v0)
{
    constexpr uint32_t kTable = 0x3E9C08;
    const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(call.w(a0) & 0xFF)));
    call.r(a0) = Call::sx(index + kTable);
    call.r(v0) = call.load<uint8_t>(call.w(a0));
}

// The byte at 0x3DFE80 + a0: a table lookup.
TTA_ROUTINE(0x1a79b0, "fn_1a79b0", leaf, v0)
{
    call.r(a0) = Call::sx(call.w(a0) + 0x3DFE80);
    call.r(v0) = call.load<uint8_t>(call.w(a0));
}

// The address 0x3A5578 (a global's).
TTA_ROUTINE(0x180e90, "fn_180e90", leaf, v0)
{
    call.r(v0) = 0x3A5578;
}

// Whether any byte a0..a1 (inclusive) of the flags at 0x3EF8C0 is set (the flags fn_1c9978 sets).
TTA_ROUTINE(0x1c9990, "fn_1c9990", leaf, v0)
{
    constexpr uint32_t kFlags = 0x3EF8C0;
    if (call.from == 0)
    {
        const bool empty = b3Sgn(call.r(a1)) < b3Sgn(call.r(a0));
        if (empty)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(a2) = kFlags;
        call.r(v0) = Call::sx(call.w(a0) + call.w(a2));
    }
    // 0x1c99a8: the loop's head.
    for (;;)
    {
        call.r(v1) = call.load<uint8_t>(call.w(v0));
        call.r(a0) = Call::sx(call.w(a0) + 1);
        if (call.r(v1) != 0)
        {
            call.r(v0) = 1;
            return;
        }
        const bool done = b3Sgn(call.r(a1)) < b3Sgn(call.r(a0));
        call.r(v0) = Call::sx(call.w(a0) + call.w(a2));
        if (done)
        {
            call.r(v0) = 0;
            return;
        }
        if (call.checkpoint(32, 0x1c99a8))
            return;
    }
}
TTA_RESUMES(0x1c9990, 0x1c99a8);

// The previous one (a1 - 1, wrapping below 0 by +4) of the 0x24-byte slots at a0 + 0x20, unless it is the slot the
// halfword at +0x1E names; null then, or when the slot's words +0 or +0x20 are zero.
TTA_ROUTINE(0x13f530, "fn_13f530", leaf, v0)
{
    const uint32_t object = call.w(a0);
    call.r(a1) = Call::sx(call.w(a1) - 1);
    call.r(a2) = 0;
    if (b3Sgn(call.r(a1)) < 0)
        call.r(a1) = Call::sx(call.w(a1) + 4);
    const uint64_t current = b3Sx16(call.load<uint16_t>(object + 0x1E));
    call.r(v0) = 0x24;
    if (call.r(a1) == current)
    {
        call.r(v0) = call.r(a2);
        return;
    }
    call.mult(v0, call.w(a1), 0x24);
    call.r(v0) = Call::sx(call.w(v0) + 0x20);
    call.r(a2) = Call::sx(object + call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a2)));
    if (call.r(v1) == 0)
        call.r(a2) = 0;
    else
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x20));
        if (call.r(v0) == 0)
            call.r(a2) = 0;
    }
    call.r(v0) = call.r(a2);
}

// The address 0x3A4970 (a global's: 0x3A4950 + 0x20).
TTA_ROUTINE(0x15c160, "fn_15c160", leaf, v0)
{
    call.r(v0) = 0x3A4970;
}

// The word at 0x35BD0C is zero.
TTA_ROUTINE(0x190e70, "fn_190e70", leaf, v0)
{
    const uint64_t value = Call::sx(call.load<uint32_t>(0x35BD0C));
    call.r(v0) = value < 1;
    // Left as the original leaves them.
    call.r(v1) = 0x360000;
}

// The word at +0x30 of a0 (a getter).
TTA_ROUTINE(0x1a3eb0, "fn_1a3eb0", leaf, v0)
{
    call.ret(call.load<uint32_t>(call.w(a0) + 0x30));
}

// Does nothing.
TTA_ROUTINE(0x1a7100, "fn_1a7100", leaf, none)
{
}

// Four words at a0 (cleared first), each the sum over six characters of the string a1 of (the byte table at 0x378898
// for the character) times (the weight table at 0x3789C0, one word per position): a hash of up to 24 characters. Stops
// at the string's end.
TTA_ROUTINE(0x1a0860, "fn_1a0860", leaf, none)
{
    bool inner = call.from == 0x1a0890;
    if (call.from == 0)
    {
        call.r(a3) = call.r(a0);
        call.r(v0) = 0x380000;
        call.r(v1) = 0x380000;
        call.store<uint32_t>(call.w(a3), 0);
        call.store<uint32_t>(call.w(a3) + 4, 0);
        call.r(t2) = 0x378898;
        call.store<uint32_t>(call.w(a3) + 8, 0);
        call.r(t3) = 0x3789C0;
        call.store<uint32_t>(call.w(a3) + 0xC, 0);
        call.r(t1) = 0;
    }
    // 0x1a0888: the outer loop's head.
    for (;;)
    {
        if (!inner)
        {
            call.r(t0) = 0;
            call.r(a2) = call.r(t3);
        }
        inner = false;
        // 0x1a0890: the inner loop's head.
        for (;;)
        {
            call.r(v0) = b3Sx8(call.load<uint8_t>(call.w(a1)));
            const bool end = call.r(v0) == 0;
            call.r(v0) = Call::sx(call.w(v0) + call.w(t2));
            if (end)
                return;
            call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a2)));
            call.r(v1) = call.load<uint8_t>(call.w(v0));
            call.r(t0) = Call::sx(call.w(t0) + 1);
            call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3)));
            call.r(a1) = Call::sx(call.w(a1) + 1);
            call.mult(v1, call.w(v1), call.w(a0));
            call.r(a2) = Call::sx(call.w(a2) + 4);
            call.r(a0) = b3Sgn(call.r(t0)) < 6;
            call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
            call.store<uint32_t>(call.w(a3), call.w(v0));
            if (call.r(a0) == 0)
                break;
            if (call.checkpoint(32, 0x1a0890))
                return;
        }
        call.r(t1) = Call::sx(call.w(t1) + 1);
        call.r(v0) = b3Sgn(call.r(t1)) < 4;
        call.r(a3) = Call::sx(call.w(a3) + 4);
        if (call.r(v0) == 0)
            return;
        if (call.checkpoint(32, 0x1a0888))
            return;
    }
}
TTA_RESUMES(0x1a0860, 0x1a0888, 0x1a0890);

// Whether any of the 16 0xF0-byte records at 0x3AF800 is in use (bit 0 of its first word) with bit 5 of its first
// doubleword set.
TTA_ROUTINE(0x1e0e48, "fn_1e0e48", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v1) = 0x3AF800;
        call.r(a0) = 0x3B0700;
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    }
    // 0x1e0e58: the loop's head.
    for (;;)
    {
        call.r(v0) &= 1;
        if (call.r(v0) != 0)
        {
            const uint64_t d = call.load<uint64_t>(call.w(v1));
            call.r(v0) = static_cast<uint64_t>(static_cast<int64_t>(d << 27) >> 32) & 1;
            call.r(v1) = Call::sx(call.w(v1) + 0xF0);
            if (call.r(v0) != 0)
            {
                call.r(v0) = 1;
                return;
            }
        }
        else
            call.r(v1) = Call::sx(call.w(v1) + 0xF0);
        call.r(v0) = call.r(v1) < call.r(a0);
        if (call.r(v0) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
        if (call.checkpoint(32, 0x1e0e58))
            return;
    }
}
TTA_RESUMES(0x1e0e48, 0x1e0e58);

// Returns 0.
TTA_ROUTINE(0x15be40, "fn_15be40", leaf, v0)
{
    call.r(v0) = 0;
}

// Returns 0.
TTA_ROUTINE(0x131460, "fn_131460", leaf, v0)
{
    call.r(v0) = 0;
}

// Resets a state: the word at 0x35DFA8 = a0, the words 0x35DFAC and 0x35DFB0 and the bytes 0x3E81A0 and 0x3E85A0
// cleared.
TTA_ROUTINE(0x1b0958, "fn_1b0958", leaf, none)
{
    call.store<uint32_t>(0x35DFA8, call.w(a0));
    call.store<uint32_t>(0x35DFAC, 0);
    call.store<uint8_t>(0x3E81A0, 0);
    call.store<uint32_t>(0x35DFB0, 0);
    call.store<uint8_t>(0x3E85A0, 0);
    // Left as the original leaves them.
    call.r(v0) = 0x360000;
    call.r(v1) = 0x360000;
    call.r(a1) = 0x3F0000;
    call.r(a2) = 0x360000;
    call.r(a3) = 0x3F0000;
}

// Does nothing.
TTA_ROUTINE(0x11d0e0, "fn_11d0e0", leaf, none)
{
}

// Compares the 128-bit keys (two doublewords, unsigned) at *a0 and *a1: -1, 0 or 1 (a sort's comparator).
TTA_ROUTINE(0x24b630, "fn_24b630", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(a2) = call.load<uint64_t>(call.w(v0));
    call.r(v1) = call.load<uint64_t>(call.w(a1));
    if (call.r(a2) != call.r(v1))
    {
        call.r(v1) = call.r(a2) < call.r(v1);
        call.r(a0) = call.r(v1) ? ~0ull : 1;
        call.r(v0) = call.r(a0);
        return;
    }
    call.r(a0) = call.load<uint64_t>(call.w(v0) + 8);
    call.r(a1) = call.load<uint64_t>(call.w(a1) + 8);
    const bool less = call.r(a0) < call.r(a1);
    call.r(v0) = call.r(a1) < call.r(a0);
    call.r(a0) = less ? ~0ull : call.r(v0);
    call.r(v0) = call.r(a0);
}

// When +0x468 and the record at +0x440 are both set: +0x468 = the record + (its word +4 with bits 0 and 2 cleared) / 2.
TTA_ROUTINE(0x24ec48, "fn_24ec48", leaf, none)
{
    const uint32_t object = call.w(a0);
    call.r(v0) = Call::sx(call.load<uint32_t>(object + 0x468));
    if (call.r(v0) == 0)
        return;
    call.r(a1) = Call::sx(call.load<uint32_t>(object + 0x440));
    if (call.r(a1) == 0)
        return;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 4));
    call.r(v1) = 0xFFFFFFFFFFFFFFFAull;
    call.r(v0) &= call.r(v1);
    call.r(v0) = Call::sx(call.w(v0) >> 1);
    call.r(v0) = Call::sx(call.w(a1) + call.w(v0));
    call.store<uint32_t>(object + 0x468, call.w(v0));
}

// Bit a1 of the word at +0xE24 of a0 (a flag test).
TTA_ROUTINE(0x11f280, "fn_11f280", leaf, v0)
{
    const uint32_t word = call.load<uint32_t>(call.w(a0) + 0xE24);
    call.r(v0) = (word >> (call.w(a1) & 31)) & 1;
}

// A weak handle {object, id} at a0 + 0x70: the object while its id (+0x80) still matches the handle's, else null.
TTA_ROUTINE(0x1e45f0, "fn_1e45f0", leaf, v0)
{
    call.r(v1) = Call::sx(call.w(a0) + 0x70);
    call.r(v0) = 0;
    if (call.r(v1) == 0)
        return;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x70));
    if (call.r(a0) == 0)
        return;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x80));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1) + 4));
    call.r(v0) ^= call.r(v1);
    if (call.r(v0) != 0)
        call.r(a0) = 0;
    call.r(v0) = call.r(a0);
}

// The address +0xC inside the record at +0x10 of a0; null for no record.
TTA_ROUTINE(0x1c45a0, "fn_1c45a0", leaf, v0)
{
    const uint64_t record = Call::sx(call.load<uint32_t>(call.w(a0) + 0x10));
    if (record == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = Call::sx(static_cast<uint32_t>(record) + 0xC);
}

// Copies the word at +0xC of a0 to 0x3D1298 and clears the word at 0x3D12A8.
TTA_ROUTINE(0x226b60, "fn_226b60", leaf, none)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xC));
    call.store<uint32_t>(0x3D1298, call.w(v1));
    call.store<uint32_t>(0x3D12A8, 0);
    // Left as the original leaves them.
    call.r(v0) = 0x3D1280;
}

// Does nothing.
TTA_ROUTINE(0x2251a8, "fn_2251a8", leaf, none)
{
}

// Selects entry a0 of the table at 0x3B5BE8 (index at +0, its buffer at +4 from entry +8, +0x10 from entry +0x14) and
// resets the buffer's head: doubleword +8 cleared, word +0 = 0x70000000, word +4 cleared.
TTA_ROUTINE(0x2160a0, "fn_2160a0", leaf, none)
{
    constexpr uint32_t kTable = 0x3B5BE8;
    call.r(a2) = 0x70000000;
    call.store<uint32_t>(kTable, call.w(a0));
    call.r(v0) = kTable;
    call.r(a0) = Call::sx(call.w(a0) << 2);
    call.r(v1) = Call::sx(call.w(v0) + call.w(a0));
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(v1) + 8));
    call.r(a0) = call.r(v1);
    call.store<uint32_t>(kTable + 4, call.w(a1));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x14));
    call.store<uint32_t>(kTable + 0x10, call.w(v1));
    call.store<uint64_t>(call.w(a1) + 8, 0);
    call.r(v1) = Call::sx(call.load<uint32_t>(kTable + 4));
    call.store<uint32_t>(call.w(v1), call.w(a2));
    call.r(a0) = Call::sx(call.load<uint32_t>(kTable + 4));
    call.store<uint32_t>(call.w(a0) + 4, 0);
}

// Does nothing.
TTA_ROUTINE(0x2126a0, "fn_2126a0", leaf, none)
{
}

// The address 0x3B5170 (a global's).
TTA_ROUTINE(0x209778, "fn_209778", leaf, v0)
{
    call.r(v0) = 0x3B5170;
}

// Does nothing.
TTA_ROUTINE(0x1c3898, "fn_1c3898", leaf, none)
{
}

// Clears the first word of each of 34 0x10-byte entries (0x35F66C down to 0x35F45C), then the word at 0x35F670 =
// 0x3E9C70.
TTA_ROUTINE(0x1c1488, "fn_1c1488", leaf, none)
{
    if (call.from == 0)
    {
        call.r(v1) = 0x21;
        call.r(v0) = 0x35F66C;
    }
    // 0x1c1498: the loop's head.
    for (;;)
    {
        call.store<uint32_t>(call.w(v0), 0);
        call.r(v1) = Call::sx(call.w(v1) - 1);
        const bool more = b3Sgn(call.r(v1)) >= 0;
        call.r(v0) = Call::sx(call.w(v0) - 0x10);
        if (!more)
            break;
        if (call.checkpoint(32, 0x1c1498))
            return;
    }
    call.r(v0) = 0x3E9C70;
    call.r(v1) = 0x360000;
    call.store<uint32_t>(0x35F670, 0x3E9C70);
}
TTA_RESUMES(0x1c1488, 0x1c1498);

// Does nothing.
TTA_ROUTINE(0x1b6ea8, "fn_1b6ea8", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x1a0540, "fn_1a0540", leaf, none)
{
}

// Returns 0.
TTA_ROUTINE(0x15e1a8, "fn_15e1a8", leaf, v0)
{
    call.r(v0) = 0;
}

// Whether the key at a1 (word +0, halfword +4) differs from a0's (word +0x2DF0, halfword +0x50): 1 differs, 0 same.
TTA_ROUTINE(0x151d60, "fn_151d60", leaf, v0)
{
    call.r(a2) = call.r(a0);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x2DF0));
    if (call.r(v1) != call.r(v0))
    {
        call.r(v0) = 1;
        return;
    }
    call.r(a0) = call.load<uint16_t>(call.w(a1) + 4);
    call.r(v1) = call.load<uint16_t>(call.w(a2) + 0x50);
    call.r(v0) = call.r(a0) == call.r(v1) ? 0 : 1;
}

// Copies the 12 bytes at a0 + 0x40 (a point) to a1.
TTA_ROUTINE(0x14faa0, "fn_14faa0", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x48));
    call.r(v1) = call.load<uint64_t>(call.w(a0) + 0x40);
    call.store<uint32_t>(call.w(a1) + 8, call.w(v0));
    call.store<uint64_t>(call.w(a1), call.r(v1));
}

// The address 0x3A4900 (a global's).
TTA_ROUTINE(0x15e608, "fn_15e608", leaf, v0)
{
    call.r(v0) = 0x3A4900;
}

// Returns 1.
TTA_ROUTINE(0x160f58, "fn_160f58", leaf, v0)
{
    call.r(v0) = 1;
}
