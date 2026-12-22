// Small leaf routines, batch l14. Not named yet where the subsystem is not understood: fn_ADDRESS. Each does exactly
// what the original does to memory and to every register it writes, temporaries included (written in line, in the
// original's order, where the routine is a straight transcription of its branches).
//
// Skipped:
//   0x1b9f70 - runs a VU0 microprogram (vcallms 0xD38): bozo_vu0_callms.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12,
                  t5 = 13, t6 = 14, t7 = 15, t8 = 24, sp = 29;
    inline int64_t l14Sgn(uint64_t v) { return static_cast<int64_t>(v); }
    inline uint64_t l14Sx8(uint8_t b) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(b))); }
    inline uint64_t l14Sx16(uint16_t h) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(h))); }
    inline uint64_t l14Lw(const Call &call, uint32_t address) { return Call::sx(call.load<uint32_t>(address)); }
    inline uint64_t l14Sra16(uint32_t v) { return Call::sx(static_cast<uint32_t>(static_cast<int32_t>(v) >> 16)); }
}

// A value of field a2 of a record a1 by the field's type tag ('it32', 'flot', ' did', else a 16-bit value): the field
// table at 0x35B758 (8-byte entries, its id at +4) picks a column of the schema a0 (+0x38, 0x14-byte columns); a
// column with a key (+0xC) is looked up in the record's key list (a0 + 0x30, pairs of halfwords). Floats are scaled by
// 1/8; missing ones fall back to the default at 0x35B754 or the base at a0 + 0x34.
TTA_ROUTINE(0x164880, "fn_164880", leaf, v0)
{
    switch (call.from)
    {
    case 0x16493c: goto L_16493c;
    default: break;
    }
    call.r(v0) = 0x360000;
    call.r(a2) = Call::sx(call.w(a2) << 3);
    call.r(v0) = Call::sx(call.w(v0) + 0xffffb758u);
    call.r(t3) = 0;
    call.r(v0) = Call::sx(call.w(v0) + call.w(a2));
    call.r(v1) = l14Lw(call, call.w(v0) + 0x4u);
    call.r(v0) = 0xFFFFFFFFFFFFFFFFull;
    {
        const bool c = call.r(v1) != call.r(v0);
        call.r(a2) = call.r(v1);
        if (!c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(v0) = 0x14;
    call.r(v1) = l14Lw(call, call.w(a0) + 0x38u);
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a2), call.w(v0));
    call.r(a3) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = l14Lw(call, call.w(a3) + 0xcu);
    {
        const bool c = call.r(v0) == 0;
        call.r(t2) = l14Lw(call, call.w(a3) + 0x4u);
        if (c)
            goto L_164900;
    }
    call.r(v0) = 0x32337469; // 'it32'
    {
        const bool c = call.r(t2) == call.r(v0);
        call.r(v0) = 0x746f0000;
        if (c)
            goto L_1648e4;
    }
    call.r(v0) = 0x746f6c66; // 'flot'
    if (call.r(t2) != call.r(v0))
    {
        call.r(v0) = l14Lw(call, call.w(a3) + 0x10u);
        goto L_1648f4;
    }
L_1648e4:
    call.r(v0) = l14Lw(call, call.w(a3) + 0x10u);
    call.r(v0) = Call::sx(call.w(a1) + call.w(v0));
    call.r(v1) = l14Sx16(call.load<uint16_t>(call.w(v0)));
    goto L_164980;
L_1648f4:
    call.r(v0) = Call::sx(call.w(a1) + call.w(v0));
    call.r(v1) = call.load<uint16_t>(call.w(v0));
    goto L_164980;
L_164900:
    call.r(v0) = l14Lw(call, call.w(a1));
    call.r(t0) = 0;
    call.r(v1) = l14Lw(call, call.w(a0) + 0x30u);
    call.r(a2) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(a2)));
    {
        const bool c = l14Sgn(call.r(v0)) <= 0;
        call.r(v1) = call.load<uint16_t>(call.w(a2));
        if (c)
            goto L_164978;
    }
    call.r(a3) = l14Lw(call, call.w(a3) + 0x8u);
    call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(a2) + 0x2u));
    {
        const bool c = call.r(v0) != call.r(a3);
        call.r(t1) = call.r(v1);
        if (c)
            goto L_164938;
    }
    call.r(v1) = call.load<uint16_t>(call.w(a2) + 0x4u);
    goto L_164964;
L_164938:
    call.r(v0) = Call::sx(call.w(t1) << 16);
L_16493c:
    // 0x16493c: the key loop's head.
    call.r(t0) = Call::sx(call.w(t0) + 0x1u);
    call.r(v0) = l14Sra16(call.w(v0));
    call.r(v0) = l14Sgn(call.r(t0)) < l14Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(a1) = Call::sx(call.w(t0) << 2);
        if (c)
            goto L_164978;
    }
    call.r(v0) = Call::sx(call.w(a2) + call.w(a1));
    call.r(v1) = l14Sx16(call.load<uint16_t>(call.w(v0) + 0x2u));
    if (call.r(v1) != call.r(a3))
    {
        call.r(v0) = Call::sx(call.w(t1) << 16);
        if (call.checkpoint(32, 0x16493c))
            return;
        goto L_16493c;
    }
    call.r(v1) = call.load<uint16_t>(call.w(v0) + 0x4u);
L_164964:
    call.r(v0) = Call::sx(call.w(t1) << 16);
    call.r(v0) = l14Sra16(call.w(v0));
    call.r(v0) = l14Sgn(call.r(t0)) < l14Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 0x32330000;
        if (c)
            goto L_164984;
    }
L_164978:
    call.r(t3) = 1;
    call.r(v1) = 0;
L_164980:
    call.r(v0) = 0x32330000;
L_164984:
    call.r(v0) = call.r(v0) | 0x7469u;
    {
        const bool c = call.r(t2) != call.r(v0);
        call.r(v0) = 0x20200000;
        if (!c)
        {
            call.r(v0) = call.r(v1);
            return;
        }
    }
    call.r(v0) = call.r(v0) | 0x6469u; // ' did'
    if (call.r(t2) == call.r(v0))
    {
        call.r(v0) = l14Lw(call, call.w(a0) + 0x28u);
        call.r(v1) = Call::sx(call.w(v1) << 2);
        call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
        call.r(v0) = l14Lw(call, call.w(v1));
        return;
    }
    call.r(v0) = 0x746f0000;
    call.r(v0) = call.r(v0) | 0x6c66u; // 'flot'
    {
        const bool c = call.r(t2) != call.r(v0);
        call.r(v0) = Call::sx(call.w(v1) << 16);
        if (c)
            goto L_1649ec;
    }
    call.r(at) = 0x3e000000; // 0.125
    call.fbits(1) = call.w(at);
    call.r(v0) = l14Sra16(call.w(v0));
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.r(v0) = Call::sx(call.fbits(0));
    return;
