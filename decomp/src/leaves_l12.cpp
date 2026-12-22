// Small leaf routines, batch l12 (decomp/README.md, "Next"). Same rules as leaves.cpp: each does exactly what the
// original does to memory and to every register it writes, temporaries included. Written close to the original's
// instruction order (its branches as gotos) so that every register, flag and memory access matches; the FPU and VU0
// work goes through the engine's helpers (bozo/recomp.h), as the recompiled code does.
//
// Skipped: none.
#include "tta/decomp/routine.h"
#include "bozo/recomp.h"

#include <cstring>

namespace
{
    using tta::decomp::Call;
    constexpr int at = 1, v0 = 2, v1 = 3, a0 = 4, a1 = 5, a2 = 6, a3 = 7, t0 = 8, t1 = 9, t2 = 10, t3 = 11, t4 = 12,
                  t5 = 13, t6 = 14, t7 = 15, t8 = 24, sp = 29;
    inline int64_t l12_sgn(uint64_t v) { return static_cast<int64_t>(v); }
}

// Steers a record (a0) at its target (+0x60C): when the target is not done (+0x40) and the planar offset to it is
// under its radius (+0x44) or over ~0.457, the offset through the matrix at +0x10 is kept at +0x620 and, normalized,
// at +0x60 (its length at +0x7C, the target's +0x44 = that length); else the offset is kept, the target's +0x44 set
// to 1e6 and its done flag raised.
TTA_ROUTINE(0x132340, "fn_132340", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    auto &acc = call.ctx->vu0_acc;
    call.r(a2) = call.r(a0);
    call.r(sp) = Call::sx(call.w(sp) + 0xffffffe0u);
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(a2) + 0x74u)));
    { const bool c = call.r(a1) == 0ull; call.r(a0) = 0ull; if (c) { goto L_132364; } }
    call.r(v1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(a1))));
    call.r(v0) = Call::sx(0x1u);
    { const bool c = call.r(v1) == call.r(v0); if (c) { call.r(a0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x4u))); goto L_132364; } }
L_132364:;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a2) + 0x60cu)));
    call.r(v0) = call.load<uint8_t>((call.w(v1) + 0x40u));
    { const bool c = call.r(v0) != 0ull; call.r(a1) = Call::sx(call.w(a2) + 0x40u); if (c) { goto L_1324f0; } }
    call.fbits(2) = call.load<uint32_t>((call.w(v1) + 0x20u));
    call.fbits(0) = call.load<uint32_t>((call.w(a2) + 0x40u));
    call.store<uint32_t>((call.w(sp) + 0x4u), 0u);
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(0), call.fbits(2));
    call.fbits(1) = call.load<uint32_t>((call.w(a1) + 0x8u));
    call.store<uint32_t>(call.w(sp), call.fbits(0));
    call.fbits(2) = call.load<uint32_t>((call.w(v1) + 0x28u));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(2));
    call.store<uint32_t>((call.w(sp) + 0x8u), call.fbits(1));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(sp), &vf[10]);
    bozo::vu0::add(call.ctx, vf[31], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[10], vf[9], vf[10], 15);
    bozo::vu0::add(call.ctx, acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[31], bozo::vu0::bc(vf[10], 2), 8);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(0) = call.w(t0);
    call.fbits(2) = bozo::fsqrt(call.ctx, call.fbits(0));
    call.fbits(1) = call.load<uint32_t>((call.w(v1) + 0x44u));
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(2), call.fbits(1)));
    { const bool c = bozo::fcond(call.ctx); call.r(a0) = Call::sx(call.w(a0) + 0xd0u); if (c) { goto L_1323f8; } }
    call.r(at) = 0x3eea0000ull;
    call.r(at) = call.r(at) | 0x2577ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(0), call.fbits(2)));
    { const bool c = !bozo::fcond(call.ctx); call.r(v1) = Call::sx(call.w(v1) + 0x20u); if (c) { goto L_1324b4; } }
L_1323f8:;
    call.r(v1) = Call::sx(call.w(sp) + 0x10u);
    call.r(v0) = Call::sx(call.w(a2) + 0x10u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[1]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x10u), &vf[2]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x20u), &vf[3]);
    bozo::load128(call.ram, call.ctx, call.rt, (call.w(v0) + 0x30u), &vf[4]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[10]);
    bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[9], 0), 14);
    bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[9], 1), 14);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[3], bozo::vu0::bc(vf[9], 2), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v1), &vf[10]);
    call.r(a0) = call.r(v1);
    call.r(v0) = call.load<uint64_t>((call.w(sp) + 0x10u));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(sp) + 0x18u)));
    call.store<uint64_t>((call.w(a2) + 0x620u), call.r(v0));
    call.store<uint32_t>((call.w(a2) + 0x628u), call.w(v1));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a0), &vf[11]);
    bozo::vu0::add(call.ctx, vf[12], vf[0], bozo::vu0::bc(vf[0], 3), 8);
    bozo::vu0::mul(call.ctx, vf[10], vf[9], vf[9], 14);
    bozo::vu0::add(call.ctx, acc, vf[10], bozo::vu0::bc(vf[10], 1), 8);
    bozo::vu0::madd(call.ctx, vf[10], acc, vf[12], bozo::vu0::bc(vf[10], 2), 8);
    call.ctx->vu0_q_bits = bozo::vu0::rsqrt(call.ctx, vf[0].u[3], vf[10].u[0]);
    std::memcpy(&call.ctx->r[t0], &vf[10], 16);
    call.fbits(1) = call.w(t0);
    call.fbits(1) = bozo::fsqrt(call.ctx, call.fbits(1));
    /* vwaitq: Q is ready at once */
    bozo::vu0::mul(call.ctx, vf[11], vf[9], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a0), &vf[11]);
    call.r(at) = 0x30800000ull;
    call.fbits(0) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); call.r(v0) = call.load<uint64_t>((call.w(sp) + 0x10u)); if (c) { goto L_132498; } }
    call.store<uint64_t>(call.w(a0), 0ull);
    call.store<uint32_t>((call.w(a0) + 0x8u), 0u);
    call.r(v0) = call.load<uint64_t>((call.w(sp) + 0x10u));
L_132498:;
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(sp) + 0x18u)));
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(a2) + 0x60cu)));
    call.store<uint64_t>((call.w(a2) + 0x60u), call.r(v0));
    call.store<uint32_t>((call.w(a2) + 0x68u), call.w(v1));
    call.store<uint32_t>((call.w(a2) + 0x7cu), call.fbits(1));
    call.store<uint32_t>((call.w(a0) + 0x44u), call.fbits(2)); goto L_1324f0;
