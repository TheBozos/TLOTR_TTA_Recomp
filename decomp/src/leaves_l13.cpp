// Small leaf routines, batch l13. Not named yet where the subsystem is not understood: fn_ADDRESS. Each does exactly
// what the original does to memory and to every register it writes, temporaries included (written in line, as the
// original writes them).
//
// Skipped: 0x1d87f0 (reads the COP0 Count register: bozo_cop0_read).
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstdint>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12,
                  t5 = 13, sp = 29;
    inline int64_t l13Sgn(uint64_t v) { return static_cast<int64_t>(v); }
}

// Builds a GIF packet at a0 (an A+D tag, a register pair from f12 and the draw state's colour, a tag) and
// copies a 0x160-byte block from a1 after it, then a VIF DIRECT tail; also copies a 12-byte record to 0x403708.
// Returns the packet's end (a0 unchanged when a0 or a1 is null).
TTA_ROUTINE(0x21d278, "fn_21d278", leaf, v0)
{
    switch (call.from)
    {
    case 0x21d3dc: goto L_21d3dc;
    default: break;
    }
    call.r(v1) = 0x400000ull;
    call.r(v0) = Call::sx(0u + 0x53u);
    call.r(a2) = 0x400000ull;
    call.r(a3) = 0x390000ull;
    call.store<uint32_t>(call.w(v1) + 0x3714u, call.w(v0));
    call.r(t1) = call.r(a0) + 0ull;
    call.r(t3) = call.r(a1) + 0ull;
    call.r(a1) = Call::sx(call.w(a3) + 0x7c68u);
    call.r(a0) = Call::sx(call.w(a2) + 0x3708u);
    call.r(v0) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x7u), call.r(v0));
    call.r(v0) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(a1), call.r(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x8u));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x7u), call.r(v0));
    bozo::sdr(call.ram, call.ctx, call.rt, call.w(a0), call.r(v0));
    call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v1));
    { const bool c = call.r(t1) == 0ull; call.r(t5) = Call::sx(call.w(a2) + 0x3708u); if (c) { goto L_21d42c; } }
    { const bool c = call.r(t3) == 0ull;  if (c) { goto L_21d42c; } }
    call.r(v0) = 0ull | 0xa000ull;
    call.r(v0) = call.r(v0) << 29;
    call.r(v0) = call.r(v0) | 0xc4c0ull;
    call.r(v0) = call.r(v0) << 18;
    call.ctx->r[v0] = bozo::mmi::pcpyld(call.ctx->r[v0], call.ctx->r[0]);
    call.r(v0) = 0x10000000ull;
    call.r(v0) = call.r(v0) | 0x3ull;
    call.r(v1) = Call::sx(0u + 0xeu);
    call.ctx->r[v1] = bozo::mmi::pcpyld(call.ctx->r[v1], call.ctx->r[0]);
    call.r(v1) = 0ull | 0x8000ull;
    call.r(v1) = call.r(v1) << 45;
    call.r(v1) = call.r(v1) | 0x8002ull;
    bozo::store128(call.ram, call.ctx, call.rt, call.w(t1), &call.ctx->r[v0]);
    call.r(t1) = Call::sx(call.w(t1) + 0x10u);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(t1), &call.ctx->r[v1]);
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(12));
    call.r(v0) = Call::sx(call.fbits(8));
    call.r(v1) = 0x370000ull;
    call.r(v0) = call.r(v0) << 56;
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xfffff850u));
    call.r(a0) = Call::sx(0u + 0xau);
    call.store<uint64_t>(call.w(t1) + 0x10u, call.r(v0));
    call.r(a2) = Call::sx(0u + 0x3du);
    call.store<uint64_t>(call.w(t1) + 0x18u, call.r(a0));
    call.r(t4) = Call::sx(0u + 0x10u);
    call.r(t2) = 0x370000ull;
    call.r(t0) = 0x3000000ull;
    call.r(v1) = call.load<uint8_t>(call.w(a1) + 0x721u);
    call.r(a3) = 0x2000000ull;
    call.r(a0) = call.load<uint8_t>(call.w(a1) + 0x722u);
    call.r(v0) = call.load<uint8_t>(call.w(a1) + 0x720u);
    call.r(v1) = call.r(v1) << 8;
    call.r(a0) = call.r(a0) << 16;
    call.store<uint64_t>(call.w(t1) + 0x28u, call.r(a2));
    call.r(v0) = call.r(v0) | call.r(v1);
    call.r(v0) = call.r(v0) | call.r(a0);
    call.store<uint64_t>(call.w(t1) + 0x20u, call.r(v0));
    call.r(t1) = Call::sx(call.w(t1) + 0x30u);
    call.store<uint8_t>(call.w(t1) + 0x2u, static_cast<uint8_t>(0u));
    call.store<uint8_t>(call.w(t1) + 0x3u, static_cast<uint8_t>(call.w(t4)));
    call.store<uint16_t>(call.w(t1), static_cast<uint16_t>(0u));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t2) + 0x79f4u));
    call.store<uint32_t>(call.w(t1) + 0x4u, 0u);
    call.r(v1) = Call::sx(call.w(a0) << 2);
    call.r(v1) = Call::sx(call.w(v1) + call.w(t5));
    call.r(a0) = Call::sx(call.w(a0) + 0x1u);
    call.r(v0) = call.load<uint16_t>(call.w(v1));
    call.r(a1) = call.r(a0) < 0x3ull ? 1u : 0u;
    call.store<uint32_t>(call.w(t1) + 0xcu, call.w(a3));
    call.r(v0) = call.r(v0) | call.r(t0);
    call.store<uint32_t>(call.w(t1) + 0x8u, call.w(v0));
    call.r(t1) = Call::sx(call.w(t1) + 0x10u);
    { const bool c = call.r(a1) != 0ull; call.store<uint32_t>(call.w(t2) + 0x79f4u, call.w(a0)); if (c) { goto L_21d3a0; } }
    call.store<uint32_t>(call.w(t2) + 0x79f4u, 0u);
