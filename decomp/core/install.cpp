// TTA decompilation (after Dark Cloud's, DC_Recomp decomp/): binding the decompiled routines, and the differential check (decomp/README.md).
#include "tta/decomp/routine.h"

#include "bozo/ee/dispatcher.h"
#include "bozo/host/free_host.h"
#include "bozo/libs/libraries.h"
#include "bozo/port.h"
#include "bozo/recomp.h"
#include "bozo/runtime_api.h"
#include "bozo/runtime.h"
#include "bozo/state.h"

#include <algorithm>
#include <atomic>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <chrono>
#include <string>
#include <thread>
#include <vector>

// The main image's external table (the recompiler's dc_table.cpp: what FreeHost::setUp binds by name).
extern const BozoExternalEntry tta_external_table[];
extern const size_t tta_external_count;


// The port's save-state parts (runtime/tta_audio.cpp: the compiled IOP modules, the sound driver's host; runtime/
// tta_2d.cpp: the resources loaded and where the textures are placed), for the check's rollback.
namespace tta
{
    void audioState(bozo::state::Archive &);
    std::string audioUnsaveable();
    void twoDState(bozo::state::Archive &);
}

namespace tta::decomp
{
    namespace
    {
        Routine *g_routines = nullptr;

        enum class Mode
        {
            on,    // the decompiled routines run
            off,   // bound, but each calls the recompiled original (the binding alone must change nothing)
            check, // both run on the same state at sampled calls; the original's outcome is kept
        };
        Mode g_mode = Mode::on;

        struct Bound
        {
            Routine *routine;
            RecompiledFunction original;
            RecompiledFunction originalResume = nullptr; // the original's resume entry (it runs on from ctx->pc)
            uint64_t calls = 0, checked = 0, skipped = 0, failed = 0, resumed = 0;
            bool skip = false;
            bool direct = false; // registered as itself (entry), no port's override wrapping it: callGuest calls it
            bool trace = false; // TTA_DECOMP_SKIP: the original runs, as with TTA_DECOMP=off (to find a routine by halves)
        };
        std::vector<Bound> g_bound; // sorted by address
        std::vector<uint32_t> g_boundAt; // their addresses, in the same order (a search without a pointer a step)
        size_t boundIndex(uint32_t address)
        {
            return std::lower_bound(g_boundAt.begin(), g_boundAt.end(), address) - g_boundAt.begin();
        }
        struct Label
        {
            uint32_t pc;
            size_t bound; // index in g_bound
        };
        std::vector<Label> g_labels; // every TTA_RESUMES label, sorted
        // The port's overrides that run a routine as their original (portOriginal): address, its recompiled function.
        std::vector<std::pair<uint32_t, RecompiledFunction>> g_wrapped;
        // The routines the port only calls (portRoutine), their recompiled functions: what runs while none is bound.
        std::vector<std::pair<uint32_t, RecompiledFunction>> g_called;
        bool wrapped(uint32_t address)
        {
            return std::any_of(g_wrapped.begin(), g_wrapped.end(), [&](const auto &w) { return w.first == address; });
        }

        Bound *find(uint32_t address)
        {
            const size_t i = boundIndex(address);
            return i < g_bound.size() && g_boundAt[i] == address ? &g_bound[i] : nullptr;
        }
        // The routine bound at address that is there now: the resident ELF's, or the overlay routine whose module is
        // resident (the runtime's generated function there is its original). Null when another module's function is
        // there (or none).
        Bound *resident(uint32_t address, Runtime *rt)
        {
            // The main ELF's routines found before (their address is theirs for good; an overlay's is looked up each
            // time, the module there may have changed): a direct-mapped table, asked at every call between routines.
            struct Cached
            {
                uint32_t address;
                Bound *bound;
            };
            static Cached cache[4096] = {};
            Cached &c = cache[(address >> 2) & 4095];
            if (c.address == address && c.bound)
                return c.bound;
            auto it = g_bound.begin() + boundIndex(address);
            if (it != g_bound.end() && it->routine->address == address && !it->routine->module &&
                (it + 1 == g_bound.end() || (it + 1)->routine->address != address))
                return c = Cached{address, &*it}, &*it;
            RecompiledFunction here = nullptr;
            bool asked = false;
            for (; it != g_bound.end() && it->routine->address == address; ++it)
            {
                if (!it->routine->module)
                    return &*it;
                if (!asked)
                    here = rt->functions.generated(address), asked = true;
                if (here == it->original)
                    return &*it;
            }
            return nullptr;
        }

        void finish(const Call &call)
        {
            call.ctx->pc = call.ctx->r[31].uw[0];
        }

        [[noreturn]] void fault(const char *what, uint32_t address, uint32_t pc)
        {
            std::fprintf(stderr, "[tta:decomp] %s 0x%06x: came back at 0x%08x, not its return address\n", what, address, pc);
            std::fflush(stderr);
            std::abort();
        }

        // The disc library's drive and stream, as a save state keeps them (BozoEngine libraries_state.cpp): not its
        // DiscImage, whose copy would close the disc's file as it went (sceCdRead failing from then on).
        struct CdDrive
        {
            std::map<int32_t, bozo::libs::CdState::File> files;
            int32_t nextFile;
            bool initialized, callbackConfigured, streaming, paused;
            int32_t error;
            uint64_t readEnd, produced, producedAt;
            uint32_t readBytes, callback, callbackGp, callbackStack, ringSectors, banks, iopBuffer, streamLbn, delivered,
                pendingSectors, pendingBuffer, pendingError, head;

