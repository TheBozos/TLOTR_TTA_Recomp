// TTA decompilation: how decompiled routines reach the game's memory and registers (decomp/README.md).
//
// A decompiled routine is ordinary C++ over typed views of the game's data. The data still lives in the guest's
// 32 MB of RAM for now (the recompiled code around it reads it there); a view is a C++ struct laid out exactly as the
// game's, placed over those bytes. The PS2 is little-endian like the PC, so a view reads and writes the bytes in place.
#pragma once

#include "bozo/context.h"
#include "bozo/ops_mem.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

namespace tta::decomp
{
    // The guest's flat memory: RAM at 0, its uncached and kernel mirrors folded onto it, the scratchpad after it.
    // Anything else (hardware registers) is never reached through a view: a routine touching it stays recompiled.
    // A native block's pages reach its native home while it is there (an access across its end reaches the guest
    // pages, whose fault brings the block back there first).
    inline uint8_t *at(uint8_t *ram, uint32_t address, uint32_t size)
    {
        uint32_t a = address;
        if (a >= 0x20000000u && a < 0x40000000u) // uncached (0x2...) and uncached-accelerated (0x3...) mirrors
            a &= 0x0FFFFFFFu;
        else if (a >= 0x80000000u && a < 0xC0000000u) // kseg0 / kseg1
            a &= 0x1FFFFFFFu;
        if (a + size <= bozo::kRamSize && a + size >= a)
            return ram + a;
        if (a - bozo::kScratchpadAt <= bozo::kScratchpadSize - size)
            return ram + bozo::kScratchpadInFlat + (a - bozo::kScratchpadAt);
        std::abort(); // not RAM: a decompiled routine must not get here (the recompiled one handles devices)
    }

    // lq and sq: the 16 bytes at the address with its low 4 bits cleared, wherever they live (at(): a native block's
    // home, else guest RAM or the scratchpad).
    inline void lq(uint8_t *ram, uint32_t address, void *out) { std::memcpy(out, at(ram, address & ~15u, 16), 16); }
    inline void sq(uint8_t *ram, uint32_t address, const void *in) { std::memcpy(at(ram, address & ~15u, 16), in, 16); }

    // A guest pointer: the 32-bit address, typed. `->` and `*` reach the view over the bytes.
    template <typename T>
    struct Ptr
    {
        uint8_t *ram;
        uint32_t address;
        T *get() const { return reinterpret_cast<T *>(at(ram, address, sizeof(T))); }
        T *operator->() const { return get(); }
        T &operator*() const { return *get(); }
        explicit operator bool() const { return address != 0; }
    };

    // The 128-bit and float vector types the game's classes keep (CVector3<float> is padded to 16 bytes, aligned).
    struct alignas(16) Vec4
    {
        float x, y, z, w;
        float &operator[](int i) { return (&x)[i]; }
        float operator[](int i) const { return (&x)[i]; }
    };
    static_assert(sizeof(Vec4) == 16);
    // sceVu0FMATRIX: four rows of four floats (a point is a row: p' = p.x * row[0] + ... + p.w * row[3]).
    struct alignas(16) Mat4
    {
        Vec4 row[4];
    };
    static_assert(sizeof(Mat4) == 64);

    // The calling convention (CodeWarrior's EE ABI), as a decompiled routine sees it: integer and pointer arguments in
    // a0-a3 then t0-t3, floats in f12-f19, results in v0 (and v1) or f0; s0-s7, fp, gp, sp, ra and f20-f31 survive a
    // call. A struct passed by value (CVector3<float>) comes as the address of a copy the caller made.
    struct Call
    {
        uint8_t *ram;
        R5900Context *ctx;
        Runtime *rt;
        // Where the routine starts: 0 at its entry, else one of its labels (TTA_RESUMES) where the thread runs on after
        // a stop inside it, from the guest state the original has there (registers, its frame).
        uint32_t from = 0;

        uint32_t arg(int i) const { return ctx->r[(i < 4 ? 4 : 8) + (i & 3)].uw[0]; }
        float farg(int i) const { return ctx->f[12 + i]; }
        uint32_t fargBits(int i) const { return ctx->fu[12 + i]; }
        template <typename T>
        Ptr<T> ptr(int i) const { return Ptr<T>{ram, arg(i)}; }
        // A 128-bit vector at an argument's address, as lq/sq reach it: the address's low 4 bits are ignored.
        Ptr<Vec4> quad(int i) const { return Ptr<Vec4>{ram, arg(i) & ~15u}; }