L_1649ec:
    if (call.r(t3) != 0)
    {
        call.r(v1) = 0x360000;
        goto L_164a04;
    }
    call.r(v0) = 0xffff;
    if (call.r(v1) != call.r(v0))
    {
        call.r(v0) = l14Lw(call, call.w(a0) + 0x34u);
        call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
        return;
    }
    call.r(v1) = 0x360000;
L_164a04:
    call.r(v0) = l14Lw(call, call.w(v1) + 0xffffb754u);
}
TTA_RESUMES(0x164880, 0x16493c);

// Collects into the word array a2 (at most a1 entries) the handles of the slots of kind a0 (-1: any) that are ready:
// first the 0xC8-byte slots of the table at 0x3A9C50 (count at +0x30, from +0x198; their sub-entries at +0x20 whose
// halfword at +0x50 is 1), then, when t0 is set, the list at *0x3A9C58 (next at +0) without flags 0x120000. Returns
// the count.
TTA_ROUTINE(0x1d98d0, "fn_1d98d0", leaf, v0)
{
    switch (call.from)
    {
    case 0x1d9900: goto L_1d9900;
    case 0x1d9938: goto L_1d9938;
    case 0x1d9960: goto L_1d9960;
    case 0x1d99b8: goto L_1d99b8;
    default: break;
    }
    {
        const bool c = call.r(a3) == 0;
        call.r(t4) = 0;
        if (c)
            goto L_1d9990;
    }
    call.r(v1) = 0x3b0000;
    call.r(v1) = Call::sx(call.w(v1) + 0xffff9c50u);
    call.r(v0) = l14Lw(call, call.w(v1) + 0x30u);
    {
        const bool c = l14Sgn(call.r(v0)) <= 0;
        call.r(t5) = 0;
        if (c)
            goto L_1d9990;
    }
    call.r(t6) = call.r(v1);
    call.r(t8) = 0xFFFFFFFFFFFFFFFFull;
    call.r(t7) = 1;
    call.r(t3) = Call::sx(call.w(t6) + 0x198u);
L_1d9900:
    // 0x1d9900: the slot loop's head.
    call.r(v0) = l14Lw(call, call.w(t3) + 0x14u);
    if (call.r(v0) == call.r(a0))
    {
        call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(t3) + 0xcu));
        goto L_1d9918;
    }
    if (call.r(a0) != call.r(t8))
    {
        call.r(v0) = l14Lw(call, call.w(t6) + 0x30u);
        goto L_1d9980;
    }
    call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(t3) + 0xcu));
L_1d9918:
    if (call.r(v0) != call.r(t7))
    {
        call.r(v0) = l14Lw(call, call.w(t6) + 0x30u);
        goto L_1d9980;
    }
    call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(t3) + 0xau));
    {
        const bool c = l14Sgn(call.r(v0)) <= 0;
        call.r(t2) = 0;
        if (c)
            goto L_1d997c;
    }
    call.r(v0) = Call::sx(call.w(t4) << 2);
    call.r(a3) = Call::sx(call.w(t3) + 0x20u);
    call.r(t1) = Call::sx(call.w(v0) + call.w(a2));
L_1d9938:
    // 0x1d9938: the sub-entry loop's head.
    call.r(v0) = call.load<uint16_t>(call.w(a3) + 0x50u);
    call.r(v0) = call.r(v0) ^ 0x1u;
    if (call.r(v0) != 0)
    {
        call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(t3) + 0xau));
        goto L_1d996c;
    }
    call.r(v0) = l14Lw(call, call.w(a3));
    call.r(t4) = Call::sx(call.w(t4) + 0x1u);
    call.r(v1) = l14Sgn(call.r(t4)) < l14Sgn(call.r(a1)) ? 1u : 0u;
    call.store<uint32_t>(call.w(t1), call.w(v0));
    {
        const bool c = call.r(v1) != 0;
        call.r(t1) = Call::sx(call.w(t1) + 0x4u);
        if (c)
            goto L_1d9968;
    }
L_1d9960:
    call.r(v0) = call.r(t4);
    return;
L_1d9968:
    call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(t3) + 0xau));
L_1d996c:
    call.r(t2) = Call::sx(call.w(t2) + 0x1u);
    call.r(v0) = l14Sgn(call.r(t2)) < l14Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(a3) = Call::sx(call.w(a3) + 0x4u);
        if (c)
        {
            if (call.checkpoint(32, 0x1d9938))
                return;
            goto L_1d9938;
        }
    }
L_1d997c:
    call.r(v0) = l14Lw(call, call.w(t6) + 0x30u);
L_1d9980:
    call.r(t5) = Call::sx(call.w(t5) + 0x1u);
    call.r(v0) = l14Sgn(call.r(t5)) < l14Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(t3) = Call::sx(call.w(t3) + 0xc8u);
        if (c)
        {
            if (call.checkpoint(32, 0x1d9900))
                return;
            goto L_1d9900;
        }
    }
L_1d9990:
    {
        const bool c = call.r(t0) == 0;
        call.r(v0) = 0x3b0000;
        if (c)
            goto L_1d99fc;
    }
    call.r(a3) = l14Lw(call, call.w(v0) + 0xffff9c58u);
    {
        const bool c = call.r(a3) == 0;
        call.r(v0) = Call::sx(call.w(t4) << 2);
        if (c)
            goto L_1d99fc;
    }
    call.r(t1) = 0x120000;
    call.r(a2) = Call::sx(call.w(v0) + call.w(a2));
    call.r(t0) = 0xFFFFFFFFFFFFFFFFull;
    call.r(v0) = l14Lw(call, call.w(a3) + 0x20u);
L_1d99b8:
    // 0x1d99b8: the list loop's head.
    call.r(v0) = call.r(v0) & call.r(t1);
    if (call.r(v0) != 0)
    {
        call.r(a3) = l14Lw(call, call.w(a3));
        goto L_1d99f4;
    }
    call.r(v0) = l14Lw(call, call.w(a3) + 0x14u);
    if (call.r(v0) == call.r(a0))
    {
        call.r(v0) = l14Lw(call, call.w(a3) + 0x10u);
        goto L_1d99dc;
    }
    if (call.r(a0) != call.r(t0))
    {
        call.r(a3) = l14Lw(call, call.w(a3));
        goto L_1d99f4;
    }
    call.r(v0) = l14Lw(call, call.w(a3) + 0x10u);