            explicit CdDrive(const bozo::libs::CdState &c)
                : files(c.files), nextFile(c.nextFile), initialized(c.initialized),
                  callbackConfigured(c.callbackConfigured), streaming(c.streaming), paused(c.paused), error(c.error),
                  readEnd(c.readEnd), produced(c.produced), producedAt(c.producedAt), readBytes(c.readBytes),
                  callback(c.callback), callbackGp(c.callbackGp), callbackStack(c.callbackStack),
                  ringSectors(c.ringSectors), banks(c.banks), iopBuffer(c.iopBuffer), streamLbn(c.streamLbn),
                  delivered(c.delivered), pendingSectors(c.pendingSectors), pendingBuffer(c.pendingBuffer),
                  pendingError(c.pendingError), head(c.head)
            {
            }
            void restore(bozo::libs::CdState &c) const
            {
                c.files = files, c.nextFile = nextFile, c.initialized = initialized;
                c.callbackConfigured = callbackConfigured, c.streaming = streaming, c.paused = paused, c.error = error;
                c.readEnd = readEnd, c.produced = produced, c.producedAt = producedAt, c.readBytes = readBytes;
                c.callback = callback, c.callbackGp = callbackGp, c.callbackStack = callbackStack;
                c.ringSectors = ringSectors, c.banks = banks, c.iopBuffer = iopBuffer, c.streamLbn = streamLbn;
                c.delivered = delivered, c.pendingSectors = pendingSectors, c.pendingBuffer = pendingBuffer;
                c.pendingError = pendingError, c.head = head;
            }
        };
        // No game state lives natively yet (decomp/README.md, "Native state"): the guest homes are the only ones.
        struct GuestHome
        {
            explicit GuestHome(uint8_t *) {}
        };
        struct NativeHome
        {
            explicit NativeHome(uint8_t *) {}
        };

        // The check's reference side: the original from the routine's entry, or from `from` (one of its labels) to the
        // routine's return; false when it came back elsewhere than `ra` (a resumed one's return address is in its frame:
        // the decompiled side's is used).
        bool runOriginal(const Bound &b, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t from, uint32_t ra)
        {
            GuestHome home(ram);
            if (b.routine->kind != Kind::calls && from == 0)
            {
                b.original(ram, ctx, rt); // a leaf has no checkpoint: run in place
                return true;
            }
            R5900Context copy(*ctx);
            copy.cycleLimit = ~0ull;
            copy.leaving = 0;
            copy.pc = from ? from : b.routine->address;
            (from ? b.originalResume : b.original)(ram, &copy, rt);
            if (copy.leaving)
                fault("guest code at", from ? from : b.routine->address, copy.pc);
            const uint64_t limit = ctx->cycleLimit;
            const uint32_t outcall = ctx->outcall, noStop = ctx->noStop, inPlace = ctx->inPlace, stopDue = ctx->stopDue,
                           leaving = ctx->leaving;
            *ctx = copy;
            ctx->cycleLimit = limit;
            ctx->outcall = outcall;
            ctx->noStop = noStop;
            ctx->inPlace = inPlace;
            ctx->stopDue = stopDue;
            ctx->leaving = leaving;
            return ctx->pc == ra;
        }
        bool g_noStops = false; // the check's decompiled side runs: its checkpoints only charge, its guest calls on copies
        int g_depth = 0;      // decompiled routines running (one inside another's GuestCall)
        // Decompiled bodies running on the thread's context, each in an out-call of its own (every entry and label of a
        // routine is an override): the context's out-call depth beyond them is a port's (or the engine's).
        uint32_t g_entered = 0;
        const bool g_outerOnly = std::getenv("TTA_DECOMP_OUTER") != nullptr; // check the outermost routine only
        int g_reference = 0;  // the check's original running: the routines it calls run their originals too

        // ---- The differential check -------------------------------------------------------------------------------
        // At a sampled call: the state before (RAM, scratchpad, registers) is kept; the decompiled routine runs and its
        // outcome is kept; the state is put back and the recompiled original runs; the two outcomes are compared. The
        // run goes on from the original's outcome, so a check run is the reference run, only slower.
        //
        // Compared: all of RAM and the scratchpad except the stack below the caller's sp (dead once the routine has
        // returned: the original's frame, which the decompiled routine has no reason to reproduce); every general and
        // floating-point register, all 128 bits of the GPRs, HI/LO and FCR31; the return (pc = ra); the EE time charged
        // (cycles, checkpoints). The temporaries too, dead by the ABI after a call: a later routine may still spill a
        // dead register into memory (seen: a2 after sceVu0CopyVector, stored into a stack slot of the main thread at
        // 0x1fff4c8 that nothing reads), so a routine that leaves one otherwise makes a run differ from the reference by
        // a word, and the RAM hash is no longer a proof. A routine sets the temporaries the original leaves with
        // Call::leave, apart from its reading code. VU0's registers and flags are counted apart: no spill of them has
        // been seen, and the game clears VU0's sticky flags before it reads them.
        constexpr uint32_t kFlatSize = bozo::kScratchpadInFlat + bozo::kScratchpadSize;
        constexpr uint32_t kDeadStack = 0x10000u; // how far below the caller's sp a routine's frame may reach
        std::unique_ptr<uint8_t[]> g_before, g_decompiled;
        uint64_t g_tempDiffs = 0;
        uint32_t g_reportsLeft = std::getenv("TTA_DECOMP_REPORTS") ? std::atoi(std::getenv("TTA_DECOMP_REPORTS")) : 40;

        bool g_every = false; // TTA_DECOMP_EVERY=1: check every call, not a sample

        // The first 64 calls, then every 256th up to 1,000 checks, then every 65,536th: each check copies all of RAM
        // three times, and the hottest routines are called millions of times a run. Inside another decompiled routine
        // (most of them, under the loops that are decompiled too): until 8 checks (calls inside another's check do not
        // count: there it cannot be checked), then every 65,536th call.
        bool sampled(const Bound &b, bool nested)
        {
            if (g_every)
                return true;
            if (nested)
                return b.checked + b.skipped < 8 || (b.calls & 65535u) == 0;
            if (b.calls <= 64)
                return true;
            return b.checked + b.skipped < 1000 ? (b.calls & 255u) == 0 : (b.calls & 65535u) == 0;
        }