L_21d3a0:;
    call.r(v0) = 0x1000000ull;
    call.r(v1) = 0x6c170000ull;
    call.r(a0) = Call::sx(0u + 0x18u);
    call.r(v0) = call.r(v0) | 0x101ull;
    call.r(v1) = call.r(v1) | 0x8000ull;
    call.r(a1) = call.r(t3) + 0ull;
    call.store<uint16_t>(call.w(t1), static_cast<uint16_t>(call.w(a0)));
    call.r(a2) = Call::sx(call.w(a1) + 0x160u);
    call.store<uint8_t>(call.w(t1) + 0x3u, static_cast<uint8_t>(call.w(t4)));
    call.r(a3) = Call::sx(call.w(t1) + 0x190u);
    call.store<uint32_t>(call.w(t1) + 0x8u, call.w(v0));
    call.r(a0) = Call::sx(call.w(t1) + 0x10u);
    call.store<uint32_t>(call.w(t1) + 0xcu, call.w(v1));
    call.store<uint8_t>(call.w(t1) + 0x2u, static_cast<uint8_t>(0u));
    call.store<uint32_t>(call.w(t1) + 0x4u, 0u);
L_21d3dc:;
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[t0]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(a1) + 0x10u), &call.ctx->r[t1]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a0), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(a0) + 0x10u), &call.ctx->r[t1]);
    call.r(a1) = Call::sx(call.w(a1) + 0x20u);
    { const bool c = call.r(a1) != call.r(a2); call.r(a0) = Call::sx(call.w(a0) + 0x20u); if (c) { if (call.checkpoint(32, 0x21d3dc)) return; goto L_21d3dc; } }
    call.r(v0) = 0x0ull;
    call.r(v1) = 0x14000000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0x10u);
    call.r(t1) = call.r(a3) + 0ull;
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 3));
    call.r(v0) = call.r(v0) | call.r(v1);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[a2]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a0), &call.ctx->r[a2]);
    call.store<uint32_t>(call.w(t1) + 0xfffffff0u, call.w(v0));
    call.r(v1) = Call::sx(call.w(t1) + 0xfffffff0u);
    call.store<uint32_t>(call.w(v1) + 0xcu, 0u);
    call.store<uint32_t>(call.w(v1) + 0x4u, 0u);
    call.store<uint32_t>(call.w(v1) + 0x8u, 0u);
L_21d42c:;
    { call.r(v0) = call.r(t1) + 0ull; return; }
}
TTA_RESUMES(0x21d278, 0x21d3dc);

// Builds the viewport's projection: the screen offsets and scales of the camera record at *0x36F870 from its
// size (+0xA4/+0xA8) and factors (+0x94..+0xA0), and two identity matrices (+0x00 and +0x40) with their scales.
TTA_ROUTINE(0x2196f0, "fn_2196f0", leaf, none)
{
    call.r(v0) = 0x370000ull;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0) + 0xfffff870u));
    call.fbits(3) = call.load<uint32_t>(call.w(v1) + 0xa4u);
    call.fbits(3) = bozo::ps2f::fromInt(call.fbits(3));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x94u);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(3));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(a2) = Call::sx(call.fbits(8));
    call.fbits(2) = call.load<uint32_t>(call.w(v1) + 0xa8u);
    call.fbits(2) = bozo::ps2f::fromInt(call.fbits(2));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x98u);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(a1) = Call::sx(call.fbits(8));
    call.fbits(1) = call.load<uint32_t>(call.w(v1) + 0x9cu);
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(3));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(1));
    call.r(a3) = Call::sx(call.fbits(8));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0xa0u);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(t2) = Call::sx(call.fbits(8));
    call.r(v0) = Call::sx(call.w(v1) + 0x40u);
    call.ctx->r[t0] = bozo::mmi::pand(call.ctx->r[0], call.ctx->r[0]);
    call.r(t0) = 0x3f800000ull;
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    call.ctx->r[t0] = bozo::mmi::pextlw(call.ctx->r[t0], call.ctx->r[0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x10u), &call.ctx->r[t0]);
    call.ctx->r[t1] = bozo::mmi::pextlw(call.ctx->r[0], call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x20u), &call.ctx->r[t1]);
    call.ctx->r[t1] = bozo::mmi::pextlw(call.ctx->r[t0], call.ctx->r[0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x30u), &call.ctx->r[t1]);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xa4u));
    call.fbits(9) = call.w(a2);
    call.fbits(9) = bozo::ps2f::fromInt(call.fbits(9));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xa8u));
    call.fbits(8) = call.w(a1);
    call.fbits(8) = bozo::ps2f::fromInt(call.fbits(8));
    call.r(a2) = Call::sx(call.w(a0) >> 31);
    call.r(at) = 0x45000000ull;
    call.fbits(1) = call.w(at);
    call.r(a1) = Call::sx(call.w(v0) >> 31);
    call.r(a0) = Call::sx(call.w(a0) + call.w(a2));
    call.r(v0) = Call::sx(call.w(v0) + call.w(a1));
    call.r(a0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(a0)) >> 1));
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> 1));
    call.fbits(0) = call.w(a0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(7) = call.w(v0);
    call.fbits(7) = bozo::ps2f::fromInt(call.fbits(7));
    call.fbits(5) = call.load<uint32_t>(call.w(v1) + 0xb4u);
    call.fbits(6) = call.w(a3);
    call.fbits(6) = bozo::ps2f::fromInt(call.fbits(6));
    call.fbits(4) = call.load<uint32_t>(call.w(v1) + 0xb8u);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(0));
    call.r(at) = 0x4b7f0000ull;
    call.r(at) = call.r(at) | 0xffffull;
    call.fbits(2) = call.w(at);
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(7));
    call.fbits(3) = call.w(t2);
    call.fbits(3) = bozo::ps2f::fromInt(call.fbits(3));
    call.store<uint32_t>(call.w(v1) + 0x68u, call.fbits(2));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(9));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(8));
    call.fbits(5) = bozo::fmul(call.ctx, call.fbits(6), call.fbits(5));
    call.fbits(4) = bozo::fmul(call.ctx, call.fbits(3), call.fbits(4));
    call.store<uint32_t>(call.w(v1) + 0x70u, call.fbits(0));
    call.store<uint32_t>(call.w(v1) + 0x74u, call.fbits(1));
    call.store<uint32_t>(call.w(v1) + 0x40u, call.fbits(5));
    call.store<uint32_t>(call.w(v1) + 0x54u, call.fbits(4));
    call.ctx->r[t0] = bozo::mmi::pand(call.ctx->r[0], call.ctx->r[0]);
    call.r(t0) = 0x3f800000ull;
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v1), &call.ctx->r[t0]);
    call.ctx->r[t0] = bozo::mmi::pextlw(call.ctx->r[t0], call.ctx->r[0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(v1) + 0x10u), &call.ctx->r[t0]);
    call.ctx->r[t1] = bozo::mmi::pextlw(call.ctx->r[0], call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(v1) + 0x20u), &call.ctx->r[t1]);
    call.ctx->r[t1] = bozo::mmi::pextlw(call.ctx->r[t0], call.ctx->r[0]);
    bozo::store128(call.ram, call.ctx, call.rt, (call.w(v1) + 0x30u), &call.ctx->r[t1]);
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0xb4u);
    call.fbits(1) = call.load<uint32_t>(call.w(v1) + 0xb8u);
    call.fbits(6) = bozo::fmul(call.ctx, call.fbits(6), call.fbits(0));
    call.r(at) = 0x44da0000ull;
    call.r(at) = call.r(at) | 0x8000ull;
    call.fbits(2) = call.w(at);
    call.fbits(3) = bozo::fmul(call.ctx, call.fbits(3), call.fbits(1));
    call.r(at) = 0x3f800000ull;
    call.fbits(0) = call.w(at);
    call.fbits(6) = bozo::fdiv(call.ctx, call.fbits(6), call.fbits(2));
    call.store<uint32_t>(call.w(v1) + 0x28u, call.fbits(0));
    call.fbits(3) = bozo::fdiv(call.ctx, call.fbits(3), call.fbits(2));
    call.store<uint32_t>(call.w(v1), call.fbits(6));
    { call.store<uint32_t>(call.w(v1) + 0x14u, call.fbits(3)); return; }
}