L_1324b4:;
    call.r(v0) = Call::sx(call.w(a2) + 0x620u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[9]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &vf[10]);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v0), &vf[11]);
    bozo::vu0::sub(call.ctx, vf[11], vf[9], vf[10], 14);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &vf[11]);
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(a2) + 0x60cu)));
    call.r(v1) = Call::sx(0x1u);
    call.r(at) = 0x49740000ull;
    call.r(at) = call.r(at) | 0x2400ull;
    call.fbits(0) = call.w(at);
    call.store<uint32_t>((call.w(a0) + 0x44u), call.fbits(0));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a2) + 0x60cu)));
    call.store<uint8_t>((call.w(v0) + 0x40u), static_cast<uint8_t>(call.w(v1)));
L_1324f0:;
    { call.r(sp) = Call::sx(call.w(sp) + 0x20u); return; }
}

// Writes a 0x40-byte record at a0 from a1: a fixed header (0x0205, 0x0040), the word at a1, 32 bytes from *(a1 +
// 0x1C), then a1's words +0x18, +4..+0x14 (unaligned copies).
TTA_ROUTINE(0x1e1868, "fn_1e1868", leaf, none)
{
    call.r(sp) = Call::sx(call.w(sp) + 0xfffffff0u);
    call.r(v0) = Call::sx(0x40u);
    call.store<uint16_t>((call.w(sp) + 0x2u), static_cast<uint16_t>(call.w(v0)));
    call.r(v1) = Call::sx(0x205u);
    call.store<uint16_t>(call.w(sp), static_cast<uint16_t>(call.w(v1)));
    call.r(v1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>(call.w(sp))));
    call.r(a2) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(sp) + 0x1u))));
    call.store<uint8_t>(call.w(a0), static_cast<uint8_t>(call.w(v1)));
    call.store<uint8_t>((call.w(a0) + 0x1u), static_cast<uint8_t>(call.w(a2)));
    call.r(t1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(sp) + 0x2u))));
    call.r(v1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(sp) + 0x3u))));
    call.store<uint8_t>((call.w(a0) + 0x2u), static_cast<uint8_t>(call.w(t1)));
    call.store<uint8_t>((call.w(a0) + 0x3u), static_cast<uint8_t>(call.w(v1)));
    call.r(t0) = bozo::lwl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x3u), call.r(t0));
    call.r(t0) = bozo::lwr(call.ram, call.ctx, call.rt, call.w(a1), call.r(t0));
    bozo::swl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x7u), call.r(t0));
    bozo::swr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x4u), call.r(t0));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x1cu)));
    call.r(a3) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(v1) + 0x7u), call.r(a3));
    call.r(a3) = bozo::ldr(call.ram, call.ctx, call.rt, call.w(v1), call.r(a3));
    call.r(t0) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(v1) + 0xfu), call.r(t0));
    call.r(t0) = bozo::ldr(call.ram, call.ctx, call.rt, (call.w(v1) + 0x8u), call.r(t0));
    call.r(t1) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(v1) + 0x17u), call.r(t1));
    call.r(t1) = bozo::ldr(call.ram, call.ctx, call.rt, (call.w(v1) + 0x10u), call.r(t1));
    call.r(a2) = bozo::ldl(call.ram, call.ctx, call.rt, (call.w(v1) + 0x1fu), call.r(a2));
    call.r(a2) = bozo::ldr(call.ram, call.ctx, call.rt, (call.w(v1) + 0x18u), call.r(a2));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(a0) + 0xfu), call.r(a3));
    bozo::sdr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x8u), call.r(a3));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x17u), call.r(t0));
    bozo::sdr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x10u), call.r(t0));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x1fu), call.r(t1));
    bozo::sdr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x18u), call.r(t1));
    bozo::sdl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x27u), call.r(a2));
    bozo::sdr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x20u), call.r(a2));
    call.r(a3) = bozo::lwl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x1bu), call.r(a3));
    call.r(a3) = bozo::lwr(call.ram, call.ctx, call.rt, (call.w(a1) + 0x18u), call.r(a3));
    bozo::swl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x2bu), call.r(a3));
    bozo::swr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x28u), call.r(a3));
    call.r(a2) = bozo::lwl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x7u), call.r(a2));
    call.r(a2) = bozo::lwr(call.ram, call.ctx, call.rt, (call.w(a1) + 0x4u), call.r(a2));
    bozo::swl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x2fu), call.r(a2));
    bozo::swr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x2cu), call.r(a2));
    call.r(v1) = bozo::lwl(call.ram, call.ctx, call.rt, (call.w(a1) + 0xbu), call.r(v1));
    call.r(v1) = bozo::lwr(call.ram, call.ctx, call.rt, (call.w(a1) + 0x8u), call.r(v1));
    bozo::swl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x33u), call.r(v1));
    bozo::swr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x30u), call.r(v1));
    call.r(t1) = bozo::lwl(call.ram, call.ctx, call.rt, (call.w(a1) + 0xfu), call.r(t1));
    call.r(t1) = bozo::lwr(call.ram, call.ctx, call.rt, (call.w(a1) + 0xcu), call.r(t1));
    bozo::swl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x37u), call.r(t1));
    bozo::swr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x34u), call.r(t1));
    call.r(t0) = bozo::lwl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x13u), call.r(t0));
    call.r(t0) = bozo::lwr(call.ram, call.ctx, call.rt, (call.w(a1) + 0x10u), call.r(t0));
    bozo::swl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x3bu), call.r(t0));
    bozo::swr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x38u), call.r(t0));
    call.r(a3) = bozo::lwl(call.ram, call.ctx, call.rt, (call.w(a1) + 0x17u), call.r(a3));
    call.r(a3) = bozo::lwr(call.ram, call.ctx, call.rt, (call.w(a1) + 0x14u), call.r(a3));
    bozo::swl(call.ram, call.ctx, call.rt, (call.w(a0) + 0x3fu), call.r(a3));
    bozo::swr(call.ram, call.ctx, call.rt, (call.w(a0) + 0x3cu), call.r(a3));
    { call.r(sp) = Call::sx(call.w(sp) + 0x10u); return; }
}

// Picks an entry from the list at 0x3A9C50 (+8, next at +0): of the entries with the smallest +0x18 (all, when the
// byte at +0x131 is set), the one with the smallest key (+0x10, or *(key + 4) for a pointer) at or above the
// threshold at +0x38, else the smallest key below it.
TTA_ROUTINE(0x1d8450, "fn_1d8450", leaf, v0)
{
    switch (call.from)
    {
    case 0x1d8488: goto L_1d8488;
    default: break;
    }
    call.r(v0) = 0x3b0000ull;
    call.r(a3) = 0x7fff0000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0xffff9c50u);
    call.r(a1) = 0x7fff0000ull;
    call.r(a2) = 0x7fff0000ull;
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x8u)));
    call.r(a3) = call.r(a3) | 0xffffull;
    call.r(a1) = call.r(a1) | 0xffffull;
    call.r(a2) = call.r(a2) | 0xffffull;
    call.r(t0) = 0ull;
    { const bool c = call.r(a0) == 0ull; call.r(t1) = 0ull; if (c) { goto L_1d8530; } }
    call.r(t2) = call.r(v0);
    call.r(t3) = call.load<uint8_t>((call.w(t2) + 0x131u));