        bool sameMemory(const uint8_t *a, const uint8_t *b, uint32_t sp, uint32_t &where)
        {
            const uint32_t deadLow = sp > kDeadStack ? sp - kDeadStack : 0u;
            auto differ = [&](uint32_t from, uint32_t to) {
                if (from >= to || std::memcmp(a + from, b + from, to - from) == 0)
                    return false;
                for (where = from; a[where] == b[where]; ++where) {}
                return true;
            };
            const uint32_t spLow = std::min(deadLow, bozo::kRamSize), spHigh = std::min(sp, bozo::kRamSize);
            return !differ(0, spLow) && !differ(spHigh, kFlatSize);
        }

        void report(const Bound &b, const char *what, uint64_t original, uint64_t decompiled)
        {
            if (g_reportsLeft == 0)
                return;
            --g_reportsLeft;
            std::fprintf(stderr, "[tta:decomp] MISMATCH %s @0x%06x call %" PRIu64 ": %s original 0x%" PRIx64 " decompiled 0x%" PRIx64 "\n",
                         b.routine->symbol, b.routine->address, b.calls, what, original, decompiled);
        }

        // A check runs both sides to their return with no stop: a routine that waits for an event (an interrupt,
        // another thread) spins there for ever. The watch names it after two minutes and ends the run (mark it
        // TTA_WAITS).
        std::atomic<const Bound *> g_checking{nullptr};
        std::atomic<int64_t> g_checkSince{0};
        int64_t nowMs()
        {
            using namespace std::chrono;
            return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
        }
        void watchChecks()
        {
            static std::once_flag once;
            std::call_once(once, [] {
                std::thread([] {
                    for (;;)
                    {
                        std::this_thread::sleep_for(std::chrono::seconds(5));
                        const Bound *b = g_checking.load();
                        if (b && nowMs() - g_checkSince.load() > 120000 && b == g_checking.load())
                        {
                            std::fprintf(stderr, "[tta:decomp] the check of %s (0x%06x) has run for two minutes: "
                                                 "it waits (TTA_WAITS)\n",
                                         b->routine->symbol, b->routine->address);
                            std::fflush(stderr);
                            std::_Exit(3);
                        }
                    }
                }).detach();
            });
        }
        struct Checking
        {
            explicit Checking(const Bound &b) { watchChecks(), g_checkSince = nowMs(), g_checking = &b; }
            ~Checking() { g_checking = nullptr; }
        };