// Writes a 64-bit value's two halves as six digits each into a1 (through a radix table and a digit map at
// 0x3789C0/0x378998), then clears the trailing '?' characters of the second group and the byte at +0xC.
TTA_ROUTINE(0x26cf38, "fn_26cf38", leaf, none)
{
    switch (call.from)
    {
    case 0x26cf68: goto L_26cf68;
    case 0x26cfc0: goto L_26cfc0;
    case 0x26d018: goto L_26d018;
    default: break;
    }
    call.r(t1) = call.r(a0) + 0ull;
    call.r(v0) = Call::sx(0u + 0xffffffffu);
    call.r(v0) = call.r(v0) >> 32;
    call.r(a0) = 0x380000ull;
    call.r(v0) = call.r(t1) & call.r(v0);
    call.r(a0) = Call::sx(call.w(a0) + 0xffff89c0u);
    call.r(v1) = 0x380000ull;
    call.r(t2) = Call::sx(call.w(v1) + 0xffff8998u);
    call.r(a2) = call.r(v0) << 32;
    call.r(a2) = static_cast<uint64_t>(l13Sgn(call.r(a2)) >> 32);
    call.r(t0) = Call::sx(call.w(a0) + 0x14u);
    call.r(a3) = Call::sx(0u + 0x5u);
L_26cf68:;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(t0)));
    call.r(a0) = Call::sx(call.w(a1) + call.w(a3));
    call.r(a3) = Call::sx(call.w(a3) + 0xffffffffu);
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(a2), call.w(v1));
    call.r(v0) = call.ctx->lo;
    call.r(v0) = Call::sx(call.w(v0) + call.w(t2));
    call.r(v1) = call.load<uint8_t>(call.w(v0));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(v1)));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t0)));
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(a2), call.w(v0));
    call.r(a2) = call.ctx->hi;
    { const bool c = l13Sgn(call.r(a3)) >= 0; call.r(t0) = Call::sx(call.w(t0) + 0xfffffffcu); if (c) { if (call.checkpoint(32, 0x26cf68)) return; goto L_26cf68; } }
    call.r(v0) = 0x380000ull;
    call.r(v1) = 0x380000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0xffff89c0u);
    call.r(a2) = static_cast<uint64_t>(l13Sgn(call.r(t1)) >> 32);
    call.r(t2) = Call::sx(call.w(v1) + 0xffff8998u);
    call.r(t0) = Call::sx(call.w(v0) + 0x14u);
    call.r(a3) = Call::sx(0u + 0x5u);
    call.r(t1) = Call::sx(call.w(a1) + 0xbu);
L_26cfc0:;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(t0)));
    call.r(a0) = Call::sx(call.w(a3) + call.w(a1));
    call.r(a3) = Call::sx(call.w(a3) + 0xffffffffu);
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(a2), call.w(v1));
    call.r(v0) = call.ctx->lo;
    call.r(v0) = Call::sx(call.w(v0) + call.w(t2));
    call.r(v1) = call.load<uint8_t>(call.w(v0));
    call.store<uint8_t>(call.w(a0) + 0x6u, static_cast<uint8_t>(call.w(v1)));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t0)));
    bozo::divu(call.ctx->hi, call.ctx->lo, call.w(a2), call.w(v0));
    call.r(a2) = call.ctx->hi;
    { const bool c = l13Sgn(call.r(a3)) >= 0; call.r(t0) = Call::sx(call.w(t0) + 0xfffffffcu); if (c) { if (call.checkpoint(32, 0x26cfc0)) return; goto L_26cfc0; } }
    call.r(v1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(a1) + 0xbu)));
    call.r(v0) = Call::sx(0u + 0x3fu);
    { const bool c = call.r(v1) != call.r(v0); call.r(a0) = call.r(t1) + 0ull; if (c) { goto L_26d030; } }
    call.r(v0) = call.r(a0) < call.r(a1) ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.r(v1) = Call::sx(0u + 0x3fu); if (c) { goto L_26d030; } }
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(0u));
L_26d018:;
    call.r(a0) = Call::sx(call.w(a0) + 0xffffffffu);
    call.r(v0) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(a0))));
    { const bool c = call.r(v0) != call.r(v1); call.r(v0) = call.r(a0) < call.r(a1) ? 1u : 0u; if (c) { goto L_26d030; } }
    { const bool c = call.r(v0) == 0ull; if (c) { call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(0u)); if (call.checkpoint(32, 0x26d018)) return; goto L_26d018; } }
L_26d030:;
    { call.store<uint8_t>(call.w(a1) + 0xcu, static_cast<uint8_t>(0u)); return; }
}
TTA_RESUMES(0x26cf38, 0x26cf68, 0x26cfc0, 0x26d018);

