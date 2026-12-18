// Small leaf routines, batch 2 (the next 35 by probe count). Not named yet where the subsystem is not understood:
// fn_ADDRESS. Each does exactly what the original does to memory and to every register it writes, temporaries
// included (the block after "Left as the original leaves them").
//
// Skipped: none.
#include "tta/decomp/routine.h"

namespace
{
    using tta::decomp::Call;
    constexpr int v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10;
    inline int64_t b2sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t b2sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t b2sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
}

// The index (0-3) of the word equal to a2 among +0xE8..+0xF4 of the record at +0xAA0 of the object a1 (when bit 27 of
// its +0x98 is set); the four-character codes 'tgil' 4, 'krad' 5, 'ntop' 6 instead; -1 otherwise.
TTA_ROUTINE(0x195e10, "fn_195e10", leaf, v0)
{
    constexpr uint64_t kKrad = 0x6B726164, kEnon = 0x656E6F6E, kNtop = 0x6E746F70, kTgil = 0x7467696C;
    call.r(a0) = ~0ull;
    call.r(v1) = 0;
    if (call.r(a1) != 0)
    {
        call.r(v0) = (call.load<uint32_t>(call.w(a1) + 0x98) >> 27) & 1;
        if (call.r(v0) != 0)
            call.r(v1) = call.r(a1);
    }
    if (call.r(v1) == 0)
    {
        call.r(v0) = ~0ull;
        return;
    }
    const uint64_t key = call.r(a2);
    if (key == kKrad)
    {
        call.r(a0) = 5;
        call.r(v0) = 5;
        return;
    }
    if (static_cast<int64_t>(kKrad) < b2sgn(key))
    {
        if (key == kNtop)
        {
            call.r(a0) = 6;
            call.r(v0) = 6;
            return;
        }
        if (key == kTgil)
        {
            call.r(a0) = 4;
            call.r(v0) = 4;
            return;
        }
    }
    else if (key == kEnon)
    {
        call.r(v0) = call.r(a0);
        return;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xAA0));
    const uint32_t table = call.w(v1);
    call.r(v0) = Call::sx(call.load<uint32_t>(table + 0xE8));
    if (call.r(v0) == key)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(table + 0xEC));
    if (call.r(v0) == key)
    {
        call.r(v0) = 1;
        return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(table + 0xF0));
    if (call.r(v0) == key)
    {
        call.r(v0) = 2;
        return;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(table + 0xF4));
    call.r(v0) = call.r(v1) == key ? 3 : call.r(a0);
}

// Compares two four-word keys at a0 and a1 (unsigned, first word first): -1, 0 or 1.
TTA_ROUTINE(0x139d60, "fn_139d60", leaf, v0)
{
    if (call.from == 0)
    {
        for (uint32_t off = 0; off < 0xC; off += 4)
        {
            call.r(a3) = Call::sx(call.load<uint32_t>(call.w(a0) + off));
            call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a1) + off));
            if (call.r(a2) < call.r(a3))
            {
                call.r(v0) = 1;
                return;
            }
            if (call.r(a3) < call.r(a2))
            {
                call.r(v0) = 1;
                if (off != 0 && call.checkpoint(32, 0x139d7c))
                    return;
                call.ret(0xFFFFFFFFu);
                return;
            }
        }
        const uint64_t x = Call::sx(call.load<uint32_t>(call.w(a0) + 0xC));
        const uint64_t y = Call::sx(call.load<uint32_t>(call.w(a1) + 0xC));
        call.r(a0) = x;
        call.r(v1) = x < y;
        if (y < x)
        {
            call.r(v0) = 1;
            return;
        }
        call.r(v0) = call.r(v1) ? ~0ull : 0;
        return;
    }
    // 0x139d7c: the "less" return.
    call.ret(0xFFFFFFFFu);
}
TTA_RESUMES(0x139d60, 0x139d7c);