        void check(Bound &b, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t from)
        {
            const Checking checking(b);
            if (!g_before)
            {
                g_before.reset(new uint8_t[kFlatSize]);
                g_decompiled.reset(new uint8_t[kFlatSize]);
            }
            std::memcpy(g_before.get(), ram, kFlatSize);
            R5900Context *before = new R5900Context(*ctx);
            // The native state the game's calls move outside RAM, rolled back with the rest: rand's sequence, the
            // game's heap, the disc library's, the memory card library's (the cards, the pending operation's result
            // sceMcSync hands over, open files), and the compiled IOP modules' (the sound driver's memory, heap,
            // tasks and disc requests: dc_audio.cpp's save-state part), unless it cannot be saved now.
            bozo::libs::Libraries &libraries = bozo::port::libraries(rt);
            const bozo::libs::Rand randBefore = libraries.rand;
            const bozo::libs::Heap heapBefore = libraries.heap;
            const bozo::libs::McState mcBefore = libraries.mc;
            const bozo::libs::IopHeap iopHeapBefore = libraries.sif.heap;
            const CdDrive cdBefore(libraries.cd);
            // The port's own state, through its save-state parts: the sound driver's (unless it cannot be saved now)
            // and the 2D port's (the resources and the texture places its overrides note).
            bozo::state::Archive iop, twoD;
            const std::string iopWhy = tta::audioUnsaveable();
            const bool iopSaved = iopWhy.empty();
            if (iopSaved)
                tta::audioState(iop);
            else
            {
                // Its sound commands then reach the driver twice (both sides): the run may end elsewhere than none,
                // with no failure counted. Said once.
                static bool told = false;
                if (!told)
                    std::fprintf(stderr, "[tta:decomp] check of %s: the sound driver's state cannot be saved now (%s)\n",
                                 b.routine->symbol, iopWhy.c_str()), told = true;
            }
            tta::twoDState(twoD);

            // A game frame that ends on the decompiled side (a routine that waits for vblanks) cannot be taken back:
            // the host's frame count and its last frame's clock would run ahead of the state put back (the clock then
            // behind its last frame's end: "no game frame ended for 600 fields"). Such a routine is TTA_WAITS.
            const auto *host = dynamic_cast<const bozo::host::FreeHost *>(&bozo::port::host(rt));
            const uint64_t framesBefore = host ? host->framesEnded() : 0;
            const uint64_t limit = ctx->cycleLimit;
            ctx->cycleLimit = ~0ull;
            g_noStops = true;
            b.routine->body(Call{ram, ctx, rt, from});
            g_noStops = false;
            if (host && host->framesEnded() != framesBefore)
            {
                std::fprintf(stderr,
                             "[tta:decomp] a game frame ended in the check of %s@0x%06x (its decompiled side): it "
                             "waits for vblanks, mark it (or its callee that waits) TTA_WAITS\n",
                             b.routine->symbol, from ? from : b.routine->address);
                std::fflush(stderr);
                std::abort();
            }
            ctx->cycleLimit = limit;
            const uint64_t randDecompiled = libraries.rand.state;
            libraries.rand = randBefore;
            libraries.heap = heapBefore;
            libraries.mc = mcBefore;
            libraries.sif.heap = iopHeapBefore;
            cdBefore.restore(libraries.cd);
            if (iopSaved)
            {
                bozo::state::Archive back(iop.data());
                tta::audioState(back);
            }
            {
                bozo::state::Archive back(twoD.data());
                tta::twoDState(back);
            }
            if (ctx->leaving)
                fault("the check's decompiled side of", b.routine->address, ctx->pc);
            finish(Call{ram, ctx, rt});
            std::memcpy(g_decompiled.get(), ram, kFlatSize);
            R5900Context *decompiled = new R5900Context(*ctx);

            std::memcpy(ram, g_before.get(), kFlatSize);
            *ctx = *before;
            ++g_reference;
            const bool returned = runOriginal(b, ram, ctx, rt, from, from ? decompiled->pc : before->r[31].uw[0]);
            --g_reference;
            if (from && !returned)
            {
                report(b, "resumed: pc", ctx->pc, decompiled->pc);
                ++b.failed;
                delete before;
                delete decompiled;
                return;
            }
            if (ctx->leaving || (!from && ctx->pc != before->r[31].uw[0]))
            {
                ++b.skipped; // the original left on an event due: nothing comparable (the run goes on from it)
                delete before;
                delete decompiled;
                return;
            }
            ++b.checked;
            bool ok = true;
            const uint32_t sp = decompiled->r[29].uw[0]; // the caller's: a resumed routine's frame is dead too
            uint32_t where = 0;
            if (!sameMemory(ram, g_decompiled.get(), sp, where))
            {
                uint32_t o = 0, d = 0;
                std::memcpy(&o, ram + (where & ~3u), 4);
                std::memcpy(&d, g_decompiled.get() + (where & ~3u), 4);
                char what[64];
                std::snprintf(what, sizeof what, "memory at 0x%08x", where & ~3u);
                report(b, what, o, d);
                ok = false;
            }
            for (int r = 1; r < 32; ++r)
                for (int half = 0; half < 2; ++half)
                    if (r != 26 && r != 27 && ctx->r[r].ud[half] != decompiled->r[r].ud[half])
                    {
                        char what[48];
                        std::snprintf(what, sizeof what, "r%d.ud[%d] (ra 0x%x)", r, half, before->r[31].uw[0]);
                        report(b, what, ctx->r[r].ud[half], decompiled->r[r].ud[half]);
                        ok = false;
                    }
            for (int f = 0; f < 32; ++f)
                if (ctx->fu[f] != decompiled->fu[f])
                {
                    char what[48];
                    std::snprintf(what, sizeof what, "f%d (ra 0x%x)", f, before->r[31].uw[0]);
                    report(b, what, ctx->fu[f], decompiled->fu[f]);
                    ok = false;
                }
            if (ctx->hi != decompiled->hi || ctx->lo != decompiled->lo || ctx->hi1 != decompiled->hi1 ||
                ctx->lo1 != decompiled->lo1)
                report(b, "hi/lo", ctx->lo, decompiled->lo), ok = false;
            if (ctx->fcr31 != decompiled->fcr31)
                report(b, "fcr31", ctx->fcr31, decompiled->fcr31), ok = false;
            if (ctx->pc != decompiled->pc)
                report(b, "pc", ctx->pc, decompiled->pc), ok = false;
            if (libraries.rand.state != randDecompiled)
                report(b, "rand", libraries.rand.state, randDecompiled), ok = false;
            if (ctx->cycles != decompiled->cycles)
                report(b, "cycles", ctx->cycles, decompiled->cycles), ok = false;
            if (ctx->checkpoints != decompiled->checkpoints)
                report(b, "checkpoints", ctx->checkpoints, decompiled->checkpoints), ok = false;
            if (!ok)
                ++b.failed;
            g_tempDiffs += std::memcmp(ctx->vu0_vf, decompiled->vu0_vf, sizeof ctx->vu0_vf) != 0 ||
                           std::memcmp(&ctx->vu0_acc, &decompiled->vu0_acc, sizeof ctx->vu0_acc) != 0 ||
                           ctx->vu0_q_bits != decompiled->vu0_q_bits || ctx->vu0_status != decompiled->vu0_status ||
                           ctx->vu0_mac != decompiled->vu0_mac || ctx->vu0_clip_flags != decompiled->vu0_clip_flags;
            delete before;
            delete decompiled;
        }

