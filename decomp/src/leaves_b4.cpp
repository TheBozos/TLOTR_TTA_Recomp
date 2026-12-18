// Small leaf routines, batch 4 (decomp/README.md, "Next"). Same rules as leaves.cpp: each does exactly what the
// original does to memory and to every register it writes, temporaries included.
//
// Skipped: none.
#include "tta/decomp/routine.h"

namespace
{
    using tta::decomp::Call;
    constexpr int v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11;
    inline int64_t b4Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t b4Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
}

// Allocates a 0x14-byte node {a0, a1, next, key a3, byte t0} from the bump pointer at 0x35F670 (limit 0x3EEC70) and
// links it into list a2 (16-byte heads at 0x35F450: +0 the list's mode byte, +0xC its first node): mode 0 at the
// front, mode 2 sorted by descending key, any other mode by ascending key. Nothing when the pool is full.
TTA_ROUTINE(0x1c1200, "fn_1c1200", leaf, none)
{
    if (call.from == 0x1c12a0)
        goto descending;
    if (call.from == 0x1c12c8)
        goto ascending;
    call.r(v1) = 0x360000;
    call.r(t1) = Call::sx(call.load<uint32_t>(0x35F670));
    call.r(t2) = 0x360000;
    call.r(a2) &= 0xFF;
    call.r(v0) = call.r(t1) < 0x3EEC70ull;
    call.r(t0) &= 0xFF;
    if (call.r(v0) == 0)
        return;
    call.r(v1) = 0x360000;
    call.r(v0) = Call::sx(call.w(a2) << 4);
    call.store<uint8_t>(call.w(t1) + 0x10, static_cast<uint8_t>(call.w(t0)));
    call.r(t3) = 0x360000;
    call.r(v1) = 0x35F450;
    call.store<uint32_t>(call.w(t1), call.w(a0));
    call.store<uint32_t>(call.w(t1) + 4, call.w(a1));
    call.r(t0) = call.r(v0);
    call.store<uint32_t>(call.w(t1) + 0xC, call.w(a3));
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(a2) = b4Sx8(call.load<uint8_t>(call.w(v0)));
    if (call.r(a2) == 0)
    {
        call.r(v0) = Call::sx(call.w(v1) + 0xC);
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t2) + 0xFFFFF670u));
        call.r(v0) = Call::sx(call.w(t0) + call.w(v0));
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0)));
        call.store<uint32_t>(call.w(a0) + 8, call.w(v1));
        call.store<uint32_t>(call.w(v0), call.w(a0));
        goto bump;
    }
    call.r(v1) = Call::sx(call.w(v1) + call.w(t0));
    call.r(a1) = 0;
    call.r(v0) = 2;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xC));
    if (call.r(a2) != call.r(v0))
        goto ascendingTest;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t2) + 0xFFFFF670u));
    if (call.r(v1) == 0)
        goto link;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xC));
    call.r(v0) = b4Sgn(call.r(a3)) < b4Sgn(call.r(v0));
    if (call.r(v0) == 0)
        goto link;
    call.r(a1) = call.r(v1);
descending:
    // 0x1c12a0: the descending walk's head.
    for (;;)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1) + 8));
        if (call.r(v1) == 0)
            break;
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xC));
        call.r(v0) = b4Sgn(call.r(a3)) < b4Sgn(call.r(v0));
        if (call.r(v0) == 0)
            break;
        call.r(a1) = call.r(v1);
        if (call.checkpoint(32, 0x1c12a0))
            return;
    }
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t2) + 0xFFFFF670u));
    goto link;
ascending:
    // 0x1c12c8: the ascending walk's head.
    for (;;)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1) + 8));
    ascendingTest:
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t2) + 0xFFFFF670u));
        if (call.r(v1) == 0)
            goto link;
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xC));
        call.r(v0) = b4Sgn(call.r(v0)) < b4Sgn(call.r(a3));
        if (call.r(v0) == 0)
            break;
        call.r(a1) = call.r(v1);
        if (call.checkpoint(32, 0x1c12c8))
            return;
    }
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t2) + 0xFFFFF670u));
link:
    call.store<uint32_t>(call.w(a0) + 8, call.w(v1));
    if (call.r(a1) != 0)
    {
        call.store<uint32_t>(call.w(a1) + 8, call.w(a0));
        goto bump;
    }
    call.r(v0) = Call::sx(call.w(t3) + 0xFFFFF450u);
    call.r(v0) = Call::sx(call.w(v0) + call.w(t0));
    call.store<uint32_t>(call.w(v0) + 0xC, call.w(a0));