// The address 0x50 past the record at +0x14 of the object's +0x30.
TTA_ROUTINE(0x1a3e68, "fn_1a3e68", leaf, v0)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x30));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x14));
    call.r(v0) = Call::sx(call.w(v0) + 0x50);
}

// The word at 0x3BAD18.
TTA_ROUTINE(0x117808, "fn_117808", leaf, v0)
{
    call.ret(call.load<uint32_t>(0x3BAD18));
    // Left as the original leaves them.
    call.r(v1) = 0x3C0000;
}

// The signed byte a0[a1] for a1 below 2, else 0.
TTA_ROUTINE(0x15c968, "fn_15c968", leaf, v0)
{
    call.r(v1) = Call::sx(call.w(a0) + call.w(a1));
    if (call.r(a1) < 2)
        call.r(v0) = b2sx8(call.load<uint8_t>(call.w(v1)));
    else
        call.r(v0) = 0;
}

// The word at +4 of a0: a getter.
TTA_ROUTINE(0x139f90, "fn_139f90", leaf, v0)
{
    call.ret(call.load<uint32_t>(call.w(a0) + 4));
}

// The byte at 0x3F5F66.
TTA_ROUTINE(0x20c900, "fn_20c900", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(0x3F5F66);
    // Left as the original leaves them.
    call.r(v1) = 0x3F0000;
}

// Resets a three-word record: its first word 25 when a1 is 1, else 0; the other two 0.
TTA_ROUTINE(0x18dfd8, "fn_18dfd8", leaf, none)
{
    const uint32_t p = call.w(a0);
    call.r(v0) = 1;
    call.store<uint32_t>(p, 0);
    if (call.r(a1) == 1)
    {
        call.r(v0) = 25;
        call.store<uint32_t>(p, 25);
    }
    call.store<uint32_t>(p + 8, 0);
    call.store<uint32_t>(p + 4, 0);
}

// The 0x28-byte entry (a0 & 0xFF) of the table at 0x3E9BB0 for indices 0 and 1, the table itself for 3, else null.
TTA_ROUTINE(0x1bd3e8, "fn_1bd3e8", leaf, v0)
{
    constexpr uint32_t kTable = 0x3E9BB0;
    call.r(a0) &= 0xFF;
    call.r(v0) = 3;
    call.r(a1) = call.r(a0);
    if (call.r(a0) == 3)
    {
        call.r(v0) = kTable;
        return;
    }
    call.r(v0) = call.r(a0) < 2;
    call.r(v1) = 0x28;
    if (!call.r(v0))
    {
        call.r(v0) = 0;
        return;
    }
    call.mult(v1, call.w(a1), call.w(v1));
    call.r(v0) = Call::sx(call.w(v1) + kTable);
}

// The address 0x10 past a0.
TTA_ROUTINE(0x1a3e98, "fn_1a3e98", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a0) + 0x10);
}

// A constructor: vtable 0x3823B8 at +0, the byte a2 at +4, the word a1 at +8; returns the object.
TTA_ROUTINE(0x17db98, "fn_17db98", leaf, v0)
{
    const uint32_t p = call.w(a0);
    call.store<uint8_t>(p + 4, static_cast<uint8_t>(call.w(a2)));
    call.store<uint32_t>(p + 8, call.w(a1));
    call.store<uint32_t>(p, 0x3823B8);
    call.r(v0) = call.r(a0);
}

// The word at 0x35FC84.
TTA_ROUTINE(0x1c22c8, "fn_1c22c8", leaf, v0)
{
    call.ret(call.load<uint32_t>(0x35FC84));
    // Left as the original leaves them.
    call.r(v1) = 0x360000;
}

// Sets the byte at +0x574 of a0 to a1.
TTA_ROUTINE(0x11e370, "fn_11e370", leaf, none)
{
    call.store<uint8_t>(call.w(a0) + 0x574, static_cast<uint8_t>(call.w(a1)));
}