        // Every decompiled routine is reached here: the runtime sets ctx->pc to the address called before an override
        // runs (bozo/runtime.h, FunctionTable).
        void run(Bound *b, uint32_t from, uint8_t *ram, R5900Context *ctx, Runtime *rt, bool outcall = true);
        // The routines run() is in, outermost first (to g_depth): a crash's report names them (crashNote).
        constexpr int kRunning = 64;
        struct Running
        {
            const Bound *bound;
            uint32_t from;
        };
        Running g_running[kRunning];
        void resume(uint8_t *ram, R5900Context *ctx, Runtime *rt);
        void resumeAt(uint8_t *ram, R5900Context *ctx, Runtime *rt);
        void entry(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            Bound *b = resident(ctx->pc, rt);
            if (!b)
            {
                // An overlay routine's address while another module is resident: that module's function, as unbound;
                // or, when the address is a label inside one of its functions (a thread running on there after a stop:
                // the dispatcher asks the overrides first), that function from there: ours when we have the label
                // (the title's setTexScroll starts at 0x1db82d0, a label of the dungeon's motionDrive: the original
                // ran on there and read a field's stale guest word, the frame animations skipped for a frame).
                if (RecompiledFunction other = rt->functions.generated(ctx->pc))
                    return other(ram, ctx, rt);
                const auto label = std::lower_bound(g_labels.begin(), g_labels.end(), ctx->pc,
                                                    [](const Label &l, uint32_t a) { return l.pc < a; });
                if (label != g_labels.end() && label->pc == ctx->pc)
                    return resume(ram, ctx, rt);
                if (const BozoResumeEntry *e = rt->functions.resumeEntry(ctx->pc))
                    return e->resume(ram, ctx, rt);
                std::fprintf(stderr, "[tta:decomp] 0x%06x called with no module resident there\n", ctx->pc);
                std::abort();
            }
            run(b, 0, ram, ctx, rt);
        }
        // A port override's original (portOriginal): the routine when bound, else the recompiled function.
        void original(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (Bound *b = find(ctx->pc))
                return run(b, 0, ram, ctx, rt, false);
            for (const auto &w : g_wrapped)
                if (w.first == ctx->pc)
                    return w.second(ram, ctx, rt);
            for (const auto &c : g_called)
                if (c.first == ctx->pc)
                    return c.second(ram, ctx, rt);
            std::fprintf(stderr, "[tta:decomp] a port override's original entered at 0x%06x\n", ctx->pc);
            std::abort();
        }
        // A stop inside a routine (one of its TTA_RESUMES labels): the dispatcher runs the thread on here.
        // The dispatcher runs a thread on at a label as at any override (FreeHost::runOverride), whose return address
        // is r31 as the label found it: what the last call there left (a callee returning to the label), not where the
        // routine returns. An override that does not come back to its return address stops there (abi.md section 3:
        // the thread runs on from there), the same as the generated code's return to the dispatcher, except at 0: the
        // bottom of a handler or a thread, which returns there to end, and stopped there faulted ("no code at 0x0":
        // the vblank handler resumed after its round trip at PlayTimeCount, the options screen open in town). There
        // the override gives runOverride its return address back and leaves r31 (0) for Dispatcher::enter, which
        // takes it as the pc: the handler ends as the original's does.
        void resume(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const uint32_t ra = ctx->r[31].uw[0];
            resumeAt(ram, ctx, rt);
            if (ctx->pc == 0 && !ctx->leaving)
                ctx->pc = ra;
        }
        void resumeAt(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const uint32_t pc = ctx->pc;
            auto it = std::lower_bound(g_labels.begin(), g_labels.end(), pc,
                                       [](const Label &l, uint32_t a) { return l.pc < a; });
            if (it == g_labels.end() || it->pc != pc)
                std::abort();
            const BozoResumeEntry *e = nullptr;
            bool asked = false;
            for (; it != g_labels.end() && it->pc == pc; ++it)
            {
                Bound &b = g_bound[it->bound];
                if (!b.routine->module)
                    return run(&b, pc, ram, ctx, rt);
                if (!asked)
                    e = rt->functions.resumeEntry(pc), asked = true;
                if (e && e->resume == b.originalResume)
                    return run(&b, pc, ram, ctx, rt);
            }
            // A label of one overlay's routine where the resident one's routine starts (12 such addresses between the
            // title and the dungeon): that routine, called.
            if (Bound *b = resident(pc, rt))
                return run(b, 0, ram, ctx, rt);
            // An overlay routine's label while another module is resident: its function runs on, as unbound.
            if (!asked)
                e = rt->functions.resumeEntry(pc);
            if (e)
                return e->resume(ram, ctx, rt);
            std::fprintf(stderr, "[tta:decomp] resumed at 0x%06x with no module resident there\n", pc);
            std::abort();
        }
        // `outcall`: entered as an override (an entry or a label: an out-call of its own), not by a port's override.
        void run(Bound *b, uint32_t from, uint8_t *ram, R5900Context *ctx, Runtime *rt, bool outcall)
        {
            if (from)
                ++b->resumed;
            else
                ++b->calls;
            if (b->trace && b->calls <= 16) // TTA_DECOMP_TRACE=a,b: the first calls' sp and ra (which thread, which caller)
                std::fprintf(stderr, "[tta:decomp] trace %s call %" PRIu64 ": sp 0x%08x ra 0x%08x\n", b->routine->symbol,
                             b->calls, ctx->r[29].uw[0], ctx->r[31].uw[0]);
            if (b->routine->kind == Kind::probe)
            {
                b->original(ram, ctx, rt);
                return;
            }
            if (from)
                ctx->pc = from; // the original's resume entry runs on from ctx->pc
            if (g_mode == Mode::off || b->skip || g_reference > 0)
            {
                // In place, as if nothing were bound: it may leave like any guest code (or, inside the check's
                // reference side, run on the copy that cannot).
                GuestHome home(ram);
                (from ? b->originalResume : b->original)(ram, ctx, rt);
                return;
            }
            NativeHome home(ram);
            ++g_depth;
            if (g_depth <= kRunning)
                g_running[g_depth - 1] = {b, from};
            // Checked at any depth while no check runs (its decompiled side: g_noStops; its original: g_reference,
            // above): a check keeps one copy of the state at a time. TTA_DECOMP_OUTER=1: the outermost routine only.
            const bool checkable = g_mode == Mode::check && !g_noStops && (!g_outerOnly || g_depth == 1);
            if (checkable && b->routine->waits)
                ++b->skipped;
            if (checkable && !b->routine->waits &&
                (from ? b->resumed <= 4096 || g_every : sampled(*b, g_depth > 1)))
                check(*b, ram, ctx, rt, from);
            else
            {
                const Call call{ram, ctx, rt, from};
                g_entered += outcall;
                b->routine->body(call);
                g_entered -= outcall;
                if (!ctx->leaving) // left: ctx->pc is where the thread goes on, in the original
                    finish(call);
            }
            --g_depth;
        }