L_1d8488:;
    { const bool c = call.r(t3) != 0ull; if (c) { call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x10u))); goto L_1d84c8; } }
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x18u)));
    call.r(v0) = l12_sgn(call.r(a3)) < l12_sgn(call.r(v1)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; if (c) { call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0))); goto L_1d8528; } }
    call.r(v0) = l12_sgn(call.r(v1)) < l12_sgn(call.r(a3)) ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x10u))); if (c) { goto L_1d84c8; } }
    call.r(a2) = 0x7fff0000ull;
    call.r(a1) = 0x7fff0000ull;
    call.r(a3) = call.r(v1);
    call.r(t1) = 0ull;
    call.r(t0) = 0ull;
    call.r(a2) = call.r(a2) | 0xffffull;
    call.r(a1) = call.r(a1) | 0xffffull;
L_1d84c8:;
    call.r(v1) = call.r(v0);
    call.r(v0) = call.r(v0) < 0x200ull ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; if (c) { call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x4u))); goto L_1d84d8; } }
L_1d84d8:;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(t2) + 0x38u)));
    call.r(v0) = l12_sgn(call.r(v1)) < l12_sgn(call.r(v0)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull;  if (c) { goto L_1d8504; } }
    { const bool c = call.r(t0) == 0ull; call.r(v0) = l12_sgn(call.r(v1)) < l12_sgn(call.r(a1)) ? 1u : 0u; if (c) { goto L_1d84f8; } }
    { const bool c = call.r(v0) == 0ull; if (c) { call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0))); goto L_1d8528; } }
L_1d84f8:;
    call.r(a1) = call.r(v1);
    call.r(t0) = call.r(a0); goto L_1d8524;
L_1d8504:;
    { const bool c = call.r(t0) != 0ull; if (c) { call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0))); goto L_1d8528; } }
    { const bool c = call.r(t1) == 0ull; call.r(v0) = l12_sgn(call.r(v1)) < l12_sgn(call.r(a2)) ? 1u : 0u; if (c) { goto L_1d851c; } }
    { const bool c = call.r(v0) == 0ull; if (c) { call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0))); goto L_1d8528; } }
L_1d851c:;
    call.r(a2) = call.r(v1);
    call.r(t1) = call.r(a0);
L_1d8524:;
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a0)));
L_1d8528:;
    { const bool c = call.r(a0) != 0ull;  if (c) { if (call.checkpoint(32, 0x1d8488)) return; goto L_1d8488; } }
L_1d8530:;
    call.r(v0) = call.r(t1);
    { if (call.r(t0) != 0) call.r(v0) = call.r(t0); return; }
}
TTA_RESUMES(0x1d8450, 0x1d8488);

// Marks bit a1 of slot a0 (0x30-byte records at 0x3D12B0) when the flag at 0x3D42C4 is set and a0 is not 0xFF: in
// the slot's byte +0x22 and its owner's byte +4 (unless t0 = 2 and the owner has it already), t0 << 2*a1 into the
// owner's halfword +6, bytes a2 and a3 at the owner's +8 + a1 and +0x10 + a1.
TTA_ROUTINE(0x1422c8, "fn_1422c8", leaf, none)
{
    call.r(t3) = call.r(a0) & 0xffull;
    call.r(v0) = 0x3d0000ull;
    call.r(a0) = Call::sx(0x30u);
    call.r(t1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x42c4u)));
    call.r(a0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(t3), call.w(a0));
    call.r(v1) = 0x3d0000ull;
    call.r(v1) = Call::sx(call.w(v1) + 0x12b0u);
    call.r(t2) = call.r(a1) & 0xffull;
    call.r(t4) = call.r(a2) & 0xffull;
    call.r(a3) = call.r(a3) & 0xffull;
    call.r(t0) = call.r(t0) & 0xffull;
    call.r(t1) = call.r(t1) & 0x1ull;
    { const bool c = call.r(t1) != 0ull; call.r(v1) = Call::sx(call.w(a0) + call.w(v1)); if (c) { goto L_142308; } }
    call.r(t1) = 0ull; goto L_142314;
L_142308:;
    call.r(v0) = call.r(t3) ^ 0xffull;
    call.r(t1) = 0ull;
    if (call.r(v0) != 0) call.r(t1) = call.r(v1);
L_142314:;
    call.r(v0) = Call::sx(0x1u);
    call.r(v0) = Call::sx(call.w(v0) << (call.w(t2) & 31u));
    { const bool c = call.r(t1) == 0ull; call.r(a0) = call.r(v0) & 0xffull; if (c) { goto L_142390; } }
    call.r(v0) = Call::sx(0x2u);
    { const bool c = call.r(t0) != call.r(v0); if (c) { call.r(v1) = call.load<uint8_t>((call.w(t1) + 0x22u)); goto L_142348; } }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(t1)));
    call.r(v0) = call.load<uint8_t>((call.w(v1) + 0x4u));
    call.r(v0) = call.r(v0) & call.r(a0);
    { const bool c = call.r(v0) != 0ull;  if (c) { goto L_142390; } }
    call.r(v1) = call.load<uint8_t>((call.w(t1) + 0x22u));
L_142348:;
    call.r(a1) = Call::sx(call.w(t2) << 1);
    call.r(a2) = Call::sx(call.load<uint32_t>(call.w(t1)));
    call.r(a1) = Call::sx(call.w(t0) << (call.w(a1) & 31u));
    call.r(v1) = call.r(a0) | call.r(v1);
    call.store<uint8_t>((call.w(t1) + 0x22u), static_cast<uint8_t>(call.w(v1)));
    call.r(v0) = call.load<uint8_t>((call.w(a2) + 0x4u));
    call.r(v0) = call.r(a0) | call.r(v0);
    call.store<uint8_t>((call.w(a2) + 0x4u), static_cast<uint8_t>(call.w(v0)));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(t1)));
    call.r(v0) = call.load<uint16_t>((call.w(a0) + 0x6u));
    call.r(v0) = call.r(v0) | call.r(a1);
    call.store<uint16_t>((call.w(a0) + 0x6u), static_cast<uint16_t>(call.w(v0)));
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(t1)));
    call.r(v1) = Call::sx(call.w(v1) + call.w(t2));
    call.store<uint8_t>((call.w(v1) + 0x8u), static_cast<uint8_t>(call.w(t4)));
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t1)));
    call.r(v0) = Call::sx(call.w(v0) + call.w(t2));
    call.store<uint8_t>((call.w(v0) + 0x10u), static_cast<uint8_t>(call.w(a3)));