bump:
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t2) + 0xFFFFF670u));
    call.r(v0) = Call::sx(call.w(v0) + 0x14);
    call.store<uint32_t>(call.w(t2) + 0xFFFFF670u, call.w(v0));
}
TTA_RESUMES(0x1c1200, 0x1c12a0, 0x1c12c8);

// The byte at 0x36F35C.
TTA_ROUTINE(0x212560, "fn_212560", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(0x36F35C);
    // Left as the original leaves them.
    call.r(v1) = 0x370000;
}

// The word at +8 of slot a1 (0x20-byte slots from a0 + 0xB9C, count at +8); 0 when a1 is out of range.
TTA_ROUTINE(0x192e70, "fn_192e70", leaf, v0)
{
    call.r(v0) = 0;
    if (b4Sgn(call.r(a1)) >= 0)
    {
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
        call.r(v0) = b4Sgn(call.r(a1)) < b4Sgn(call.r(v0));
    }
    call.r(v0) &= 0xFF;
    call.r(v1) = Call::sx(call.w(a1) << 5);
    if (call.r(v0) == 0)
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v1) = Call::sx(call.w(v1) + call.w(a0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xBA4));
}

// Index +0x308 of an object when the word at +4 of its 0x18-byte entry (from the object) is above the object's +0x4A0
// (and the index is below the count at +0x304); -1 otherwise.
TTA_ROUTINE(0x1813d0, "fn_1813d0", leaf, v0)
{
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x308));
    if (b4Sgn(call.r(a1)) < 0)
    {
        call.ret(0xFFFFFFFFu);
        return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x304));
    call.r(v0) = b4Sgn(call.r(a1)) < b4Sgn(call.r(v0));
    if (call.r(v0) != 0)
    {
        call.r(v0) = 0x18;
        call.mult(v1, call.w(a1), call.w(v0));
        call.r(v0) = Call::sx(call.w(v1) + call.w(a0));
        call.r(a2) = Call::sx(call.load<uint32_t>(call.w(v0) + 4));
    }
    else
        call.r(a2) = Call::sx(0xFFFFFFFFu);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x4A0));
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    call.r(v1) = b4Sgn(call.r(v1)) < b4Sgn(call.r(a2));
    if (call.r(v1) == 0)
        call.r(v0) = call.r(a1);
}

// The word at +0x30 of an object is set.
TTA_ROUTINE(0x1a0af8, "fn_1a0af8", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x30));
    call.r(v0) = 0 < call.r(v0);
}

// Clears the word at 0x35DFB8.
TTA_ROUTINE(0x1b1b08, "fn_1b1b08", leaf, none)
{
    call.store<uint32_t>(0x35DFB8, 0);
    // Left as the original leaves them.
    call.r(v0) = 0x360000;
}

// A hash lookup: bucket (*a1 & (count +8 - 1)) of the 0x14-byte buckets at *a0, chained by +0x10; the entry of kind 3
// (+0) whose key (+4) is the address a1 gives its data (+8); else 0x390A48 (a default).
TTA_ROUTINE(0x25af18, "fn_25af18", leaf, v0)
{
    if (call.from == 0)
    {
        call.r(a3) = call.r(a1);
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3)));
        call.r(a2) = 0x14;
        call.r(v1) = Call::sx(call.w(v1) - 1);
        call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a0)));
        call.r(v0) = call.r(v0) & call.r(v1);
        call.r(t0) = 3;
        call.mult(v0, call.w(v0), call.w(a2));
        call.r(a1) = Call::sx(call.w(a1) + call.w(v0));
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1)));
    }
    // 0x25af48: the loop's head.
    for (;;)
    {
        if (call.r(v0) == call.r(t0))
        {
            call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 4));
            if (call.r(v0) == call.r(a3))
            {
                call.r(v0) = Call::sx(call.w(a1) + 8);
                return;
            }
        }
        call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x10));
        if (call.r(a1) == 0)
        {
            call.r(v0) = 0x390A48;
            return;
        }
        call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1)));
        if (call.checkpoint(32, 0x25af48))
            return;
    }
}
TTA_RESUMES(0x25af18, 0x25af48);

