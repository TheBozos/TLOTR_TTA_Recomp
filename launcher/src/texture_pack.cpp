// HD textures (texture_pack.h).
//
// PCSX2's packs are DDS files of BC3 (DXT5) blocks, mostly without mip levels. The game takes BC7 with every level down
// to 1 x 1, or PNG. A BC3 block's colours and a BC7 mode 5 block's are both two ends and two steps between them, so the
// blocks of level 0 are carried over (the ends from 5-6-5 bits to 7-7-7), not compressed a second time; the smaller
// levels are averaged and compressed here (mode 6, or mode 5 where the alpha varies). Alpha is the console's (0x80
// opaque) in both.

#include "texture_pack.h"
#include "platform.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <thread>
#include <vector>

namespace fs = std::filesystem;

namespace pack
{
    namespace
    {
        struct Name
        {
            uint64_t texels, palette;
            uint32_t bits;     // TEX0's format (6 bits), log2 width (4), log2 height (4)
            uint32_t alphaMax; // the original's largest alpha
            uint64_t identity;
        };
        constexpr Name kNames[] = {
#include "texture_names.inc"
        };

        using Texel = std::array<uint8_t, 4>;
        using Block = std::array<Texel, 16>;

        struct Bits // a BC7 block, written from its lowest bit
        {
            std::array<uint8_t, 16> data{};
            unsigned at = 0;
            void put(uint32_t value, unsigned count)
            {
                for (unsigned i = 0; i < count; ++i, ++at)
                    data[at >> 3] = static_cast<uint8_t>(data[at >> 3] | ((value >> i & 1u) << (at & 7u)));
            }
        };

        int expand7(int v) { return v << 1 | v >> 6; }
        int to7(int v)
        {
            const int low = v >> 1;
            return low < 127 && std::abs(expand7(low + 1) - v) < std::abs(expand7(low) - v) ? low + 1 : low;
        }

        // Mode 5: 7-bit colour ends with two steps between them, 8-bit alpha ends with two steps of their own.
        std::array<uint8_t, 16> mode5(std::array<std::array<int, 3>, 2> colour, std::array<uint8_t, 16> colourIndex,
                                      std::array<int, 2> alpha, std::array<uint8_t, 16> alphaIndex)
        {
            // The first texel's index has no top bit: the ends swapped when it would need one.
            if (colourIndex[0] >= 2)
            {
                std::swap(colour[0], colour[1]);
                for (uint8_t &i : colourIndex)
                    i = static_cast<uint8_t>(3 - i);
            }
            if (alphaIndex[0] >= 2)
            {
                std::swap(alpha[0], alpha[1]);
                for (uint8_t &i : alphaIndex)
                    i = static_cast<uint8_t>(3 - i);
            }
            Bits b;
            b.put(1u << 5, 6);
            b.put(0, 2); // no rotation
            for (int c = 0; c < 3; ++c)
                for (int e = 0; e < 2; ++e)
                    b.put(static_cast<uint32_t>(colour[e][c]), 7);
            b.put(static_cast<uint32_t>(alpha[0]), 8);
            b.put(static_cast<uint32_t>(alpha[1]), 8);
            for (int i = 0; i < 16; ++i)
                b.put(colourIndex[i], i ? 2 : 1);
            for (int i = 0; i < 16; ++i)
                b.put(alphaIndex[i], i ? 2 : 1);
            return b.data;
        }

        // The alphas of a block between their smallest and largest, with two steps.
        void fitAlpha(const Block &t, std::array<int, 2> &ends, std::array<uint8_t, 16> &index)
        {
            static constexpr int kWeights[4] = {0, 21, 43, 64};
            int low = 255, high = 0;
            for (const Texel &p : t)
            {
                low = std::min<int>(low, p[3]);
                high = std::max<int>(high, p[3]);
            }
            ends = {low, high};
            for (int i = 0; i < 16; ++i)
            {
                int best = 1 << 30;
                for (int w = 0; w < 4; ++w)
                {
                    const int d = std::abs(((64 - kWeights[w]) * low + kWeights[w] * high + 32) / 64 - t[i][3]);
                    if (d < best)
                        best = d, index[i] = static_cast<uint8_t>(w);
                }
            }
        }