L_142390:;
    {  return; }
}

// 1 when every one of the a0 keys at a1 is found in some entry's key list (the 0xC8-byte entries from 0x3A9DE8,
// count at 0x3A9C80); 0 otherwise.
TTA_ROUTINE(0x1d97f8, "fn_1d97f8", leaf, v0)
{
    switch (call.from)
    {
    case 0x1d9818: goto L_1d9818;
    case 0x1d9828: goto L_1d9828;
    case 0x1d9840: goto L_1d9840;
    default: break;
    }
    { const bool c = l12_sgn(call.r(a0)) <= 0; call.r(t5) = 0ull; if (c) { goto L_1d9894; } }
    call.r(v0) = 0x3b0000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0xffff9c50u);
    call.r(t6) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x30u)));
    call.r(t8) = call.r(v0);
    call.r(t7) = Call::sx(call.w(v0) + 0x198u);
L_1d9818:;
    { const bool c = l12_sgn(call.r(t6)) <= 0; call.r(t1) = 0ull; if (c) { goto L_1d987c; } }
    call.r(t4) = Call::sx(call.load<uint32_t>((call.w(t8) + 0x30u)));
    call.r(t0) = call.r(t7);
L_1d9828:;
    call.r(v0) = static_cast<uint64_t>(static_cast<int16_t>(call.load<uint16_t>((call.w(t0) + 0xau))));
    { const bool c = l12_sgn(call.r(v0)) <= 0; call.r(a3) = 0ull; if (c) { goto L_1d986c; } }
    call.r(t3) = call.r(v0);
    call.r(t2) = call.r(a1);
    call.r(a2) = Call::sx(call.w(t0) + 0x20u);
L_1d9840:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a2)));
    call.r(v1) = call.r(v0);
    call.r(v0) = call.r(v0) < 0x200ull ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; if (c) { call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x4u))); goto L_1d9854; } }
L_1d9854:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(t2)));
    { const bool c = call.r(v1) == call.r(v0); call.r(a3) = Call::sx(call.w(a3) + 0x1u); if (c) { goto L_1d9884; } }
    call.r(v0) = l12_sgn(call.r(a3)) < l12_sgn(call.r(t3)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.r(a2) = Call::sx(call.w(a2) + 0x4u); if (c) { if (call.checkpoint(32, 0x1d9840)) return; goto L_1d9840; } }
L_1d986c:;
    call.r(t1) = Call::sx(call.w(t1) + 0x1u);
    call.r(v0) = l12_sgn(call.r(t1)) < l12_sgn(call.r(t4)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.r(t0) = Call::sx(call.w(t0) + 0xc8u); if (c) { if (call.checkpoint(32, 0x1d9828)) return; goto L_1d9828; } }
L_1d987c:;
    { call.r(v0) = 0ull; return; }
L_1d9884:;
    call.r(t5) = Call::sx(call.w(t5) + 0x1u);
    call.r(v0) = l12_sgn(call.r(t5)) < l12_sgn(call.r(a0)) ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.r(a1) = Call::sx(call.w(a1) + 0x4u); if (c) { if (call.checkpoint(32, 0x1d9818)) return; goto L_1d9818; } }
L_1d9894:;
    { call.r(v0) = Call::sx(0x1u); return; }
}
TTA_RESUMES(0x1d97f8, 0x1d9818, 0x1d9828, 0x1d9840);

// 1-D gradient (Perlin) noise at f12 + 4096: the two lattice gradients (floats at 0x35CC78, through the permutation
// bytes at 0x35CA68 offset by the seed at 0x35CA60) blended by the smoothstep of the fraction.
TTA_ROUTINE(0x1a6650, "fn_1a6650", leaf, f0)
{
    call.r(at) = 0x45800000ull;
    call.fbits(0) = call.w(at);
    call.r(v0) = 0x360000ull;
    call.r(a1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xffffca60u)));
    call.r(a2) = 0x360000ull;
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(0));
    call.r(a2) = Call::sx(call.w(a2) + 0xffffca68u);
    call.r(at) = 0x3f800000ull;
    call.fbits(1) = call.w(at);
    call.r(a3) = 0x360000ull;
    call.r(a3) = Call::sx(call.w(a3) + 0xffffcc78u);
    call.r(at) = 0x40400000ull;
    call.fbits(5) = call.w(at);
    call.fbits(0) = bozo::ps2f::toInt(call.fbits(12));
    call.r(a0) = Call::sx(call.fbits(0));
    call.r(v1) = call.r(a0) & 0xffull;
    call.fbits(0) = call.w(a0);
    call.fbits(0) = bozo::ps2f::fromInt(call.fbits(0));
    call.r(v0) = Call::sx(call.w(v1) + 0x1u);
    call.r(v1) = Call::sx(call.w(a1) + call.w(v1));
    call.r(v0) = call.r(v0) & 0xffull;
    call.r(a1) = Call::sx(call.w(a1) + call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) + call.w(a2));
    call.r(a1) = Call::sx(call.w(a1) + call.w(a2));
    call.fbits(12) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(0));
    call.r(v0) = call.load<uint8_t>(call.w(v1));
    call.r(a0) = call.load<uint8_t>(call.w(a1));
    call.r(v0) = Call::sx(call.w(v0) << 2);
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(1));
    call.r(a0) = Call::sx(call.w(a0) << 2);
    call.fbits(4) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(12));
    call.r(v0) = Call::sx(call.w(v0) + call.w(a3));
    call.r(a0) = Call::sx(call.w(a0) + call.w(a3));
    call.fbits(2) = call.load<uint32_t>(call.w(v0));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(12));
    call.fbits(3) = call.load<uint32_t>(call.w(a0));
    call.fbits(5) = bozo::fsub(call.ctx, call.fbits(5), call.fbits(4));
    call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(2));
    call.fbits(1) = bozo::fmul(call.ctx, call.fbits(1), call.fbits(3));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(5));
    call.fbits(1) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(12));
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    { call.fbits(0) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(0)); return; }
}