// Does nothing.
TTA_ROUTINE(0x1218e0, "fn_1218e0", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x1d9040, "fn_1d9040", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x121848, "fn_121848", leaf, none)
{
}

// A string hash (Lua's): h = length; every step-th byte (step = length / 32 + 1) h ^= (h << 5) + (h >> 2) + byte.
TTA_ROUTINE(0x25a8d8, "fn_25a8d8", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v1) = Call::sx(call.w(a1) >> 5);
        call.r(t0) = call.r(a0);
        call.r(a3) = call.r(v1) | 1;
        call.r(v0) = call.r(a1) < call.r(a3);
        call.r(a2) = call.r(a1);
        if (call.r(v0))
        {
            call.r(v0) = call.r(a1);
            return;
        }
    }
    // 0x25a8f0: the loop's head.
    for (;;)
    {
        call.r(v1) = Call::sx(call.w(a1) >> 2);
        call.r(v0) = Call::sx(call.w(a1) << 5);
        call.r(a0) = call.load<uint8_t>(call.w(t0));
        call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
        call.r(a2) = Call::sx(call.w(a2) - call.w(a3));
        call.r(t0) = Call::sx(call.w(t0) + 1);
        call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
        call.r(v1) = call.r(a2) < call.r(a3);
        call.r(a1) = call.r(a1) ^ call.r(v0);
        if (call.r(v1))
            break;
        if (call.checkpoint(32, 0x25a8f0))
            return;
    }
    call.r(v0) = call.r(a1);
}
TTA_RESUMES(0x25a8d8, 0x25a8f0);

// The 0x50-byte entry of the table at 0x3D48C0 (count at +4, entries at +8) whose half at +4 is a0; null if none.
TTA_ROUTINE(0x168960, "fn_168960", leaf, v0)
{
    constexpr uint32_t kTable = 0x3D48C0;
    if (call.from == 0)
    {
        call.r(a1) = 0;
        call.r(v0) = kTable;
        call.r(a2) = Call::sx(call.load<uint32_t>(kTable + 4));
        call.r(v1) = Call::sx(call.load<uint32_t>(kTable + 8));
        if (b2sgn(call.r(a2)) <= 0)
        {
            call.r(v0) = 0;
            return;
        }
    }
    // 0x168978: the loop's head.
    for (;;)
    {
        call.r(v0) = b2sx16(call.load<uint16_t>(call.w(v1) + 4));
        call.r(a1) = Call::sx(call.w(a1) + 1);
        if (call.r(v0) == call.r(a0))
        {
            call.r(v0) = call.r(v1);
            return;
        }
        call.r(v0) = b2sgn(call.r(a1)) < b2sgn(call.r(a2));
        call.r(v1) = Call::sx(call.w(v1) + 0x50);
        if (!call.r(v0))
        {
            call.r(v0) = 0;
            return;
        }
        if (call.checkpoint(32, 0x168978))
            return;
    }
}
TTA_RESUMES(0x168960, 0x168978);

// A constructor: vtable 0x382338 at +0, the words a1 at +4 and a2 at +8; returns the object.
TTA_ROUTINE(0x17dea0, "fn_17dea0", leaf, v0)
{
    const uint32_t p = call.w(a0);
    call.store<uint32_t>(p + 4, call.w(a1));
    call.store<uint32_t>(p + 8, call.w(a2));
    call.store<uint32_t>(p, 0x382338);
    call.r(v0) = call.r(a0);
}