        // The two ends of the line the block's colours lie nearest to.
        void fitColour(const Block &t, std::array<std::array<float, 3>, 2> &ends)
        {
            float mean[3] = {};
            for (const Texel &p : t)
                for (int c = 0; c < 3; ++c)
                    mean[c] += p[c] / 16.0f;
            float cov[3][3] = {};
            for (const Texel &p : t)
                for (int a = 0; a < 3; ++a)
                    for (int b = 0; b < 3; ++b)
                        cov[a][b] += (p[a] - mean[a]) * (p[b] - mean[b]);
            // The widest channel's row to start from: never at a right angle to the axis.
            int widest = 0;
            for (int c = 1; c < 3; ++c)
                if (cov[c][c] > cov[widest][widest])
                    widest = c;
            float axis[3] = {cov[widest][0], cov[widest][1], cov[widest][2]};
            for (int pass = 0; pass < 6; ++pass)
            {
                float next[3] = {};
                for (int a = 0; a < 3; ++a)
                    for (int b = 0; b < 3; ++b)
                        next[a] += cov[a][b] * axis[b];
                const float length = std::sqrt(next[0] * next[0] + next[1] * next[1] + next[2] * next[2]);
                if (length < 1e-6f)
                    break;
                for (int c = 0; c < 3; ++c)
                    axis[c] = next[c] / length;
            }
            const float length = std::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
            float low = 0, high = 0;
            if (length > 1e-6f)
            {
                for (float &c : axis)
                    c /= length;
                low = 1e9f, high = -1e9f;
                for (const Texel &p : t)
                {
                    const float d = (p[0] - mean[0]) * axis[0] + (p[1] - mean[1]) * axis[1] + (p[2] - mean[2]) * axis[2];
                    low = std::min(low, d);
                    high = std::max(high, d);
                }
            }
            for (int c = 0; c < 3; ++c)
            {
                ends[0][c] = std::clamp(mean[c] + axis[c] * low, 0.0f, 255.0f);
                ends[1][c] = std::clamp(mean[c] + axis[c] * high, 0.0f, 255.0f);
            }
        }

        // The nearest of the steps between two ends for each texel's colour.
        template <size_t N>
        void nearest(const Block &t, const std::array<std::array<int, 3>, 2> &ends, const int (&weights)[N], std::array<uint8_t, 16> &index)
        {
            int palette[N][3];
            for (size_t w = 0; w < N; ++w)
                for (int c = 0; c < 3; ++c)
                    palette[w][c] = ((64 - weights[w]) * ends[0][c] + weights[w] * ends[1][c] + 32) / 64;
            for (int i = 0; i < 16; ++i)
            {
                int best = 1 << 30;
                for (size_t w = 0; w < N; ++w)
                {
                    int d = 0;
                    for (int c = 0; c < 3; ++c)
                        d += (palette[w][c] - t[i][c]) * (palette[w][c] - t[i][c]);
                    if (d < best)
                        best = d, index[i] = static_cast<uint8_t>(w);
                }
            }
        }