// Copies the quadword at a1 to a0 + 0x10, through v0.
TTA_ROUTINE(0x1a3ea0, "fn_1a3ea0", leaf, none)
{
    uint8_t q[16];
    tta::decomp::lq(call.ram, call.w(a1), q);
    tta::decomp::sq(call.ram, call.w(a0) + 0x10, q);
    // Left as the original leaves them.
    call.leaveQuad(v0, q);
}

// The address 0x3D43B0.
TTA_ROUTINE(0x152458, "fn_152458", leaf, v0)
{
    call.r(v0) = 0x3D43B0;
}

// Clears the word at +0x280 of an object.
TTA_ROUTINE(0x1a6fc0, "fn_1a6fc0", leaf, none)
{
    call.store<uint32_t>(call.w(a0) + 0x280, 0);
}

// Does nothing.
TTA_ROUTINE(0x228f00, "fn_228f00", leaf, none)
{
}

// A test over the 0x3C-byte entries at 0x3F6948 (state byte at +0x28; "active" = 2..4): mode 3, both of the first two
// active; mode 5, either; mode 6, more than one; mode 4 false; any other mode, entry a0 itself active.
TTA_ROUTINE(0x215880, "fn_215880", leaf, v0)
{
    switch (call.from)
    {
    case 0x2158a8: goto all;
    case 0x2158c8: goto yes;
    case 0x2158f0: goto any;
    case 0x215910: goto no;
    case 0x215940: goto count;
    default: break;
    }
    call.r(a0) &= 0xFF;
    call.r(v0) = 3;
    {
        const bool c = call.r(a0) != call.r(v0);
        call.r(v0) = 5;
        if (c)
            goto notAll;
    }
    call.r(v0) = 0x3F6948;
    call.r(v1) = call.r(v0);
    call.r(a0) = Call::sx(call.w(v0) + 0x28);
    call.r(a1) = Call::sx(call.w(v1) + 0x78);
all:
    // 0x2158a8: mode 3's loop.
    for (;;)
    {
        call.r(v0) = call.load<uint8_t>(call.w(a0));
        call.r(v0) = Call::sx(call.w(v0) - 2);
        call.r(v0) = call.r(v0) < 3;
        call.r(v1) = Call::sx(call.w(v1) + 0x3C);
        if (call.r(v0) == 0)
            goto no;
        call.r(v0) = b4Sgn(call.r(v1)) < b4Sgn(call.r(a1));
        call.r(a0) = Call::sx(call.w(a0) + 0x3C);
        if (call.r(v0) == 0)
            break;
        if (call.checkpoint(32, 0x2158a8))
            return;
    }
yes:
    call.r(v0) = 1;
    return;
notAll:
    {
        const bool c = call.r(a0) != call.r(v0);
        call.r(v0) = 6;
        if (c)
            goto notAny;
    }
    call.r(v0) = 0x3F6948;
    call.r(v1) = call.r(v0);
    call.r(a0) = Call::sx(call.w(v0) + 0x28);
    call.r(a1) = Call::sx(call.w(v1) + 0x78);
any:
    // 0x2158f0: mode 5's loop.
    for (;;)
    {
        call.r(v0) = call.load<uint8_t>(call.w(a0));
        call.r(v0) = Call::sx(call.w(v0) - 2);
        call.r(v0) = call.r(v0) < 3;
        call.r(v1) = Call::sx(call.w(v1) + 0x3C);
        if (call.r(v0) != 0)
        {
            if (call.checkpoint(32, 0x2158c8))
                return;
            goto yes;
        }
        call.r(v0) = b4Sgn(call.r(v1)) < b4Sgn(call.r(a1));
        call.r(a0) = Call::sx(call.w(a0) + 0x3C);
        if (call.r(v0) == 0)
            break;
        if (call.checkpoint(32, 0x2158f0))
            return;
    }
no:
    call.r(v0) = 0;
    return;
notAny:
    {
        const bool c = call.r(a0) != call.r(v0);
        call.r(v0) = 4;
        if (c)
            goto single;
    }
    call.r(v0) = 0x3F0000;
    call.r(a2) = 0;
    call.r(v0) = 0x3F6948;
    call.r(t1) = 2;
    call.r(a1) = call.r(v0);
    call.r(a3) = Call::sx(call.w(v0) + 0x28);
    call.r(t0) = Call::sx(call.w(a1) + 0x78);
count:
    // 0x215940: mode 6's loop.
    for (;;)
    {
        call.r(v0) = call.load<uint8_t>(call.w(a3));
        call.r(a0) = Call::sx(call.w(a2) + 1);
        call.r(a1) = Call::sx(call.w(a1) + 0x3C);
        call.r(a3) = Call::sx(call.w(a3) + 0x3C);
        call.r(v0) = Call::sx(call.w(v0) - 2);
        call.r(v1) = b4Sgn(call.r(a1)) < b4Sgn(call.r(t0));
        call.r(v0) &= 0xFF;
        call.r(v0) = call.r(t1) < call.r(v0);
        if (call.r(v0) == 0)
            call.r(a2) = call.r(a0);
        if (call.r(v1) == 0)
            break;
        if (call.checkpoint(32, 0x215940))
            return;
    }
    call.r(v0) = 1;
    call.r(v0) = b4Sgn(call.r(v0)) < b4Sgn(call.r(a2));
    return;
single:
    {
        const bool c = call.r(a0) == call.r(v0);
        call.r(v1) = 0x3C;
        if (c)
        {
            if (call.checkpoint(32, 0x215910))
                return;
            goto no;
        }
    }
    call.r(v0) = 0x3F0000;
    call.mult(v1, call.w(a0), call.w(v1));
    call.r(v0) = 0x3F6948;
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = call.load<uint8_t>(call.w(v1) + 0x28);
    call.r(v0) = Call::sx(call.w(v0) - 2);
    call.r(v0) = call.r(v0) < 3;
}
TTA_RESUMES(0x215880, 0x2158a8, 0x2158c8, 0x2158f0, 0x215910, 0x215940);