// Allocates a0 bytes from the buffer at 0x3D1280 (base +0x10, bank +0x20 << 14, used +0x1C, up to 0x4000) with a
// header {byte a1, byte a2, half a3}; null when full. Counts the calls at 0x377DC4.
TTA_ROUTINE(0x226e68, "fn_226e68", leaf, v0)
{
    constexpr uint32_t kPool = 0x3D1280, kCount = 0x377DC4;
    call.r(t2) = call.r(a0);
    call.r(t1) = kPool;
    call.r(a2) = Call::sx(call.w(a2) << 24);
    call.r(a0) = Call::sx(call.load<uint32_t>(kPool + 0x20));
    call.r(a3) = Call::sx(call.w(a3) << 16);
    call.r(t0) = Call::sx(call.load<uint32_t>(kPool + 0x1C));
    call.r(a2) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(a2)) >> 24));
    call.r(v0) = Call::sx(call.load<uint32_t>(kPool + 0x10));
    call.r(a0) = Call::sx(call.w(a0) << 14);
    call.r(v1) = Call::sx(call.w(t0) + call.w(t2));
    call.r(a3) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(a3)) >> 16));
    call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
    call.r(a1) &= 0xFF;
    call.r(v1) = call.r(v1) < 0x4001;
    call.r(t0) = Call::sx(call.w(v0) + call.w(t0));
    if (call.r(v1) != 0)
    {
        const uint32_t p = call.w(t0);
        call.store<uint8_t>(p, static_cast<uint8_t>(call.w(a1)));
        call.store<uint8_t>(p + 1, static_cast<uint8_t>(call.w(a2)));
        call.store<uint16_t>(p + 2, static_cast<uint16_t>(call.w(a3)));
        call.r(v0) = Call::sx(call.load<uint32_t>(kPool + 0x1C));
        call.r(v0) = Call::sx(call.w(v0) + call.w(t2));
        call.store<uint32_t>(kPool + 0x1C, call.w(v0));
    }
    else
        call.r(t0) = 0;
    call.r(a0) = 0x370000;
    call.r(v0) = call.r(t0);
    call.r(v1) = Call::sx(call.load<uint32_t>(kCount));
    call.r(v1) = Call::sx(call.w(v1) + 1);
    call.store<uint32_t>(kCount, call.w(v1));
}

// A pad test, when the byte at 0x3E9C31 is set: the buttons a1 of pad a0 (held +0x10, previous +0x12) by mode a2:
// 0 all held, 1 none held, 2 all newly pressed, 3 all newly released.
TTA_ROUTINE(0x1bd4e8, "fn_1bd4e8", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v0) = 0x3F0000;
        call.r(a1) &= 0xFFFF;
        call.r(v1) = call.load<uint8_t>(0x3E9C31);
        call.r(a2) &= 0xFF;
        if (call.r(v1) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        call.r(v0) = 1;
        if (call.r(a0) == 0)
        {
            call.r(v0) = 0;
            return;
        }
        const uint32_t pad = call.w(a0);
        if (call.r(a2) == 1)
        {
            call.r(v0) = ~static_cast<uint64_t>(call.load<uint16_t>(pad + 0x10));
            if (call.checkpoint(32, 0x1bd548))
                return;
            call.r(v0) &= call.r(a1);
        }
        else if (b2sgn(call.r(a2)) < 2)
        {
            if (call.r(a2) != 0)
            {
                call.r(v0) = 0;
                return;
            }
            call.r(v0) = call.load<uint16_t>(pad + 0x10);
            call.r(v0) &= call.r(a1);
        }
        else if (call.r(a2) == 2)
        {
            call.r(v1) = call.load<uint16_t>(pad + 0x12);
            call.r(v0) = call.load<uint16_t>(pad + 0x10);
            call.r(v1) = ~call.r(v1);
            call.r(v0) &= call.r(a1);
            call.r(v0) &= call.r(v1);
            if (call.checkpoint(32, 0x1bd54c))
                return;
        }
        else if (call.r(a2) == 3)
        {
            call.r(v1) = call.load<uint16_t>(pad + 0x10);
            call.r(a0) = call.load<uint16_t>(pad + 0x12);
            call.r(v1) = ~call.r(v1);
            call.r(v1) = call.r(a1) & call.r(v1);
            call.r(v1) &= call.r(a0);
            call.r(v0) = call.r(v1) == call.r(a1) ? 1 : 0;
            return;
        }
        else
        {
            call.r(v0) = 0;
            return;
        }
    }
    else if (call.from == 0x1bd548)
        call.r(v0) &= call.r(a1);
    // 0x1bd54c: the test.
    call.r(v0) = call.r(v0) == call.r(a1) ? 1 : 0;
}
TTA_RESUMES(0x1bd4e8, 0x1bd548, 0x1bd54c);