        std::array<uint8_t, 16> compress(const Block &t)
        {
            std::array<std::array<float, 3>, 2> line;
            fitColour(t, line);
            const int alpha = t[0][3];
            const bool flat = std::all_of(t.begin(), t.end(), [&](const Texel &p) { return p[3] == alpha; });
            std::array<std::array<int, 3>, 2> stored, ends;
            std::array<uint8_t, 16> index{};
            if (!flat)
            {
                static constexpr int kWeights[4] = {0, 21, 43, 64};
                for (int e = 0; e < 2; ++e)
                    for (int c = 0; c < 3; ++c)
                    {
                        stored[e][c] = to7(static_cast<int>(line[e][c] + 0.5f));
                        ends[e][c] = expand7(stored[e][c]);
                    }
                nearest(t, ends, kWeights, index);
                std::array<int, 2> alphas;
                std::array<uint8_t, 16> alphaIndex{};
                fitAlpha(t, alphas, alphaIndex);
                return mode5(stored, index, alphas, alphaIndex);
            }
            // Mode 6: 8-bit ends whose lowest bit red, green, blue and alpha share (the alpha's here), 14 steps between.
            static constexpr int kWeights[16] = {0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64};
            const int shared = alpha & 1;
            for (int e = 0; e < 2; ++e)
                for (int c = 0; c < 3; ++c)
                {
                    stored[e][c] = std::clamp(static_cast<int>((line[e][c] - static_cast<float>(shared)) / 2.0f + 0.5f), 0, 127);
                    ends[e][c] = stored[e][c] << 1 | shared;
                }
            nearest(t, ends, kWeights, index);
            if (index[0] >= 8)
            {
                std::swap(stored[0], stored[1]);
                for (uint8_t &i : index)
                    i = static_cast<uint8_t>(15 - i);
            }
            Bits b;
            b.put(1u << 6, 7);
            for (int c = 0; c < 3; ++c)
                for (int e = 0; e < 2; ++e)
                    b.put(static_cast<uint32_t>(stored[e][c]), 7);
            b.put(static_cast<uint32_t>(alpha >> 1), 7);
            b.put(static_cast<uint32_t>(alpha >> 1), 7);
            b.put(static_cast<uint32_t>(shared), 1);
            b.put(static_cast<uint32_t>(shared), 1);
            for (int i = 0; i < 16; ++i)
                b.put(index[i], i ? 4 : 3);
            return b.data;
        }

        // A BC1 colour block's four colours (three and a clear one when `clear` is allowed and the ends say so).
        void colours(const uint8_t *block, bool clear, std::array<std::array<int, 3>, 2> &ends, std::array<Texel, 4> &palette)
        {
            uint32_t raw[2];
            for (int e = 0; e < 2; ++e)
            {
                raw[e] = block[e * 2] | static_cast<uint32_t>(block[e * 2 + 1]) << 8;
                const int r = raw[e] >> 11 & 31, g = raw[e] >> 5 & 63, b = raw[e] & 31;
                ends[e] = {r << 3 | r >> 2, g << 2 | g >> 4, b << 3 | b >> 2};
            }
            const bool three = clear && raw[0] <= raw[1];
            for (int c = 0; c < 3; ++c)
            {
                const int a = ends[0][c], b = ends[1][c];
                palette[0][c] = static_cast<uint8_t>(a);
                palette[1][c] = static_cast<uint8_t>(b);
                palette[2][c] = static_cast<uint8_t>(three ? (a + b) / 2 : (2 * a + b) / 3);
                palette[3][c] = static_cast<uint8_t>(three ? 0 : (a + 2 * b) / 3);
            }
            for (Texel &p : palette)
                p[3] = 255;
            if (three)
                palette[3][3] = 0;
        }

        // A DXT1 or DXT5 block decoded, and as BC7. The alpha is cut at the original's largest value (DXT5 rounds past it).
        std::array<uint8_t, 16> carry(const uint8_t *in, bool dxt5, int alphaMax, Block &texels)
        {
            std::array<std::array<int, 3>, 2> ends;
            std::array<Texel, 4> palette;
            const uint8_t *colour = in + (dxt5 ? 8 : 0);
            colours(colour, !dxt5, ends, palette);
            const uint32_t picks = colour[4] | colour[5] << 8 | colour[6] << 16 | static_cast<uint32_t>(colour[7]) << 24;
            std::array<int, 8> alphas{};
            uint64_t alphaPicks = 0;
            if (dxt5)
            {
                const int a = in[0], b = in[1];
                alphas[0] = a;
                alphas[1] = b;
                for (int i = 2; i < 8; ++i)
                    alphas[i] = a > b ? ((8 - i) * a + (i - 1) * b) / 7 : i < 6 ? ((6 - i) * a + (i - 1) * b) / 5 : i == 6 ? 0 : 255;
                for (int i = 0; i < 6; ++i)
                    alphaPicks |= static_cast<uint64_t>(in[2 + i]) << (8 * i);
            }
            static constexpr uint8_t kStep[4] = {0, 3, 1, 2}; // BC1's order of the four colours, as steps from end to end
            std::array<uint8_t, 16> index;
            for (int i = 0; i < 16; ++i)
            {
                const uint32_t pick = picks >> (2 * i) & 3u;
                texels[i] = palette[pick];
                index[i] = kStep[pick];
                const int alpha = dxt5 ? alphas[alphaPicks >> (3 * i) & 7u] : texels[i][3];
                texels[i][3] = static_cast<uint8_t>(std::min(alpha, alphaMax));
            }
            if (!dxt5)
                return compress(texels);
            for (auto &end : ends)
                for (int &c : end)
                    c = to7(c);
            std::array<int, 2> alphaEnds;
            std::array<uint8_t, 16> alphaIndex{};
            fitAlpha(texels, alphaEnds, alphaIndex);
            return mode5(ends, index, alphaEnds, alphaIndex);
        }