L_1d99dc:
    call.r(t4) = Call::sx(call.w(t4) + 0x1u);
    call.r(v1) = l14Sgn(call.r(t4)) < l14Sgn(call.r(a1)) ? 1u : 0u;
    call.store<uint32_t>(call.w(a2), call.w(v0));
    {
        const bool c = call.r(v1) == 0;
        call.r(a2) = Call::sx(call.w(a2) + 0x4u);
        if (c)
        {
            if (call.checkpoint(32, 0x1d9960))
                return;
            goto L_1d9960;
        }
    }
    call.r(a3) = l14Lw(call, call.w(a3));
L_1d99f4:
    if (call.r(a3) != 0)
    {
        call.r(v0) = l14Lw(call, call.w(a3) + 0x20u);
        if (call.checkpoint(32, 0x1d99b8))
            return;
        goto L_1d99b8;
    }
L_1d99fc:
    call.r(v0) = call.r(t4);
}
TTA_RESUMES(0x1d98d0, 0x1d9900, 0x1d9938, 0x1d9960, 0x1d99b8);

// Writes a 0x104-byte block at a0: the header bytes 11 02 08 01 (the halfwords 0x211 and 0x108, through a stack
// slot), then the 0x100 bytes at a1 copied after it (doublewords, unaligned when either side is), then one more word.
// Returns 0x108.
TTA_ROUTINE(0x1e1cf8, "fn_1e1cf8", leaf, v0)
{
    switch (call.from)
    {
    case 0x1e1d40: goto L_1e1d40;
    case 0x1e1d94: goto L_1e1d94;
    default: break;
    }
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.r(v0) = 0x108;
    call.r(v1) = 0x211;
    call.store<uint16_t>(call.w(sp) + 0x2u, static_cast<uint16_t>(call.w(v0)));
    call.store<uint16_t>(call.w(sp), static_cast<uint16_t>(call.w(v1)));
    call.r(a2) = l14Sx8(call.load<uint8_t>(call.w(sp)));
    call.r(a3) = l14Sx8(call.load<uint8_t>(call.w(sp) + 0x1u));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(a2)));
    call.r(v1) = Call::sx(call.w(a0) + 0x4u);
    call.r(v0) = call.r(a1) | call.r(v1);
    call.store<uint8_t>(call.w(a0) + 0x1u, static_cast<uint8_t>(call.w(a3)));
    call.r(v0) = call.r(v0) & 0x7u;
    call.r(a2) = l14Sx8(call.load<uint8_t>(call.w(sp) + 0x2u));
    call.r(a3) = l14Sx8(call.load<uint8_t>(call.w(sp) + 0x3u));
    call.store<uint8_t>(call.w(a0) + 0x2u, static_cast<uint8_t>(call.w(a2)));
    call.store<uint8_t>(call.w(a0) + 0x3u, static_cast<uint8_t>(call.w(a3)));
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = Call::sx(call.w(a1) + 0x100u);
        if (c)
            goto L_1e1d94;
    }
L_1e1d40:
    // 0x1e1d40: the unaligned copy's head.
    call.r(a0) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(a1) + 0x7u, call.r(a0));
    call.r(a0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1), call.r(a0));
    call.r(a2) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(a1) + 0xfu, call.r(a2));
    call.r(a2) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1) + 0x8u, call.r(a2));
    call.r(a3) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(a1) + 0x17u, call.r(a3));
    call.r(a3) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1) + 0x10u, call.r(a3));
    call.r(t0) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(a1) + 0x1fu, call.r(t0));
    call.r(t0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1) + 0x18u, call.r(t0));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(v1) + 0x7u, call.r(a0));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(v1), call.r(a0));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(v1) + 0xfu, call.r(a2));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(v1) + 0x8u, call.r(a2));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(v1) + 0x17u, call.r(a3));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(v1) + 0x10u, call.r(a3));
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(v1) + 0x1fu, call.r(t0));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(v1) + 0x18u, call.r(t0));
    call.r(a1) = Call::sx(call.w(a1) + 0x20u);
    {
        const bool c = call.r(a1) != call.r(v0);
        call.r(v1) = Call::sx(call.w(v1) + 0x20u);
        if (c)
        {
            if (call.checkpoint(32, 0x1e1d40))
                return;
            goto L_1e1d40;
        }
    }
    goto L_1e1dc0;
L_1e1d94:
    // 0x1e1d94: the aligned copy's head.
    call.r(t1) = call.load<uint64_t>(call.w(a1));
    call.r(a0) = call.load<uint64_t>(call.w(a1) + 0x8u);
    call.r(a2) = call.load<uint64_t>(call.w(a1) + 0x10u);
    call.r(a3) = call.load<uint64_t>(call.w(a1) + 0x18u);
    call.store<uint64_t>(call.w(v1), call.r(t1));
    call.store<uint64_t>(call.w(v1) + 0x8u, call.r(a0));
    call.store<uint64_t>(call.w(v1) + 0x10u, call.r(a2));
    call.store<uint64_t>(call.w(v1) + 0x18u, call.r(a3));
    call.r(a1) = Call::sx(call.w(a1) + 0x20u);
    {
        const bool c = call.r(a1) != call.r(v0);
        call.r(v1) = Call::sx(call.w(v1) + 0x20u);
        if (c)
        {
            if (call.checkpoint(32, 0x1e1d94))
                return;
            goto L_1e1d94;
        }
    }
L_1e1dc0:
    call.r(t0) = bozo::lwl(call.ram, call.ctx, call.rt, call.w(a1) + 0x3u, call.r(t0));
    call.r(t0) = bozo::lwr(call.ram, call.ctx, call.rt, call.w(a1), call.r(t0));
    bozo::swl(call.ram, call.ctx, call.rt, call.w(v1) + 0x3u, call.r(t0));
    call.r(v0) = 0x108;
    bozo::swr(call.ram, call.ctx, call.rt, call.w(v1), call.r(t0));
    call.r(sp) = Call::sx(call.w(sp) + 0x10u);
}
TTA_RESUMES(0x1e1cf8, 0x1e1d40, 0x1e1d94);

