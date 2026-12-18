// TTA decompilation: a decompiled routine, bound to the guest address of the recompiled one it replaces
// (decomp/README.md).
//
//   TTA_ROUTINE(0x156cd0, "SetPosition__7CObjectFfff", leaf, none)
//   {
//       call.ptr<CObject>(0)->position = ...;
//   }
//
// The body sees `call` (tta::decomp::Call: the arguments, the results; `from`, where it starts). Returning to the caller
// is done for it. The
// address is what tools/tta_overrides_list.py reads to make the routine an external of the generated code, so it must
// be written as a literal in the macro.
#pragma once

#include "tta/decomp/guest.h"
#include "bozo/runtime_api.h"

#include <cstddef>
#include <cstdint>
#include <initializer_list>

struct Runtime;
namespace bozo::port
{
    class Registry;
}

namespace tta::decomp
{
    // What the routine does besides RAM and its results, for the differential check (decomp/core/install.cpp).
    enum class Kind
    {
        leaf,  // touches only RAM/scratchpad and registers; calls nothing (its loops may have checkpoints)
        calls, // calls other routines (natively, or guest code through Call::callGuest), at the original's call sites
        probe, // no C++ yet: bound to count its calls (TTA_PROBE), the recompiled original runs
    };
    // What the routine returns: the result registers a caller reads after it (the others are temporaries).
    enum class Result
    {
        none, // void
        v0,   // an int or a pointer (v0; v1 stays a temporary)
        f0,   // a float
    };

    struct Routine
    {
        uint32_t address;
        const char *symbol;
        Kind kind;
        Result result;
        void (*body)(const Call &call);
        Routine *next;
        // The labels the routine runs on from after a stop inside it (TTA_RESUMES): call.from is one of them.
        const uint32_t *resumes = nullptr;
        uint32_t resumeCount = 0;
        // An overlay's routine (TTA_OVERLAY_ROUTINE): the module it is in (tta_main.cpp's "title", "dun"); null for the
        // resident ELF's.
        const char *module = nullptr;
        // It waits for a frame (TTA_WAITS): never checked, its check's side can make no stop to let one come.
        bool waits = false;
        // The port replaces it outright (TTA_REPLACED: its native renderer's sprite and packet routines), or BozoEngine
        // answers it by name (its kernel calls, its libm and libc): never bound, the original's code written out all
        // the same.
        bool replaced = false;
    };

    // Every TTA_ROUTINE adds itself here before main().
    struct Add
    {
        explicit Add(Routine &routine);
    };
    struct MarkWaits
    {
        explicit MarkWaits(Routine &routine) { routine.waits = true; }
    };
    struct MarkReplaced
    {
        explicit MarkReplaced(Routine &routine) { routine.replaced = true; }
    };
    struct AddResumes
    {
        template <size_t N>
        AddResumes(Routine &routine, const uint32_t (&labels)[N])
        {
            routine.resumes = labels;
            routine.resumeCount = static_cast<uint32_t>(N);
        }
    };

    // Binds every decompiled routine (tta_main.cpp calls it after the port's own overrides).
    // TTA_DECOMP=off leaves the recompiled routines in place (the externals stay: a check that the binding itself
    // changes nothing); TTA_DECOMP=check runs both on the same state at sampled calls and compares (check.cpp).
    // The overlays (BozoEngine modules sharing 0x1DABD00..0x1F00000) whose routines can be bound: each one's
    // generated tables, as tta_main.cpp registers them with the runtime.
    struct Module
    {
        const char *name;
        const BozoFunctionEntry *functions;
        size_t count;
        const BozoResumeEntry *resume;
        size_t resumeCount;
    };
    void install(Runtime &rt, bozo::port::Registry &registry, std::initializer_list<Module> modules = {});
    // TTA_DECOMP=on or check: the decompiled routines run (and the world lives natively).
    bool running();

    // For a port override that runs the routine at address as its original (the in-game cheats' Options key and draw
    // handlers), asked before install: what it then calls, the decompiled routine once bound (by install, which then
    // leaves the override in place), else the recompiled one. Null when there is no recompiled function there. The
    // override calls it with ctx->pc still at address, as the dispatcher entered it.
    RecompiledFunction portOriginal(Runtime &rt, uint32_t address);
    // For a routine the port only calls (the cheats' item and weapon lookups), with no override of its own there: the
    // decompiled routine once bound, else the recompiled one; install binds it as usual. Null when there is no
    // recompiled function there.
    RecompiledFunction portRoutine(Runtime &rt, uint32_t address);
}