// The first of four 0x80-byte slots (from a0 + 0x4D0) that is set, differs from slot a1's word, and whose float at
// +0x30 equals a0's +0x6D8 or +0x6D4; null if none.
TTA_ROUTINE(0x1391f0, "fn_1391f0", leaf, v0)
{
    switch (call.from)
    {
    case 0x139210: goto L_139210;
    default: break;
    }
    call.r(a1) = Call::sx(call.w(a1) << 7);
    call.r(v1) = Call::sx(call.w(a0) + 0x4d0u);
    call.r(a1) = Call::sx(call.w(a0) + call.w(a1));
    call.r(a2) = 0ull;
    call.r(a3) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x4d0u)));
    call.r(a1) = 0ull; goto L_139214;
L_139210:;
    call.r(v1) = Call::sx(call.w(v1) + 0x80u);
L_139214:;
    call.r(v0) = l12_sgn(call.r(a1)) < 4ll ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; call.r(v0) = 0ull; if (c) { goto L_139268; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    { const bool c = call.r(v0) == 0ull; if (c) { call.r(a1) = Call::sx(call.w(a1) + 0x1u); if (call.checkpoint(32, 0x139210)) return; goto L_139210; } }
    { const bool c = call.r(v0) == call.r(a3); if (c) { call.r(a1) = Call::sx(call.w(a1) + 0x1u); if (call.checkpoint(32, 0x139210)) return; goto L_139210; } }
    call.fbits(1) = call.load<uint32_t>((call.w(v1) + 0x30u));
    call.fbits(0) = call.load<uint32_t>((call.w(a0) + 0x6d8u));
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); if (c) { call.r(a2) = Call::sx(0x1u); goto L_139264; } }
    call.fbits(0) = call.load<uint32_t>((call.w(a0) + 0x6d4u));
    bozo::fcompare(call.ctx, bozo::ps2f::eq(call.fbits(1), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx); call.r(a1) = Call::sx(call.w(a1) + 0x1u); if (c) { if (call.checkpoint(32, 0x139210)) return; goto L_139210; } }
    call.r(a2) = Call::sx(0x1u);
L_139264:;
    call.r(v0) = 0ull;
L_139268:;
    { if (call.r(a2) != 0) call.r(v0) = call.r(v1); return; }
}
TTA_RESUMES(0x1391f0, 0x139210);

// Copies a 4x4 matrix from a1 to a2, its first three rows scaled by the float at a0 + 0x478.
TTA_ROUTINE(0x138778, "fn_138778", leaf, none)
{
    auto &vf = call.ctx->vu0_vf;
    call.fbits(0) = call.load<uint32_t>((call.w(a0) + 0x478u));
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &vf[9]);
    call.r(t0) = Call::sx(call.fbits(0));
    std::memcpy(&vf[11], &call.ctx->r[t0], 16);
    bozo::vu0::mul(call.ctx, vf[12], vf[9], bozo::vu0::bc(vf[11], 0), 15);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a2), &vf[12]);
    call.fbits(1) = call.load<uint32_t>((call.w(a0) + 0x478u));
    call.r(v1) = Call::sx(call.w(a1) + 0x10u);
    call.r(v0) = Call::sx(call.w(a2) + 0x10u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[9]);
    call.r(t0) = Call::sx(call.fbits(1));
    std::memcpy(&vf[11], &call.ctx->r[t0], 16);
    bozo::vu0::mul(call.ctx, vf[12], vf[9], bozo::vu0::bc(vf[11], 0), 15);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &vf[12]);
    call.fbits(0) = call.load<uint32_t>((call.w(a0) + 0x478u));
    call.r(v1) = Call::sx(call.w(a1) + 0x20u);
    call.r(v0) = Call::sx(call.w(a2) + 0x20u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(v1), &vf[9]);
    call.r(t0) = Call::sx(call.fbits(0));
    std::memcpy(&vf[11], &call.ctx->r[t0], 16);
    bozo::vu0::mul(call.ctx, vf[12], vf[9], bozo::vu0::bc(vf[11], 0), 15);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &vf[12]);
    call.r(a1) = Call::sx(call.w(a1) + 0x30u);
    call.r(a2) = Call::sx(call.w(a2) + 0x30u);
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(a2), &call.ctx->r[t0]);
    {  return; }
}

// Steps an iterator {table, flag byte, index} on (0xC-byte entries, the next index at +0x14): the next entry's word
// at +0xC, or 0 past the end (a link of 16 or more) or when an unflagged iterator is at the table's own index (+8,
// the index then set to -1).
TTA_ROUTINE(0x17e1f0, "fn_17e1f0", leaf, v0)
{
    call.r(a1) = call.r(a0);
    call.r(v0) = call.load<uint8_t>((call.w(a1) + 0x4u));
    { const bool c = call.r(v0) != 0ull; if (c) { call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x8u))); goto L_17e224; } }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x8u)));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x8u)));
    { const bool c = call.r(a0) != call.r(v1); if (c) { call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a1) + 0x8u))); goto L_17e224; } }
    call.r(v1) = Call::sx(0xffffffffu);
    call.r(v0) = 0ull;
    { call.store<uint32_t>((call.w(a1) + 0x8u), call.w(v1)); return; }
L_17e224:;
    call.r(a2) = Call::sx(0xcu);
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(v0) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v0), call.w(a2));
    call.r(v0) = Call::sx(call.w(a0) + call.w(v0));
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x14u)));
    call.r(v0) = call.r(v1) < 0x10ull ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.store<uint32_t>((call.w(a1) + 0x8u), call.w(v1)); if (c) { goto L_17e24c; } }
    { call.r(v0) = 0ull; return; }
L_17e24c:;
    call.r(a1) = bozo::mult(call.ctx->hi, call.ctx->lo, call.w(v1), call.w(a2));
    call.r(v0) = Call::sx(call.w(a1) + call.w(a0));
    { call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xcu))); return; }
}

// Fetches channel a1's float of an object: +0x350 when a3 is set, its mode (+0x3F4) is 2 and the channel's flag 0x40
// is set, else +0x330 when its flag 1 is set; 1 and *a2 = the float, or 0.
TTA_ROUTINE(0x173fd8, "fn_173fd8", leaf, v0)
{
    { const bool c = call.r(a3) == 0ull; call.r(v0) = Call::sx(0x2u); if (c) { goto L_174014; } }
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x3f4u)));
    { const bool c = call.r(v1) != call.r(v0); if (c) { call.r(a1) = Call::sx(call.w(a1) << 2); goto L_174018; } }
    call.r(a3) = Call::sx(call.w(a1) << 2);
    call.r(v1) = Call::sx(call.w(a0) + call.w(a3));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x310u)));
    call.r(v0) = call.r(v0) & 0x40ull;
    { const bool c = call.r(v0) == 0ull; call.r(a1) = Call::sx(call.w(a1) << 2); if (c) { goto L_174018; } }
    call.fbits(0) = call.load<uint32_t>((call.w(v1) + 0x350u));
    call.r(v0) = Call::sx(0x1u);
    { call.store<uint32_t>(call.w(a2), call.fbits(0)); return; }
