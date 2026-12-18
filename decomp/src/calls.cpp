// Routines that call others (Kind calls). At each call the thread may leave (a stop due), then runs on from the call's
// return address: every return address is a label (TTA_RESUMES), where the routine picks up again from the guest state
// alone (its registers, its stack frame), as the original would. TTA's frames save registers with sd (8 bytes): the
// saves are written here as the original writes them, not with Call::open's sq.
#include "tta/decomp/routine.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, sp = 29, ra = 31;
    inline int64_t sgn(uint64_t v) { return static_cast<int64_t>(v); }

    // addiu sp, sp, -size
    inline void grow(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() - size); }
    inline void shrink(const Call &call, uint32_t size) { call.r(sp) = Call::sx(call.sp() + size); }
    // sd reg, offset(sp) / ld reg, offset(sp)
    inline void saveD(const Call &call, int reg, uint32_t offset) { call.store<uint64_t>(call.sp() + offset, call.r(reg)); }
    inline void loadD(const Call &call, int reg, uint32_t offset) { call.r(reg) = call.load<uint64_t>(call.sp() + offset); }
    // sq reg, offset(sp) / lq reg, offset(sp): all 128 bits of a saved register.
    inline void saveQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(tta::decomp::at(call.ram, call.sp() + offset, 16), &call.ctx->r[reg], 16);
    }
    inline void loadQ(const Call &call, int reg, uint32_t offset)
    {
        std::memcpy(&call.ctx->r[reg], tta::decomp::at(call.ram, call.sp() + offset, 16), 16);
    }
    constexpr int s0 = 16, s1 = 17, t0 = 8;
}

// The game's wait poll: fn_1d5118(0, &flag) fills a byte on the stack; while it is set, fn_227518 runs (the yield).
// Called from the main loop's waits, the most called routine of all (124 million calls over the probe runs).
TTA_ROUTINE(0x1d52c8, "fn_1d52c8", calls, none)
{
    switch (call.from)
    {
    case 0x1d52dc: goto polled;
    case 0x1d52f0: goto yielded;
    default: break;
    }
    grow(call, 0x20);
    call.r(a0) = 0;
    saveD(call, ra, 0x10);
    call.r(a1) = call.r(sp);
    if (call.callGuest(8, 0x1d5118, 0x1d52dc))
        return;
polled:
    call.r(v1) = call.load<uint8_t>(call.sp());
    loadD(call, ra, 0x10);
    if (call.r(v1) != 0)
    {
        if (call.callGuest(8, 0x227518, 0x1d52f0))
            return;
    yielded:
        loadD(call, ra, 0x10);
    }
    shrink(call, 0x20);
}
TTA_RESUMES(0x1d52c8, 0x1d52dc, 0x1d52f0);

// The record of table entry a1 (fn_166050) at index a2 (fn_164808 over its key table), unless the entry's slot a2 is
// named "none" (0x656E6F6E); null when there is no entry.
TTA_ROUTINE(0x18e408, "fn_18e408", calls, v0)
{
    switch (call.from)
    {
    case 0x18e420: goto found;
    case 0x18e450: goto looked;
    default: break;
    }
    grow(call, 0x20);
    call.r(a0) = call.r(a1);
    saveQ(call, s0, 0x10);
    saveD(call, ra, 0);
    call.r(s0) = call.r(a2);
    if (call.callGuest(8, 0x166050, 0x18e420))
        return;
found:
    call.r(a0) = call.r(v0);
    call.r(a2) = 0;
    if (call.r(a0) != 0)
    {
        call.r(v0) = Call::sx(call.w(a0) + Call::sx(call.w(s0) << 2));
        call.r(v1) = 0x656E6F6E;
        call.r(a1) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x34));
        call.r(v0) = 0x360000;
        if (call.r(a1) != call.r(v1))
        {
            call.r(a0) = Call::sx(call.load<uint32_t>(0x35B750));
            if (call.callGuest(8, 0x164808, 0x18e450))
                return;
        looked:
            call.r(a2) = call.r(v0);
        }
    }
    loadQ(call, s0, 0x10);
    call.r(v0) = call.r(a2);
    loadD(call, ra, 0);
    shrink(call, 0x20);
}
TTA_RESUMES(0x18e408, 0x18e420, 0x18e450);

// fn_193110 over an object's slots from 0 to its count (+8), for the key a1.
TTA_ROUTINE(0x1925d8, "fn_1925d8", calls, v0)
{
    if (call.from == 0)
    {
        grow(call, 0x10);
        call.r(a3) = call.r(a1);
        saveD(call, ra, 0);
        call.r(a1) = 0;
        call.r(a2) = Call::sx(call.load<uint32_t>(call.w(a0) + 8));
        if (call.callGuest(8, 0x193110, 0x1925f0))
            return;
    }
    loadD(call, ra, 0);
    shrink(call, 0x10);
}
TTA_RESUMES(0x1925d8, 0x1925f0);