// Adds a0 (with its word at +0x80) and the byte a1 to the list at 0x3A4F00 (count at +0, 8-byte entries from +4,
// the bytes from +0x84) unless it is full (16), a0 is null or already listed.
TTA_ROUTINE(0x16d600, "fn_16d600", leaf, none)
{
    switch (call.from)
    {
    case 0x16d640: goto L_16d640;
    default: break;
    }
    call.r(v0) = 0x3a0000;
    call.r(v1) = l14Lw(call, call.w(v0) + 0x4f00u);
    call.r(t0) = call.r(v0);
    call.r(t1) = Call::sx(call.w(v0) + 0x4f00u);
    call.r(v0) = l14Sgn(call.r(v1)) < 16 ? 1u : 0u;
    if (call.r(v0) == 0)
        return;
    {
        const bool c = call.r(a0) == 0;
        call.r(a2) = 0;
        if (c)
            return;
    }
    {
        const bool c = l14Sgn(call.r(v1)) <= 0;
        call.r(a3) = 0;
        if (c)
            goto L_16d668;
    }
    call.r(v0) = l14Lw(call, call.w(t1) + 0x4u);
    if (call.r(v0) == call.r(a0))
    {
        call.r(a3) = 1;
        goto L_16d668;
    }
    call.r(v0) = l14Lw(call, call.w(t0) + 0x4f00u);
L_16d640:
    // 0x16d640: the search loop's head.
    call.r(a2) = Call::sx(call.w(a2) + 0x1u);
    call.r(v0) = l14Sgn(call.r(a2)) < l14Sgn(call.r(v0)) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = Call::sx(call.w(t0) + 0x4f00u);
        if (c)
            goto L_16d668;
    }
    call.r(v0) = Call::sx(call.w(a2) << 3);
    call.r(v0) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v1) = l14Lw(call, call.w(v0) + 0x4u);
    {
        const bool c = call.r(v1) != call.r(a0);
        call.r(v0) = l14Lw(call, call.w(t0) + 0x4f00u);
        if (c)
        {
            if (call.checkpoint(32, 0x16d640))
                return;
            goto L_16d640;
        }
    }
    call.r(a3) = 1;
L_16d668:
    {
        const bool c = call.r(a3) != 0;
        call.r(v1) = l14Lw(call, call.w(t0) + 0x4f00u);
        if (c)
            return;
    }
    call.r(v0) = Call::sx(call.w(t0) + 0x4f00u);
    call.r(v0) = Call::sx(call.w(v0) + 0x4u);
    call.r(v1) = Call::sx(call.w(v1) << 3);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    if (call.r(v1) == 0)
    {
        call.r(v1) = l14Lw(call, call.w(t0) + 0x4f00u);
        goto L_16d69c;
    }
    {
        const bool c = call.r(a0) == 0;
        call.store<uint32_t>(call.w(v1), call.w(a0));
        if (c)
            goto L_16d698;
    }
    call.r(v0) = l14Lw(call, call.w(a0) + 0x80u);
    call.store<uint32_t>(call.w(v1) + 0x4u, call.w(v0));
L_16d698:
    call.r(v1) = l14Lw(call, call.w(t0) + 0x4f00u);
L_16d69c:
    call.r(v0) = Call::sx(call.w(t0) + 0x4f00u);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.store<uint8_t>(call.w(v0) + 0x84u, static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = Call::sx(call.w(v1) + 0x1u);
    call.store<uint32_t>(call.w(t0) + 0x4f00u, call.w(v1));
}
TTA_RESUMES(0x16d600, 0x16d640);

// Recentres an object's distances when both of its floats +0x6D4 and +0x6D8 pass 1200: +0x6D4 -= +0x6D8, +0x6D8 = 0,
// and the same amount taken off the four pairs at +0x6F0 (those not below the new +0x6D8) and off +0x4, +0x30, +0x4C
// of the four 0x80-byte entries at +0x4D0 that are in use.
TTA_ROUTINE(0x137740, "fn_137740", leaf, none)
{
    switch (call.from)
    {
    case 0x137788: goto L_137788;
    case 0x1377c0: goto L_1377c0;
    default: break;
    }
    call.r(at) = 0x44960000; // 1200.0
    call.fbits(1) = call.w(at);
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x6d4u);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    if (!bozo::fcond(call.ctx))
        return;
    call.fbits(3) = call.load<uint32_t>(call.w(a0) + 0x6d8u);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(3)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(v1) = Call::sx(call.w(a0) + 0x6f0u);
        if (c)
            return;
    }
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(3));
    call.store<uint32_t>(call.w(a0) + 0x6d8u, 0);
    call.r(v0) = Call::sx(call.w(a0) + 0x4d0u);
    call.fbits(2) = call.load<uint32_t>(call.w(a0) + 0x6d8u);
    call.r(a1) = 3;
    call.store<uint32_t>(call.w(a0) + 0x6d4u, call.fbits(0));
L_137788:
    // 0x137788: the pair loop's head.
    call.fbits(1) = call.load<uint32_t>(call.w(v1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(2), call.fbits(1)));
    {
        const bool c = !bozo::fcond(call.ctx);
        call.r(a1) = Call::sx(call.w(a1) + 0xffffffffu);
        if (c)
            goto L_1377b0;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x4u);
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(3));
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(3));
    call.store<uint32_t>(call.w(v1), call.fbits(1));
    call.store<uint32_t>(call.w(v1) + 0x4u, call.fbits(0));
L_1377b0:
    {
        const bool c = l14Sgn(call.r(a1)) >= 0;
        call.r(v1) = Call::sx(call.w(v1) + 0x8u);
        if (c)
        {
            if (call.checkpoint(32, 0x137788))
                return;
            goto L_137788;
        }
    }
    call.r(v1) = call.r(v0);
    call.r(a0) = 3;
L_1377c0:
    // 0x1377c0: the entry loop's head.
    call.r(v0) = l14Lw(call, call.w(v1));
    {
        const bool c = call.r(v0) == 0;
        call.r(a0) = Call::sx(call.w(a0) + 0xffffffffu);
        if (c)
            goto L_1377f0;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x30u);
    call.fbits(1) = call.load<uint32_t>(call.w(v1) + 0x4u);
    call.fbits(2) = call.load<uint32_t>(call.w(v1) + 0x4cu);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(3));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(3));
    call.fbits(2) = bozo::fsub(call.ctx, call.fbits(2), call.fbits(3));
    call.store<uint32_t>(call.w(v1) + 0x30u, call.fbits(0));
    call.store<uint32_t>(call.w(v1) + 0x4u, call.fbits(1));
    call.store<uint32_t>(call.w(v1) + 0x4cu, call.fbits(2));
L_1377f0:
    {
        const bool c = l14Sgn(call.r(a0)) >= 0;
        call.r(v1) = Call::sx(call.w(v1) + 0x80u);
        if (c)
        {
            if (call.checkpoint(32, 0x1377c0))
                return;
            goto L_1377c0;
        }
    }
}
TTA_RESUMES(0x137740, 0x137788, 0x1377c0);