        void summary()
        {
            // TTA_DECOMP_CALLS=1: the on mode's calls too (what a scenario reaches past where its check stops).
            if (g_mode == Mode::on && std::getenv("TTA_DECOMP_CALLS"))
                for (const Bound &b : g_bound)
                    if ((b.calls || b.resumed) && b.routine->kind != Kind::probe)
                        std::fprintf(stderr, "[tta:decomp] %-48s 0x%06x calls %8" PRIu64 " resumed %" PRIu64 "\n",
                                     b.routine->symbol, b.routine->address, b.calls, b.resumed);
            if (g_mode == Mode::on)
                return;
            uint64_t failed = 0, checked = 0;
            for (const Bound &b : g_bound)
            {
                failed += b.failed;
                checked += b.checked;
                if (g_mode == Mode::check && (b.calls || std::getenv("TTA_DECOMP_ALL")) && b.routine->kind != Kind::probe)
                    std::fprintf(stderr, "[tta:decomp] %-48s 0x%06x calls %8" PRIu64 " checked %6" PRIu64 " skipped %" PRIu64 " failed %" PRIu64 "%s\n",
                                 b.routine->symbol, b.routine->address, b.calls, b.checked, b.skipped, b.failed,
                                 b.resumed ? (" resumed " + std::to_string(b.resumed)).c_str() : "");
            }
            size_t called = 0;
            for (const Bound &b : g_bound)
                called += b.calls != 0;
            // The probes' counts, for choosing what to decompile next (TTA_PROBE).
            if (std::FILE *f = std::getenv("TTA_DECOMP_PROBES") ? std::fopen(std::getenv("TTA_DECOMP_PROBES"), "w") : nullptr)
            {
                for (const Bound &b : g_bound)
                    std::fprintf(f, "0x%06x %s %" PRIu64 "%s\n", b.routine->address, b.routine->symbol, b.calls,
                                 b.routine->kind == Kind::probe ? " probe" : "");
                std::fclose(f);
            }
            std::fprintf(stderr, "[tta:decomp] %s: %zu routines bound, %zu called, %" PRIu64 " checks, %" PRIu64 " failed, %" PRIu64 " with VU0 state differing\n",
                         g_mode == Mode::check ? "check" : "off", g_bound.size(), called, checked, failed, g_tempDiffs);
        }
    }

    bool Call::checkpoint(uint32_t cycles, uint32_t pc) const
    {
        return bozo::checkpoint(ram, ctx, rt, cycles, pc);
    }

    bool Call::jump(uint32_t target) const { return !g_noStops && bozo_jump(ram, ctx, rt, target); }

    bool Call::recursedReturn(bool recursed, std::initializer_list<uint32_t> own) const
    {
        const uint32_t ra = ctx->r[31].uw[0];
        if (!recursed || std::find(own.begin(), own.end(), ra) != own.end() || g_noStops || ctx->outcall > g_entered)
            return false;
        bozo_leave(ram, ctx, rt, ra);
        return ctx->leaving != 0;
    }

    bool Call::recursionReturned(uint32_t site) const
    {
        if (g_noStops || ctx->outcall <= g_entered)
            return false;
        bozo_leave(ram, ctx, rt, site);
        return ctx->leaving != 0;
    }

    bool Call::callGuest(uint32_t cycles, uint32_t callee, uint32_t site) const
    {
        if (callSite(cycles, callee, site))
            return true;
        if (!g_noStops)
        {
            // As the generated code calls an address it does not know statically: overrides (ours included), library
            // stubs and recompiled routines alike. On the thread's context: a stop in it leaves (kernel.md 3b), and so
            // does a recursive call's return there; the thread then runs on from there in recompiled code.
            Bound *b = resident(callee, rt);
            if (b && b->direct)
            {
                // A routine of ours, called directly: what the engine's way there (bozo_call_indirect, its library
                // entry, FreeHost::runOverride, then entry()) does that guest code can see, without its lookups and
                // counts. Already inside an override (this routine's), so the callee is never the outermost one, and
                // an out-call of its own would change nothing the engine asks (ctx->outcall stays non-zero; leave()
                // and ownContext() ask only that): it runs in this one, not counted in g_entered either (the
                // recursion rules compare ctx->outcall with it), then the out-call's end and the time limit as the
                // engine sets them after a call, and the return address.
                bozo::ee::Dispatcher &d = bozo::port::dispatcher(rt);
                ctx->pc = callee;
                run(b, 0, ram, ctx, rt, false);
                d.markOutcallEnd(ctx);
                d.updateLimit(ctx);
                if (!rt->stopDeferred)
                    ctx->pc = ctx->r[31].uw[0];
            }
            else
                bozo_call_indirect(ram, ctx, rt, callee);
            if (ctx->leaving)
                return true; // (a block taken out comes home at a routine's entry in a later frame)
            if (ctx->pc != site)
                fault("a call to", callee, ctx->pc);
            return false;
        }
        // The check's decompiled side: nothing may leave half-way. The callee runs to its return on a copy of the
        // context (guest code on an override's own context never stops or leaves; its limit lifted), and what it
        // leaves is copied back: the registers (sp and ra are the caller's again once it returns), HI/LO, FCR31,
        // VU0; the clock.
        R5900Context *copy = new R5900Context(*ctx);
        copy->cycleLimit = ~0ull;
        bozo_call_indirect(ram, copy, rt, callee);
        if (copy->leaving || copy->pc != site)
            fault("a call to", callee, copy->pc);
        R5900Context &t = *ctx;
        for (int r = 1; r < 32; ++r)
            if (r != 29 && r != 31)
                t.r[r] = copy->r[r];
        std::memcpy(t.fu, copy->fu, sizeof t.fu);
        t.cycles = copy->cycles;
        t.checkpoints = copy->checkpoints;
        t.hi = copy->hi, t.lo = copy->lo, t.hi1 = copy->hi1, t.lo1 = copy->lo1, t.sa = copy->sa;
        t.fcr31 = copy->fcr31, t.facc = copy->facc;
        std::memcpy(t.vu0_vf, copy->vu0_vf, sizeof t.vu0_vf);
        t.vu0_acc = copy->vu0_acc;
        std::memcpy(t.vi, copy->vi, sizeof t.vi);
        t.vu0_q_bits = copy->vu0_q_bits, t.vu0_i_bits = copy->vu0_i_bits, t.vu0_p_bits = copy->vu0_p_bits;
        t.vu0_r = copy->vu0_r, t.vu0_status = copy->vu0_status, t.vu0_mac = copy->vu0_mac;
        t.vu0_clip_flags = copy->vu0_clip_flags, t.vu0_cmsar0 = copy->vu0_cmsar0;
        t.pc = site;
        delete copy;
        return false;
    }