// fn_1b2858(object +0x74, object + 0x10, object + 0xD0, a1) when the object has something at +0x74.
TTA_ROUTINE(0x1b2828, "fn_1b2828", calls, none)
{
    if (call.from == 0)
    {
        grow(call, 0x10);
        call.r(v0) = call.r(a0);
        saveD(call, ra, 0);
        call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x74));
        call.r(a3) = call.r(a1);
        if (call.r(a0) != 0)
        {
            call.r(a2) = Call::sx(call.w(v0) + 0xD0);
            call.r(a1) = Call::sx(call.w(v0) + 0x10);
            if (call.callGuest(8, 0x1b2858, 0x1b284c))
                return;
        }
    }
    loadD(call, ra, 0);
    shrink(call, 0x10);
}
TTA_RESUMES(0x1b2828, 0x1b284c);

// fn_24f780(0x3A9790, a0, a1): an operation on the record at 0x3A9790.
TTA_ROUTINE(0x1ba810, "fn_1ba810", calls, v0)
{
    if (call.from == 0)
    {
        call.r(a2) = call.r(a1);
        grow(call, 0x10);
        call.r(a1) = call.r(a0);
        call.r(v0) = 0x3B0000;
        saveD(call, ra, 0);
        call.r(a0) = 0x3A9790;
        if (call.callGuest(8, 0x24f780, 0x1ba82c))
            return;
    }
    loadD(call, ra, 0);
    shrink(call, 0x10);
}
TTA_RESUMES(0x1ba810, 0x1ba82c);

// fn_24ff28(0x3A9790, a0).
TTA_ROUTINE(0x1ba8a8, "fn_1ba8a8", calls, v0)
{
    if (call.from == 0)
    {
        call.r(a1) = call.r(a0);
        grow(call, 0x10);
        saveD(call, ra, 0);
        call.r(a0) = 0x3A9790;
        if (call.callGuest(8, 0x24ff28, 0x1ba8c0))
            return;
    }
    loadD(call, ra, 0);
    shrink(call, 0x10);
}
TTA_RESUMES(0x1ba8a8, 0x1ba8c0);

// Advances the cursor at 0x3B5BF8 by a0 quadwords after fn_2163c8(cursor, 0, 0, 0x50000000); nothing for a0 = 0.
TTA_ROUTINE(0x216370, "fn_216370", calls, none)
{
    constexpr uint32_t kRecord = 0x3B5BE8;
    if (call.from == 0)
    {
        grow(call, 0x30);
        saveQ(call, s1, 0x10);
        saveQ(call, s0, 0x20);
        call.r(s1) = call.r(a0);
        saveD(call, ra, 0);
        if (call.r(s1) == 0)
            goto out;
        call.r(s0) = kRecord;
        call.r(a1) = 0;
        call.r(a2) = 0;
        call.r(a0) = Call::sx(call.load<uint32_t>(kRecord + 0x10));
        call.r(a3) = 0x50000000;
        if (call.callGuest(8, 0x2163c8, 0x2163a4))
            return;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(s0) + 0x10));
    call.r(v1) = Call::sx(call.w(s1) << 4);
    call.r(v0) = Call::sx(call.w(v0) + call.w(v1));
    call.store<uint32_t>(call.w(s0) + 0x10, call.w(v0));
out:
    loadQ(call, s0, 0x20);
    loadQ(call, s1, 0x10);
    loadD(call, ra, 0);
    shrink(call, 0x30);
}
TTA_RESUMES(0x216370, 0x2163a4);

// fn_1b28d8 when the object's +0x74 record is of kind 1 or 2 (its +4 word set): t0 the kind-1 word, a3 the kind-2 one.
TTA_ROUTINE(0x11aad8, "fn_11aad8", calls, none)
{
    if (call.from == 0)
    {
        grow(call, 0x10);
        saveD(call, ra, 0);
        const uint32_t object = call.w(a0);
        call.r(a2) = Call::sx(call.load<uint32_t>(object + 0x74));
        call.r(t0) = 0;
        if (call.r(a2) != 0)
        {
            call.r(v1) = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(a2)))));
            call.r(v0) = 1;
            if (call.r(v1) == 1)
                call.r(t0) = Call::sx(call.load<uint32_t>(call.w(a2) + 4));
            else
                call.r(a2) = Call::sx(call.load<uint32_t>(object + 0x74));
        }
        call.r(a3) = 0;
        if (call.r(a2) != 0)
        {
            call.r(v1) = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(a2)))));
            call.r(v0) = 2;
            if (call.r(v1) == 2)
                call.r(a3) = Call::sx(call.load<uint32_t>(call.w(a2) + 4));
        }
        if (call.r(t0) == 0)
        {
            loadD(call, ra, 0);
            if (call.r(a3) == 0)
            {
                shrink(call, 0x10);
                return;
            }
        }
        if (call.callGuest(8, 0x1b28d8, 0x11ab30))
            return;
    }
    loadD(call, ra, 0);
    shrink(call, 0x10);
}
TTA_RESUMES(0x11aad8, 0x11ab30);

// fn_11aad8(a0, 0x11AF48).
TTA_ROUTINE(0x11aab8, "fn_11aab8", calls, none)
{
    if (call.from == 0)
    {
        grow(call, 0x10);
        call.r(a1) = 0x11AF48;
        saveD(call, ra, 0);
        if (call.callGuest(8, 0x11aad8, 0x11aacc))
            return;
    }
    loadD(call, ra, 0);
    shrink(call, 0x10);
}
TTA_RESUMES(0x11aab8, 0x11aacc);