        uint32_t word(const std::vector<uint8_t> &data, size_t at)
        {
            uint32_t v;
            std::memcpy(&v, data.data() + at, 4);
            return v;
        }

        std::vector<uint8_t> readFile(const fs::path &file)
        {
            std::ifstream in(file, std::ios::binary | std::ios::ate);
            if (!in)
                return {};
            const std::streamoff size = in.tellg();
            if (size <= 0 || size > (std::streamoff(1) << 30))
                return {};
            std::vector<uint8_t> data(static_cast<size_t>(size));
            in.seekg(0);
            if (!in.read(reinterpret_cast<char *>(data.data()), size))
                return {};
            return data;
        }

        bool writeFile(const fs::path &file, const std::vector<uint8_t> &data)
        {
            std::ofstream out(file, std::ios::binary | std::ios::trunc);
            out.write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(data.size()));
            out.close();
            return !out.fail();
        }

        enum class Kind
        {
            Dxt,   // DXT1 or DXT5: carried over
            Ready, // PNG, or BC7 with all its levels: copied
            Unusable,
        };

        uint32_t levelsOf(uint32_t width, uint32_t height)
        {
            uint32_t n = 1;
            for (uint32_t side = std::max(width, height); side > 1; side >>= 1)
                ++n;
            return n;
        }

        Kind inspect(const std::vector<uint8_t> &d, uint32_t &width, uint32_t &height, bool &dxt5)
        {
            static constexpr uint8_t kPng[8] = {0x89, 'P', 'N', 'G', 13, 10, 26, 10};
            if (d.size() >= 24 && std::memcmp(d.data(), kPng, 8) == 0)
            {
                width = static_cast<uint32_t>(d[16]) << 24 | d[17] << 16 | d[18] << 8 | d[19];
                height = static_cast<uint32_t>(d[20]) << 24 | d[21] << 16 | d[22] << 8 | d[23];
                return Kind::Ready;
            }
            if (d.size() < 128 || std::memcmp(d.data(), "DDS ", 4) != 0 || word(d, 4) != 124 || !(word(d, 80) & 4u))
                return Kind::Unusable;
            height = word(d, 12);
            width = word(d, 16);
            if (!width || !height || width > 8192 || height > 8192)
                return Kind::Unusable;
            const bool dxt1 = std::memcmp(&d[84], "DXT1", 4) == 0;
            dxt5 = std::memcmp(&d[84], "DXT5", 4) == 0;
            if (dxt1 || dxt5)
                return d.size() >= 128 + size_t((width + 3) / 4) * ((height + 3) / 4) * (dxt5 ? 16 : 8) ? Kind::Dxt : Kind::Unusable;
            if (std::memcmp(&d[84], "DX10", 4) != 0 || d.size() < 148 || (word(d, 128) != 98 && word(d, 128) != 99) ||
                word(d, 28) != levelsOf(width, height))
                return Kind::Unusable;
            return Kind::Ready;
        }