// The word at +0x6C of an object.
TTA_ROUTINE(0x1a2178, "fn_1a2178", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x6C));
}

// Selects entry a0 of the 0x1C-byte table at 0x3DFF00: the index into 0x3DFF20, the entry's address into 0x3DFF1C.
TTA_ROUTINE(0x1aaa48, "fn_1aaa48", leaf, none)
{
    call.r(a1) = 0x1C;
    call.r(v1) = 0x3E0000;
    call.mult(a1, call.w(a0), call.w(a1));
    call.r(v1) = 0x3DFF00;
    call.r(a2) = 0x3E0000;
    call.r(v0) = 0x3E0000;
    call.store<uint32_t>(0x3DFF20, call.w(a0));
    call.r(a1) = Call::sx(call.w(a1) + call.w(v1));
    call.store<uint32_t>(0x3DFF1C, call.w(a1));
}

// Both words +0x58 and +0x5C of an object are other than -1.
TTA_ROUTINE(0x14f990, "fn_14f990", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x58));
    call.r(a1) = Call::sx(0xFFFFFFFFu);
    if (call.r(v0) == call.r(a1))
    {
        call.r(v0) = 0;
        return;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x5C));
    call.r(v0) = call.r(v1) != call.r(a1);
}

// A size by kind a0: -1 and 0, the halfwords at 0x3B5726 * 0x3B5728 / 64 when bit 0 of 0x3B5720 is clear (-1) or
// set (0), else 0; -2 gives 0x2000; any other, the word at +0x24 of entry a0 of the 0x2C-byte table at 0x3BAEB8.
TTA_ROUTINE(0x1c1d48, "fn_1c1d48", leaf, v0)
{
    if (call.from == 0x1c1d80)
        goto divide;
    if (call.from == 0x1c1d90)
        goto zero;
    call.r(a2) = call.r(a0);
    call.r(a3) = Call::sx(0xFFFFFFFFu);
    call.r(v1) = 0x3B0000;
    if (call.r(a2) != call.r(a3))
        goto notMinusOne;
    call.r(v0) = call.load<uint8_t>(0x3B5720);
    call.r(v0) ^= 1;
    call.r(v0) &= 1;
    call.r(a0) = 0x3B0000;
    if (call.r(v0) == 0)
        goto zero;
    call.r(a1) = 0x3B0000;
    call.r(v1) = call.load<uint16_t>(0x3B5726);
    call.r(v0) = call.load<uint16_t>(0x3B5728);
    call.mult(v1, call.w(v1), call.w(v0));
    call.r(a0) = b4Sgn(call.r(a2)) < b4Sgn(call.r(v1));
divide:
    // 0x1c1d80
    call.r(v0) = Call::sx(call.w(v1) + 0x3F);
    if (call.r(a0) != 0)
        call.r(v0) = call.r(v1);
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 6));
    return;