// Finds the 0xC8-byte slot (from 0x3B9DE8, count at 0x3B9C80) whose owner (+0x14) is a0 (or any when a0 is -1)
// and whose id list (+0x20, count at +0xA) holds a1; null if none.
TTA_ROUTINE(0x1d8110, "fn_1d8110", leaf, v0)
{
    switch (call.from)
    {
    case 0x1d8170: goto L_1d8170;
    case 0x1d8138: goto L_1d8138;
    default: break;
    }
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.r(v0) = 0x3b0000ull;
    call.store<uint32_t>(call.w(sp), call.w(a1));
    call.r(v0) = Call::sx(call.w(v0) + 0xffff9c50u);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0) + 0x30u));
    { const bool c = l13Sgn(call.r(v1)) <= 0; call.r(t1) = 0ull + 0ull; if (c) { goto L_1d81a0; } }
    call.r(t2) = call.r(v1) + 0ull;
    call.r(a2) = Call::sx(call.w(v0) + 0x198u);
    call.r(t3) = Call::sx(0u + 0xffffffffu);
L_1d8138:;
    call.r(v0) = static_cast<uint64_t>(static_cast<int16_t>(call.load<uint16_t>(call.w(a2) + 0xcu)));
    { const bool c = call.r(v0) == 0ull; if (c) { call.r(t1) = Call::sx(call.w(t1) + 0x1u); goto L_1d8194; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2) + 0x14u));
    { const bool c = call.r(v0) == call.r(a0); if (c) { call.r(v0) = static_cast<uint64_t>(static_cast<int16_t>(call.load<uint16_t>(call.w(a2) + 0xau))); goto L_1d815c; } }
    { const bool c = call.r(a0) != call.r(t3); if (c) { call.r(t1) = Call::sx(call.w(t1) + 0x1u); goto L_1d8194; } }
    call.r(v0) = static_cast<uint64_t>(static_cast<int16_t>(call.load<uint16_t>(call.w(a2) + 0xau)));
L_1d815c:;
    { const bool c = l13Sgn(call.r(v0)) <= 0; call.r(a1) = 0ull + 0ull; if (c) { goto L_1d8190; } }
    call.r(t0) = Call::sx(call.load<uint32_t>(call.w(sp)));
    call.r(a3) = call.r(v0) + 0ull;
    call.r(v1) = Call::sx(call.w(a2) + 0x20u);
L_1d8170:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    { const bool c = call.r(v0) != call.r(t0); if (c) { call.r(a1) = Call::sx(call.w(a1) + 0x1u); goto L_1d8184; } }
    call.r(v0) = call.r(a2) + 0ull; goto L_1d81a4;
L_1d8184:;
    call.r(v0) = l13Sgn(call.r(a1)) < l13Sgn(call.r(a3)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.r(v1) = Call::sx(call.w(v1) + 0x4u); if (c) { if (call.checkpoint(32, 0x1d8170)) return; goto L_1d8170; } }
L_1d8190:;
    call.r(t1) = Call::sx(call.w(t1) + 0x1u);
L_1d8194:;
    call.r(v0) = l13Sgn(call.r(t1)) < l13Sgn(call.r(t2)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.r(a2) = Call::sx(call.w(a2) + 0xc8u); if (c) { if (call.checkpoint(32, 0x1d8138)) return; goto L_1d8138; } }
L_1d81a0:;
    call.r(v0) = 0ull + 0ull;
L_1d81a4:;
    { call.r(sp) = Call::sx(call.w(sp) + 0x10u); return; }
}
TTA_RESUMES(0x1d8110, 0x1d8170, 0x1d8138);

// Unlinks an object (a0) from the list of its slot (+0xCC in the table at *0x3BAD9C), the next link at +0xC8;
// sets its slot to -1 and its link to null.
TTA_ROUTINE(0x118408, "fn_118408", leaf, none)
{
    switch (call.from)
    {
    case 0x118460: goto L_118460;
    default: break;
    }
    call.r(a1) = call.r(a0) + 0ull;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0xccu));
    { const bool c = l13Sgn(call.r(a0)) < 0; call.r(v0) = 0x3c0000ull; if (c) { goto L_118490; } }
    call.r(a0) = Call::sx(call.w(a0) << 2);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0) + 0xffffad9cu));
    call.r(a0) = Call::sx(call.w(a0) + call.w(v1));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
    { const bool c = call.r(v1) != call.r(a1);  if (c) { goto L_11843c; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0xc8u));
    call.store<uint32_t>(call.w(a0), call.w(v0)); goto L_118484;
L_11843c:;
    { const bool c = call.r(v1) == 0ull; call.r(v0) = Call::sx(0u + 0xffffffffu); if (c) { goto L_118488; } }
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xc8u));
    { const bool c = call.r(a0) == 0ull; if (c) { call.store<uint32_t>(call.w(a1) + 0xc8u, 0u); goto L_11848c; } }
    { const bool c = call.r(a0) == call.r(a1); if (c) { call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0xc8u)); goto L_118480; } }
    call.r(v1) = call.r(a0) + 0ull;
L_118460:;
    { const bool c = call.r(v1) == 0ull; call.r(v0) = Call::sx(0u + 0xffffffffu); if (c) { goto L_118488; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0xc8u));
    { const bool c = call.r(v0) == 0ull; call.r(a0) = call.r(v0) + 0ull; if (c) { goto L_118484; } }
    { const bool c = call.r(v0) != call.r(a1); if (c) { call.r(v1) = call.r(a0) + 0ull; if (call.checkpoint(32, 0x118460)) return; goto L_118460; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0xc8u));
L_118480:;
    call.store<uint32_t>(call.w(v1) + 0xc8u, call.w(v0));
L_118484:;
    call.r(v0) = Call::sx(0u + 0xffffffffu);
L_118488:;
    call.store<uint32_t>(call.w(a1) + 0xc8u, 0u);
L_11848c:;
    call.store<uint32_t>(call.w(a1) + 0xccu, call.w(v0));
L_118490:;
    {  return; }
}
TTA_RESUMES(0x118408, 0x118460);