L_174014:;
    call.r(a1) = Call::sx(call.w(a1) << 2);
L_174018:;
    call.r(v1) = Call::sx(call.w(a0) + call.w(a1));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x310u)));
    call.r(v0) = call.r(v0) & 0x1ull;
    { const bool c = call.r(v0) != 0ull; call.r(v0) = Call::sx(0x1u); if (c) { goto L_174034; } }
    { call.r(v0) = 0ull; return; }
L_174034:;
    call.fbits(0) = call.load<uint32_t>((call.w(v1) + 0x330u));
    { call.store<uint32_t>(call.w(a2), call.fbits(0)); return; }
}

// Queues an object once (flags 0x9000 clear): marks it (0x8000) and appends it to the current one of the two
// 128-entry queues at 0x3BB898 (counts at 0x3BB890, selector at 0x3BB888).
TTA_ROUTINE(0x134038, "fn_134038", leaf, none)
{
    call.r(a3) = call.r(a0);
    call.r(a1) = Call::sx(call.load<uint32_t>(call.w(a3)));
    call.r(v0) = call.r(a1) & 0x9000ull;
    { const bool c = call.r(v0) != 0ull; call.r(v1) = 0x3c0000ull; if (c) { goto L_134094; } }
    call.r(a1) = call.r(a1) | 0x8000ull;
    call.r(a0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0xffffb888u)));
    call.r(v0) = 0x3c0000ull;
    call.store<uint32_t>(call.w(a3), call.w(a1));
    call.r(v0) = Call::sx(call.w(v0) + 0xffffb890u);
    call.r(a0) = call.r(a0) ^ 0x1ull;
    call.r(a2) = 0x3c0000ull;
    call.r(a1) = Call::sx(call.w(a0) << 2);
    call.r(a2) = Call::sx(call.w(a2) + 0xffffb898u);
    call.r(a1) = Call::sx(call.w(a1) + call.w(v0));
    call.r(a0) = Call::sx(call.w(a0) << 9);
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(a1)));
    call.r(v0) = Call::sx(call.w(v1) << 2);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a0));
    call.r(v1) = Call::sx(call.w(v1) + 0x1u);
    call.r(v0) = Call::sx(call.w(v0) + call.w(a2));
    call.store<uint32_t>(call.w(a1), call.w(v1));
    call.store<uint32_t>(call.w(v0), call.w(a3));
L_134094:;
    {  return; }
}

// Stores the quadword at a1 at an object's +0x70 and, when the object is not flagged 0x40000000, also at its linked
// object's (+0x84) +0x70.
TTA_ROUTINE(0x245778, "fn_245778", leaf, none)
{
    switch (call.from)
    {
    case 0x245794: goto L_245794;
    default: break;
    }
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(a0)));
    call.r(v1) = 0x40000000ull;
    call.r(v0) = call.r(v0) & call.r(v1);
    { const bool c = call.r(v0) == 0ull; call.r(v0) = Call::sx(call.w(a0) + 0x70u); if (c) { goto L_24579c; } }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
L_245794:;
    {  return; }
L_24579c:;
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x84u)));
    { const bool c = call.r(v0) == 0ull; call.r(v0) = Call::sx(call.w(v0) + 0x70u); if (c) { if (call.checkpoint(32, 0x245794)) return; goto L_245794; } }
    bozo::load128(call.ram, call.ctx, call.rt, call.w(a1), &call.ctx->r[t0]);
    bozo::store128(call.ram, call.ctx, call.rt, call.w(v0), &call.ctx->r[t0]);
    {  return; }
}
TTA_RESUMES(0x245778, 0x245794);

// A dead zone: 0 while |x| (the float at a0 + 4) is within f12, else (x -+ f12) / (1 - f12) times f13.
TTA_ROUTINE(0x146338, "fn_146338", leaf, f0)
{
    call.fbits(2) = call.load<uint32_t>((call.w(a0) + 0x4u));
    call.fbits(3) = 0u;
    call.fbits(0) = call.fbits(2) & 0x7FFFFFFFu;
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(12), call.fbits(0)));
    { const bool c = !bozo::fcond(call.ctx);  if (c) { goto L_146380; } }
    call.r(at) = 0x3f800000ull;
    call.fbits(1) = call.w(at);
    bozo::fcompare(call.ctx, bozo::ps2f::lt(call.fbits(3), call.fbits(2)));
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(1), call.fbits(12));
    call.fbits(1) = bozo::fdiv(call.ctx, call.fbits(1), call.fbits(0));
    { const bool c = !bozo::fcond(call.ctx); if (c) { call.fbits(0) = bozo::fadd(call.ctx, call.fbits(2), call.fbits(12)); goto L_146378; } }
    call.fbits(0) = bozo::fsub(call.ctx, call.fbits(2), call.fbits(12));
L_146378:;
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.fbits(3) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(13));
L_146380:;
    { call.fbits(0) = call.fbits(3); return; }
}

// Which of nine sectors the angle f12 is in, relative to the angle in degrees at 0x35B684: (f12 - that in radians +
// pi/2) * 9 / pi, truncated.
TTA_ROUTINE(0x143ef0, "fn_143ef0", leaf, v0)
{
    call.r(v0) = 0x360000ull;
    call.r(at) = 0x3c8e0000ull;
    call.r(at) = call.r(at) | 0xfa35ull;
    call.fbits(1) = call.w(at);
    call.fbits(0) = call.load<uint32_t>((call.w(v0) + 0xffffb684u));
    call.r(at) = 0x3fc90000ull;
    call.r(at) = call.r(at) | 0xfdbull;
    call.fbits(3) = call.w(at);
    call.fbits(0) = bozo::fmul(call.ctx, call.fbits(0), call.fbits(1));
    call.r(at) = 0x41100000ull;
    call.fbits(2) = call.w(at);
    call.r(at) = 0x40490000ull;
    call.r(at) = call.r(at) | 0xfdbull;
    call.fbits(1) = call.w(at);
    call.fbits(12) = bozo::fsub(call.ctx, call.fbits(12), call.fbits(0));
    call.fbits(12) = bozo::fadd(call.ctx, call.fbits(12), call.fbits(3));
    call.fbits(12) = bozo::fmul(call.ctx, call.fbits(12), call.fbits(2));
    call.fbits(12) = bozo::fdiv(call.ctx, call.fbits(12), call.fbits(1));
    call.fbits(8) = bozo::ps2f::toInt(call.fbits(12));
    call.r(v0) = Call::sx(call.fbits(8));
    {  return; }
}