// The entry of the list at *0x3BADA4 (next at +0x80) whose 128-bit key (at +4 -> two doublewords) equals the one at
// a0 and whose doubleword at +0x10 is a1; null if none.
TTA_ROUTINE(0x24da28, "fn_24da28", leaf, v0)
{
    switch (call.from)
    {
    case 0x24da40: goto L_24da40;
    default: break;
    }
    call.r(v0) = 0x3c0000;
    call.r(a3) = l14Lw(call, call.w(v0) + 0xffffada4u);
    {
        const bool c = call.r(a3) == 0;
        call.r(t1) = 1;
        if (c)
            goto L_24daac;
    }
    call.r(t0) = 0xFFFFFFFFFFFFFFFFull;
    call.r(v0) = l14Lw(call, call.w(a3) + 0x4u);
L_24da40:
    // 0x24da40: the loop's head.
    if (call.r(v0) == 0)
    {
        call.r(a3) = l14Lw(call, call.w(a3) + 0x80u);
        goto L_24daa4;
    }
    call.r(a2) = call.load<uint64_t>(call.w(a0));
    call.r(v1) = call.load<uint64_t>(call.w(v0));
    if (call.r(a2) != call.r(v1))
    {
        call.r(v0) = call.r(a2) < call.r(v1) ? 1u : 0u;
        call.r(v1) = 1;
        if (call.r(v0) != 0)
            call.r(v1) = call.r(t0);
        goto L_24da88;
    }
    call.r(a2) = call.load<uint64_t>(call.w(v0) + 0x8u);
    call.r(v1) = call.load<uint64_t>(call.w(a0) + 0x8u);
    call.r(v0) = call.r(v1) < call.r(a2) ? 1u : 0u;
    {
        const bool c = call.r(v0) == 0;
        call.r(v0) = call.r(a2) < call.r(v1) ? 1u : 0u;
        if (!c)
        {
            call.r(v1) = 0xFFFFFFFFFFFFFFFFull;
            goto L_24da88;
        }
    }
    call.r(v1) = call.r(t1);
    if (call.r(v0) == 0)
        call.r(v1) = 0;
L_24da88:
    if (call.r(v1) != 0)
    {
        call.r(a3) = l14Lw(call, call.w(a3) + 0x80u);
        goto L_24daa4;
    }
    call.r(v0) = call.load<uint64_t>(call.w(a3) + 0x10u);
    if (call.r(a1) != call.r(v0))
    {
        call.r(a3) = l14Lw(call, call.w(a3) + 0x80u);
        goto L_24daa4;
    }
    call.r(v0) = call.r(a3);
    return;
L_24daa4:
    if (call.r(a3) != 0)
    {
        call.r(v0) = l14Lw(call, call.w(a3) + 0x4u);
        if (call.checkpoint(32, 0x24da40))
            return;
        goto L_24da40;
    }
L_24daac:
    call.r(v0) = 0;
}
TTA_RESUMES(0x24da28, 0x24da40);

// Inserts a0 into the list at 0x35BA94 (prev at +0x124, next at +0x128) kept sorted by the float at +0, ascending;
// counts the insertions at 0x35BA90.
TTA_ROUTINE(0x172728, "fn_172728", leaf, none)
{
    switch (call.from)
    {
    case 0x172768: goto L_172768;
    default: break;
    }
    call.r(v1) = 0x360000;
    call.r(a3) = 0x360000;
    call.r(v0) = l14Lw(call, call.w(v1) + 0xffffba90u);
    call.r(t0) = call.r(a3);
    call.r(a1) = l14Lw(call, call.w(a3) + 0xffffba94u);
    call.r(a2) = 0;
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    {
        const bool c = call.r(a1) == 0;
        call.store<uint32_t>(call.w(v1) + 0xffffba90u, call.w(v0));
        if (c)
        {
            call.store<uint32_t>(call.w(a0) + 0x128u, 0);
            call.store<uint32_t>(call.w(a0) + 0x124u, 0);
            call.store<uint32_t>(call.w(a3) + 0xffffba94u, call.w(a0));
            return;
        }
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a1));
    call.fbits(1) = call.load<uint32_t>(call.w(a0));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (!bozo::fcond(call.ctx))
    {
        call.store<uint32_t>(call.w(a0) + 0x128u, call.w(a1));
        goto L_17278c;
    }
    call.r(a2) = call.r(a1);
L_172768:
    // 0x172768: the loop's head.
    call.r(a1) = l14Lw(call, call.w(a2) + 0x128u);
    if (call.r(a1) == 0)
    {
        call.store<uint32_t>(call.w(a0) + 0x128u, 0);
        call.store<uint32_t>(call.w(a0) + 0x124u, call.w(a2));
        call.store<uint32_t>(call.w(a2) + 0x128u, call.w(a0));
        return;
    }
    call.fbits(0) = call.load<uint32_t>(call.w(a1));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    if (bozo::fcond(call.ctx))
    {
        call.r(a2) = call.r(a1);
        if (call.checkpoint(32, 0x172768))
            return;
        goto L_172768;
    }
    call.store<uint32_t>(call.w(a0) + 0x128u, call.w(a1));
L_17278c:
    call.store<uint32_t>(call.w(a1) + 0x124u, call.w(a0));
    {
        const bool c = call.r(a2) == 0;
        call.store<uint32_t>(call.w(a0) + 0x124u, call.w(a2));
        if (c)
        {
            call.store<uint32_t>(call.w(t0) + 0xffffba94u, call.w(a0));
            return;
        }
    }
    call.store<uint32_t>(call.w(a2) + 0x128u, call.w(a0));
}
TTA_RESUMES(0x172728, 0x172768);

// A segment record at a0: the points a1 (+0) and a2 (+0x10), their distance (+0x20), the byte +0x24 and word +0x28
// cleared. The difference goes through a stack slot, the length through VU0 and t0.
TTA_ROUTINE(0x144280, "fn_144280", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    call.r(v1) = call.load<uint64_t>(call.w(a1));
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.r(v0) = l14Lw(call, call.w(a1) + 0x8u);
    call.store<uint64_t>(call.w(a0), call.r(v1));
    call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v0));
    call.r(v1) = call.load<uint64_t>(call.w(a2));
    call.r(v0) = l14Lw(call, call.w(a2) + 0x8u);
    call.store<uint64_t>(call.w(a0) + 0x10u, call.r(v1));
    call.store<uint32_t>(call.w(a0) + 0x18u, call.w(v0));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a2), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::vu0::sub(call.ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(sp), &vf[11]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[9]);
    bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[9], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, call.ctx->vu0_acc, vf[9], bozo::vu0::bc(vf[9], 1), 8);
    bozo::vu0::madd(call.ctx, vf[9], call.ctx->vu0_acc, vf[31], bozo::vu0::bc(vf[9], 2), 8);
    std::memcpy(&call.ctx->r[t0], &vf[9], 16);
    call.fbits(0) = call.w(t0);
    call.fbits(0) = bozo::fsqrt(call.ctx, call.fbits(0));
    call.store<uint32_t>(call.w(a0) + 0x20u, call.fbits(0));
    call.store<uint32_t>(call.w(a0) + 0x28u, 0);
    call.store<uint8_t>(call.w(a0) + 0x24u, 0);
    call.r(sp) = Call::sx(call.w(sp) + 0x10u);
}