// Sets two draw-state doublewords (*0x36F850 + 0x1B0/+0x1C0): the mode bits, and a fog value from the
// float at (*(*0x36F350))+0x584, offset by -3.7 and scaled by 16, into the upper word.
TTA_ROUTINE(0x1a8558, "fn_1a8558", leaf, none)
{
    call.r(t0) = 0x370000ull;
    call.r(a1) = Call::sx(0u + 0xfffffde3u);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t0) + 0xfffff850u));
    call.r(a2) = Call::sx(0u + 0xcu);
    call.r(t1) = 0x800000ull;
    call.r(a3) = 0x370000ull;
    call.r(a0) = Call::sx(call.w(a0) + 0x100u);
    call.r(at) = 0xffffffffc06c0000ull;
    call.r(at) = call.r(at) | 0xcccdull;
    call.fbits(2) = call.w(at);
    call.r(v0) = call.load<uint64_t>(call.w(a0) + 0xb0u);
    call.r(v1) = call.load<uint64_t>(call.w(a0) + 0xc0u);
    call.r(v0) = call.r(v0) & call.r(a1);
    call.r(at) = 0x41800000ull;
    call.fbits(1) = call.w(at);
    call.r(v0) = call.r(v0) | call.r(a2);
    call.r(v1) = call.r(v1) | call.r(t1);
    call.store<uint64_t>(call.w(a0) + 0xb0u, call.r(v0));
    call.store<uint64_t>(call.w(a0) + 0xc0u, call.r(v1));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3) + 0xfffff350u));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0)));
    call.fbits(0) = call.load<uint32_t>(call.w(v1) + 0x584u);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(a1) = Call::sx(call.fbits(8));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t0) + 0xfffff850u));
    call.r(a2) = 0xffffffff80070000ull;
    call.r(a2) = call.r(a2) | 0xff3full;
    call.r(a2) = call.r(a2) << 13;
    call.r(a2) = call.r(a2) | 0x1ffeull;
    call.r(a1) = call.r(a1) << 32;
    call.r(a0) = Call::sx(call.w(a0) + 0x100u);
    call.r(v0) = call.load<uint64_t>(call.w(a0) + 0xb0u);
    call.r(v1) = call.load<uint64_t>(call.w(a0) + 0xc0u);
    call.r(v0) = call.r(v0) & call.r(a2);
    call.r(v0) = call.r(v0) | call.r(a1);
    call.r(v1) = call.r(v1) | call.r(t1);
    call.store<uint64_t>(call.w(a0) + 0xc0u, call.r(v1));
    { call.store<uint64_t>(call.w(a0) + 0xb0u, call.r(v0)); return; }
}

// Fills four floats at a0 (+0, +4, +0x10, +0x14) from a1: 2*a1/256 plus half of (a1-1)&1, and 256>>a1 /256
// added; {0, 0, 1, 1} when a1 <= 0.
TTA_ROUTINE(0x1ccf60, "fn_1ccf60", leaf, none)
{
    { const bool c = l13Sgn(call.r(a1)) > 0; call.r(v0) = Call::sx(call.w(a1) + 0xffffffffu); if (c) { goto L_1ccf84; } }
    call.r(at) = 0x3f800000ull;
    call.fbits(0) = call.w(at);
    call.store<uint32_t>(call.w(a0), 0u);
    call.store<uint32_t>(call.w(a0) + 0x14u, call.fbits(0));
    call.store<uint32_t>(call.w(a0) + 0x4u, 0u);
    { call.store<uint32_t>(call.w(a0) + 0x10u, call.fbits(0)); return; }
L_1ccf84:;
    call.r(v1) = Call::sx(call.w(a1) << 1);
    call.r(v0) = call.r(v0) & 0x1ull;
    call.fbits(0) = call.w(v1);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(3) = call.w(v0);
    call.fbits(3) = bozo::ps2f::fromInt(call.fbits(3));
    call.r(at) = 0x3b800000ull;
    call.fbits(4) = call.w(at);
    call.r(at) = 0x3f000000ull;
    call.fbits(2) = call.w(at);
    call.r(v0) = Call::sx(0u + 0x100u);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(4));
    call.r(v0) = Call::sx(static_cast<uint32_t>(static_cast<int32_t>(call.w(v0)) >> (call.w(a1) & 31u)));
    call.fbits(3) = bozo::fmul(call.ctx, call.fbits(3), call.fbits(2));
    call.fbits(1) = call.w(v0);
    call.fbits(1) = bozo::ps2f::fromInt(call.fbits(1));
    call.fbits(2) = 0u;
    call.fbits(3) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(3));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(4));
    call.store<uint32_t>(call.w(a0), call.fbits(3));
    call.store<uint32_t>(call.w(a0) + 0x4u, call.fbits(0));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0));
    call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(3));
    call.store<uint32_t>(call.w(a0) + 0x14u, call.fbits(0));
    { call.store<uint32_t>(call.w(a0) + 0x10u, call.fbits(1)); return; }
}

// A timer step: sets bit 0 of the flags (+0x84) when the time (+0xA4) passes the limit (+0xA0 -> +4); while
// bit 0 is set sets bit 29, else clears it and advances the time by f12.
TTA_ROUTINE(0x232a10, "fn_232a10", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xa0u));
    call.fbits(0) = 0u;
    call.fbits(1) = call.load<uint32_t>(call.w(v0) + 0x4u);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(1)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x84u)); goto L_232a50; } }
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0xa4u);
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); if (c) { call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x84u)); goto L_232a50; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x84u));
    call.r(v0) = call.r(v0) | 0x1ull;
    call.store<uint32_t>(call.w(a0) + 0x84u, call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x84u));
L_232a50:;
    call.r(v0) = call.r(v1) & 0x1ull;
    { const bool c = call.r(v0) == 0ull; if (c) { call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0xa4u); goto L_232a6c; } }
    call.r(v0) = 0x20000000ull;
    call.r(v0) = call.r(v1) | call.r(v0);
    { call.store<uint32_t>(call.w(a0) + 0x84u, call.w(v0)); return; }
L_232a6c:;
    call.r(v0) = 0xffffffffdfff0000ull;
    call.r(v0) = call.r(v0) | 0xffffull;
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(12));
    call.r(v0) = call.r(v1) & call.r(v0);
    call.store<uint32_t>(call.w(a0) + 0x84u, call.w(v0));
    { call.store<uint32_t>(call.w(a0) + 0xa4u, call.fbits(0)); return; }
}

// The next time after f12 for a repeat mode (+8): 2 holds f12, 1 adds f14, else the next multiple of the
// period f13 (minus 1 when it does not pass f12 + f14), capped at f12 + f14.
TTA_ROUTINE(0x13fbd0, "fn_13fbd0", leaf, f0)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x8u));
    call.r(v0) = Call::sx(0u + 0x2u);
    { const bool c = call.r(v1) != call.r(v0); call.fbits(1) = call.fbits(13); if (c) { goto L_13fbe8; } }
    { call.fbits(0) = call.fbits(12); return; }