zero:
    // 0x1c1d90
    call.r(v0) = 0;
    return;
notMinusOne:
    {
        const bool c = call.r(a2) != 0;
        call.r(v0) = Call::sx(0xFFFFFFFEu);
        if (c)
            goto other;
    }
    call.r(v1) = 0x3B0000;
    call.r(v0) = Call::sx(call.load<uint32_t>(0x3B5720));
    call.r(v0) &= 1;
    call.r(a0) = 0x3B0000;
    if (call.r(v0) == 0)
    {
        if (call.checkpoint(32, 0x1c1d90))
            return;
        goto zero;
    }
    call.r(a1) = 0x3B0000;
    call.r(v1) = call.load<uint16_t>(0x3B5726);
    call.r(v0) = call.load<uint16_t>(0x3B5728);
    call.mult(v1, call.w(v1), call.w(v0));
    call.r(a0) = b4Sgn(call.r(a3)) < b4Sgn(call.r(v1));
    if (call.checkpoint(32, 0x1c1d80))
        return;
    goto divide;
other:
    {
        const bool c = call.r(a2) != call.r(v0);
        call.r(v1) = 0x2C;
        if (!c)
        {
            call.r(v0) = 0x2000;
            return;
        }
    }
    call.r(v0) = 0x3C0000;
    call.mult(v1, call.w(a2), call.w(v1));
    call.r(v0) = 0x3BAEB8;
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x24));
}
TTA_RESUMES(0x1c1d48, 0x1c1d80, 0x1c1d90);

// A constructor: the vtable 0x3823D8 at +0, the byte a1 at +4. Returns the object.
TTA_ROUTINE(0x17da28, "fn_17da28", leaf, v0)
{
    call.r(v1) = 0x3823D8;
    call.r(v0) = call.r(a0);
    call.store<uint8_t>(call.w(v0) + 4, static_cast<uint8_t>(call.w(a1)));
    call.store<uint32_t>(call.w(v0), call.w(v1));
}

// Element a1 of an array of 8-byte elements (data at +0): a negative index from the start; else counted from the
// end (+0x10) backwards, null when that falls before the data.
TTA_ROUTINE(0x250e80, "fn_250e80", leaf, v0)
{
    if (b4Sgn(call.r(a1)) < 0)
    {
        call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
        call.r(v0) = Call::sx(call.w(a1) << 3);
        call.r(v0) = Call::sx(call.w(v1) + call.w(v0));
        return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x10));
    call.r(v1) = Call::sx(call.w(a1) << 3);
    call.r(v1) = Call::sx(call.w(v1) - 8);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(a0) = call.r(v0) < call.r(a0);
    if (call.r(a0) == 0)
        call.r(v0) = 0;
}

// The address a0 + 0x10.
TTA_ROUTINE(0x148328, "fn_148328", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a0) + 0x10);
}

// The address a0 + 0x10.
TTA_ROUTINE(0x1a0b08, "fn_1a0b08", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a0) + 0x10);
}

// The address a0 + 0x218.
TTA_ROUTINE(0x14b050, "fn_14b050", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a0) + 0x218);
}

// Does nothing.
TTA_ROUTINE(0x249560, "fn_249560", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x2198e8, "fn_2198e8", leaf, none)
{
}

// The byte at 0x3F6940 is 11 or more.
TTA_ROUTINE(0x215698, "fn_215698", leaf, v0)
{
    call.r(v0) = call.load<uint8_t>(0x3F6940);
    call.r(v0) = call.r(v0) < 11;
    call.r(v0) ^= 1;
    // Left as the original leaves them.
    call.r(v1) = 0x3F0000;
}