// True when the words at 0x3F4D18 and 0x3F65A4 are both 0.
TTA_ROUTINE(0x20c8d8, "fn_20c8d8", leaf, v0)
{
    call.r(v1) = 0x3F4A10;
    call.r(v0) = Call::sx(call.load<uint32_t>(0x3F4A10 + 0x308));
    call.r(a0) = 0;
    if (call.r(v0) == 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(0x3F4A10 + 0x1B94));
        call.r(v0) = call.r(v0) < 1;
        call.r(a0) = call.r(v0);
    }
    call.r(v0) = call.r(a0);
}

// Does nothing.
TTA_ROUTINE(0x245d78, "fn_245d78", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x2183e0, "fn_2183e0", leaf, none)
{
}

// Resets the draw state's (*0x36F850) packet cursor: +0x740 = 0, +0x2768 and +0x276C to the buffers of bank +0x744,
// the first word cleared, and +0x694 = +0x690 + bank * 0x5DC00 + (+0x740) * 16.
TTA_ROUTINE(0x213348, "fn_213348", leaf, none)
{
    call.r(a3) = 0x370000;
    call.r(a2) = 0x5DC00;
    call.r(a0) = Call::sx(call.load<uint32_t>(0x36F850));
    const uint32_t ds = call.w(a0);
    call.r(v0) = Call::sx(call.load<uint32_t>(ds + 0x744));
    call.store<uint32_t>(ds + 0x740, 0);
    call.r(v1) = Call::sx(call.w(v0) << 12);
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.r(v1) = Call::sx(call.w(v1) + 0x768);
    call.r(v0) = Call::sx(call.w(v0) + 0x760);
    call.r(v1) = Call::sx(ds + call.w(v1));
    call.r(v0) = Call::sx(ds + call.w(v0));
    call.store<uint32_t>(ds + 0x276C, call.w(v1));
    call.store<uint32_t>(ds + 0x2768, call.w(v0));
    call.store<uint32_t>(call.w(v0), 0);
    call.r(a1) = Call::sx(call.load<uint32_t>(0x36F850));
    const uint32_t ds2 = call.w(a1);
    call.r(a0) = Call::sx(call.load<uint32_t>(ds2 + 0x744));
    call.r(v1) = Call::sx(call.load<uint32_t>(ds2 + 0x690));
    call.mult(a0, call.w(a0), call.w(a2));
    call.r(v0) = Call::sx(call.load<uint32_t>(ds2 + 0x740));
    call.r(v0) = Call::sx(call.w(v0) << 4);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.store<uint32_t>(ds2 + 0x694, call.w(v1));
}

// 1 when the count at 0x3F65A4 is positive; else scans the 0x1540-byte records from 0x3F4A10 (one, as the counter
// runs) for one in state 1 whose +0x304 is set and below +0x308 - 4: that state, else 0.
TTA_ROUTINE(0x20d3c8, "fn_20d3c8", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(v1) = 0x3F4A10;
        call.r(v0) = Call::sx(call.load<uint32_t>(0x3F4A10 + 0x1B94));
        call.r(a2) = 0;
        if (!(b2sgn(call.r(v0)) <= 0))
        {
            call.r(v0) = 1;
            return;
        }
        call.r(a3) = 1;
        call.r(a1) = 0;
    }
    // 0x20d3f0: the loop's head.
    for (;;)
    {
        call.r(a0) = call.load<uint8_t>(call.w(v1) + 0x10);
        call.r(a1) = Call::sx(call.w(a1) - 1);
        if (call.r(a0) == call.r(a3))
        {
            call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x304));
            if (call.r(v0) != 0)
            {
                call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x308));
                call.r(v0) = Call::sx(call.w(v0) - 4);
                call.r(v0) = call.r(a0) < call.r(v0);
                if (call.r(v0) == 0)
                    call.r(a2) = call.r(a0);
            }
        }
        const bool more = b2sgn(call.r(a1)) >= 0;
        call.r(v1) = Call::sx(call.w(v1) + 0x1540);
        if (!more)
            break;
        if (call.checkpoint(32, 0x20d3f0))
            return;
    }
    call.r(v0) = call.r(a2);
}
TTA_RESUMES(0x20d3c8, 0x20d3f0);