L_13fbe8:;
    call.r(v0) = Call::sx(0u + 0x1u);
    { const bool c = call.r(v1) != call.r(v0);  if (c) { goto L_13fbfc; } }
    { call.fbits(0) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(14)); return; }
L_13fbfc:;
    call.fbits(0) = bozo::fdiv(call.ctx, call.fbits(12), call.fbits(1));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(0));
    call.r(v0) = Call::sx(call.fbits(8));
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    call.fbits(13) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(14));
    call.fbits(0) = call.w(v0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.fbits(12) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(12), call.fbits(13)));
    { const bool c = !bozo::fcond(call.ctx);  if (c) { goto L_13fc48; } }
    call.r(at) = 0x3f800000ull;
    call.fbits(0) = call.w(at);
    { call.fbits(0) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(0)); return; }
L_13fc48:;
    { call.fbits(0) = call.fbits(13); return; }
}

// A speed clamped to [min, max]: the smaller of +8 + +0xC*f12 and +0x10 + +0x14*f12, raised to +0x18,
// lowered to +0x1C.
TTA_ROUTINE(0x24e3d8, "fn_24e3d8", leaf, f0)
{
    call.fbits(1) = call.load<uint32_t>(call.w(a0) + 0xcu);
    call.fbits(2) = call.load<uint32_t>(call.w(a0) + 0x14u);
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(12));
    call.fbits(3) = call.load<uint32_t>(call.w(a0) + 0x8u);
    call.fbits(2) = bozo::fmul(call.ctx, call.fbits(2), call.fbits(12));
    call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x10u);
    call.fbits(5) = call.load<uint32_t>(call.w(a0) + 0x1cu);
    call.fbits(3) = bozo::fadd(call.ctx, call.fbits(3), call.fbits(1));
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(2));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(3), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); call.fbits(4) = call.load<uint32_t>(call.w(a0) + 0x18u); if (c) { goto L_24e410; } }
    call.fbits(0) = call.fbits(3);
L_24e410:;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(4)));
    { const bool c = !bozo::fcond(call.ctx);  if (c) { goto L_24e428; } }
    { call.fbits(0) = call.fbits(4); return; }
L_24e428:;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(5), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); if (c) { call.fbits(0) = call.fbits(5); goto L_24e438; } }
L_24e438:;
    {  return; }
}

// Writes the four bytes of the halfwords 0x100 and 4 (through a stack slot) to a0.
TTA_ROUTINE(0x1e15d0, "fn_1e15d0", leaf, none)
{
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.r(v0) = Call::sx(0u + 0x4u);
    call.r(v1) = Call::sx(0u + 0x100u);
    call.store<uint16_t>(call.w(sp) + 0x2u, static_cast<uint16_t>(call.w(v0)));
    call.store<uint16_t>(call.w(sp), static_cast<uint16_t>(call.w(v1)));
    call.r(v1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(sp))));
    call.r(a1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(sp) + 0x1u)));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(call.w(a0) + 0x1u, static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(sp) + 0x2u)));
    call.r(a1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(sp) + 0x3u)));
    call.store<uint8_t>(call.w(a0) + 0x2u, static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>(call.w(a0) + 0x3u, static_cast<uint8_t>(call.w(a1)));
    { call.r(sp) = Call::sx(call.w(sp) + 0x10u); return; }
}

// Compares two 128-bit keys (a0 and *a1) as unsigned doublewords, high first: -1, 0 or 1.
TTA_ROUTINE(0x24b680, "fn_24b680", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(a2) = call.load<uint64_t>(call.w(a0));
    call.r(v1) = call.load<uint64_t>(call.w(v0));
    { const bool c = call.r(a2) != call.r(v1); if (c) { call.r(v1) = call.r(a2) < call.r(v1) ? 1u : 0u; goto L_24b6b8; } }
    call.r(a0) = call.load<uint64_t>(call.w(a0) + 0x8u);
    call.r(a1) = call.load<uint64_t>(call.w(v0) + 0x8u);
    call.r(v0) = call.r(a0) < call.r(a1) ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; call.r(v0) = call.r(a1) < call.r(a0) ? 1u : 0u; if (c) { goto L_24b6b0; } }
    call.r(a0) = Call::sx(0u + 0xffffffffu); goto L_24b6c4;
L_24b6b0:;
    call.r(a0) = call.r(v0) + 0ull; goto L_24b6c4;
L_24b6b8:;
    call.r(a0) = Call::sx(0u + 0x1u);
    call.r(v0) = Call::sx(0u + 0xffffffffu);
    if (call.r(v1) != 0) call.r(a0) = call.r(v0);
L_24b6c4:;
    { call.r(v0) = call.r(a0) + 0ull; return; }
}

// Finds the node of the list at *0x3B9C58 (next at +0) whose key (+0x10) is a0; null if none.
TTA_ROUTINE(0x1d8060, "fn_1d8060", leaf, v0)
{
    switch (call.from)
    {
    case 0x1d8078: goto L_1d8078;
    default: break;
    }
    call.r(v0) = 0x3b0000ull;
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v0) + 0xffff9c58u));
    { const bool c = call.r(v1) == 0ull; call.store<uint32_t>(call.w(sp), call.w(a0)); if (c) { goto L_1d8090; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x10u));
L_1d8078:;
    { const bool c = call.r(v0) != call.r(a0); if (c) { call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1))); goto L_1d8088; } }
    call.r(v0) = call.r(v1) + 0ull; goto L_1d8094;
L_1d8088:;
    { const bool c = call.r(v1) != 0ull; if (c) { call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1) + 0x10u)); if (call.checkpoint(32, 0x1d8078)) return; goto L_1d8078; } }
L_1d8090:;
    call.r(v0) = 0ull + 0ull;
L_1d8094:;
    { call.r(sp) = Call::sx(call.w(sp) + 0x10u); return; }
}
TTA_RESUMES(0x1d8060, 0x1d8078);