        // The DDS file of a DXT1 / DXT5 one: BC7 with its whole mip chain.
        std::vector<uint8_t> convert(const std::vector<uint8_t> &in, uint32_t width, uint32_t height, bool dxt5, int alphaMax)
        {
            const uint32_t levels = levelsOf(width, height);
            size_t size = 148;
            for (uint32_t n = 0; n < levels; ++n)
                size += size_t((std::max(1u, width >> n) + 3) / 4) * ((std::max(1u, height >> n) + 3) / 4) * 16;
            std::vector<uint8_t> out(148);
            out.reserve(size);
            const auto put = [&](size_t at, uint32_t v) { std::memcpy(out.data() + at, &v, 4); };
            std::memcpy(out.data(), "DDS ", 4);
            put(4, 124);
            put(8, 0x1 | 0x2 | 0x4 | 0x1000 | 0x20000 | 0x80000); // caps, height, width, pixel format, mip levels, linear size
            put(12, height);
            put(16, width);
            put(20, ((width + 3) / 4) * ((height + 3) / 4) * 16);
            put(28, levels);
            put(76, 32);
            put(80, 4);
            std::memcpy(out.data() + 84, "DX10", 4);
            put(108, 0x1000 | 0x400000 | 0x8); // texture, mip map, complex
            put(128, 98);                      // DXGI_FORMAT_BC7_UNORM
            put(132, 3);                       // 2D
            put(140, 1);

            std::vector<Texel> level(size_t(width) * height);
            const uint8_t *block = in.data() + 128;
            for (uint32_t y = 0; y < height; y += 4)
                for (uint32_t x = 0; x < width; x += 4, block += dxt5 ? 16 : 8)
                {
                    Block t;
                    const auto bc7 = carry(block, dxt5, alphaMax, t);
                    out.insert(out.end(), bc7.begin(), bc7.end());
                    for (uint32_t i = 0; i < 16; ++i)
                        if (x + i % 4 < width && y + i / 4 < height)
                            level[size_t(y + i / 4) * width + x + i % 4] = t[i];
                }
            uint32_t w = width, h = height;
            for (uint32_t n = 1; n < levels; ++n)
            {
                const uint32_t nw = std::max(1u, w / 2), nh = std::max(1u, h / 2);
                std::vector<Texel> next(size_t(nw) * nh);
                for (uint32_t y = 0; y < nh; ++y)
                    for (uint32_t x = 0; x < nw; ++x)
                    {
                        const uint32_t x0 = std::min(x * 2, w - 1), x1 = std::min(x * 2 + 1, w - 1);
                        const uint32_t y0 = std::min(y * 2, h - 1), y1 = std::min(y * 2 + 1, h - 1);
                        const Texel &a = level[size_t(y0) * w + x0], &b = level[size_t(y0) * w + x1];
                        const Texel &c = level[size_t(y1) * w + x0], &d = level[size_t(y1) * w + x1];
                        for (int i = 0; i < 4; ++i)
                            next[size_t(y) * nw + x][i] = static_cast<uint8_t>((a[i] + b[i] + c[i] + d[i] + 2) / 4);
                    }
                level = std::move(next);
                w = nw;
                h = nh;
                for (uint32_t y = 0; y < h; y += 4)
                    for (uint32_t x = 0; x < w; x += 4)
                    {
                        Block t;
                        for (uint32_t i = 0; i < 16; ++i) // the edge repeated past a level smaller than a block
                            t[i] = level[size_t(std::min(y + i / 4, h - 1)) * w + std::min(x + i % 4, w - 1)];
                        const auto bc7 = compress(t);
                        out.insert(out.end(), bc7.begin(), bc7.end());
                    }
            }
            return out;
        }

        bool hex(const std::string &s, uint64_t &value)
        {
            if (s.empty() || s.size() > 16)
                return false;
            value = 0;
            for (char c : s)
            {
                const int v = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
                if (v < 0)
                    return false;
                value = value << 4 | static_cast<uint64_t>(v);
            }
            return true;
        }

        // "png" or "dds" (lower case) of a texture's file, else "".
        std::string textureKind(const fs::path &file)
        {
            std::string e = plat::str(file.extension());
            for (char &c : e)
                c = c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
            return e == ".png" || e == ".dds" ? e.substr(1) : std::string();
        }

        bool ownName(const fs::path &file, uint64_t &identity)
        {
            const std::string stem = plat::str(file.stem());
            return stem.size() == 16 && hex(stem, identity) && !textureKind(file).empty();
        }

        struct Job
        {
            fs::path file;
            std::string name; // its name for the game, without the extension
            uint32_t width = 0, height = 0; // the original's (0: not known, a file already named for the game)
            int alphaMax = 255;
        };

        const char *const kMarker = "pack.ini"; // in a texture_pack folder add() made

        fs::path folderOf(const std::string &user) { return plat::path(user) / plat::path("texture_pack"); }
        fs::path newFolderOf(const std::string &user) { return plat::path(user) / plat::path("texture_pack.new"); }