        // Results: written as the original's instructions write them (addiu/lw sign-extend into the 64-bit register).
        void ret(uint32_t v) const { ctx->r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        void retBits(uint32_t bits) const { ctx->fu[0] = bits; }
        void retFloat(float f) const { std::memcpy(&ctx->fu[0], &f, 4); }

        uint32_t returnAddress() const { return ctx->r[31].uw[0]; }

        // ---- Plain guest words and registers, for the routines that keep no view ---------------------------------------
        // A 32-bit value sign-extended into a 64-bit register, as lw, addiu and the 32-bit ALU ops leave it.
        static uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        // A general register's low 64 bits (its upper 64, what only the 128-bit ops reach, stay as they are).
        uint64_t &r(int n) const { return ctx->r[n].ud[0]; }
        uint32_t w(int n) const { return ctx->r[n].uw[0]; }
        // A floating-point register's bits (lwc1/swc1 move them unchanged).
        uint32_t &fbits(int n) const { return ctx->fu[n]; }
        template <typename T>
        T load(uint32_t address) const
        {
            T v;
            std::memcpy(&v, at(ram, address, sizeof(T)), sizeof(T));
            return v;
        }
        template <typename T>
        void store(uint32_t address, T v) const
        {
            std::memcpy(at(ram, address, sizeof(T)), &v, sizeof(T));
        }
        // mult: the signed 64-bit product's halves into LO and HI (each sign-extended), LO also into rd.
        void mult(int rd, uint32_t a, uint32_t b) const
        {
            const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
            ctx->lo = sx(static_cast<uint32_t>(p));
            ctx->hi = sx(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
            if (rd)
                ctx->r[rd].ud[0] = ctx->lo;
        }

        // The temporaries the original leaves (see install.cpp, "The differential check": a dead register can reach
        // memory). Kept apart from the reading code, in a block of their own at the routine's end.
        void leave(int r, uint32_t v) const { ctx->r[r].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        void leave64(int r, uint64_t v) const { ctx->r[r].ud[0] = v; }
        void leaveQuad(int r, const void *q) const { std::memcpy(&ctx->r[r], q, 16); }
        void leaveCopy(int to, int from) const { ctx->r[to] = ctx->r[from]; } // a 128-bit move (paddub/por)
        void leaveF(int f, float v) const { std::memcpy(&ctx->fu[f], &v, 4); }
        void leaveFBits(int f, uint32_t bits) const { ctx->fu[f] = bits; }
        // The FPU's condition bit (FCR31.C), as a c.*.s compare leaves it.
        void leaveCondition(bool c) const { ctx->fcr31 = c ? (ctx->fcr31 | (1u << 23)) : (ctx->fcr31 & ~(1u << 23)); }
        // A VU0 register the original leaves for a later routine to read (pre_trance_normal's matrix in vf10-vf13).
        void leaveVf(int vf, const void *q) const { std::memcpy(&ctx->vu0_vf[vf], q, 16); }
        void readVf(int vf, void *q) const { std::memcpy(q, &ctx->vu0_vf[vf], 16); }
        uint32_t sp() const { return ctx->r[29].uw[0]; }
        // A global the game addresses from gp (its small-data area): gp + offset, the offset as in the instruction.
        uint32_t gpRelative(int16_t offset) const { return ctx->r[28].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(offset)); }

        // ---- Stopping where the original stops ----------------------------------------------------------------------
        // The thread may stop at any of the original's checkpoints (an event due), and then runs on from there in the
        // recompiled original (BozoEngine kernel.md section 3b: code under an override leaves at a checkpoint, the stop
        // taken once the override returns). So at each checkpoint a decompiled routine has the registers, sp and its
        // stack frame as the original has them at that pc, and when it leaves it returns at once (`left()`), changing
        // nothing more. Its own C++ state is then dropped: the thread goes on from the guest state alone, in the
        // original, or in the routine again (`from`) at a label it declares with TTA_RESUMES.

        // A register saved in the original's frame (sq reg, offset(sp)).
        struct Save
        {
            int reg;
            uint32_t offset;
        };
        // The original's prologue (addiu sp, sp, -size; the saves) and epilogue (the loads back; addiu sp, sp, size).
        void open(uint32_t size, std::initializer_list<Save> saves) const
        {
            const uint32_t sp = this->sp() - size;
            ctx->r[29].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sp)));
            for (const Save &s : saves)
                std::memcpy(at(ram, sp + s.offset, 16), &ctx->r[s.reg], 16);
        }
        void close(uint32_t size, std::initializer_list<Save> saves) const
        {
            const uint32_t sp = this->sp();
            for (const Save &s : saves)
                std::memcpy(&ctx->r[s.reg], at(ram, sp + s.offset, 16), 16);
            ctx->r[29].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sp + size)));
        }
        // One of the original's checkpoints: its cycles charged; true when the thread leaves here, ctx->pc = `pc`.
        bool checkpoint(uint32_t cycles, uint32_t pc) const;
        // A call of the original's (jal callee, return address site): ra set, its checkpoint before the callee (the
        // arguments already set). True: the thread leaves before the callee. Then the routine runs the callee's work.
        bool callSite(uint32_t cycles, uint32_t callee, uint32_t site) const
        {
            ctx->r[31].ud[0] = site;
            return checkpoint(cycles, callee);
        }
        // A call to guest code (a recompiled routine, or anything bound at the address) as the original makes it: the
        // call site, then the callee on the thread's context, which may leave in it. True: the thread left.
        bool callGuest(uint32_t cycles, uint32_t callee, uint32_t site) const;
        // A jump through a register (a jump table's, a tail call's), its checkpoint charged: as the generated code
        // makes it, back to the dispatcher, which runs the thread on from `target` (one of the routine's labels: a
        // dispatch charged, the events due taken there). True: the thread left. False where guest code cannot leave
        // (the check's sides, an override's own context): the routine jumps in place.
        bool jump(uint32_t target) const;
        // A function that calls itself, as the generated code runs one (its `recursed`): an invocation that made such a
        // call returns through the dispatcher (a stop at its return address) unless it returns to one of `own`, its
        // calls to itself (a nested invocation returning), or runs in a port's out-call (the jump to ra is a return
        // there). After the routine's close, ra restored; true: the thread left (ctx->pc its return address).
        bool recursedReturn(bool recursed, std::initializer_list<uint32_t> own) const;
        // After a call to itself came back at `site`: inside a port's out-call the generated code leaves there (the
        // thread runs on from the label, outside it). True: the thread left.
        bool recursionReturned(uint32_t site) const;
        bool left() const { return ctx->leaving != 0; }
    };
}