// The sum, as a float, of the first min(+4, a1) integers from a0 + 0x4C.
TTA_ROUTINE(0x174118, "fn_174118", leaf, f0)
{
    switch (call.from)
    {
    case 0x174138: goto L_174138;
    default: break;
    }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x4u));
    call.fbits(1) = 0u;
    call.r(v0) = l13Sgn(call.r(v1)) < l13Sgn(call.r(a1)) ? 1u : 0u;
    if (call.r(v0) == 0) call.r(v1) = call.r(a1);
    call.r(v0) = call.r(v1) + 0ull;
    { const bool c = l13Sgn(call.r(v0)) <= 0; call.r(a0) = Call::sx(call.w(a0) + 0x4cu); if (c) { goto L_174150; } }
L_174138:;
    call.fbits(0) = call.load<uint32_t>(call.w(a0));
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.r(v0) = Call::sx(call.w(v0) + 0xffffffffu);
    call.r(a0) = Call::sx(call.w(a0) + 0x4u);
    { const bool c = call.r(v0) != 0ull; call.fbits(1) = bozo::fadd(call.ctx, call.fbits(1), call.fbits(0)); if (c) { if (call.checkpoint(32, 0x174138)) return; goto L_174138; } }
L_174150:;
    { call.fbits(0) = call.fbits(1); return; }
}
TTA_RESUMES(0x174118, 0x174138);

// The number of entries whose halfword is 1 among the first +0xA (halfword) entries of 4 bytes from
// a0 + 0x70.
TTA_ROUTINE(0x1d9d58, "fn_1d9d58", leaf, v0)
{
    switch (call.from)
    {
    case 0x1d9d70: goto L_1d9d70;
    default: break;
    }
    call.r(v0) = static_cast<uint64_t>(static_cast<int16_t>(call.load<uint16_t>(call.w(a0) + 0xau)));
    { const bool c = l13Sgn(call.r(v0)) <= 0; call.r(a1) = 0ull + 0ull; if (c) { goto L_1d9d8c; } }
    call.r(a0) = Call::sx(call.w(a0) + 0x70u);
    call.r(a2) = call.r(v0) + 0ull;
L_1d9d70:;
    call.r(v0) = call.load<uint16_t>(call.w(a0));
    call.r(v1) = Call::sx(call.w(a1) + 0x1u);
    call.r(a0) = Call::sx(call.w(a0) + 0x4u);
    call.r(a2) = Call::sx(call.w(a2) + 0xffffffffu);
    call.r(v0) = call.r(v0) ^ 0x1ull;
    { const bool c = call.r(a2) != 0ull; if (call.r(v0) == 0) call.r(a1) = call.r(v1); if (c) { if (call.checkpoint(32, 0x1d9d70)) return; goto L_1d9d70; } }
L_1d9d8c:;
    { call.r(v0) = call.r(a1) + 0ull; return; }
}
TTA_RESUMES(0x1d9d58, 0x1d9d70);

// The record at 0x3A2100, set up on first use (+0 = 0x37FC68, +4 = 0x380208, the flag at 0x3A2108).
TTA_ROUTINE(0x164400, "fn_164400", leaf, v0)
{
    call.r(a3) = 0x3a0000ull;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a3) + 0x2108u));
    { const bool c = call.r(v0) != 0ull; call.r(a2) = 0x3a0000ull; if (c) { goto L_164434; } }
    call.r(v0) = 0x380000ull;
    call.r(v1) = 0x380000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0x208u);
    call.r(a0) = Call::sx(call.w(a2) + 0x2100u);
    call.store<uint32_t>(call.w(a0) + 0x4u, call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) + 0xfffffc68u);
    call.r(a1) = Call::sx(0u + 0x1u);
    call.store<uint32_t>(call.w(a2) + 0x2100u, call.w(v1));
    call.store<uint32_t>(call.w(a3) + 0x2108u, call.w(a1));
L_164434:;
    { call.r(v0) = Call::sx(call.w(a2) + 0x2100u); return; }
}

// Folds the count at a1 back below 2000 (moving a0 on by 4 when it does); returns a0, or 0 when the count
// is above 31.
TTA_ROUTINE(0x1752d0, "fn_1752d0", leaf, v0)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(v0) = l13Sgn(call.r(v1)) < 2000ll ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; if (c) { call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1))); goto L_1752f0; } }
    call.r(v0) = Call::sx(call.w(v1) + 0xfffff830u);
    call.r(a0) = Call::sx(call.w(a0) + 0x4u);
    call.store<uint32_t>(call.w(a1), call.w(v0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1)));
L_1752f0:;
    call.r(v1) = Call::sx(0u + 0x1fu);
    call.r(v1) = l13Sgn(call.r(v1)) < l13Sgn(call.r(v0)) ? 1u : 0u;
    call.r(v0) = 0ull + 0ull;
    { if (call.r(v1) == 0) call.r(v0) = call.r(a0); return; }
}

// Sets the word at +8 of entry a0 (byte) of the 0x28-byte table at 0x36AFF8 to f12 times 1200, as an integer.
TTA_ROUTINE(0x1c7540, "fn_1c7540", leaf, none)
{
    call.r(at) = 0x44960000ull;
    call.fbits(0) = call.w(at);
    call.r(a0) = call.r(a0) & 0xffull;
    call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(0));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(12));
    call.r(a1) = Call::sx(call.fbits(8));
    call.r(v1) = Call::sx(0u + 0x28u);
    call.r(v0) = 0x370000ull;
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(a0), call.w(v1));
    call.r(v0) = Call::sx(call.w(v0) + 0xffffaff8u);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
    { call.store<uint32_t>(call.w(v0) + 0x8u, call.w(a1)); return; }
}

// True when a0 holds the tag 'seqb' (0x62716573) followed by version 3.
TTA_ROUTINE(0x26cbf0, "fn_26cbf0", leaf, v0)
{
    call.r(v0) = 0x62710000ull;
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v0) = call.r(v0) | 0x6573ull;
    { const bool c = call.r(v1) != call.r(v0); call.r(v0) = Call::sx(0u + 0x3u); if (c) { goto L_26cc10; } }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0x4u));
    { const bool c = call.r(v1) == call.r(v0);  if (c) { goto L_26cc18; } }
L_26cc10:;
    { call.r(v0) = 0ull + 0ull; return; }
L_26cc18:;
    { call.r(v0) = Call::sx(0u + 0x1u); return; }
}