#define TTA_DECOMP_CAT2(a, b) a##b
#define TTA_DECOMP_CAT(a, b) TTA_DECOMP_CAT2(a, b)
#define TTA_ROUTINE(address, symbol, kind, result)                                                                      \
    static void TTA_DECOMP_CAT(tta_routine_, address)(const ::tta::decomp::Call &call);                                   \
    static ::tta::decomp::Routine TTA_DECOMP_CAT(tta_routine_entry_, address){                                            \
        address, symbol, ::tta::decomp::Kind::kind, ::tta::decomp::Result::result, &TTA_DECOMP_CAT(tta_routine_, address), \
        nullptr};                                                                                                      \
    static ::tta::decomp::Add TTA_DECOMP_CAT(tta_routine_add_, address){TTA_DECOMP_CAT(tta_routine_entry_, address)};      \
    static void TTA_DECOMP_CAT(tta_routine_, address)([[maybe_unused]] const ::tta::decomp::Call &call)

// The labels inside a routine where the thread runs on after a stop inside it, each one bound (as an override at that
// pc, which the dispatcher prefers to the original's resume entry) to the routine again with call.from = the label:
// the return address of each of its calls, and the head of each loop whose back edge has a checkpoint. Written after
// the routine's body, on one line (tools/tta_overrides_list.py reads the addresses).
#define TTA_RESUMES(address, ...)                                                                                       \
    static const uint32_t TTA_DECOMP_CAT(tta_resumes_, address)[] = {__VA_ARGS__};                                       \
    static ::tta::decomp::AddResumes TTA_DECOMP_CAT(tta_resumes_add_, address){TTA_DECOMP_CAT(tta_routine_entry_, address), \
                                                                           TTA_DECOMP_CAT(tta_resumes_, address)}

// A routine that waits for a frame (a call that spins until a vsync handler ends it, wait_now_loading_vsync's): the
// check runs it as the on mode does (its decompiled side runs with no stops, where the wait could never end) and counts
// it skipped. Written after the routine, like its labels.
#define TTA_WAITS(address)                                                                                              \
    static ::tta::decomp::MarkWaits TTA_DECOMP_CAT(tta_waits_, address){TTA_DECOMP_CAT(tta_routine_entry_, address)}
#define TTA_OVERLAY_WAITS(module, address)                                                                              \
    static ::tta::decomp::MarkWaits TTA_DECOMP_CAT(tta_waits_##module##_, address){                                      \
        TTA_DECOMP_CAT(tta_routine_entry_##module##_, address)}

// A routine the port replaces with its own override (one that never runs the original: the native renderer's sprites,
// packets and GS state), or one BozoEngine answers itself by its name (a kernel call such as SyncDCache, a library
// function such as __kernel_sinf): the original's code all the same, never bound. The install stops on a routine the
// port or the engine answers that has no such mark, and on a mark neither answers (each a mistake in the address).
#define TTA_REPLACED(address)                                                                                           \
    static ::tta::decomp::MarkReplaced TTA_DECOMP_CAT(tta_replaced_, address){TTA_DECOMP_CAT(tta_routine_entry_, address)}

// An overlay's routine: bound at its address while its module is the one resident there (the runtime's identity
// check, FunctionTable::generated); another module's function at that address runs as if nothing were bound. `module`
// is the module's name as an identifier (title, dun). Its labels: TTA_OVERLAY_RESUMES(module, address, ...).
#define TTA_OVERLAY_ROUTINE(module, address, symbol, kind, result)                                                      \
    static void TTA_DECOMP_CAT(tta_routine_##module##_, address)(const ::tta::decomp::Call &call);                        \
    static ::tta::decomp::Routine TTA_DECOMP_CAT(tta_routine_entry_##module##_, address){                                 \
        address, symbol, ::tta::decomp::Kind::kind, ::tta::decomp::Result::result,                                       \
        &TTA_DECOMP_CAT(tta_routine_##module##_, address), nullptr, nullptr, 0, #module};                                \
    static ::tta::decomp::Add TTA_DECOMP_CAT(tta_routine_add_##module##_, address){                                       \
        TTA_DECOMP_CAT(tta_routine_entry_##module##_, address)};                                                          \
    static void TTA_DECOMP_CAT(tta_routine_##module##_, address)([[maybe_unused]] const ::tta::decomp::Call &call)
#define TTA_OVERLAY_RESUMES(module, address, ...)                                                                       \
    static const uint32_t TTA_DECOMP_CAT(tta_resumes_##module##_, address)[] = {__VA_ARGS__};                            \
    static ::tta::decomp::AddResumes TTA_DECOMP_CAT(tta_resumes_add_##module##_, address){                                \
        TTA_DECOMP_CAT(tta_routine_entry_##module##_, address), TTA_DECOMP_CAT(tta_resumes_##module##_, address)}

// A routine not decompiled yet, bound only to count its calls in a check run (what a reference covers).
#define TTA_PROBE(address, symbol)                                                                                      \
    static ::tta::decomp::Routine TTA_DECOMP_CAT(tta_routine_entry_, address){                                            \
        address, symbol, ::tta::decomp::Kind::probe, ::tta::decomp::Result::none, nullptr, nullptr};                     \
    static ::tta::decomp::Add TTA_DECOMP_CAT(tta_routine_add_, address){TTA_DECOMP_CAT(tta_routine_entry_, address)}