        // Deletes the textures and the marker, then the folder if nothing else is in it.
        bool removeOurs(const fs::path &folder)
        {
            std::error_code ec;
            if (!fs::exists(folder, ec))
                return true;
            std::vector<fs::path> files;
            for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec))
            {
                uint64_t identity;
                if (ownName(it->path(), identity) || plat::str(it->path().filename()) == kMarker)
                    files.push_back(it->path());
            }
            bool all = !ec;
            for (const fs::path &f : files)
                all = fs::remove(f, ec) && all;
            fs::remove(folder, ec); // fails, and stays, when the player has something of their own in it
            return all;
        }
    }

    Installed installed(const std::string &user)
    {
        Installed r;
        std::error_code ec;
        const fs::path folder = folderOf(user);
        for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec))
        {
            uint64_t identity;
            std::error_code sizeError;
            if (!ownName(it->path(), identity))
                continue;
            ++r.textures;
            const auto size = it->file_size(sizeError);
            r.bytes += sizeError ? 0 : size;
        }
        r.any = r.textures > 0;
        std::ifstream marker(folder / plat::path(kMarker));
        r.ours = static_cast<bool>(marker);
        std::string line;
        while (std::getline(marker, line))
            if (line.rfind("name = ", 0) == 0)
                r.name = line.substr(7);
        return r;
    }

    bool remove(const std::string &user) { return !installed(user).ours || removeOurs(folderOf(user)); }

    void cleanUp(const std::string &user) { removeOurs(newFolderOf(user)); }

    Result add(const std::string &source, const std::string &user, Progress &progress)
    {
        Result r;
        const auto stop = [&](Problem p, const std::string &detail = "")
        {
            r.problem = p;
            r.detail = detail;
            return r;
        };
        const Installed before = installed(user);
        if (before.any && !before.ours)
            return stop(Problem::NotOurs, plat::str(folderOf(user)));

        std::multimap<std::pair<uint64_t, uint64_t>, const Name *> names;
        for (const Name &n : kNames)
            names.emplace(std::make_pair(n.texels, n.palette), &n);

        // The pack's files: the folder and what is in it, six deep at most (a wrong pick, a whole drive, ends soon).
        std::vector<Job> jobs;
        std::set<std::string> taken;
        uint64_t bytes = 0;
        std::error_code ec;
        size_t seen = 0;
        for (fs::recursive_directory_iterator it(plat::path(source), fs::directory_options::skip_permission_denied, ec), end;
             !ec && it != end; it.increment(ec))
        {
            if (progress.cancel)
                return stop(Problem::Cancelled);
            if (it.depth() >= 6)
                it.disable_recursion_pending();
            if (++seen > 400000)
                break;
            std::error_code fileError;
            const std::string kind = textureKind(it->path());
            if (kind.empty() || !it->is_regular_file(fileError))
                continue;
            const uint64_t size = it->file_size(fileError);
            const std::string stem = plat::str(it->path().stem());
            uint64_t identity;
            if (ownName(it->path(), identity))
            {
                ++r.found;
                if (taken.insert(stem).second)
                {
                    jobs.push_back({it->path(), stem});
                    bytes += size;
                }
                continue;
            }
            // <texels>-<palette>-<bits>; a mip level ("-mip1") or a texture with no palette is not taken.
            const size_t a = stem.find('-'), b = a == std::string::npos ? a : stem.find('-', a + 1);
            uint64_t texels, palette, bits;
            if (b == std::string::npos || !hex(stem.substr(0, a), texels) || !hex(stem.substr(a + 1, b - a - 1), palette) ||
                !hex(stem.substr(b + 1), bits))
                continue;
            ++r.found;
            bool known = false;
            const auto range = names.equal_range({texels, palette});
            for (auto at = range.first; at != range.second; ++at)
            {
                const Name &n = *at->second;
                if (n.bits != (bits & 0x3fffu))
                    continue;
                known = true;
                char name[24];
                std::snprintf(name, sizeof(name), "%016llx", static_cast<unsigned long long>(n.identity));
                if (!taken.insert(name).second)
                    continue;
                jobs.push_back({it->path(), name, 1u << (n.bits >> 6 & 15u), 1u << (n.bits >> 10 & 15u), static_cast<int>(n.alphaMax)});
                bytes += size + size / 3; // with its mip levels
            }
            r.unknown += !known;
        }
        if (r.found == 0)
            return stop(Problem::NotAPack);
        if (jobs.empty())
            return stop(Problem::NoMatch);
        const uint64_t needed = bytes + (uint64_t(200) << 20);
        if (plat::freeBytes(user) < needed)
        {
            char gb[32];
            std::snprintf(gb, sizeof(gb), "%.1f", needed / 1073741824.0);
            return stop(Problem::NoSpace, gb);
        }

        const fs::path target = newFolderOf(user);
        cleanUp(user);
        fs::create_directories(target, ec);
        if (ec)
            return stop(Problem::Disk, plat::str(target));
        progress.done = 0;
        progress.total = static_cast<int>(jobs.size());
        std::atomic<size_t> next{0};
        std::atomic<int> used{0}, unread{0};
        std::atomic<bool> failed{false};
        std::mutex mutex;
        std::string failedFile;
        const auto work = [&]
        {
            for (size_t i; !progress.cancel && !failed && (i = next++) < jobs.size(); ++progress.done)
            {
                const Job &job = jobs[i];
                std::vector<uint8_t> data = readFile(job.file);
                uint32_t width = 0, height = 0;
                bool dxt5 = false;
                const Kind kind = inspect(data, width, height, dxt5);
                // The size the game takes: the original's, or 2, 4 or 8 times it each way.
                const uint32_t factor = job.width ? width / job.width : 1;
                if (kind == Kind::Unusable || (kind == Kind::Dxt && !job.width) || (factor != 1 && factor != 2 && factor != 4 && factor != 8) ||
                    (job.width && (width != job.width * factor || height != job.height * factor)))
                {
                    ++unread;
                    continue;
                }
                if (kind == Kind::Dxt)
                    data = convert(data, width, height, dxt5, job.alphaMax);
                const fs::path file = target / plat::path(job.name + "." + (kind == Kind::Dxt ? std::string("dds") : textureKind(job.file)));
                if (!writeFile(file, data))
                {
                    std::lock_guard<std::mutex> lock(mutex);
                    failed = true;
                    failedFile = plat::str(file);
                    return;
                }
                ++used;
            }
        };
        const unsigned count = std::clamp(std::thread::hardware_concurrency() / 2, 1u, 8u);
        std::vector<std::thread> threads;
        for (unsigned i = 0; i < count; ++i)
            threads.emplace_back(work);
        for (std::thread &t : threads)
            t.join();
        r.used = used;
        r.unread = unread;
        const std::string marker = "# HD textures added by the launcher (it writes and removes this folder).\nname = " +
                                   plat::str(plat::path(source).filename()) + "\n";
        if (!progress.cancel && !failed && r.used > 0 &&
            !writeFile(target / plat::path(kMarker), std::vector<uint8_t>(marker.begin(), marker.end())))
        {
            failed = true;
            failedFile = plat::str(target);
        }
        if (progress.cancel || failed || r.used == 0)
        {
            cleanUp(user);
            return progress.cancel ? stop(Problem::Cancelled) : failed ? stop(Problem::Disk, failedFile) : stop(Problem::NoMatch);
        }
        // The new pack in the old one's place.
        if (before.ours && !removeOurs(folderOf(user)))
        {
            cleanUp(user);
            return stop(Problem::Disk, plat::str(folderOf(user)));
        }
        // File by file: the folder may still be there with something of the player's own in it. The marker first, so
        // that what was moved can be removed if a later one fails.
        fs::create_directories(folderOf(user), ec);
        std::vector<fs::path> files{plat::path(kMarker)};
        for (fs::directory_iterator it(target, ec), end; !ec && it != end; it.increment(ec))
            if (plat::str(it->path().filename()) != kMarker)
                files.push_back(it->path().filename());
        for (const fs::path &f : files)
            if (!ec)
                fs::rename(target / f, folderOf(user) / f, ec);
        const bool moved = !ec;
        if (!moved)
            removeOurs(folderOf(user));
        cleanUp(user);
        return moved ? r : stop(Problem::Disk, plat::str(folderOf(user)));
    }
}