// An object's flags: +0xA0 |= 0x44, bit 1 of +0x84 cleared; +0xB4 = its model's (+0x134) halfword +0x44 when not
// negative; bit 0 of +0x84 set when the model's float +0 is not above 0 or is above 60.
TTA_ROUTINE(0x22ef20, "fn_22ef20", leaf, none)
{
    call.r(a2) = call.r(a0);
    call.r(v1) = 0xffffffffffff0000ull;
    call.r(a0) = l14Lw(call, call.w(a2) + 0xa0u);
    call.r(v1) = call.r(v1) | 0xfffdu;
    call.r(v0) = l14Lw(call, call.w(a2) + 0x84u);
    call.r(a0) = call.r(a0) | 0x44u;
    call.r(a1) = l14Lw(call, call.w(a2) + 0x134u);
    call.r(v0) = call.r(v0) & call.r(v1);
    call.store<uint32_t>(call.w(a2) + 0xa0u, call.w(a0));
    call.store<uint32_t>(call.w(a2) + 0x84u, call.w(v0));
    call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(a1) + 0x44u));
    if (l14Sgn(call.r(v0)) >= 0)
        call.store<uint32_t>(call.w(a2) + 0xb4u, call.w(v0));
    call.r(v0) = l14Lw(call, call.w(a2) + 0x134u);
    call.fbits(0) = 0;
    call.fbits(1) = call.load<uint32_t>(call.w(v0));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(1), call.fbits(0)));
    if (!bozo::fcond(call.ctx))
    {
        call.r(at) = 0x42700000; // 60.0
        call.fbits(0) = call.w(at);
        bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
        if (!bozo::fcond(call.ctx))
            return;
    }
    call.r(v0) = l14Lw(call, call.w(a2) + 0x84u);
    call.r(v0) = call.r(v0) | 0x1u;
    call.store<uint32_t>(call.w(a2) + 0x84u, call.w(v0));
}

// An object's +0xA4 = the float +4 of its +0xA0 record; when it has a slot (+0xA8), that slot's 0x100-byte record in
// the table at *0x36B228 (+0x2C0) with its byte +0xD6 set is marked (+0xD7 = 1, +0xD5 = 1, +0xD6 = 0) and the slot
// cleared. Then bit 0 of +0x84 is set.
TTA_ROUTINE(0x2329b0, "fn_2329b0", leaf, none)
{
    call.r(a1) = call.r(a0);
    call.r(v0) = l14Lw(call, call.w(a1) + 0xa0u);
    call.r(a0) = l14Lw(call, call.w(a1) + 0xa8u);
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x4u);
    {
        const bool c = call.r(a0) == 0;
        call.store<uint32_t>(call.w(a1) + 0xa4u, call.fbits(0));
        if (c)
            goto L_2329fc;
    }
    call.r(v1) = 0x370000;
    call.r(v0) = Call::sx(call.w(a0) << 8);
    call.r(a0) = l14Lw(call, call.w(v1) + 0xffffb228u);
    call.r(v0) = Call::sx(call.w(v0) + 0x2c0u);
    call.r(a0) = Call::sx(call.w(a0) + call.w(v0));
    call.r(v1) = call.load<uint8_t>(call.w(a0) + 0xd6u);
    {
        const bool c = call.r(v1) == 0;
        call.r(v1) = 1;
        if (!c)
        {
            call.r(v0) = 1;
            call.store<uint8_t>(call.w(a0) + 0xd7u, static_cast<uint8_t>(call.w(v0)));
            call.store<uint8_t>(call.w(a0) + 0xd5u, static_cast<uint8_t>(call.w(v1)));
            call.store<uint8_t>(call.w(a0) + 0xd6u, 0);
        }
    }
    call.store<uint32_t>(call.w(a1) + 0xa8u, 0);
L_2329fc:
    call.r(v0) = l14Lw(call, call.w(a1) + 0x84u);
    call.r(v0) = call.r(v0) | 0x1u;
    call.store<uint32_t>(call.w(a1) + 0x84u, call.w(v0));
}

// A second lagged Fibonacci generator (as fn_1ba9c8): 20 words at 0x3E9660, its index at 0x3E96B0;
// table[i - 1] += table[i + 2] (both mod 20), the index steps back. Returns the new word.
TTA_ROUTINE(0x1ba968, "fn_1ba968", leaf, v0)
{
    call.r(v0) = 0x3f0000;
    call.r(v1) = l14Lw(call, call.w(v0) + 0xffff96b0u);
    call.r(a3) = call.r(v0);
    call.r(a2) = Call::sx(call.w(v1) + 0xffffffffu);
    {
        const bool c = l14Sgn(call.r(a2)) >= 0;
        call.r(a1) = Call::sx(call.w(v1) + 0x2u);
        if (!c)
            call.r(a2) = 0x13;
        else
        {
            call.r(v1) = Call::sx(call.w(v1) + 0xffffffeeu);
            call.r(v0) = l14Sgn(call.r(a1)) < 20 ? 1u : 0u;
            if (call.r(v0) == 0)
                call.r(a1) = call.r(v1);
        }
    }
    call.r(v1) = 0x3f0000;
    call.r(v0) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(v1) + 0xffff9660u);
    call.r(a0) = Call::sx(call.w(a2) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.r(a0) = Call::sx(call.w(a0) + call.w(v1));
    call.r(a1) = l14Lw(call, call.w(v0));
    call.r(v0) = l14Lw(call, call.w(a0));
    call.store<uint32_t>(call.w(a3) + 0xffff96b0u, call.w(a2));
    call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
    call.store<uint32_t>(call.w(a0), call.w(v0));
}

// The address of element (its halfword +0x1A + a1) of an object's (+0x1C) index table (+0x30, halfwords) in its
// 0x14-byte records (+0x20); null for no object.
TTA_ROUTINE(0x1748f8, "fn_1748f8", leaf, v0)
{
    call.r(a2) = l14Lw(call, call.w(a0) + 0x1cu);
    {
        const bool c = call.r(a2) == 0;
        call.r(a3) = call.r(a1);
        if (c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(v1) = l14Sx16(call.load<uint16_t>(call.w(a0) + 0x1au));
    call.r(a1) = 0x14;
    call.r(v0) = l14Lw(call, call.w(a2) + 0x30u);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a3));
    call.r(a0) = l14Lw(call, call.w(a2) + 0x20u);
    call.r(v1) = Call::sx(call.w(v1) << 1);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(v0) = l14Sx16(call.load<uint16_t>(call.w(v1)));
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(a1));
    call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
}