// Adds an entry (byte a1 at +0xE + n, word a2 at +0x10 + 4n) to a two-slot list counted by the byte at +0xC.
TTA_ROUTINE(0x16b760, "fn_16b760", leaf, none)
{
    call.r(v1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(a0) + 0xcu))));
    call.r(v0) = l12_sgn(call.r(v1)) < 2ll ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; call.r(v0) = Call::sx(call.w(a0) + call.w(v1)); if (c) { goto L_16b790; } }
    call.store<uint8_t>((call.w(v0) + 0xeu), static_cast<uint8_t>(call.w(a1)));
    call.r(v1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(a0) + 0xcu))));
    call.r(v1) = Call::sx(call.w(v1) << 2);
    call.r(v1) = Call::sx(call.w(a0) + call.w(v1));
    call.store<uint32_t>((call.w(v1) + 0x10u), call.w(a2));
    call.r(v0) = call.load<uint8_t>((call.w(a0) + 0xcu));
    call.r(v0) = Call::sx(call.w(v0) + 0x1u);
    call.store<uint8_t>((call.w(a0) + 0xcu), static_cast<uint8_t>(call.w(v0)));
L_16b790:;
    {  return; }
}

// Appends the node a0 (its +0xC cleared) at the end of the list at 0x3F2A20 (next at +0).
TTA_ROUTINE(0x1d4bd0, "fn_1d4bd0", leaf, none)
{
    switch (call.from)
    {
    case 0x1d4c00: goto L_1d4c00;
    default: break;
    }
    call.r(v1) = 0x3f0000ull;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v1) + 0x2a20u)));
    { const bool c = call.r(v0) != 0ull; call.store<uint32_t>((call.w(a0) + 0xcu), 0u); if (c) { goto L_1d4be8; } }
    { call.store<uint32_t>((call.w(v1) + 0x2a20u), call.w(a0)); return; }
L_1d4be8:;
    call.r(v1) = call.r(v0);
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    { const bool c = call.r(v0) == 0ull;  if (c) { goto L_1d4c18; } }
    call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1)));
L_1d4c00:;
    call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    { const bool c = call.r(v0) != 0ull; if (c) { call.r(v1) = Call::sx(call.load<uint32_t>(call.w(v1))); if (call.checkpoint(32, 0x1d4c00)) return; goto L_1d4c00; } }
L_1d4c18:;
    { call.store<uint32_t>(call.w(v1), call.w(a0)); return; }
}
TTA_RESUMES(0x1d4bd0, 0x1d4c00);

// The record at 0x3A2170, set up on first use (its vtable 0x37F5D8 and data 0x380208).
TTA_ROUTINE(0x164588, "fn_164588", leaf, v0)
{
    call.r(a3) = 0x3a0000ull;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a3) + 0x2178u)));
    { const bool c = call.r(v0) != 0ull; call.r(a2) = 0x3a0000ull; if (c) { goto L_1645bc; } }
    call.r(v0) = 0x380000ull;
    call.r(v1) = 0x380000ull;
    call.r(v0) = Call::sx(call.w(v0) + 0x208u);
    call.r(a0) = Call::sx(call.w(a2) + 0x2170u);
    call.store<uint32_t>((call.w(a0) + 0x4u), call.w(v0));
    call.r(v1) = Call::sx(call.w(v1) + 0xfffff5d8u);
    call.r(a1) = Call::sx(0x1u);
    call.store<uint32_t>((call.w(a2) + 0x2170u), call.w(v1));
    call.store<uint32_t>((call.w(a3) + 0x2178u), call.w(a1));
L_1645bc:;
    { call.r(v0) = Call::sx(call.w(a2) + 0x2170u); return; }
}

// Takes the next of eight 0x20-byte slots (from a0 + 4, count byte at +2); null when full.
TTA_ROUTINE(0x16b818, "fn_16b818", leaf, v0)
{
    call.r(a1) = static_cast<uint64_t>(static_cast<int8_t>(call.load<uint8_t>((call.w(a0) + 0x2u))));
    call.r(v0) = l12_sgn(call.r(a1)) < 8ll ? 1u : 0u;
    { const bool c = call.r(v0) != 0ull; call.r(v1) = call.load<uint8_t>((call.w(a0) + 0x2u)); if (c) { goto L_16b830; } }
    { call.r(v0) = 0ull; return; }
L_16b830:;
    call.r(v1) = Call::sx(call.w(v1) + 0x1u);
    call.r(v0) = Call::sx(call.w(a1) << 5);
    call.r(v0) = Call::sx(call.w(v0) + 0x4u);
    call.store<uint8_t>((call.w(a0) + 0x2u), static_cast<uint8_t>(call.w(v1)));
    { call.r(v0) = Call::sx(call.w(a0) + call.w(v0)); return; }
}

// 1 when there is no limit (byte at 0x3BAE30 clear) or f12 is within the limit at 0x3BAE34; else 0.
TTA_ROUTINE(0x1bee08, "fn_1bee08", leaf, v0)
{
    call.r(v1) = 0x3c0000ull;
    call.r(v0) = call.load<uint8_t>((call.w(v1) + 0xffffae30u));
    { const bool c = call.r(v0) == 0ull; call.r(v1) = 0x3c0000ull; if (c) { goto L_1bee34; } }
    call.fbits(0) = call.load<uint32_t>((call.w(v1) + 0xffffae34u));
    bozo::fcompare(call.ctx, bozo::ps2f::le(call.fbits(12), call.fbits(0)));
    { const bool c = bozo::fcond(call.ctx); call.r(v0) = Call::sx(0x1u); if (c) { goto L_1bee38; } }
    { call.r(v0) = 0ull; return; }
L_1bee34:;
    call.r(v0) = Call::sx(0x1u);
L_1bee38:;
    {  return; }
}

// Fills a header at a0 when a1's low 16 bits are set: kind 2 at +8, 1 at +4, a1 at +6, a2 at +0xC, 0 at +0.
TTA_ROUTINE(0x1dd978, "fn_1dd978", leaf, none)
{
    call.r(a1) = call.r(a1) & 0xffffull;
    { const bool c = call.r(a1) == 0ull; call.r(v1) = Call::sx(0x1u); if (c) { goto L_1dd99c; } }
    call.r(v0) = Call::sx(0x2u);
    call.store<uint16_t>((call.w(a0) + 0x8u), static_cast<uint16_t>(call.w(v0)));
    call.store<uint16_t>((call.w(a0) + 0x4u), static_cast<uint16_t>(call.w(v1)));
    call.store<uint16_t>((call.w(a0) + 0x6u), static_cast<uint16_t>(call.w(a1)));
    call.store<uint32_t>((call.w(a0) + 0xcu), call.w(a2));
    call.store<uint32_t>(call.w(a0), 0u);
L_1dd99c:;
    {  return; }
}