// Initialises a record at a0: position f12/f13, a1 at +0x1C, a2 at +0xC, +8 = 0x1000000 when a3 is set else
// 0x800000, +0x18 and +0x20 cleared.
TTA_ROUTINE(0x16c4a8, "fn_16c4a8", leaf, none)
{
    call.store<uint32_t>(call.w(a0), call.fbits(12));
    call.store<uint32_t>(call.w(a0) + 0x4u, call.fbits(13));
    call.store<uint32_t>(call.w(a0) + 0x1cu, call.w(a1));
    call.store<uint32_t>(call.w(a0) + 0x18u, 0u);
    call.store<uint32_t>(call.w(a0) + 0x20u, 0u);
    { const bool c = call.r(a3) != 0ull; call.r(v0) = 0x1000000ull; if (c) { goto L_16c4c8; } }
    call.r(v0) = 0x800000ull;
L_16c4c8:;
    call.store<uint32_t>(call.w(a0) + 0x8u, call.w(v0));
    { call.store<uint32_t>(call.w(a0) + 0xcu, call.w(a2)); return; }
}

// Pushes the node a1 at the head of the doubly linked list a0 (next at +0, prev at +4).
TTA_ROUTINE(0x1b8c08, "fn_1b8c08", leaf, none)
{
    { const bool c = call.r(a0) == 0ull;  if (c) { goto L_1b8c2c; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.store<uint32_t>(call.w(a1) + 0x4u, call.w(a0));
    call.store<uint32_t>(call.w(a1), call.w(v0));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    { const bool c = call.r(v0) != 0ull; if (c) { call.store<uint32_t>(call.w(v0) + 0x4u, call.w(a1)); goto L_1b8c28; } }
L_1b8c28:;
    call.store<uint32_t>(call.w(a0), call.w(a1));
L_1b8c2c:;
    {  return; }
}

// Clears the back pointer of a0's record (+0xC) when it points at a0.
TTA_ROUTINE(0x245728, "fn_245728", leaf, none)
{
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xcu));
    { const bool c = call.r(v1) == 0ull;  if (c) { goto L_245740; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    { const bool c = call.r(v0) == call.r(a0); if (c) { call.store<uint32_t>(call.w(v1), 0u); goto L_245740; } }
L_245740:;
    {  return; }
}

// Pushes the node a1 on the singly linked list at a0 + 0xC and counts it (+0xA).
TTA_ROUTINE(0x1ba6d8, "fn_1ba6d8", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0) + 0xcu));
    call.store<uint32_t>(call.w(a1), call.w(v0));
    call.store<uint32_t>(call.w(a0) + 0xcu, call.w(a1));
    call.r(v0) = call.load<uint16_t>(call.w(a0) + 0xau);
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    { call.store<uint16_t>(call.w(a0) + 0xau, static_cast<uint16_t>(call.w(v0))); return; }
}

// Sets the byte at +7 to 1 when it is clear.
TTA_ROUTINE(0x161b80, "fn_161b80", leaf, none)
{
    call.r(v0) = call.load<uint8_t>(call.w(a0) + 0x7u);
    { const bool c = call.r(v0) != 0ull; call.r(v0) = Call::sx(0u + 0x1u); if (c) { goto L_161b90; } }
    call.store<uint8_t>(call.w(a0) + 0x7u, static_cast<uint8_t>(call.w(v0)));
L_161b90:;
    {  return; }
}

// Adds f12 to the float at 0x35B42C.
TTA_ROUTINE(0x13e830, "fn_13e830", leaf, none)
{
    call.r(v0) = 0x360000ull;
    call.fbits(0) = call.load<uint32_t>(call.w(v0) + 0xffffb42cu);
    call.fbits(0) = bozo::fadd(call.ctx, call.fbits(0), call.fbits(12));
    { call.store<uint32_t>(call.w(v0) + 0xffffb42cu, call.fbits(0)); return; }
}

// Copies a 12-byte vector from a1 to a0 + 0x4F0.
TTA_ROUTINE(0x11dee0, "fn_11dee0", leaf, none)
{
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1) + 0x8u));
    call.r(v1) = call.load<uint64_t>(call.w(a1));
    call.store<uint32_t>(call.w(a0) + 0x4f8u, call.w(v0));
    { call.store<uint64_t>(call.w(a0) + 0x4f0u, call.r(v1)); return; }
}

// True when the byte a0 is in 11..14.
TTA_ROUTINE(0x140ad0, "fn_140ad0", leaf, v0)
{
    call.r(v0) = Call::sx(call.w(a0) + 0xfffffff5u);
    call.r(v0) = call.r(v0) & 0xffull;
    { call.r(v0) = call.r(v0) < 0x4ull ? 1u : 0u; return; }
}

// Stores 16 to *a1; returns 0xC0.
TTA_ROUTINE(0x232950, "fn_232950", leaf, v0)
{
    call.r(v1) = Call::sx(0u + 0x10u);
    call.r(v0) = Call::sx(0u + 0xc0u);
    { call.store<uint32_t>(call.w(a1), call.w(v1)); return; }
}

// 0x60 when a0 is null, else 0.
TTA_ROUTINE(0x232e50, "fn_232e50", leaf, v0)
{
    call.r(v0) = Call::sx(0u + 0x60u);
    { if (call.r(a0) != 0) call.r(v0) = 0ull; return; }
}

// 0x50 when a0 is null, else 0.
TTA_ROUTINE(0x240178, "fn_240178", leaf, v0)
{
    call.r(v0) = Call::sx(0u + 0x50u);
    { if (call.r(a0) != 0) call.r(v0) = 0ull; return; }
}

// The address 0x3A1900.
TTA_ROUTINE(0x110438, "fn_110438", leaf, v0)
{
    call.r(v0) = 0x3a0000ull;
    { call.r(v0) = Call::sx(call.w(v0) + 0x1900u); return; }
}

// Stores a0 to a1 + 0xA0; returns a1.
TTA_ROUTINE(0x242b50, "fn_242b50", leaf, v0)
{
    call.r(v0) = call.r(a1) + 0ull;
    { call.store<uint32_t>(call.w(v0) + 0xa0u, call.w(a0)); return; }
}

// The float at a0 + 4.
TTA_ROUTINE(0x19b588, "fn_19b588", leaf, f0)
{
    { call.fbits(0) = call.load<uint32_t>(call.w(a0) + 0x4u); return; }
}

// Returns 0.
TTA_ROUTINE(0x15e080, "fn_15e080", leaf, v0)
{
    { call.r(v0) = 0ull + 0ull; return; }
}