// Does nothing.
TTA_ROUTINE(0x212698, "fn_212698", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x1e10d8, "fn_1e10d8", leaf, none)
{
}

// Bit 1 of the word at 0x3EEF70.
TTA_ROUTINE(0x1c2978, "fn_1c2978", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(0x3EEF70));
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 1));
    call.r(v0) &= 1;
    // Left as the original leaves them.
    call.r(v1) = 0x3F0000;
}

// Does nothing.
TTA_ROUTINE(0x1ba960, "fn_1ba960", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x1abdf0, "fn_1abdf0", leaf, none)
{
}

// Does nothing.
TTA_ROUTINE(0x197bc8, "fn_197bc8", leaf, none)
{
}

// Returns 0.
TTA_ROUTINE(0x15e1a0, "fn_15e1a0", leaf, v0)
{
    call.r(v0) = 0;
}

// The address a0 + 0x20.
TTA_ROUTINE(0x148330, "fn_148330", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a0) + 0x20);
}

// Copies the quadword at a1 to the object's +0x30; when bit 30 of its flags (+0) is clear, also to +0x30 of the
// object at +0x84 when there is one.
TTA_ROUTINE(0x2457c0, "fn_2457c0", leaf, none)
{
    uint8_t q[16];
    if (call.from == 0x2457dc)
        return;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v1) = 0x40000000;
    call.r(v0) &= call.r(v1);
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(a0) + 0x30);
        if (!c)
        {
            tta::decomp::lq(call.ram, call.w(a1), q);
            tta::decomp::sq(call.ram, call.w(v0), q);
            call.leaveQuad(t0, q);
            return;
        }
    }
    tta::decomp::lq(call.ram, call.w(a1), q);
    tta::decomp::sq(call.ram, call.w(v0), q);
    call.leaveQuad(t0, q);
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x84));
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(v0) + 0x30);
        if (c)
        {
            if (call.checkpoint(32, 0x2457dc))
                return;
            return;
        }
    }
    tta::decomp::lq(call.ram, call.w(a1), q);
    tta::decomp::sq(call.ram, call.w(v0), q);
    call.leaveQuad(t0, q);
}
TTA_RESUMES(0x2457c0, 0x2457dc);

// An object's +0x74 record is of kind 1 and its owner (+4) has bit 12 of its flags clear; false when a1 is -1 or
// there is no object.
TTA_ROUTINE(0x14f868, "fn_14f868", leaf, v0)
{
    call.r(v0) = Call::sx(0xFFFFFFFFu);
    if (call.r(a1) == call.r(v0) || call.r(a0) == 0)
        goto no;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x74));
    call.r(v0) = 1;
    if (call.r(a0) == 0)
        goto no;
    call.r(v1) = b4Sx8(call.load<uint8_t>(call.w(a0)));
    if (call.r(v1) != call.r(v0))
        goto no;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 4));
    if (call.r(v0) == 0)
        goto no;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v0)));
    call.r(v0) &= 0x1000;
    if (call.r(v0) == 0)
    {
        call.r(v0) = 1;
        return;
    }
no:
    call.r(v0) = 0;
}

// Entry a0 of the word table at 0x4264D0 (count at 0x3A1710); 0 out of range or while the word at 0x35BA88 is clear.
TTA_ROUTINE(0x16d560, "fn_16d560", leaf, v0)
{
    if (call.from == 0x16d570)
        goto zero;
    call.r(v1) = 0x360000;
    call.r(v0) = Call::sx(call.load<uint32_t>(0x35BA88));
    if (call.r(v0) == 0)
        goto zero;
    call.r(v1) = 0x3A0000;
    if (b4Sgn(call.r(a0)) < 0)
    {
        if (call.checkpoint(32, 0x16d570))
            return;
        goto zero;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(0x3A1710));
    call.r(v0) = b4Sgn(call.r(a0)) < b4Sgn(call.r(v0));
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = 0x420000;
        if (c)
        {
            if (call.checkpoint(32, 0x16d570))
                return;
            goto zero;
        }
    }
    call.r(v1) = Call::sx(call.w(a0) << 2);
    call.r(v0) = 0x4264D0;
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    return;
zero:
    // 0x16d570
    call.r(v0) = 0;
}
TTA_RESUMES(0x16d560, 0x16d570);
