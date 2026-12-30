#pragma once

// HD textures: a texture pack made for PCSX2 (the USA disc's) turned into one the game reads, in the runner's user
// folder's texture_pack, which the game uses when it is there (BozoEngine's docs/texture-replace.md). PCSX2 names a file
// by checksums of the texture's data; texture_names.inc (tools/tta_texture_names.py) has the game's own name of each.
// Files already named for the game are taken as they are. Paths are UTF-8.

#include <atomic>
#include <cstdint>
#include <string>

namespace pack
{
    struct Progress
    {
        std::atomic<int> done{0}, total{0};
        std::atomic<bool> cancel{false};
    };

    enum class Problem
    {
        None,
        NotAPack,  // no file named as a replacement
        NoMatch,   // replacements, none of this game's (another disc's or another game's)
        NoSpace,   // detail: the GB needed
        NotOurs,   // texture_pack has files the launcher did not put there
        Disk,      // a file could not be written: detail
        Cancelled,
    };

    struct Result
    {
        Problem problem = Problem::None;
        std::string detail;
        int found = 0;   // the pack's replacements
        int used = 0;    // written for the game
        int unknown = 0; // not of this game
        int unread = 0;  // a format or a size that cannot be used
    };

    struct Installed
    {
        bool any = false;  // a texture_pack folder with textures
        bool ours = false; // put there by add()
        int textures = 0;
        uint64_t bytes = 0;
        std::string name; // the folder it came from
    };

    Installed installed(const std::string &userFolder);
    // Converts the pack in `source` (its subfolders too) on several threads. The pack already there is kept until the new
    // one is complete. Blocking: call it from a thread.
    Result add(const std::string &source, const std::string &userFolder, Progress &progress);
    // Deletes what add() wrote; false when something could not be deleted.
    bool remove(const std::string &userFolder);
    // What an add() that never finished left behind.
    void cleanUp(const std::string &userFolder);
}