    bool running() { return g_mode != Mode::off; }

    void crashNote(std::FILE *out)
    {
        std::fprintf(out, "[tta:crash] in %d decompiled routine(s)%s", g_depth,
                     g_mode == Mode::check ? " (check mode)" : "");
        for (int i = 0; i < g_depth && i < kRunning; ++i)
            if (g_running[i].from)
                std::fprintf(out, " %s@0x%06x", g_running[i].bound->routine->symbol, g_running[i].from);
            else
                std::fprintf(out, " %s", g_running[i].bound->routine->symbol);
        std::fputc('\n', out);
    }

    Add::Add(Routine &routine)
    {
        routine.next = g_routines;
        g_routines = &routine;
    }

    // Whether BozoEngine answers the main image's function at that address itself, in place of the game's code there:
    // as FreeHost::setUp, at an address of the external table (the recompiler's; the toml's `native` functions, DC's
    // soft-double libm, are not there: their code runs), a kernel call by name, else one of its libraries' functions.
    static bool engineAnswers(uint32_t address, const char *symbol)
    {
        const BozoExternalEntry *const end = tta_external_table + tta_external_count;
        const BozoExternalEntry *const e = std::lower_bound(
            tta_external_table, end, address, [](const BozoExternalEntry &x, uint32_t a) { return x.address < a; });
        if (e == end || e->address != address)
            return false;
        static const std::set<std::string> libraries = [] {
            std::vector<bozo::libs::Function> f;
            bozo::libs::addLibc(f), bozo::libs::addLibm(f), bozo::libs::addGs(f), bozo::libs::addDma(f);
            bozo::libs::addPad(f), bozo::libs::addPad2(f), bozo::libs::addMc(f), bozo::libs::addCd(f);
            bozo::libs::addMpeg(f), bozo::libs::addSif(f), bozo::libs::addTimer(f);
            std::set<std::string> names;
            for (const bozo::libs::Function &x : f)
                names.insert(x.name);
            return names;
        }();
        return bozo::ee::kernelCallByName(symbol) != bozo::ee::KernelCall::None || libraries.count(symbol) != 0;
    }