// Clears the six words +0x24..+0x38 of the record at *0x36DAD8, then sets its +0x320 to its own +0x12C and copies
// +0x3C to +0x40.
TTA_ROUTINE(0x1d4210, "fn_1d4210", leaf, none)
{
    constexpr uint32_t kRecord = 0x36DAD8;
    if (call.from == 0)
    {
        call.r(a0) = 0x370000;
        call.r(v1) = 5;
        call.r(v0) = Call::sx(call.load<uint32_t>(kRecord));
        call.r(v0) = Call::sx(call.w(v0) + 0x38);
    }
    // 0x1d4220: the loop's head.
    for (;;)
    {
        call.store<uint32_t>(call.w(v0), 0);
        call.r(v1) = Call::sx(call.w(v1) - 1);
        const bool more = b2sgn(call.r(v1)) >= 0;
        call.r(v0) = Call::sx(call.w(v0) - 4);
        if (!more)
            break;
        if (call.checkpoint(32, 0x1d4220))
            return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) - 0x2528));
    const uint32_t rec = call.w(v0);
    call.r(a0) = Call::sx(call.load<uint32_t>(rec + 0x3C));
    call.r(v1) = Call::sx(rec + 0x12C);
    call.store<uint32_t>(rec + 0x320, call.w(v1));
    call.store<uint32_t>(rec + 0x40, call.w(a0));
}
TTA_RESUMES(0x1d4210, 0x1d4220);

// Stores the word at 0x3B5720 where the pointer at 0x35F688 points.
TTA_ROUTINE(0x1c1fb0, "fn_1c1fb0", leaf, none)
{
    call.r(v1) = 0x360000;
    call.r(a0) = 0x3B0000;
    call.r(a1) = Call::sx(call.load<uint32_t>(0x35F688));
    call.r(v0) = Call::sx(call.load<uint32_t>(0x3B5720));
    call.store<uint32_t>(call.w(a1), call.w(v0));
}

// Does nothing.
TTA_ROUTINE(0x1b75a0, "fn_1b75a0", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x1a5a90, "fn_1a5a90", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x16d0d8, "fn_16d0d8", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x158588, "fn_158588", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x119518, "fn_119518", leaf, none)
{
}

// The byte at 0x3EF87C.
TTA_ROUTINE(0x1c76d8, "fn_1c76d8", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(0x3EF87C);
    // Left as the original leaves them.
    call.r(v1) = 0x3F0000;
}

// Copies three words (a point) from a1 to a0 + 4.
TTA_ROUTINE(0x21e800, "fn_21e800", leaf, none)
{
    const uint32_t from = call.w(a1);
    call.r(v1) = Call::sx(call.load<uint32_t>(from));
    call.r(a2) = Call::sx(call.w(a0) + 4);
    const uint32_t to = call.w(a2);
    call.store<uint32_t>(call.w(a0) + 4, call.w(v1));
    call.r(v0) = Call::sx(call.load<uint32_t>(from + 4));
    call.store<uint32_t>(to + 4, call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(from + 8));
    call.store<uint32_t>(to + 8, call.w(v1));
}