// Clears the word +0x20 of each 0x2C-byte entry of an object's array (+0x14C, count at +0x150).
TTA_ROUTINE(0x1e9900, "fn_1e9900", leaf, none)
{
    if (call.from == 0)
    {
        call.r(a1) = Call::sx(call.w(a0) + 0x14cu);
        call.r(v0) = l14Lw(call, call.w(a1) + 0x4u);
        {
            const bool c = l14Sgn(call.r(v0)) <= 0;
            call.r(v1) = 0;
            if (c)
                return;
        }
        call.r(a2) = call.r(a1);
        call.r(a1) = 0;
    }
    // 0x1e9918: the loop's head.
    for (;;)
    {
        call.r(v0) = l14Lw(call, call.w(a0) + 0x14cu);
        call.r(v1) = Call::sx(call.w(v1) + 0x1u);
        call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
        call.store<uint32_t>(call.w(v0) + 0x20u, 0);
        call.r(v0) = l14Lw(call, call.w(a2) + 0x4u);
        call.r(v0) = l14Sgn(call.r(v1)) < l14Sgn(call.r(v0)) ? 1u : 0u;
        const bool c = call.r(v0) != 0;
        call.r(a1) = Call::sx(call.w(a1) + 0x2cu);
        if (!c)
            return;
        if (call.checkpoint(32, 0x1e9918))
            return;
    }
}
TTA_RESUMES(0x1e9900, 0x1e9918);

// When the word at 0x3D10A8 is set, copies the 12 bytes there to 0x3D10B8 and returns 1; else 0.
TTA_ROUTINE(0x141b28, "fn_141b28", leaf, v0)
{
    call.r(a0) = 0x3d0000;
    call.r(v0) = l14Lw(call, call.w(a0) + 0x10a8u);
    {
        const bool c = call.r(v0) == 0;
        call.r(v1) = 0x3d0000;
        if (c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.r(t0) = Call::sx(call.w(a0) + 0x10a8u);
    call.r(a3) = Call::sx(call.w(v1) + 0x10b8u);
    call.r(a1) = bozo::ldl(call.ram, call.ctx, call.rt, call.w(t0) + 0x7u, call.r(a1));
    call.r(a1) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(t0), call.r(a1));
    call.r(a2) = l14Lw(call, call.w(t0) + 0x8u);
    bozo::sdl(call.ram, call.ctx, call.rt, call.w(a3) + 0x7u, call.r(a1));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(a3), call.r(a1));
    call.store<uint32_t>(call.w(a3) + 0x8u, call.w(a2));
    call.r(v0) = 1;
}

// An angle from a0: a0 * 0.3491 (20 degrees) - pi/2, plus the float at 0x35B684 times 0.01745 (one degree).
TTA_ROUTINE(0x143f48, "fn_143f48", leaf, f0)
{
    call.fbits(2) = call.w(a0);
    call.fbits(2) = bozo::ps2f::fromInt(call.fbits(2));
    call.r(at) = 0x3eb20000;
    call.r(at) = call.r(at) | 0xb8c2u;
    call.fbits(3) = call.w(at);
    call.r(v0) = 0x360000;
    call.r(at) = 0x3fc90000;
    call.r(at) = call.r(at) | 0xfdbu;
    call.fbits(4) = call.w(at);
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0xffffb684u);
    call.fbits(2) = bozo::fmul(call.ctx, call.fbits(2), call.fbits(3));
    call.r(at) = 0x3c8e0000;
    call.r(at) = call.r(at) | 0xfa35u;
    call.fbits(1) = call.w(at);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(2) = bozo::fsub(call.ctx, call.fbits(2), call.fbits(4));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(2), call.fbits(0));
}

// Counts one more of kind a1 (+0x2C table), sets +0x128 = *a2 * f13 + f12 and bit 4 of the kind's flags (+0x310).
TTA_ROUTINE(0x1745a0, "fn_1745a0", leaf, none)
{
    call.r(a1) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a0) + 0x2cu);
    call.r(v1) = Call::sx(call.w(v1) + call.w(a1));
    call.r(a3) = Call::sx(call.w(a0) + 0x310u);
    call.r(v0) = l14Lw(call, call.w(v1));
    call.r(a3) = Call::sx(call.w(a3) + call.w(a1));
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    call.store<uint32_t>(call.w(v1), call.w(v0));
    call.fbits(0) = call.load<uint32_t>(call.w(a2));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(13));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0x128u, call.fbits(0));
    call.r(v0) = l14Lw(call, call.w(a3));
    call.r(v0) = call.r(v0) | 0x10u;
    call.store<uint32_t>(call.w(a3), call.w(v0));
}

// Sets the float at 0x3F6588 to 1.0 when either byte 0x3F6588 - 0x10 or 0x3F6594 is set, else to f12; returns the
// float at 0x3F658C.
TTA_ROUTINE(0x20f408, "fn_20f408", leaf, f0)
{
    call.r(v1) = 0x3f0000;
    call.r(a0) = call.r(v1);
    call.r(v1) = Call::sx(call.w(v1) + 0x4a10u);
    call.r(v0) = call.load<uint8_t>(call.w(v1) + 0x1b78u);
    bool one = call.r(v0) != 0;
    if (!one)
    {
        call.r(v0) = call.load<uint8_t>(call.w(v1) + 0x1b84u);
        one = call.r(v0) != 0;
        if (!one)
            call.store<uint32_t>(call.w(v1) + 0x1b80u, call.fbits(12));
    }
    if (one)
    {
        call.r(at) = 0x3f800000;
        call.fbits(0) = call.w(at);
        call.store<uint32_t>(call.w(v1) + 0x1b80u, call.fbits(0));
    }
    call.r(v0) = Call::sx(call.w(a0) + 0x4a10u);
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0x1b7cu);
}

// Hands out four globals: *a0 = the word at 0x3789F0, *a1 = the word at 0x3789F4, *a2 = 0x3789F8, *a3 = 0x3799F8.
// Returns 0.
TTA_ROUTINE(0x270b38, "fn_270b38", leaf, v0)
{
    call.r(v0) = 0x380000;
    call.r(t2) = 0x380000;
    call.r(v1) = l14Lw(call, call.w(v0) + 0xffff89f0u);
    call.r(t1) = 0x380000;
    call.r(t1) = Call::sx(call.w(t1) + 0xffff89f8u);
    call.r(t0) = 0x380000;
    call.store<uint32_t>(call.w(a0), call.w(v1));
    call.r(t0) = Call::sx(call.w(t0) + 0xffff99f8u);
    call.r(v0) = 0;
    call.r(v1) = l14Lw(call, call.w(t2) + 0xffff89f4u);
    call.store<uint32_t>(call.w(a1), call.w(v1));
    call.store<uint32_t>(call.w(a2), call.w(t1));
    call.store<uint32_t>(call.w(a3), call.w(t0));
}