// 1 when the current entry (*0x3A9C54) has a0 as its word at +8.
TTA_ROUTINE(0x1d8038, "fn_1d8038", leaf, v0)
{
    call.r(v0) = 0x3b0000ull;
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(v0) + 0xffff9c54u)));
    { const bool c = call.r(v0) == 0ull; if (c) { call.r(v0) = 0ull; goto L_1d8058; } }
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(v0) + 0x8u)));
    { const bool c = call.r(a0) == call.r(v1); call.r(v0) = Call::sx(0x1u); if (c) { goto L_1d8058; } }
    call.r(v0) = 0ull;
L_1d8058:;
    {  return; }
}

// Pushes a1 on the front of list a0 of the heads at 0x3BADC0 (next at +0x80).
TTA_ROUTINE(0x247698, "fn_247698", leaf, none)
{
    { const bool c = call.r(a1) == 0ull; call.r(v0) = 0x3c0000ull; if (c) { goto L_2476b8; } }
    call.r(v1) = Call::sx(call.w(a0) << 2);
    call.r(v0) = Call::sx(call.w(v0) + 0xffffadc0u);
    call.r(v1) = Call::sx(call.w(v1) + call.w(v0));
    call.r(a0) = Call::sx(call.load<uint32_t>(call.w(v1)));
    call.store<uint32_t>((call.w(a1) + 0x80u), call.w(a0));
    call.store<uint32_t>(call.w(v1), call.w(a1));
L_2476b8:;
    {  return; }
}

// The word at a0 + a1 * 8 for a1 below 0x200, else 0.
TTA_ROUTINE(0x1947b0, "fn_1947b0", leaf, v0)
{
    call.r(v0) = call.r(a1) < 0x200ull ? 1u : 0u;
    { const bool c = call.r(v0) == 0ull; call.r(v1) = Call::sx(call.w(a1) << 3); if (c) { goto L_1947c8; } }
    call.r(v1) = Call::sx(call.w(a0) + call.w(v1));
    { call.r(v0) = Call::sx(call.load<uint32_t>(call.w(v1))); return; }
L_1947c8:;
    { call.r(v0) = 0ull; return; }
}

// Sets flag 1 of an object's +0x84 and copies its +0xA0 record's float +8 to +0xA4.
TTA_ROUTINE(0x23fc08, "fn_23fc08", leaf, none)
{
    call.r(v1) = Call::sx(call.load<uint32_t>((call.w(a0) + 0xa0u)));
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x84u)));
    call.fbits(0) = call.load<uint32_t>((call.w(v1) + 0x8u));
    call.r(v0) = call.r(v0) | 0x1ull;
    call.store<uint32_t>((call.w(a0) + 0x84u), call.w(v0));
    { call.store<uint32_t>((call.w(a0) + 0xa4u), call.fbits(0)); return; }
}

// Sets the record at 0x3A9780: 6 at +4, 0 in the byte at +8.
TTA_ROUTINE(0x1b8698, "fn_1b8698", leaf, none)
{
    call.r(v0) = 0x3b0000ull;
    call.r(v1) = Call::sx(0x6u);
    call.r(v0) = Call::sx(call.w(v0) + 0xffff9780u);
    call.store<uint32_t>((call.w(v0) + 0x4u), call.w(v1));
    { call.store<uint8_t>((call.w(v0) + 0x8u), static_cast<uint8_t>(0u)); return; }
}

// The word at +0x30 is greater than the byte at +0xC2.
TTA_ROUTINE(0x204cb0, "fn_204cb0", leaf, v0)
{
    call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x30u)));
    call.r(v1) = call.load<uint8_t>((call.w(a0) + 0xc2u));
    call.r(v0) = Call::sx(call.w(v0) - call.w(v1));
    { call.r(v0) = 0ll < l12_sgn(call.r(v0)) ? 1u : 0u; return; }
}

// Sets the byte at +0x321 to 1; returns 2.
TTA_ROUTINE(0x1ff9a0, "fn_1ff9a0", leaf, v0)
{
    call.r(v1) = Call::sx(0x1u);
    call.r(v0) = Call::sx(0x2u);
    { call.store<uint8_t>((call.w(a0) + 0x321u), static_cast<uint8_t>(call.w(v1))); return; }
}

// *a1 = 0x10; returns 0x250.
TTA_ROUTINE(0x234f50, "fn_234f50", leaf, v0)
{
    call.r(v1) = Call::sx(0x10u);
    call.r(v0) = Call::sx(0x250u);
    { call.store<uint32_t>(call.w(a1), call.w(v1)); return; }
}

// Sets +8 to 1 and +0xC to 0.
TTA_ROUTINE(0x1f1880, "fn_1f1880", leaf, none)
{
    call.r(v0) = Call::sx(0x1u);
    call.store<uint32_t>((call.w(a0) + 0xcu), 0u);
    { call.store<uint32_t>((call.w(a0) + 0x8u), call.w(v0)); return; }
}

// Stores a0's low byte at 0x3EF7D1.
TTA_ROUTINE(0x1c6068, "fn_1c6068", leaf, none)
{
    call.r(v0) = 0x3f0000ull;
    { call.store<uint8_t>((call.w(v0) + 0xfffff7d1u), static_cast<uint8_t>(call.w(a0))); return; }
}

// 0xB0 for a0 = 0, else 0.
TTA_ROUTINE(0x234f40, "fn_234f40", leaf, v0)
{
    call.r(v0) = Call::sx(0xb0u);
    { if (call.r(a0) != 0) call.r(v0) = 0ull; return; }
}

// The address 0x3D70A8.
TTA_ROUTINE(0x1968e8, "fn_1968e8", leaf, v0)
{
    call.r(v0) = 0x3d0000ull;
    { call.r(v0) = Call::sx(call.w(v0) + 0x70a8u); return; }
}

// The word at +0x74.
TTA_ROUTINE(0x1e5830, "fn_1e5830", leaf, v0)
{
    { call.r(v0) = Call::sx(call.load<uint32_t>((call.w(a0) + 0x74u))); return; }
}

// a0 + 0x10.
TTA_ROUTINE(0x1a0d38, "fn_1a0d38", leaf, v0)
{
    { call.r(v0) = Call::sx(call.w(a0) + 0x10u); return; }
}

// Returns 0.
TTA_ROUTINE(0x15e4f0, "fn_15e4f0", leaf, v0)
{
    { call.r(v0) = 0ull; return; }
}

// Does nothing.
TTA_ROUTINE(0x1354f0, "fn_1354f0", leaf, none)
{
    {  return; }
}