    void install(Runtime &rt, bozo::port::Registry &registry, std::initializer_list<Module> modules)
    {
        bool none = false;
        if (const char *env = std::getenv("TTA_DECOMP"))
        {
            const std::string v = env;
            none = v == "none";
            g_mode = v == "off" || v == "0" || none ? Mode::off : v == "check" ? Mode::check : Mode::on;
        }
        // TTA_DECOMP=none: nothing bound, not even the off mode's wrappers (an original entered through one runs inside
        // an override, where a recursive original's inner returns leave it: search_tree at boot stops more often than
        // in the game). The plain recompiled game, the references' baseline; the world in its guest home throughout.
        if (none)
            return;
        bool mistakes = false;
        for (Routine *r = g_routines; r; r = r->next)
        {
            // An overlay's routine: its module's own tables (no module is resident yet, and another may be later).
            const Module *module = nullptr;
            if (r->module)
            {
                for (const Module &m : modules)
                    if (std::strcmp(m.name, r->module) == 0)
                        module = &m;
                if (!module)
                {
                    std::fprintf(stderr, "[tta:decomp] %s @0x%06x: no module %s\n", r->symbol, r->address, r->module);
                    std::abort();
                }
            }
            const auto generatedIn = [&](uint32_t address) -> RecompiledFunction {
                if (!module)
                    return rt.functions.generated(address);
                const BozoFunctionEntry *end = module->functions + module->count;
                const BozoFunctionEntry *f = std::lower_bound(module->functions, end, address,
                                                              [](const BozoFunctionEntry &x, uint32_t a) { return x.address < a; });
                return f != end && f->address == address ? f->function : nullptr;
            };
            const auto resumeIn = [&](uint32_t address) -> const BozoResumeEntry * {
                if (!module)
                    return rt.functions.resumeEntry(address);
                for (size_t i = 0; i < module->resumeCount; ++i)
                    if (module->resume[i].start <= address && address < module->resume[i].end)
                        return &module->resume[i];
                return nullptr;
            };
            RecompiledFunction original = generatedIn(r->address);
            // Overridden by the port (a wrapping override runs it), or answered by BozoEngine itself in place of the
            // game's code: its kernel calls and libraries, which the host binds by symbol at the external table's
            // functions of that name (__kernel_sinf, SyncDCache...). Bound, the routine would take the engine's answer
            // away.
            const bool overridden = (registry.find(r->address) && !wrapped(r->address)) ||
                                    (!r->module && engineAnswers(r->address, r->symbol));
            if ((!original || overridden) && r->kind == Kind::probe)
                continue; // a probe only counts: one the port or nothing answers is left out
            if (!original || overridden != r->replaced)
            {
                // No recompiled function there, the port already overrides it (no TTA_REPLACED), or a TTA_REPLACED one it
                // does not: a mistake in the routine's address. All of them listed, then the stop.
                std::fprintf(stderr, "[tta:decomp] %s @0x%06x: %s\n", r->symbol, r->address,
                             !original    ? "no recompiled function at that address"
                             : overridden ? "already answered by the port or the engine (TTA_REPLACED?)"
                                          : "TTA_REPLACED, but neither the port nor the engine answers it");
                mistakes = true;
                continue;
            }
            if (r->replaced)
                continue; // the port's or the engine's (TTA_REPLACED): written out, never bound
            // TTA_DECOMP_UNBIND=a,b,...: these left unbound, as in the none mode (their generated code runs as if
            // nothing were there): to find a binding that by itself moves a run (SKIP and ONLY keep the binding).
            if (const char *unbind = std::getenv("TTA_DECOMP_UNBIND"))
            {
                bool listed = false;
                const std::string list = std::string(",") + unbind + ",";
                char hex[16];
                std::snprintf(hex, sizeof hex, ",0x%x,", r->address);
                listed = list.find(hex) != std::string::npos || list.find(std::string(",") + r->symbol + ",") != std::string::npos;
                if (listed)
                    continue;
            }
            g_bound.push_back(Bound{r, original});
            if (r->resumeCount)
            {
                const BozoResumeEntry *e = resumeIn(r->address);
                if (!e || e->start != r->address)
                {
                    std::fprintf(stderr, "[tta:decomp] %s @0x%06x: no resume entry\n", r->symbol, r->address);
                    std::abort();
                }
                g_bound.back().originalResume = e->resume;
                for (uint32_t i = 0; i < r->resumeCount; ++i)
                    if (r->resumes[i] <= e->start || r->resumes[i] >= e->end || registry.find(r->resumes[i]))
                    {
                        std::fprintf(stderr, "[tta:decomp] %s: label 0x%06x is not inside it [0x%06x, 0x%06x)%s\n", r->symbol,
                                     r->resumes[i], e->start, e->end, registry.find(r->resumes[i]) ? " or already bound" : "");
                        std::abort();
                    }
            }
        }
        if (mistakes)
            std::abort();
        // TTA_DECOMP_SKIP=a,b,...: routines whose symbol contains one of them, or at one of these addresses (0x...),
        // keep their original. TTA_DECOMP_ONLY=...: the same, the other way round.
        auto listed = [](const char *env, const Routine &r) {
            std::string list = env ? env : "";
            size_t at = 0;
            while (at <= list.size())
            {
                const size_t end = std::min(list.find(',', at), list.size());
                const std::string item = list.substr(at, end - at);
                if (!item.empty() && (std::strstr(r.symbol, item.c_str()) ||
                                      (item.rfind("0x", 0) == 0 && std::strtoul(item.c_str(), nullptr, 16) == r.address)))
                    return true;
                at = end + 1;
            }
            return false;
        };
        const char *skipList = std::getenv("TTA_DECOMP_SKIP"), *onlyList = std::getenv("TTA_DECOMP_ONLY");
        const char *traceList = std::getenv("TTA_DECOMP_TRACE");
        for (Bound &b : g_bound)
        {
            b.skip = listed(skipList, *b.routine) || (onlyList && !listed(onlyList, *b.routine));
            b.trace = listed(traceList, *b.routine);
        }
        g_every = std::getenv("TTA_DECOMP_EVERY") != nullptr;
        std::sort(g_bound.begin(), g_bound.end(),
                  [](const Bound &a, const Bound &b) { return a.routine->address < b.routine->address; });
        for (const Bound &b : g_bound)
            g_boundAt.push_back(b.routine->address);
        // An engine with registerRoutine (BozoEngine after 0.7.63) takes the routines as the game's own code: no host
        // work on their calls. Without it, every call to one runs the host's watchdog, which while no frame ends (a
        // load) advances the sound libraries: binding a routine called then moves the run (decomp/README.md).
        const auto bindIn = [](auto &into, uint32_t address, RecompiledFunction fn) {
            if constexpr (requires { into.registerRoutine(address, fn); })
                into.registerRoutine(address, fn);
            else
                into.registerFunction(address, fn);
        };
        const auto bind = [&](uint32_t address, RecompiledFunction fn) { bindIn(registry, address, fn); };
        for (size_t i = 0; i < g_bound.size(); ++i)
        {
            if (!wrapped(g_bound[i].routine->address)) // a wrapping override stays, and calls it (original)
                bind(g_bound[i].routine->address, &entry), g_bound[i].direct = true;
            // TTA_DECOMP=off leaves the labels unbound: the original then runs on from them as with nothing bound. (Bound,
            // it would run on inside an override, where a recursive original's every return leaves it: SearchFrame
            // stopped more often, and the town walk ran a frame counter a tick further.)
            if (g_mode == Mode::off)
                continue;
            for (uint32_t k = 0; k < g_bound[i].routine->resumeCount; ++k)
            {
                g_labels.push_back(Label{g_bound[i].routine->resumes[k], i});
                bind(g_bound[i].routine->resumes[k], &resume);
            }
        }
        std::sort(g_labels.begin(), g_labels.end(), [](const Label &a, const Label &b) { return a.pc < b.pc; });
        std::atexit(summary);
    }

    RecompiledFunction portOriginal(Runtime &rt, uint32_t address)
    {
        const RecompiledFunction generated = rt.functions.generated(address);
        if (!generated)
            return nullptr;
        if (!wrapped(address))
            g_wrapped.push_back({address, generated});
        return &original;
    }

    RecompiledFunction portRoutine(Runtime &rt, uint32_t address)
    {
        const RecompiledFunction generated = rt.functions.generated(address);
        if (!generated)
            return nullptr;
        if (std::none_of(g_called.begin(), g_called.end(), [&](const auto &c) { return c.first == address; }))
            g_called.push_back({address, generated});
        return &original;
    }
}