// When bit 2 of the flags of kind a1 (+0x310) is set: *a2 = its float (+0x3B0), returns 1; else 0.
TTA_ROUTINE(0x1740a0, "fn_1740a0", leaf, v0)
{
    call.r(a3) = call.r(a0);
    call.r(a0) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a3) + call.w(a0));
    call.r(v0) = l14Lw(call, call.w(v1) + 0x310u);
    call.r(v0) = call.r(v0) & 0x4u;
    {
        const bool c = call.r(v0) != 0;
        call.r(v0) = 1;
        if (!c)
        {
            call.r(v0) = 0;
            return;
        }
    }
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x3b0u);
    call.store<uint32_t>(call.w(a2), call.fbits(0));
}

// Compares the words at a0 and a1 (unsigned): 1 when *a0 > *a1, -1 when below, 0 when equal (a qsort comparator).
TTA_ROUTINE(0x1421b8, "fn_1421b8", leaf, v0)
{
    call.r(a0) = l14Lw(call, call.w(a0));
    call.r(v1) = l14Lw(call, call.w(a1));
    call.r(v0) = call.r(v1) < call.r(a0) ? 1u : 0u;
    {
        const bool c = call.r(v0) != 0;
        call.r(v1) = call.r(a0) < call.r(v1) ? 1u : 0u;
        if (c)
        {
            call.r(v0) = 1;
            return;
        }
    }
    call.r(v0) = 0xFFFFFFFFFFFFFFFFull;
    if (call.r(v1) == 0)
        call.r(v0) = 0;
}

// Marks an object's record (+0x60C): byte +0xC = 1, the point a1 (12 bytes) copied to +0x30.
TTA_ROUTINE(0x131f08, "fn_131f08", leaf, none)
{
    call.r(v0) = l14Lw(call, call.w(a0) + 0x60cu);
    call.r(v1) = 1;
    call.store<uint8_t>(call.w(v0) + 0xcu, static_cast<uint8_t>(call.w(v1)));
    call.r(a2) = l14Lw(call, call.w(a0) + 0x60cu);
    call.r(v0) = l14Lw(call, call.w(a1) + 0x8u);
    call.r(v1) = call.load<uint64_t>(call.w(a1));
    call.store<uint32_t>(call.w(a2) + 0x38u, call.w(v0));
    call.store<uint64_t>(call.w(a2) + 0x30u, call.r(v1));
}

// a1 when it is 0 or 1, 1 when negative, 0 when above 1.
TTA_ROUTINE(0x1825c8, "fn_1825c8", leaf, v0)
{
    {
        const bool c = l14Sgn(call.r(a1)) < 0;
        call.r(v1) = 1;
        if (c)
        {
            call.r(v0) = 1;
            return;
        }
    }
    call.r(v0) = 0;
    call.r(v1) = l14Sgn(call.r(v1)) < l14Sgn(call.r(a1)) ? 1u : 0u;
    if (call.r(v1) == 0)
        call.r(v0) = call.r(a1);
}

// Pushes a1 at the head of the list a0 (next at +0, prev at +4).
TTA_ROUTINE(0x1d78c0, "fn_1d78c0", leaf, none)
{
    call.r(v0) = l14Lw(call, call.w(a0));
    if (call.r(v0) != 0)
        call.store<uint32_t>(call.w(v0) + 0x4u, call.w(a1));
    call.r(v0) = l14Lw(call, call.w(a0));
    call.store<uint32_t>(call.w(a1), call.w(v0));
    call.store<uint32_t>(call.w(a0), call.w(a1));
}

// Stores a1, f12 and f13 at +0x2E30, +0x2E34 and +0x2E38 of a0 (when there is one).
TTA_ROUTINE(0x14c638, "fn_14c638", leaf, none)
{
    if (call.r(a0) == 0)
        return;
    call.store<uint32_t>(call.w(a0) + 0x2e38u, call.fbits(13));
    call.store<uint32_t>(call.w(a0) + 0x2e30u, call.w(a1));
    call.store<uint32_t>(call.w(a0) + 0x2e34u, call.fbits(12));
}

// Copies the float +0x60 to +0x5C and clears +0x68.
TTA_ROUTINE(0x1f2bc0, "fn_1f2bc0", leaf, none)
{
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x60u);
    call.store<uint32_t>(call.w(a0) + 0x68u, 0);
    call.store<uint32_t>(call.w(a0) + 0x5cu, call.fbits(0));
}

// Copies the point (12 bytes) at a0 + 0x30 to a1.
TTA_ROUTINE(0x14fa88, "fn_14fa88", leaf, none)
{
    call.r(v0) = l14Lw(call, call.w(a0) + 0x38u);
    call.r(v1) = call.load<uint64_t>(call.w(a0) + 0x30u);
    call.store<uint32_t>(call.w(a1) + 0x8u, call.w(v0));
    call.store<uint64_t>(call.w(a1), call.r(v1));
}

// Sets bit 0 of an object's word +0x84.
TTA_ROUTINE(0x2333c0, "fn_2333c0", leaf, none)
{
    call.r(v0) = l14Lw(call, call.w(a0) + 0x84u);
    call.r(v0) = call.r(v0) | 0x1u;
    call.store<uint32_t>(call.w(a0) + 0x84u, call.w(v0));
}

// *a1 = 0x10; returns 0xB0 (a size query).
TTA_ROUTINE(0x244298, "fn_244298", leaf, v0)
{
    call.r(v1) = 0x10;
    call.r(v0) = 0xb0;
    call.store<uint32_t>(call.w(a1), call.w(v1));
}

// 0x90 when a0 is 0, else 0.
TTA_ROUTINE(0x23fbb0, "fn_23fbb0", leaf, v0)
{
    call.r(v0) = 0x90;
    if (call.r(a0) != 0)
        call.r(v0) = 0;
}

// 0x40 when a0 is 0, else 0.
TTA_ROUTINE(0x232940, "fn_232940", leaf, v0)
{
    call.r(v0) = 0x40;
    if (call.r(a0) != 0)
        call.r(v0) = 0;
}

// a1 == 2002.
TTA_ROUTINE(0x177970, "fn_177970", leaf, v0)
{
    call.r(v0) = call.r(a1) ^ 0x7d2u;
    call.r(v0) = call.r(v0) < 1u ? 1u : 0u;
}

// The word at a0 + 0x10.
TTA_ROUTINE(0x192de8, "fn_192de8", leaf, v0)
{
    call.r(v0) = l14Lw(call, call.w(a0) + 0x10u);
}

// a0 + 0x10.
TTA_ROUTINE(0x191ee8, "fn_191ee8", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a0) + 0x10u);
}

// Returns 0.
TTA_ROUTINE(0x15e1f0, "fn_15e1f0", leaf, v0)
{
    call.r(v0) = 0;
}

// Does nothing.
TTA_ROUTINE(0x1b8dd8, "fn_1b8dd8", leaf, none)
{
}
