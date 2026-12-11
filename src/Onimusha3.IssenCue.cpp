// Issen cue for the Simplified Chinese PC 1.0.0.1 release.
// Build from an x86 Native Tools prompt:
// cl /nologo /W4 /WX /O2 /MT /LD /std:c++17 /EHsc Onimusha3.IssenCue.cpp /link /OUT:Onimusha3.IssenCue.asi
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d9.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <limits>
#include <type_traits>
#include <vector>

namespace
{
    constexpr std::uintptr_t ImageBase = 0x00400000;
    constexpr DWORD GameTimestamp = 0x4364f2d3;
    constexpr DWORD GameImageSize = 0x03f00000;

    constexpr std::uintptr_t MainEndScene = 0x0041f187;
    constexpr BYTE OriginalEndScene[] = {0x8b, 0x16, 0x8b, 0x82, 0xa8, 0, 0, 0, 0x56, 0xff, 0xd0};
    constexpr std::uintptr_t IssenSelector = 0x00407522;
    constexpr BYTE SelectorThunk[] = {0xe9, 0x09, 0x19, 0x41, 0};
    constexpr std::uintptr_t InputSelectCallSite = 0x0081a6b4;
    constexpr BYTE OriginalInputSelectCall[] = {0xe8, 0x69, 0xce, 0xbe, 0xff};
    constexpr std::uintptr_t PlayerInputSampleSite = 0x005dcb0a;
    constexpr BYTE OriginalPlayerInputSample[] = {0x8b, 0x4e, 0x28, 0x3b, 0xcb};
    constexpr std::uintptr_t BindTargetCallSite = 0x0081a6c3;
    constexpr BYTE OriginalBindTargetCall[] = {0xe8, 0xfc, 0xc7, 0xbe, 0xff};
    constexpr std::uintptr_t NativeBindTarget = 0x00406ec4;
    constexpr BYTE BindTargetThunk[] = {0xe9, 0x67, 0x72, 0x41, 0};
    constexpr std::uintptr_t CommitCallSite = 0x0081a6ce;
    constexpr BYTE OriginalCommitCall[] = {0xe8, 0x6f, 0xea, 0xbe, 0xff};
    constexpr std::uintptr_t IssenCommit = 0x00409142;
    constexpr BYTE CommitThunk[] = {0xe9, 0x29, 0x4d, 0x41, 0};
    constexpr std::uintptr_t WorldToScreen = 0x00408e9f;
    constexpr BYTE ProjectionThunk[] = {0xe9, 0xec, 0x37, 0x42, 0};
    constexpr std::uintptr_t ChainSetupThunk = 0x00405eac;
    constexpr BYTE OriginalChainSetupThunk[] = {0xe9, 0xdf, 0x31, 0x41, 0};
    constexpr std::uintptr_t NativeChainSetup = 0x00819090;
    constexpr std::uintptr_t PlayerTimerCallSite = 0x0081b0a2;
    constexpr BYTE OriginalPlayerTimerCall[] = {0xe8, 0xa9, 0xe3, 0xff, 0xff};
    constexpr std::uintptr_t NativePlayerTimer = 0x00819450;
    constexpr std::uintptr_t ChainInputCallSite = 0x0081b201;
    constexpr BYTE OriginalChainInputCall[] = {0xe8, 0xea, 0xdf, 0xff, 0xff};
    constexpr std::uintptr_t NativeChainInput = 0x008191f0;

    constexpr std::uintptr_t OuijaUpdateCallSite = 0x006801d0;
    constexpr BYTE OriginalOuijaUpdateCall[] = {0xe8, 0x3b, 0xf3, 0xff, 0xff};
    constexpr std::uintptr_t NativeOuijaUpdate = 0x0067f510;
    constexpr std::uintptr_t OuijaIssenEvaluator = 0x0067d9e0;

    constexpr std::uintptr_t GyaranHitSite = 0x006852d1;
    constexpr BYTE OriginalGyaranHit[] = {
        0x83, 0xa6, 0x54, 0x01, 0x00, 0x00, 0xfe, 0xc7, 0x86, 0xe8, 0x21, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
    };
    constexpr std::uintptr_t GyaranSpinDurations = 0x00acfedc;
    constexpr std::uintptr_t NuraRootContactSite = 0x00754a62;
    constexpr BYTE OriginalNuraRootContact[] = {0xc6, 0x43, 0x13, 0x01, 0x80, 0x7f, 0x04, 0x03};
    constexpr std::uintptr_t NuraIssenEvaluator = 0x006b7e40;

    constexpr std::uintptr_t BazuIssenEvaluator = 0x006aaac0;
    constexpr BYTE BazuIssenEntry[] = {0xf3, 0x0f, 0x10, 0x0d, 0xd4, 0xad, 0xca, 0x03, 0x0f, 0x57, 0xc0};

    constexpr std::uintptr_t Player = 0x03caad40;
    constexpr std::uintptr_t EnemyListHead = 0x04239810;
    constexpr std::uintptr_t ObjectListHead = 0x04239818;
    constexpr std::uintptr_t Difficulty = 0x03cb47c4;
    constexpr std::uintptr_t IssenWindowSite = 0x00818e89;
    constexpr std::uintptr_t ActorDistance = 0x0040a5f6;
    constexpr BYTE ActorDistanceThunk[] = {0xe9, 0xc5, 0x0e, 0x42, 0x00};
    constexpr std::uintptr_t CommonIssenEvaluator = 0x00402c98;
    constexpr std::uintptr_t CommonIssenEvaluatorBody = 0x005923c0;
    constexpr BYTE CommonIssenThunk[] = {0xe9, 0x23, 0xf7, 0x18, 0x00};
    constexpr BYTE CommonIssenEntry[] = {0x51, 0xf7, 0x05, 0x0c, 0xa1, 0x18, 0x04, 0, 0x10, 0, 0, 0x56};
    constexpr std::uintptr_t BlendedMotionVtable = 0x0091ccf8;
    constexpr std::uintptr_t EnemyListCursor = 0x042398f0;
    constexpr std::uintptr_t SkipFrame = 0x031b9bfe;
    constexpr std::uintptr_t WidescreenProjectionSite = 0x00433bca;
    constexpr std::uintptr_t DeviceSettings = 0x04260a0c;

    struct RingColors
    {
        D3DCOLOR edge, fill, line, halo;
    };

    struct CueSettings
    {
        bool direct = true;
        bool chain = true;
        bool directMiss = true;
        bool directRejected = true;
        bool chainMiss = true;
        unsigned inputHoldMs = 2000;

        float innerRadius = 42.0f;
        unsigned maxRadius = 300;
        float pixelsPerFrame = 7.0f;
        float ringWidth = 2.15f;
        float ringHalo = 1.10f;
        float bandEdgeWidth = 0.8f;
        float enemyHeight = 90.0f;
        float tallEnemyHeight = 170.0f;
        float playerHeight = 90.0f;
        unsigned nextWindowLeadFrames = 12;


        int missFrames = 10;
        float missRadius = 14.0f;
        float missWidth = 1.2f;
        float missHalo = 0.65f;
        float labelPixelSize = 1.8f;
        D3DCOLOR earlyColor = 0xff78e7fa;
        D3DCOLOR lateColor = 0xffff967b;
        D3DCOLOR missHaloColor = 0xd812191f;
        D3DCOLOR labelBackground = 0xd912191f;

        RingColors directColors[2] = {
            {0xb4ffdca4, 0x67e8b25e, 0xf2fff3d5, 0xbc151319},
            {0xdfffe29b, 0x84ffd05a, 0xffffd05a, 0xdc9a4505},
        };
        RingColors chainColors[2] = {
            {0xc8c6aaff, 0x786f56cb, 0xf2e0ceff, 0xbc181128},
            {0xfff1daff, 0x96ae79ff, 0xffedc3ff, 0xe05a279b},
        };
    };

    CueSettings settings;

    constexpr std::uint32_t DifficultyMasks[] = {0x00200000, 0x04000000, 0x00100000, 0x00100000};

    HMODULE cueModule;
    BYTE* gameImage;
    unsigned configuredMinimumFrames;
    bool usesIssenWindow;
    bool canReadBazuRoll;

    BYTE* At(std::uintptr_t address)
    {
        return gameImage + (address - ImageBase);
    }

    template<typename T>
    const T& Field(const BYTE* actor, unsigned offset)
    {
        return *reinterpret_cast<const T*>(actor + offset);
    }

    using SelectIssen = BYTE* (__fastcall *)(BYTE* player, BYTE* result);

    BYTE* GetActivePlayer()
    {
        auto* player = At(Player);
        const BYTE character = player[2];
        const BYTE state = player[8]; // Normal gameplay uses actor state 1.

        // Practice uses the same player actor as the story.
        if (character == 3 || character > 4 || state != 1 ||
            !Field<void*>(player, 0x30) || Field<int>(player, 0x21e8) < 0)
            return nullptr;

        return player;
    }

    const BYTE* QueryIssenTarget(BYTE* player)
    {
        // Its evaluator also runs IssenWindow when that plugin is present.
        auto& cursor = *reinterpret_cast<void**>(At(EnemyListCursor));
        const auto savedCursor = cursor;
        BYTE result = 0xfe;
        auto* enemy = reinterpret_cast<SelectIssen>(At(IssenSelector))(player, &result);
        cursor = savedCursor;
        return result != 0xfe ? enemy : nullptr;
    }

    const BYTE* GetIssenTarget(BYTE* player)
    {
        if ((Field<DWORD>(player, 0x4444) & 0x40000) || (Field<DWORD>(player, 0x22f4) & 0x40000))
            return nullptr;
        return QueryIssenTarget(player);
    }

    template<std::size_t N>
    bool SiblingIniPath(wchar_t (&path)[MAX_PATH], const wchar_t (&filename)[N])
    {
        const DWORD length = GetModuleFileNameW(cueModule, path, ARRAYSIZE(path));
        if (!length || length >= ARRAYSIZE(path))
            return false;

        auto* slash = std::wcsrchr(path, L'\\');
        if (!slash || ARRAYSIZE(path) - static_cast<std::size_t>(slash + 1 - path) < N)
            return false;

        std::memcpy(slash + 1, filename, sizeof(filename));
        return true;
    }

    class CueIni
    {
    public:
        explicit CueIni(const wchar_t* path) : path(path) {}

        template<typename T>
        void Number(const wchar_t* section, const wchar_t* key, T& setting, double min, double max) const
        {
            wchar_t text[48];
            if (!Read(section, key, text))
                return;

            wchar_t* end = nullptr;
            const double number = std::wcstod(text, &end);
            if (end == text || *end || !(number >= min && number <= max))
                return;

            if constexpr (std::is_integral_v<T>)
            {
                if (std::trunc(number) != number)
                    return;
            }
            setting = static_cast<T>(number);
        }

        void Color(const wchar_t* section, const wchar_t* key, D3DCOLOR& setting) const
        {
            wchar_t text[48];
            if (!Read(section, key, text) || std::wcslen(text) != 8 || !std::iswxdigit(text[0]))
                return;

            wchar_t* end = nullptr;
            const auto argb = std::wcstoul(text, &end, 16);
            if (end == text + 8)
                setting = argb;
        }

    private:
        bool Read(const wchar_t* section, const wchar_t* key, wchar_t (&text)[48]) const
        {
            const DWORD count = GetPrivateProfileStringW(section, key, L"", text, ARRAYSIZE(text), path);
            return count > 0 && count < ARRAYSIZE(text) - 1;
        }

        const wchar_t* path;
    };

    void ReadRingColors(const CueIni& ini, const wchar_t* section, RingColors (&colors)[2])
    {
        ini.Color(section, L"IdleEdge", colors[0].edge);
        ini.Color(section, L"IdleFill", colors[0].fill);
        ini.Color(section, L"IdleLine", colors[0].line);
        ini.Color(section, L"IdleHalo", colors[0].halo);
        ini.Color(section, L"ActiveEdge", colors[1].edge);
        ini.Color(section, L"ActiveFill", colors[1].fill);
        ini.Color(section, L"ActiveLine", colors[1].line);
        ini.Color(section, L"ActiveHalo", colors[1].halo);
    }

    CueSettings ReadCueSettings(const wchar_t* path)
    {
        CueSettings config;
        const CueIni ini(path);
        ini.Number(L"Display", L"Direct", config.direct, 0, 1);
        ini.Number(L"Display", L"Chain", config.chain, 0, 1);
        ini.Number(L"Display", L"DirectMiss", config.directMiss, 0, 1);
        ini.Number(L"Display", L"DirectRejected", config.directRejected, 0, 1);
        ini.Number(L"Display", L"ChainMiss", config.chainMiss, 0, 1);

        ini.Number(L"Geometry", L"InnerRadius", config.innerRadius, 1, 300);
        ini.Number(L"Geometry", L"MaxRadius", config.maxRadius, 0, 1200);
        ini.Number(L"Geometry", L"PixelsPerFrame", config.pixelsPerFrame, 0.5, 40);
        ini.Number(L"Geometry", L"RingWidth", config.ringWidth, 0.1, 20);
        ini.Number(L"Geometry", L"RingHalo", config.ringHalo, 0, 20);
        ini.Number(L"Geometry", L"BandEdgeWidth", config.bandEdgeWidth, 0, 10);
        ini.Number(L"Geometry", L"EnemyHeight", config.enemyHeight, -500, 500);
        ini.Number(L"Geometry", L"TallEnemyHeight", config.tallEnemyHeight, -500, 500);
        ini.Number(L"Geometry", L"PlayerHeight", config.playerHeight, -500, 500);

        ini.Number(L"Direct", L"NextWindowLeadFrames", config.nextWindowLeadFrames, 0, 120);
        // Existing INIs can supply the old near-miss duration as a default.
        ini.Number(L"NearMiss", L"HoldMs", config.inputHoldMs, 0, 60000);
        ini.Number(L"Display", L"InputHoldMs", config.inputHoldMs, 0, 60000);

        ini.Number(L"NearMiss", L"MaxFrames", config.missFrames, 0, 99);
        ini.Number(L"NearMiss", L"MinRadius", config.missRadius, 1, 300);
        ini.Number(L"NearMiss", L"StrokeWidth", config.missWidth, 0.1, 20);
        ini.Number(L"NearMiss", L"StrokeHalo", config.missHalo, 0, 20);
        ini.Number(L"NearMiss", L"LabelPixelSize", config.labelPixelSize, 0.5, 10);
        ini.Color(L"NearMiss", L"EarlyColor", config.earlyColor);
        ini.Color(L"NearMiss", L"LateColor", config.lateColor);
        ini.Color(L"NearMiss", L"HaloColor", config.missHaloColor);
        ini.Color(L"NearMiss", L"LabelBackground", config.labelBackground);

        ReadRingColors(ini, L"DirectColors", config.directColors);

        ReadRingColors(ini, L"ChainColors", config.chainColors);
        return config;
    }

    unsigned ReadMinimumFrames()
    {
        wchar_t path[MAX_PATH];
        if (!SiblingIniPath(path, L"Onimusha3.IssenWindow.ini"))
            return 0;

        wchar_t value[16];
        const DWORD chars = GetPrivateProfileStringW(L"Issen", L"MinimumFrames", L"",
                                                      value, ARRAYSIZE(value), path);
        if (!chars || chars >= ARRAYSIZE(value) - 1)
            return 0;
        wchar_t* end = nullptr;
        const long frames = std::wcstol(value, &end, 10);
        return end != value && !*end && frames >= 2 && frames <= 255 ? static_cast<unsigned>(frames) : 0;
    }

    unsigned EffectiveMinimumFrames()
    {
        if (!configuredMinimumFrames || usesIssenWindow)
            return configuredMinimumFrames;

        // Test the installed jump, so ASI load order, a disabled patch, and
        // an INI left behind after removal all give the correct baseline.
        const BYTE* site = At(IssenWindowSite);
        constexpr BYTE Padding[] = {0x90, 0x90, 0x90, 0x90, 0x90};
        if (site[0] != 0xe9 || std::memcmp(site + 5, Padding, sizeof(Padding)))
            return 0;

        const auto windowModule = GetModuleHandleW(L"Onimusha3.IssenWindow.asi");
        if (!windowModule)
            return 0;
        std::uintptr_t relative;
        std::memcpy(&relative, site + 1, sizeof(relative));
        const auto* destination = reinterpret_cast<const void*>(
            reinterpret_cast<std::uintptr_t>(site + 5) + relative);
        MEMORY_BASIC_INFORMATION region{};
        usesIssenWindow = VirtualQuery(destination, &region, sizeof(region)) &&
                          region.AllocationBase == windowModule;
        return usesIssenWindow ? configuredMinimumFrames : 0;
    }

    struct MotionFrames
    {
        const std::uint32_t* flags;
        unsigned count;
        unsigned current;
        float sample;
    };

    bool ReadMotion(const BYTE* enemy, MotionFrames& frames)
    {
        const auto* motion = Field<const BYTE*>(enemy, 0x30);
        if (!motion)
            return false;

        const bool blended = Field<const void*>(motion, 0) == At(BlendedMotionVtable);
        const unsigned channel = blended ? Field<BYTE>(motion, 0x1fc) : 0;
        if (blended ? channel >= Field<BYTE>(motion, 0x1f8) : !Field<const void*>(motion, 0x94))
            return false;

        // The single player and the selected blend track share these fields.
        const auto* flags = Field<const std::uint32_t*>(motion, 0xa4);
        const unsigned current = Field<std::uint32_t>(motion, 0xc4);
        const unsigned last = Field<std::uint16_t>(motion, 0xc8);
        if (!flags || current > last)
            return false;

        float sample = static_cast<float>(current);
        if (blended)
        {
            // The source track stores eight fraction bits. Use them when the
            // source still agrees with the index copied into the shared fields.
            const auto* tracks = Field<const BYTE*>(motion, 0x1e0);
            if (tracks)
            {
                const auto fixed = Field<std::uint32_t>(tracks + channel * 0x310, 0x2e0);
                if ((fixed >> 8) == current)
                    sample += static_cast<float>(fixed & 0xff) / 256.0f;
            }
        }
        frames = {flags, last + 1, current, sample};
        return true;
    }

    struct FrameWindow
    {
        unsigned begin;
        unsigned end; // Exclusive.

        explicit operator bool() const { return begin < end; }
    };

    FrameWindow NextWindow(const MotionFrames& frames, unsigned scan, std::uint32_t mask, unsigned minimum)
    {
        unsigned first = scan;
        while (first < frames.count && !(frames.flags[first] & mask))
            ++first;
        unsigned end = first;
        while (end < frames.count && (frames.flags[end] & mask))
            ++end;
        if (first == end)
            return {first, end};

        // IssenWindow extends each run back from its end. The previous run
        // stops its lookahead, so an extension can only fill the preceding gap.
        const unsigned earliest = end > minimum ? end - minimum : 0;
        return {std::max(scan, std::min(first, earliest)), end};
    }

    struct RingGeometry
    {
        float innerRadius;
        float pixelsPerFrame;
    };

    RingGeometry GeometryFor(FrameWindow window)
    {
        RingGeometry geometry{settings.innerRadius, settings.pixelsPerFrame};
        if (!settings.maxRadius)
            return geometry;

        const float limit = static_cast<float>(settings.maxRadius);
        geometry.innerRadius = std::min(geometry.innerRadius, limit - std::min(1.0f, limit * 0.5f));
        if (window)
        {
            // Fit unusually wide bands using one scale across the whole window.
            const float frameCount = static_cast<float>(window.end - window.begin);
            geometry.pixelsPerFrame = std::min(geometry.pixelsPerFrame, (limit - geometry.innerRadius) / frameCount);
        }
        return geometry;
    }

    unsigned RecoveryFrames(FrameWindow window)
    {
        const auto geometry = GeometryFor(window);
        return static_cast<unsigned>(std::ceil(geometry.innerRadius / geometry.pixelsPerFrame));
    }

    struct RingTiming
    {
        float frame;
        FrameWindow window;
        bool open;
    };

    int OffsetFromWindow(unsigned current, FrameWindow window)
    {
        if (current < window.begin)
            return static_cast<int>(current) - static_cast<int>(window.begin);
        if (current >= window.end)
            return static_cast<int>(current) - static_cast<int>(window.end - 1);
        return 0;
    }

    bool CalculateTiming(const MotionFrames& frames, std::uint32_t mask, unsigned minimum,
                         RingTiming& timing, int* nearestOffset = nullptr)
    {
        FrameWindow window = NextWindow(frames, 0, mask, minimum);
        if (!window)
            return false;

        FrameWindow selected{};
        int selectedOffset = 0;

        while (window)
        {
            auto next = NextWindow(frames, window.end, mask, minimum);
            while (next && next.begin == window.end)
            {
                window.end = next.end;
                next = NextWindow(frames, window.end, mask, minimum);
            }

            const int offset = OffsetFromWindow(frames.current, window);
            if (!nearestOffset || !selected || std::abs(offset) <= std::abs(selectedOffset))
            {
                selected = window;
                selectedOffset = offset;
            }
            if (next && !nearestOffset)
            {
                // Split short gaps between recovery and anticipation. In a
                // long gap, let the ring disappear before cueing the next hit.
                const unsigned gap = next.begin - window.end;
                const unsigned recovery = std::min(gap / 2, RecoveryFrames(window));
                const unsigned leadIn = std::min(gap, settings.nextWindowLeadFrames);
                const unsigned displayFrom = std::max(window.end + recovery, next.begin - leadIn);
                if (frames.current < displayFrom)
                    break;
            }
            window = next;
        }

        timing = {frames.sample, selected, selectedOffset == 0};
        if (nearestOffset)
            *nearestOffset = selectedOffset;
        return true;
    }

    bool IsBazuRolling(const BYTE* enemy)
    {
        constexpr BYTE Bazu = 0x28;
        constexpr BYTE DoraBazu = 0x33;
        constexpr BYTE RollingMotion = 0x25;
        if ((enemy[2] != Bazu && enemy[2] != DoraBazu) ||
            Field<const BYTE*>(enemy, 0x228c) != At(BazuIssenEvaluator))
            return false;

        const auto* motion = Field<const BYTE*>(enemy, 0x30);
        return motion && motion[0xca] == RollingMotion;
    }

    bool CalculateEnemyTiming(const BYTE* enemy, const MotionFrames& frames, std::uint32_t mask,
                              unsigned minimum, RingTiming& timing, int* nearestOffset = nullptr)
    {
        if (!canReadBazuRoll || !IsBazuRolling(enemy))
            return CalculateTiming(frames, mask, minimum, timing, nearestOffset);

        using Evaluate = BYTE (__thiscall *)(const BYTE*);
        const auto evaluate = reinterpret_cast<Evaluate>(At(BazuIssenEvaluator));
        // Only results 0 and 1 come from the rolling branch. The common
        // evaluator it falls back to returns FE or FF, including Orange Haori.
        if (!enemy[0xef] || !(enemy[0x0a] & 4) || evaluate(enemy) > 1)
            return false;

        // The opportunity follows distance and heading each tick, so there
        // is no animation interval to use for a countdown or a frame offset.
        timing = {0.0f, {}, true};
        if (nearestOffset)
            *nearestOffset = 0;
        return true;
    }

    struct alignas(16) WorldPoint
    {
        float x, y, z, w;
    };

    struct ScreenPoint
    {
        int x, y, z, unused;
    };

    using ProjectPoint = int (__fastcall *)(ScreenPoint*, const WorldPoint*, float* inverseDepth);

    WorldPoint ActorAnchor(const BYTE* actor)
    {
        WorldPoint point = Field<WorldPoint>(actor, 0x90);
        const float enemyHeight = actor[2] == 0x34 ? settings.tallEnemyHeight : settings.enemyHeight;
        point.y += actor == At(Player) ? settings.playerHeight : enemyHeight;
        return point;
    }

    bool ProjectAnchor(const WorldPoint& position, const D3DVIEWPORT9& viewport, float& x, float& y)
    {
        // The game's own projection uses the current camera and rejects points
        // outside its clip volume. Its output is in 12.4 fixed-point GS units.
        ScreenPoint projected{};
        float inverseDepth = 0.0f;
        if (!reinterpret_cast<ProjectPoint>(At(WorldToScreen))(&projected, &position, &inverseDepth) ||
            !(inverseDepth > 0.0f))
            return false;

        constexpr float ScreenCenter = 2048.0f * 16.0f;
        constexpr float ScreenWidth = 512.0f * 16.0f;
        constexpr float ScreenHeight = 224.0f * 16.0f;
        const float offsetX = (static_cast<float>(projected.x) - ScreenCenter) / ScreenWidth;
        const float offsetY = (static_cast<float>(projected.y) - ScreenCenter) / ScreenHeight;
        float width = static_cast<float>(viewport.Width);
        const float height = static_cast<float>(viewport.Height);

        // The installed WidescreenFix preserves the central 4:3 horizontal
        // scale for its 16:9 windowed mode. The fullscreen projection is stock.
        const auto wideDifference = viewport.Width * 9LL - viewport.Height * 16LL;
        if (At(WidescreenProjectionSite)[0] == 0xe9 && wideDifference >= -9 && wideDifference <= 9)
        {
            const auto* deviceSettings = *reinterpret_cast<const DWORD* const*>(At(DeviceSettings));
            if (deviceSettings && deviceSettings[12])
                width = height * (4.0f / 3.0f);
        }

        x = static_cast<float>(viewport.X) + static_cast<float>(viewport.Width) * 0.5f + offsetX * width;
        y = static_cast<float>(viewport.Y) + (0.5f + offsetY) * height;
        return x >= static_cast<float>(viewport.X) && y >= static_cast<float>(viewport.Y) &&
               x < static_cast<float>(viewport.X + viewport.Width) &&
               y < static_cast<float>(viewport.Y + viewport.Height);
    }

    constexpr unsigned CircleSteps = 72;
    constexpr unsigned StrokeLayers = 6;

    constexpr float FullTurn = 6.28318530718f;

    struct UnitPoint { float x, y; };
    std::array<UnitPoint, CircleSteps> circle;

    template<unsigned Period, unsigned Pattern>
    constexpr auto MakeStrokeIndices()
    {
        static_assert(CircleSteps % Period == 0 && Pattern < (1u << Period));
        constexpr unsigned steps = []
        {
            unsigned total = 0;
            for (unsigned step = 0; step < Period; ++step)
                total += (Pattern >> step) & 1u;
            return total * (CircleSteps / Period);
        }();
        std::array<WORD, steps * (StrokeLayers - 1) * 6> indices{};
        unsigned index = 0;
        for (unsigned step = 0; step < CircleSteps; ++step)
        {
            if (!(Pattern & (1u << (step % Period))))
                continue;
            const unsigned next = (step + 1) % CircleSteps;
            for (unsigned layer = 0; layer + 1 < StrokeLayers; ++layer)
            {
                const auto a = static_cast<WORD>(step * StrokeLayers + layer);
                const auto b = static_cast<WORD>(next * StrokeLayers + layer);
                indices[index++] = a;
                indices[index++] = b;
                indices[index++] = a + 1;
                indices[index++] = a + 1;
                indices[index++] = b;
                indices[index++] = b + 1;
            }
        }
        return indices;
    }

    enum class Stroke : std::uint8_t { Solid, ShortDash, DashDot, LongDash, Dotted };

    constexpr auto SolidIndices = MakeStrokeIndices<1, 0x1>();
    constexpr auto ShortDashIndices = MakeStrokeIndices<6, 0xf>();
    // The short stroke in each quadrant straddles its diagonal.
    constexpr auto DashDotIndices = MakeStrokeIndices<18, 0x3f33f>();
    // Leave two segments on either side of each cardinal axis.
    constexpr auto LongDashIndices = MakeStrokeIndices<18, 0xfffc>();
    constexpr auto DottedIndices = MakeStrokeIndices<6, 0x3>();

    struct StrokeMesh
    {
        const WORD* indices;
        UINT triangles;
    };

    constexpr StrokeMesh StrokeMeshes[] = {
        {SolidIndices.data(), SolidIndices.size() / 3},
        {ShortDashIndices.data(), ShortDashIndices.size() / 3},
        {DashDotIndices.data(), DashDotIndices.size() / 3},
        {LongDashIndices.data(), LongDashIndices.size() / 3},
        {DottedIndices.data(), DottedIndices.size() / 3},
    };

    float RadiusAtFrame(const RingGeometry& geometry, unsigned windowEnd, float frame)
    {
        const float framesToClose = static_cast<float>(windowEnd) - frame;
        return std::max(0.0f, geometry.innerRadius + framesToClose * geometry.pixelsPerFrame);
    }

    struct Vertex { float x, y, z, rhw; D3DCOLOR color; };

    void PrepareCircle()
    {
        for (unsigned step = 0; step < CircleSteps; ++step)
        {
            const float angle = FullTurn * static_cast<float>(step) / CircleSteps;
            circle[step] = {std::cos(angle), std::sin(angle)};
        }
    }

    void DrawRingMesh(IDirect3DDevice9* device, float x, float y,
                      const float (&radii)[StrokeLayers], const D3DCOLOR (&colors)[StrokeLayers],
                      Stroke stroke = Stroke::Solid)
    {
        std::array<Vertex, CircleSteps * StrokeLayers> vertices;
        for (unsigned step = 0; step < CircleSteps; ++step)
        {
            for (unsigned layer = 0; layer < StrokeLayers; ++layer)
            {
                const float distance = radii[layer];
                vertices[step * StrokeLayers + layer] = {
                    x + circle[step].x * distance - 0.5f,
                    y + circle[step].y * distance - 0.5f,
                    0.0f, 1.0f, colors[layer],
                };
            }
        }
        const auto& mesh = StrokeMeshes[static_cast<unsigned>(stroke)];
        device->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, static_cast<UINT>(vertices.size()),
                                       mesh.triangles, mesh.indices, D3DFMT_INDEX16,
                                       vertices.data(), sizeof(Vertex));
    }

    void DrawRing(IDirect3DDevice9* device, float x, float y, float radius,
                  float width, float halo, D3DCOLOR lineColor, D3DCOLOR haloColor, Stroke stroke = Stroke::Solid)
    {
        if (radius <= 0.0f)
            return;

        const float outer = radius + width * 0.5f;
        const float inner = radius - width * 0.5f;
        const float radii[] = {outer + halo + 1.0f, outer + halo, outer,
                               std::max(0.0f, inner), std::max(0.0f, inner - halo),
                               std::max(0.0f, inner - halo - 1.0f)};
        const auto transparent = haloColor & 0x00ffffff;
        const D3DCOLOR colors[] = {transparent, haloColor, lineColor, lineColor, haloColor, transparent};
        DrawRingMesh(device, x, y, radii, colors, stroke);
    }

    enum class RingStyle : std::uint8_t { Issen, Chain, TargetFiltered, BindingFailed, SelectionSkipped, Unconfirmed };

    Stroke StrokeFor(RingStyle style)
    {
        switch (style)
        {
        case RingStyle::Issen: return Stroke::Solid;
        case RingStyle::Chain: return Stroke::ShortDash;
        case RingStyle::TargetFiltered: return Stroke::LongDash;
        case RingStyle::BindingFailed: return Stroke::DashDot;
        case RingStyle::SelectionSkipped: return Stroke::ShortDash;
        case RingStyle::Unconfirmed: return Stroke::Dotted;
        }
        return Stroke::Solid;
    }

    D3DCOLOR ScaleAlpha(D3DCOLOR color, unsigned percent)
    {
        return (color & 0x00ffffff) | (((color >> 24) * percent + 50) / 100 << 24);
    }

    void DrawWindowBand(IDirect3DDevice9* device, float x, float y, float outer, float inner,
                        float scale, const RingColors& palette)
    {
        // Keep the brighter edges completely inside the two frame boundaries.
        const float edgeWidth = std::min(settings.bandEdgeWidth * scale, (outer - inner) * 0.25f);
        const float radii[] = {outer, outer - edgeWidth * 0.5f, outer - edgeWidth,
                               inner + edgeWidth, inner + edgeWidth * 0.5f, inner};
        const D3DCOLOR colors[] = {palette.edge, palette.edge, palette.fill, palette.fill, palette.edge, palette.edge};
        DrawRingMesh(device, x, y, radii, colors);
    }

    void DrawFrameOffset(IDirect3DDevice9* device, float x, float y, float scale,
                         int offset, D3DCOLOR color)
    {
        // A five-pixel-high bitmap font keeps the label independent of fonts and textures.
        constexpr char Digits[][16] = {
            "###" "#.#" "#.#" "#.#" "###",
            ".#." "##." ".#." ".#." "###",
            "###" "..#" "###" "#.." "###",
            "###" "..#" "###" "..#" "###",
            "#.#" "#.#" "###" "..#" "..#",
            "###" "#.." "###" "..#" "###",
            "###" "#.." "###" "#.#" "###",
            "###" "..#" "..#" ".#." ".#.",
            "###" "#.#" "###" "#.#" "###",
            "###" "#.#" "###" "..#" "###",
        };
        constexpr char Minus[] = "..." "..." "###" "..." "...";
        constexpr char Plus[] = "..." ".#." "###" ".#." "...";
        const unsigned magnitude = static_cast<unsigned>(std::abs(offset));
        const bool twoDigits = magnitude >= 10;
        const char* glyphs[] = {offset < 0 ? Minus : Plus,
                                Digits[twoDigits ? magnitude / 10 : magnitude], Digits[magnitude % 10]};
        const unsigned glyphCount = twoDigits ? 3 : 2;
        const float pixel = std::max(1.25f, settings.labelPixelSize * scale);
        const float width = static_cast<float>(4 * glyphCount - 1) * pixel;
        const float left = std::floor(x - width * 0.5f);
        const float top = std::floor(y);
        std::array<Vertex, (1 + 3 * 15) * 6> vertices;
        unsigned count = 0;
        const auto rectangle = [&](float x0, float y0, float x1, float y1, D3DCOLOR fill)
        {
            const Vertex a{x0 - 0.5f, y0 - 0.5f, 0.0f, 1.0f, fill};
            const Vertex b{x1 - 0.5f, y0 - 0.5f, 0.0f, 1.0f, fill};
            const Vertex c{x0 - 0.5f, y1 - 0.5f, 0.0f, 1.0f, fill};
            const Vertex d{x1 - 0.5f, y1 - 0.5f, 0.0f, 1.0f, fill};
            for (const auto& v : {a, b, c, c, b, d})
                vertices[count++] = v;
        };
        rectangle(left - 2.0f * pixel, top - pixel, left + width + 2.0f * pixel, top + 6.0f * pixel,
                  settings.labelBackground);
        for (unsigned glyph = 0; glyph < glyphCount; ++glyph)
        {
            for (unsigned row = 0; row < 5; ++row)
            {
                for (unsigned column = 0; column < 3; ++column)
                {
                    if (glyphs[glyph][3 * row + column] == '#')
                    {
                        const float x0 = left + static_cast<float>(4 * glyph + column) * pixel;
                        const float y0 = top + static_cast<float>(row) * pixel;
                        rectangle(x0, y0, x0 + pixel, y0 + pixel, color);
                    }
                }
            }
        }
        device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, count / 3, vertices.data(), sizeof(Vertex));
    }

    class Overlay
    {
    public:
        explicit Overlay(IDirect3DDevice9* device) : device(device) {}

        ~Overlay()
        {
            if (state)
            {
                state->Apply();
                state->Release();
            }
        }

        Overlay(const Overlay&) = delete;
        Overlay& operator=(const Overlay&) = delete;

        void Draw(float x, float y, const D3DVIEWPORT9& viewport, const RingTiming& timing, bool accepted,
                  RingStyle style = RingStyle::Issen, int offset = 0)
        {
            const auto geometry = GeometryFor(timing.window);
            const float radius = RadiusAtFrame(geometry, timing.window.end, timing.frame);
            const float limit = settings.maxRadius ? static_cast<float>(settings.maxRadius)
                                                   : std::numeric_limits<float>::infinity();
            const bool diagnostic = offset || (style != RingStyle::Issen && style != RingStyle::Chain);

            // Delay the live cue so it always appears while moving inward.
            if (!diagnostic && (radius <= 0.0f || (radius > limit && timing.frame < static_cast<float>(timing.window.begin))))
                return;
            if (!state && !Begin())
                return;

            const float height = static_cast<float>(viewport.Height);
            const float scale = std::max(0.75f, height / 900.0f);
            const float radiusScale = std::max(0.5f, height / 900.0f);
            const float screenRadius = std::min(radius, limit) * radiusScale;
            const auto& colors = style == RingStyle::Chain ? settings.chainColors : settings.directColors;
            const auto& palette = colors[accepted && !diagnostic];
            if (timing.window)
            {
                const float outer = RadiusAtFrame(geometry, timing.window.end, static_cast<float>(timing.window.begin));
                DrawWindowBand(device, x, y, std::min(outer, limit) * radiusScale, geometry.innerRadius * radiusScale,
                               scale, palette);
            }
            if (diagnostic)
            {
                const auto color = offset < 0 ? settings.earlyColor : offset > 0 ? settings.lateColor : colors[1].line;
                const auto stroke = StrokeFor(style);
                const unsigned opacity = style == RingStyle::SelectionSkipped ? 65
                                       : style == RingStyle::Unconfirmed ? 50 : 100;
                const float markerRadius = std::min(std::max(settings.missRadius * scale, screenRadius), limit * radiusScale);
                DrawRing(device, x, y, markerRadius, settings.missWidth * scale, settings.missHalo * scale,
                         ScaleAlpha(color, opacity), ScaleAlpha(settings.missHaloColor, opacity), stroke);
                if (offset)
                    DrawOffsetLabel(x, y, viewport, markerRadius, scale, offset, color);
            }
            else
                DrawRing(device, x, y, screenRadius, settings.ringWidth * scale, settings.ringHalo * scale,
                         palette.line, palette.halo);
        }

    private:
        void DrawOffsetLabel(float x, float y, const D3DVIEWPORT9& viewport, float radius, float scale,
                             int offset, D3DCOLOR color)
        {
            const float pixel = std::max(1.25f, settings.labelPixelSize * scale);
            const float left = static_cast<float>(viewport.X);
            const float top = static_cast<float>(viewport.Y);
            const float right = left + static_cast<float>(viewport.Width);
            const float height = static_cast<float>(viewport.Height);
            const float bottom = top + height;
            const float labelMargin = std::min(8.0f * pixel, (right - left) * 0.5f);
            const float clampedPixel = std::min(pixel, height / 7.0f);
            const float labelX = std::clamp(x + radius * 0.73f, left + labelMargin, right - labelMargin);
            const float labelY = std::clamp(y - radius * 0.73f - 5.0f * pixel,
                                            top + clampedPixel, bottom - 6.0f * clampedPixel);
            DrawFrameOffset(device, labelX, labelY, scale, offset, color);
        }

        bool Begin()
        {
            if (FAILED(device->CreateStateBlock(D3DSBT_ALL, &state)))
                return false;

            // The game caches device state. Restore all the state changed by
            // this untextured overlay before handing the D3D9 scene back.
            device->SetVertexShader(nullptr);
            device->SetPixelShader(nullptr);
            device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
            device->SetTexture(0, nullptr);
            device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
            device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
            device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
            device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
            device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            device->SetRenderState(D3DRS_STENCILENABLE, FALSE);
            device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
            device->SetRenderState(D3DRS_FOGENABLE, FALSE);
            device->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
            device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
            device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
            device->SetRenderState(D3DRS_COLORWRITEENABLE, 0x0f);
            device->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
            device->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, FALSE);
            device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            return true;
        }

        IDirect3DDevice9* device;
        IDirect3DStateBlock9* state = nullptr;
    };

    // The selector scans the type-2 actor list. Walking the same list provides
    // upcoming windows even when a timing query has no valid target yet.
    struct EnemyNode
    {
        const EnemyNode* next;
        const BYTE* actor;
    };

    const EnemyNode* EnemyList()
    {
        return *reinterpret_cast<const EnemyNode* const*>(At(EnemyListHead));
    }

    struct FrozenCue
    {
        WorldPoint anchor;
        RingTiming timing;
        ULONGLONG expires;
        unsigned round;
        std::int8_t offset;
        RingStyle style;
        bool scripted = false;
    };

    struct EnemyRound
    {
        const EnemyNode* node;
        const BYTE* actor;
        const std::uint32_t* frames;
        unsigned frame;
        unsigned id;
        bool seen;
    };

    constexpr unsigned PressedCommands = 0x4454;
    constexpr DWORD AttackPressed = 0x2000;

    struct DirectPress
    {
        const BYTE* enemy;
        const std::uint32_t* frames;
        unsigned frame;
        FrozenCue cue;
        bool followingTick;
    };

    std::vector<FrozenCue> frozenCues;
    FrozenCue selectedInput;
    bool observesInputSelection;
    bool canProbeCommonEvaluator;
    DirectPress pendingDirectPress;
    std::vector<EnemyRound> enemyRounds;
    unsigned nextRound;

    // Ouija (em0e) opens Issen from the spell update, independently of its
    // animation-frame flags. The two spell modes use different collapse limits.
    constexpr BYTE OuijaEnemy = 0x0e;
    constexpr BYTE OuijaDamageSpell = 4;
    constexpr BYTE OuijaBindSpell = 6;
    constexpr BYTE OuijaWindup = 1;
    constexpr BYTE OuijaContraction = 2;
    constexpr DWORD OuijaContact = 0x04;

    struct OuijaCue
    {
        WorldPoint anchor;
        RingTiming timing;
        FrameWindow observed;
        const BYTE* enemy;
        const BYTE* effect;
        unsigned round;
        unsigned tick;
        unsigned mode;
        unsigned phase;
    };

    std::vector<OuijaCue> ouijaCues;

    OuijaCue* FindOuijaCue(const BYTE* enemy)
    {
        const auto entry = std::find_if(ouijaCues.begin(), ouijaCues.end(),
            [enemy](const OuijaCue& cue) { return cue.enemy == enemy; });
        return entry == ouijaCues.end() ? nullptr : &*entry;
    }

    FrameWindow ForecastOuijaWindow(unsigned tick, unsigned delay, BYTE mode, float radius,
                                    float velocity, float horizontal, float vertical, bool contact)
    {
        const bool bind = mode == OuijaBindSpell;
        const float deceleration = bind ? 4.2f : 3.6f;
        const float collapseRadius = bind ? 25.0f : 0.0f;
        const float homing = bind ? 2.6f : 3.0f;

        // Forecast with the player's joint held at its current position. The
        // spell homes horizontally, then snaps to the joint on first contact.
        const auto home = [&](float distance, unsigned frames)
        {
            if (distance < 0.5f)
                return distance;
            const float steps = std::min(std::floor((distance - 0.5f) / homing) + 1.0f, static_cast<float>(frames));
            return std::max(0.0f, distance - homing * steps);
        };
        horizontal = contact ? 0.0f : home(horizontal, delay);
        vertical = contact ? 0.0f : vertical;
        FrameWindow window = contact ? FrameWindow{tick, tick + 1} : FrameWindow{};
        for (unsigned step = 1; step <= 32; ++step)
        {
            const unsigned frame = tick + delay + step;
            velocity -= deceleration;
            radius += velocity;
            if (radius < collapseRadius)
                break;

            horizontal = home(horizontal, 1);
            const float distance = std::sqrt(horizontal * horizontal + vertical * vertical);
            if (radius > distance)
            {
                if (!window)
                    window.begin = frame;
                window.end = frame + 1;
                horizontal = vertical = 0.0f;
            }
            else if (window)
                break;
        }
        return window;
    }

    void __fastcall UpdateOuijaCue(const BYTE* enemy)
    {
        if (enemy[2] != OuijaEnemy || Field<const BYTE*>(enemy, 0x228c) != At(OuijaIssenEvaluator))
            return;

        const auto* effect = Field<const BYTE*>(enemy, 0x54);
        const auto* player = GetActivePlayer();
        const BYTE mode = effect ? effect[0xd1] : 0;
        const BYTE phase = effect ? effect[0xd6] : 0;
        const bool active = player && Field<int>(enemy, 0x21e8) > 0 &&
            (mode == OuijaDamageSpell || mode == OuijaBindSpell) &&
            (phase == OuijaWindup || phase == OuijaContraction);
        auto* cue = FindOuijaCue(enemy);
        if (!cue)
        {
            if (!active)
                return;
            ouijaCues.push_back({});
            cue = &ouijaCues.back();
        }

        if (active && (cue->effect != effect || cue->mode != mode || !cue->phase ||
                       (phase == OuijaWindup && cue->phase != OuijaWindup)))
        {
            *cue = {};
            cue->enemy = enemy;
            cue->effect = effect;
            cue->mode = mode;
            cue->round = ++nextRound;
        }

        const unsigned tick = ++cue->tick;
        cue->phase = active ? phase : 0;
        FrameWindow window{};
        bool open = false;
        if (active)
        {
            cue->anchor = Field<WorldPoint>(effect, 0xc0);
            const float radius = Field<float>(effect, 0xdc);
            const float velocity = Field<float>(effect, 0xe0);
            open = phase == OuijaContraction && (enemy[0xf0] & OuijaContact) &&
                   (Field<DWORD>(player, 0x22f4) & 0x40000);
            const auto* model = Field<const BYTE*>(player, 0x28);
            const auto* joints = model ? Field<const BYTE*>(model, 0xa0) : nullptr;
            if (joints)
            {
                const auto& joint = Field<WorldPoint>(joints, 0x2b0);
                const float x = joint.x - cue->anchor.x;
                const float z = joint.z - cue->anchor.z;
                const float horizontal = std::sqrt(x * x + z * z);
                const float vertical = joint.y - cue->anchor.y;
                const unsigned delay = phase == OuijaWindup ? Field<std::uint16_t>(effect, 0xd8) : 0;
                if (delay <= 180 && std::isfinite(radius) && std::isfinite(velocity) &&
                    std::isfinite(horizontal) && std::isfinite(vertical))
                    window = ForecastOuijaWindow(tick, delay, mode, radius, velocity, horizontal, vertical, open);
            }
        }

        if (open)
        {
            if (cue->observed && cue->observed.end != tick)
            {
                cue->observed = {};
                cue->round = ++nextRound;
            }
            if (!cue->observed)
                cue->observed.begin = tick;
            cue->observed.end = tick + 1;
            window = {cue->observed.begin, std::max(window.end, cue->observed.end)};
        }
        else if (window && cue->observed)
        {
            // Leaving the spell and entering it again can open another run.
            cue->observed = {};
            cue->round = ++nextRound;
        }
        cue->timing = {static_cast<float>(tick), window ? window : cue->observed, open};
    }

    BYTE* nativeOuijaUpdate;

    void __declspec(naked) OuijaUpdateWithCue()
    {
        // The original spell routine takes its owner in ESI.
        __asm
        {
            call dword ptr [nativeOuijaUpdate]
            pushfd
            pushad
            mov ecx, esi
            call UpdateOuijaCue
            popad
            popfd
            ret
        }
    }

    EnemyRound* FindEnemyRound(const EnemyNode* node)
    {
        const auto entry = std::find_if(enemyRounds.begin(), enemyRounds.end(),
            [node](const EnemyRound& round) { return round.node == node; });
        return entry == enemyRounds.end() ? nullptr : &*entry;
    }

    void ObserveEnemyRound(EnemyRound& round, const EnemyNode* node, const MotionFrames& frames)
    {
        // The short rolling animation loops during a single attack.
        const bool restarted = frames.current < round.frame && !IsBazuRolling(node->actor);
        if (round.actor != node->actor || round.frames != frames.flags || restarted)
        {
            round.actor = node->actor;
            round.frames = frames.flags;
            round.id = ++nextRound;
        }
        round.frame = frames.current;
    }

    FrozenCue* FindFrozenCue(unsigned round, FrameWindow window = {})
    {
        const auto entry = std::find_if(frozenCues.begin(), frozenCues.end(),
            [round, window](const FrozenCue& cue)
            {
                return cue.round == round && (!window || cue.timing.window.end == window.end);
            });
        return entry == frozenCues.end() ? nullptr : &*entry;
    }

    void StoreFrozenCue(const FrozenCue& cue)
    {
        auto* previous = FindFrozenCue(cue.round, cue.scripted ? FrameWindow{} : cue.timing.window);
        if (!previous)
        {
            frozenCues.push_back(cue);
            return;
        }
        if (cue.style == RingStyle::Chain)
        {
            if (previous->offset == 0)
                return;
            const auto anchor = previous->anchor;
            *previous = cue;
            previous->anchor = anchor;
        }
        else
            *previous = cue;
    }

    void FreezeCue(unsigned round, const WorldPoint& anchor, const RingTiming& timing, int offset, RingStyle style)
    {
        const auto expires = GetTickCount64() + settings.inputHoldMs;
        StoreFrozenCue({anchor, timing, expires, round, static_cast<std::int8_t>(offset), style});
    }

    constexpr BYTE GyaranEnemy = 0x11;
    constexpr BYTE NuraEnemy = 0x34;
    constexpr BYTE NuraRoot = 0xf7;

    bool ReadGyaranTiming(const BYTE* enemy, unsigned difficulty, RingTiming& timing)
    {
        if (enemy[2] != GyaranEnemy || enemy[8] != 1 || enemy[4] != 5 || enemy[5] != 0 ||
            (enemy[6] != 1 && enemy[6] != 2))
            return false;

        const auto* state = Field<const BYTE*>(enemy, 0x54);
        if (!state || !(state[0] & 8))
            return false;

        // The escape controller resets the timer between the two spinning
        // phases. Its first phase has a difficulty-specific limit.
        const unsigned acceleration = *reinterpret_cast<const std::uint16_t*>(
            At(GyaranSpinDurations) + sizeof(std::uint16_t) * difficulty);
        const unsigned frame = Field<std::uint16_t>(enemy, 0xe8) + (enemy[6] == 2 ? acceleration : 0);
        const FrameWindow window{1, acceleration + 120};
        if (frame < window.begin || frame >= window.end)
            return false;
        timing = {static_cast<float>(frame), window, true};
        return true;
    }

    void __fastcall RecordGyaranHit(const BYTE* enemy)
    {
        RingTiming timing{};
        const unsigned difficulty = *At(Difficulty);
        if (difficulty < ARRAYSIZE(DifficultyMasks) && ReadGyaranTiming(enemy, difficulty, timing))
            FreezeCue(++nextRound, ActorAnchor(enemy), timing, 0, RingStyle::Issen);
    }

    void __declspec(naked) GyaranHitWithCue()
    {
        // This branch has already decided to convert the hit to Issen.
        __asm
        {
            pushfd
            pushad
            mov ecx, esi
            call RecordGyaranHit
            popad
            popfd
            and dword ptr [esi + 154h], 0fffffffeh
            mov dword ptr [esi + 21e8h], 0ffffffffh
            ret
        }
    }

    struct NuraRootRound
    {
        const BYTE* root;
        const BYTE* boss;
        const std::uint32_t* frames;
        unsigned frame;
        unsigned contact; // One plus the frame at the native flag write.
        unsigned id;
        bool seen;
    };

    std::vector<NuraRootRound> nuraRootRounds;

    NuraRootRound& TrackNuraRoot(const BYTE* boss, const BYTE* root, const MotionFrames& motion)
    {
        auto entry = std::find_if(nuraRootRounds.begin(), nuraRootRounds.end(),
            [root](const NuraRootRound& round) { return round.root == root; });
        if (entry == nuraRootRounds.end())
        {
            nuraRootRounds.push_back({root, boss, motion.flags, motion.current, 0, ++nextRound, false});
            return nuraRootRounds.back();
        }
        if (entry->boss != boss || entry->frames != motion.flags || motion.current < entry->frame)
            *entry = {root, boss, motion.flags, motion.current, 0, ++nextRound, false};
        entry->frame = motion.current;
        return *entry;
    }

    bool ReadNuraMotion(const BYTE* root, MotionFrames& motion)
    {
        if (!root || root[1] != 4 || root[2] != NuraRoot || root[8] != 1)
            return false;

        const auto* driver = Field<const BYTE*>(root, 0x30);
        // em34.ldt contains the root's F70485 bank. These are its two
        // animations carrying the flag the root update uses for Issen.
        return driver && (driver[0xca] == 4 || driver[0xca] == 5) && ReadMotion(root, motion);
    }

    void __fastcall RecordNuraRootContact(const BYTE* root, const BYTE* boss)
    {
        MotionFrames motion{};
        if (boss[2] == NuraEnemy && Field<const BYTE*>(boss, 0x228c) == At(NuraIssenEvaluator) &&
            ReadNuraMotion(root, motion))
            TrackNuraRoot(boss, root, motion).contact = motion.current + 1;
    }

    void __declspec(naked) NuraRootContactWithCue()
    {
        // Record which root set the shared flag before its animation advances.
        __asm
        {
            pushad
            mov ecx, esi
            mov edx, edi
            call RecordNuraRootContact
            popad
            mov byte ptr [ebx + 13h], 1
            cmp byte ptr [edi + 4], 3
            ret
        }
    }

    bool IsNuraBoss(const BYTE* enemy)
    {
        return enemy[2] == NuraEnemy && Field<const BYTE*>(enemy, 0x228c) == At(NuraIssenEvaluator);
    }

    const EnemyNode* ObjectList()
    {
        // The spawned roots are type-4 objects. Each stores its owning boss
        // in +0x60, independently of the boss's generic child slots.
        return *reinterpret_cast<const EnemyNode* const*>(At(ObjectListHead));
    }

    struct NuraCue
    {
        RingTiming timing;
        unsigned round;
        int offset;
    };

    bool ReadNuraCue(const BYTE* boss, const BYTE* root, const BYTE* player, bool drawing, NuraCue& cue)
    {
        MotionFrames frames{};
        if (!ReadNuraMotion(root, frames) || Field<const BYTE*>(root, 0x60) != boss)
            return false;

        const auto& body = Field<WorldPoint>(boss, 0x90);
        const auto& origin = Field<WorldPoint>(root, 0x90);
        const float x = origin.x - body.x;
        const float z = origin.z - body.z;
        if (!(x * x + z * z < 300.0f * 300.0f) ||
            !CalculateTiming(frames, 0x80, 0, cue.timing, &cue.offset))
            return false;

        auto& round = TrackNuraRoot(boss, root, frames);
        if (drawing)
            round.seen = true;
        cue.round = round.id;

        const auto* state = Field<const BYTE*>(boss, 0x54);
        const auto& position = Field<WorldPoint>(player, 0x90);
        const float dx = position.x - body.x;
        const float dy = position.y - body.y;
        const float dz = position.z - body.z;
        cue.timing.open = state && state[0x13] && boss[5] != 0x0d && player[2] <= 3 &&
            dx * dx + dy * dy + dz * dz <= 450.0f * 450.0f && round.contact &&
            (frames.current == round.contact - 1 || frames.current == round.contact);
        if (cue.timing.open)
        {
            // The root may have advanced past the last marked frame after
            // setting the boss's flag, which the next player update can use.
            cue.timing.frame = std::clamp(cue.timing.frame, static_cast<float>(cue.timing.window.begin),
                                           static_cast<float>(cue.timing.window.end - 1));
            cue.offset = 0;
        }
        return true;
    }

    FrozenCue CaptureNuraInput(const BYTE* boss, const BYTE* player)
    {
        FrozenCue result{};
        int best = settings.missFrames + 1;
        for (auto* node = ObjectList(); node; node = node->next)
        {
            const auto* root = node->actor;
            NuraCue cue{};
            if (!ReadNuraCue(boss, root, player, false, cue))
                continue;
            const int distance = cue.timing.open ? -1 : std::abs(cue.offset);
            if (distance >= best)
                continue;
            best = distance;
            result = {ActorAnchor(root), cue.timing, GetTickCount64() + settings.inputHoldMs,
                      cue.round, static_cast<std::int8_t>(cue.offset), RingStyle::Unconfirmed, true};
        }
        return result;
    }

    unsigned TrackEnemyInput(const EnemyNode* node, const MotionFrames& frames)
    {
        auto* round = FindEnemyRound(node);
        if (!round)
        {
            enemyRounds.push_back({node, nullptr, nullptr, 0, 0, false});
            round = &enemyRounds.back();
        }
        ObserveEnemyRound(*round, node, frames);
        return round->id;
    }

    const EnemyNode* FindTargetNode(const BYTE* enemy)
    {
        for (auto* node = EnemyList(); node; node = node->next)
        {
            if (node->actor == enemy)
                return node;
        }
        return nullptr;
    }

    void PublishDirectPress()
    {
        if (pendingDirectPress.enemy)
        {
            const bool bindingFailed = pendingDirectPress.cue.style == RingStyle::BindingFailed;
            if (bindingFailed ? settings.directRejected : settings.directMiss)
                StoreFrozenCue(pendingDirectPress.cue);
        }
        pendingDirectPress = {};
    }

    FrozenCue CaptureOuijaInput(const OuijaCue& spell, int offset)
    {
        return {spell.anchor, spell.timing, GetTickCount64() + settings.inputHoldMs,
            spell.round, static_cast<std::int8_t>(offset), RingStyle::Unconfirmed, true};
    }

    void CaptureDirectPress(const BYTE* player)
    {
        const unsigned level = *At(Difficulty);
        if (level >= ARRAYSIZE(DifficultyMasks))
            return;

        const auto mask = DifficultyMasks[level];
        const auto minimum = EffectiveMinimumFrames();
        const auto* locked = (Field<DWORD>(player, 0x22f0) & 1) ? Field<const BYTE*>(player, 0x2254) : nullptr;
        const auto& playerPosition = Field<WorldPoint>(player, 0x90);
        using Distance = float (__fastcall *)(const WorldPoint*, const WorldPoint*);
        const auto distanceBetween = reinterpret_cast<Distance>(At(ActorDistance));
        const EnemyNode* closest = nullptr;
        MotionFrames closestFrames{};
        RingTiming closestTiming{};
        int closestOffset = 0;
        FrozenCue closestScripted{};
        int closestPriority = -1;
        float closestDistance = std::numeric_limits<float>::infinity();

        for (auto* node = EnemyList(); node; node = node->next)
        {
            const auto* enemy = node->actor;
            if (!enemy || Field<int>(enemy, 0x21e8) <= 0)
                continue;

            MotionFrames frames{};
            RingTiming timing{};
            int offset = 0;
            FrozenCue scripted{};
            const auto* spell = enemy[2] == OuijaEnemy ? FindOuijaCue(enemy) : nullptr;
            if (spell && spell->timing.window)
            {
                offset = OffsetFromWindow(spell->tick, spell->timing.window);
                if (std::abs(offset) <= settings.missFrames)
                    scripted = CaptureOuijaInput(*spell, offset);
            }
            else if (IsNuraBoss(enemy))
                scripted = CaptureNuraInput(enemy, player);

            if (!scripted.round &&
                (!ReadMotion(enemy, frames) || !CalculateEnemyTiming(enemy, frames, mask, minimum, timing, &offset) ||
                 std::abs(offset) > settings.missFrames))
                continue;

            const bool scriptedOpen = scripted.round ? scripted.timing.open : !timing.window;
            const int priority = scriptedOpen ? 2 : enemy == locked ? 1 : 0;
            const auto& position = scripted.round ? scripted.anchor : Field<WorldPoint>(enemy, 0x90);
            const float distance = distanceBetween(&playerPosition, &position);
            if (!std::isfinite(distance) || priority < closestPriority ||
                (priority == closestPriority && distance >= closestDistance))
                continue;
            closest = node;
            closestFrames = frames;
            closestTiming = timing;
            closestOffset = offset;
            closestScripted = scripted;
            closestPriority = priority;
            closestDistance = distance;
        }
        if (!closest)
            return;

        const auto style = observesInputSelection ? RingStyle::SelectionSkipped : RingStyle::Unconfirmed;
        FrozenCue cue = closestScripted.round
            ? closestScripted
            : FrozenCue{ActorAnchor(closest->actor), closestTiming, GetTickCount64() + settings.inputHoldMs,
                        TrackEnemyInput(closest, closestFrames), static_cast<std::int8_t>(closestOffset),
                        style, !closestTiming.window};
        cue.style = style;
        pendingDirectPress = {closest->actor, closestFrames.flags, closestFrames.current, cue, false};
    }

    void __fastcall UpdateDirectPress(BYTE* player)
    {
        if (player != GetActivePlayer())
            return;

        const bool pressed = (Field<DWORD>(player, PressedCommands) & AttackPressed) != 0;
        // Starting the attack can defer selection until the next actor tick.
        // A newer press always takes ownership of any new selection.
        if (pressed || pendingDirectPress.followingTick)
            PublishDirectPress();
        if (pressed)
            CaptureDirectPress(player);
        else if (pendingDirectPress.enemy)
            pendingDirectPress.followingTick = true;
    }

    // Both native input branches join here, after they write or clear the
    // pressed commands and before the player's state update can consume them.
    // Replay the overwritten mov/cmp for the game's following conditional jump.
    void __declspec(naked) SamplePlayerInputWithCue()
    {
        __asm
        {
            push eax
            push edx
            mov ecx, esi
            call UpdateDirectPress
            pop edx
            pop eax
            mov ecx, dword ptr [esi + 28h]
            cmp ecx, ebx
            ret
        }
    }

    bool HasBindableIssenRegion(const BYTE* enemy)
    {
        // The selector already found the actor on the native enemy list.
        // Check the target state and the hit-region bits used by bind/commit.
        if (enemy[8] != 1 || !enemy[0xef])
            return false;
        const unsigned count = enemy[0x108];
        for (unsigned index = 0; index < count; ++index)
        {
            const auto* region = Field<const BYTE*>(enemy, 0x110 + index * sizeof(void*));
            if (region && (Field<DWORD>(region, 4) & 0xf0000000))
                return true;
        }
        return false;
    }

    RingStyle DiagnoseSelection(BYTE* player, const DirectPress& press)
    {
        const auto* enemy = press.enemy;
        if (press.cue.scripted)
            return press.cue.timing.open ? RingStyle::TargetFiltered : RingStyle::Unconfirmed;

        MotionFrames current{};
        if (!canProbeCommonEvaluator || !FindTargetNode(enemy) || !ReadMotion(enemy, current) ||
            current.flags != press.frames || current.current < press.frame)
            return RingStyle::Unconfirmed;

        const auto* evaluator = Field<const BYTE*>(enemy, 0x228c);
        if (evaluator != At(CommonIssenEvaluator) && evaluator != At(CommonIssenEvaluatorBody))
            return RingStyle::Unconfirmed;

        const unsigned level = *At(Difficulty);
        if (level >= ARRAYSIZE(DifficultyMasks))
            return RingStyle::Unconfirmed;

        const auto mask = DifficultyMasks[level];
        auto& flags = *reinterpret_cast<std::uint32_t*>(Field<BYTE*>(enemy, 0x30) + 0xb4);
        const auto original = flags;
        if (original & mask)
            return RingStyle::TargetFiltered; // The real selector already checked an open timing bit.

        // The original input already failed. Only this query gets the timing
        // bit. Restore it and keep the original selector's return unchanged.
        flags = original | mask;
        const auto* selected = QueryIssenTarget(player);
        flags = original;
        if (selected != enemy)
            return RingStyle::TargetFiltered;
        return HasBindableIssenRegion(enemy) ? RingStyle::Issen : RingStyle::BindingFailed;
    }

    BYTE* __fastcall SelectFromInput(BYTE* player, BYTE* result)
    {
        auto* target = reinterpret_cast<SelectIssen>(At(IssenSelector))(player, result);
        if (player == GetActivePlayer() && pendingDirectPress.enemy)
        {
            // An actual selection will run bind/commit with its own result.
            pendingDirectPress.cue.style = target || !settings.directMiss
                ? RingStyle::Unconfirmed : DiagnoseSelection(player, pendingDirectPress);
            if (!target)
                PublishDirectPress();
        }
        return target;
    }

    void CaptureSelectedInput(const BYTE* enemy)
    {
        FrozenCue scripted{};
        if (enemy[2] == OuijaEnemy)
        {
            const auto* spell = FindOuijaCue(enemy);
            if (spell && spell->timing.open)
                scripted = CaptureOuijaInput(*spell, 0);
        }
        else if (IsNuraBoss(enemy))
        {
            if (const auto* player = GetActivePlayer())
                scripted = CaptureNuraInput(enemy, player);
        }
        if (scripted.round && scripted.timing.open)
        {
            const auto& pending = pendingDirectPress.cue;
            selectedInput = pendingDirectPress.enemy == enemy && pending.round == scripted.round && !pending.offset
                ? pending : scripted;
            return;
        }
        if (pendingDirectPress.enemy == enemy)
        {
            selectedInput = pendingDirectPress.cue;
            return;
        }

        const auto* node = FindTargetNode(enemy);
        const unsigned level = *At(Difficulty);
        MotionFrames frames{};
        RingTiming timing{};
        int offset = 0;
        if (!node || level >= ARRAYSIZE(DifficultyMasks) || !ReadMotion(enemy, frames) ||
            !CalculateEnemyTiming(enemy, frames, DifficultyMasks[level], EffectiveMinimumFrames(), timing, &offset) ||
            std::abs(offset) > settings.missFrames)
            return;

        selectedInput = {ActorAnchor(enemy), timing, GetTickCount64() + settings.inputHoldMs,
            TrackEnemyInput(node, frames), static_cast<std::int8_t>(offset), RingStyle::Unconfirmed, !timing.window};
    }

    void RecordSelectedOutcome(bool accepted)
    {
        if (selectedInput.round)
        {
            if (accepted ? settings.direct : settings.directRejected)
            {
                selectedInput.style = accepted ? RingStyle::Issen : RingStyle::BindingFailed;
                StoreFrozenCue(selectedInput);
            }
            pendingDirectPress = {};
        }
        selectedInput = {};
    }

    int __fastcall BindTargetWithCue(BYTE* player, const BYTE* enemy, int hitRegion)
    {
        selectedInput = {};
        if (player == GetActivePlayer() && enemy)
            CaptureSelectedInput(enemy);

        using Bind = int (__fastcall *)(BYTE*, const BYTE*, int);
        const int result = reinterpret_cast<Bind>(At(NativeBindTarget))(player, enemy, hitRegion);
        if (!result)
            RecordSelectedOutcome(false);
        return result;
    }

    constexpr unsigned ChainFlags = 0x22f8;
    constexpr DWORD ChainAttack = 0x04;
    constexpr DWORD ChainReady = 0x40;
    constexpr DWORD ChainRejected = 0x80;
    constexpr DWORD ChainAccepted = 0x100;
    constexpr DWORD ChainArmed = 0x800;
    constexpr unsigned ChainWidth = 0x44dc;
    constexpr unsigned ChainRemaining = 0x44de;
    constexpr unsigned ChainDelay = 0x44e2;
    constexpr ULONGLONG ChainIdleTimeoutMs = 500;

    struct ChainCue
    {
        WorldPoint pendingAnchor;
        ULONGLONG lastUpdate;
        const BYTE* player;
        unsigned round;
        unsigned width;
        int tick;
        int openingTick;
        int pendingPress;
    };

    ChainCue chainCue;

    void __fastcall SetupChainCue(BYTE* player, BYTE delay, unsigned continuation)
    {
        using Setup = void (__fastcall *)(BYTE*, BYTE, unsigned);
        reinterpret_cast<Setup>(At(NativeChainSetup))(player, delay, continuation);
        if (player != GetActivePlayer())
            return;

        chainCue = {};
        const unsigned width = Field<std::uint16_t>(player, ChainWidth);
        if (width)
        {
            chainCue.player = player;
            chainCue.round = ++nextRound;
            chainCue.width = width;
            chainCue.lastUpdate = GetTickCount64();
        }
    }

    void __fastcall UpdateChainCue(BYTE* player)
    {
        using Update = void (__thiscall *)(BYTE*);
        reinterpret_cast<Update>(At(NativePlayerTimer))(player);
        if (player != chainCue.player)
            return;

        const DWORD flags = Field<DWORD>(player, ChainFlags);
        if (!(flags & ChainAttack) || (flags & ChainAccepted))
        {
            chainCue = {};
            return;
        }

        chainCue.lastUpdate = GetTickCount64();
        const int tick = ++chainCue.tick;
        const int missFrames = settings.chainMiss ? settings.missFrames : 0;
        const bool attack = missFrames && (Field<DWORD>(player, PressedCommands) & AttackPressed);
        if (!chainCue.openingTick)
        {
            if (!(flags & ChainArmed))
            {
                // The game only starts its countdown once the strike connects.
                if (attack)
                {
                    chainCue.pendingPress = tick;
                    chainCue.pendingAnchor = ActorAnchor(player);
                }
                return;
            }

            // The last delay tick is closed. The last countdown tick is open
            // even after the game decrements the remaining count to zero.
            const auto delay = Field<std::uint16_t>(player, ChainDelay);
            const auto remaining = Field<std::uint16_t>(player, ChainRemaining);
            chainCue.openingTick = flags & ChainReady
                ? std::max(1, tick - (static_cast<int>(chainCue.width) - remaining - 1))
                : tick + delay + 1;
        }

        const int pressedAt = attack ? tick : chainCue.pendingPress;
        chainCue.pendingPress = 0;
        const FrameWindow window{0, chainCue.width};
        const int frame = tick - chainCue.openingTick;
        const int recovery = settings.chain ? static_cast<int>(RecoveryFrames(window)) : 0;
        if (frame >= static_cast<int>(window.end) + std::max(missFrames, recovery))
        {
            chainCue = {};
            return;
        }
        if (pressedAt)
        {
            const int pressedFrame = pressedAt - chainCue.openingTick;
            const int offset = pressedFrame < 0 ? pressedFrame
                : OffsetFromWindow(static_cast<unsigned>(pressedFrame), window);
            if (offset && std::abs(offset) <= missFrames)
            {
                const auto anchor = attack ? ActorAnchor(player) : chainCue.pendingAnchor;
                const RingTiming timing{static_cast<float>(pressedFrame), window, false};
                FreezeCue(chainCue.round, anchor, timing, offset, RingStyle::Chain);
            }
        }
    }

    void __fastcall RecordChainCommit(const BYTE* player)
    {
        if (!settings.chain || chainCue.player != player || !chainCue.openingTick ||
            !(Field<DWORD>(player, ChainFlags) & ChainAccepted) ||
            !(Field<DWORD>(player, PressedCommands) & AttackPressed))
            return;

        const FrameWindow window{0, chainCue.width};
        const int frame = chainCue.tick - chainCue.openingTick;
        if (frame >= 0 && static_cast<unsigned>(frame) < window.end)
        {
            const RingTiming timing{static_cast<float>(frame), window, true};
            FreezeCue(chainCue.round, ActorAnchor(player), timing, 0, RingStyle::Chain);
        }
    }

    BYTE* nativeChainInput;

    // The original handler receives the player in EDX and its caller still
    // needs EDX afterward. Preserve the original register and flag results.
    void __declspec(naked) ChainInputWithCue()
    {
        __asm
        {
            call dword ptr [nativeChainInput]
            pushfd
            pushad
            mov ecx, edx
            call RecordChainCommit
            popad
            popfd
            ret
        }
    }

    void DrawChainCue(Overlay& overlay, const D3DVIEWPORT9& viewport, const BYTE* player)
    {
        const DWORD flags = Field<DWORD>(player, ChainFlags);
        const FrameWindow window{0, chainCue.width};
        const int frame = chainCue.tick - chainCue.openingTick;
        if (chainCue.player != player || !chainCue.openingTick ||
            GetTickCount64() - chainCue.lastUpdate > ChainIdleTimeoutMs || (flags & ChainAccepted) ||
            frame >= static_cast<int>(chainCue.width + RecoveryFrames(window)) || FindFrozenCue(chainCue.round, window))
            return;

        float x, y;
        if (ProjectAnchor(ActorAnchor(player), viewport, x, y))
        {
            const bool open = (flags & (ChainReady | ChainRejected)) == ChainReady;
            const RingTiming timing{static_cast<float>(frame), window, open};
            overlay.Draw(x, y, viewport, timing, open, RingStyle::Chain);
        }
    }

    int __fastcall CommitWithCue(BYTE* player)
    {
        using Commit = int (__thiscall *)(BYTE*);
        const int result = reinterpret_cast<Commit>(At(IssenCommit))(player);
        if (result && player == GetActivePlayer() && !selectedInput.round)
        {
            if (const auto* enemy = Field<const BYTE*>(player, 0x2254))
                CaptureSelectedInput(enemy);
        }
        RecordSelectedOutcome(result != 0);
        return result;
    }

    void DrawNuraCues(Overlay& overlay, const D3DVIEWPORT9& viewport, const BYTE* boss, const BYTE* player)
    {
        for (auto* node = ObjectList(); node; node = node->next)
        {
            const auto* root = node->actor;
            NuraCue cue{};
            float x, y;
            if (ReadNuraCue(boss, root, player, true, cue) && settings.direct && !FindFrozenCue(cue.round) &&
                ProjectAnchor(ActorAnchor(root), viewport, x, y))
                overlay.Draw(x, y, viewport, cue.timing, cue.timing.open);
        }
    }

    void DrawEnemy(Overlay& overlay, const D3DVIEWPORT9& viewport, const EnemyNode* node,
                   const BYTE* player, unsigned difficulty, unsigned minimum, bool selected)
    {
        const auto* enemy = node->actor;
        if (!enemy || Field<int>(enemy, 0x21e8) <= 0)
            return;

        RingTiming escape{};
        if (settings.direct && ReadGyaranTiming(enemy, difficulty, escape))
        {
            float x, y;
            if (ProjectAnchor(ActorAnchor(enemy), viewport, x, y))
                overlay.Draw(x, y, viewport, escape, true);
        }
        if (IsNuraBoss(enemy))
            DrawNuraCues(overlay, viewport, enemy, player);

        if (const auto* spell = enemy[2] == OuijaEnemy ? FindOuijaCue(enemy) : nullptr)
        {
            float x, y;
            if (settings.direct && spell->timing.window && !FindFrozenCue(spell->round) &&
                spell->tick < spell->timing.window.end + RecoveryFrames(spell->timing.window) &&
                ProjectAnchor(spell->anchor, viewport, x, y))
                overlay.Draw(x, y, viewport, spell->timing, spell->timing.open);
        }

        auto* round = FindEnemyRound(node);
        if (!settings.direct && !round)
            return;

        MotionFrames frames{};
        const bool hasMotion = ReadMotion(enemy, frames);
        if (round)
        {
            ObserveEnemyRound(*round, node, frames);
            round->seen = true;
        }

        RingTiming timing{};
        if (!settings.direct || !hasMotion || !enemy[0xef] || !(enemy[0x0a] & 4) ||
            !CalculateEnemyTiming(enemy, frames, DifficultyMasks[difficulty], minimum, timing) ||
            (round && FindFrozenCue(round->id, timing.window)))
            return;

        float x, y;
        if (ProjectAnchor(ActorAnchor(enemy), viewport, x, y))
            overlay.Draw(x, y, viewport, timing, timing.open && (selected || !timing.window));
    }

    void DrawFrozenCues(Overlay& overlay, const D3DVIEWPORT9& viewport)
    {
        enemyRounds.erase(std::remove_if(enemyRounds.begin(), enemyRounds.end(), [](EnemyRound& round)
        {
            const bool unseen = !round.seen;
            round.seen = false;
            return unseen;
        }), enemyRounds.end());

        ouijaCues.erase(std::remove_if(ouijaCues.begin(), ouijaCues.end(), [](const OuijaCue& cue)
        {
            return !FindTargetNode(cue.enemy);
        }), ouijaCues.end());

        nuraRootRounds.erase(std::remove_if(nuraRootRounds.begin(), nuraRootRounds.end(), [](NuraRootRound& round)
        {
            const bool unseen = !round.seen;
            round.seen = false;
            return unseen;
        }), nuraRootRounds.end());

        const ULONGLONG now = GetTickCount64();
        for (const auto& cue : frozenCues)
        {
            float x, y;
            if (now >= cue.expires || !ProjectAnchor(cue.anchor, viewport, x, y))
                continue;

            overlay.Draw(x, y, viewport, cue.timing, cue.offset == 0, cue.style, cue.offset);
        }

        // Keep suppressing the live cue for a resolved window even if its
        // display time elapses before the animation advances to the next one.
        frozenCues.erase(std::remove_if(frozenCues.begin(), frozenCues.end(), [now](const FrozenCue& cue)
        {
            return now >= cue.expires && chainCue.round != cue.round &&
                   std::none_of(enemyRounds.begin(), enemyRounds.end(),
                       [&cue](const EnemyRound& round) { return round.id == cue.round; }) &&
                   std::none_of(ouijaCues.begin(), ouijaCues.end(),
                       [&cue](const OuijaCue& spell) { return spell.round == cue.round; }) &&
                   std::none_of(nuraRootRounds.begin(), nuraRootRounds.end(),
                       [&cue](const NuraRootRound& root) { return root.id == cue.round; });
        }), frozenCues.end());
    }

    void DrawCues(IDirect3DDevice9* device)
    {
        if (*At(SkipFrame))
            return;

        auto* player = GetActivePlayer();
        if (!player)
        {
            frozenCues.clear();
            selectedInput = {};
            pendingDirectPress = {};
            enemyRounds.clear();
            ouijaCues.clear();
            nuraRootRounds.clear();
            chainCue = {};
            return;
        }

        const unsigned level = *At(Difficulty);
        D3DVIEWPORT9 viewport{};
        if (level >= ARRAYSIZE(DifficultyMasks) || FAILED(device->GetViewport(&viewport)))
            return;

        if (pendingDirectPress.followingTick)
            PublishDirectPress();
        const auto minimum = settings.direct ? EffectiveMinimumFrames() : 0;
        const auto* target = settings.direct ? GetIssenTarget(player) : nullptr;
        const EnemyNode* targetNode = nullptr;

        Overlay overlay(device);
        for (auto* node = EnemyList(); node; node = node->next)
        {
            if (target && node->actor == target)
                targetNode = node;
            else
                DrawEnemy(overlay, viewport, node, player, level, minimum, false);
        }
        if (targetNode)
            DrawEnemy(overlay, viewport, targetNode, player, level, minimum, true);
        if (settings.chain)
            DrawChainCue(overlay, viewport, player);
        DrawFrozenCues(overlay, viewport);
    }

    HRESULT WINAPI EndSceneWithCue(IDirect3DDevice9* device)
    {
        DrawCues(device);
        return device->EndScene();
    }

    std::array<BYTE, 5> MakeCall(const BYTE* site, std::uintptr_t target)
    {
        std::array<BYTE, 5> call{0xe8};
        const auto distance = target - reinterpret_cast<std::uintptr_t>(site + call.size());
        static_assert(sizeof(distance) == 4, "Build this ASI for x86.");
        std::memcpy(call.data() + 1, &distance, sizeof(distance));
        return call;
    }

    struct Patch
    {
        BYTE* address;
        const BYTE* bytes;
        std::size_t size;
        DWORD protection;
    };

    void ApplyPatches(Patch* patches, std::size_t count)
    {
        std::size_t unlocked = 0;
        for (; unlocked < count; ++unlocked)
        {
            auto& patch = patches[unlocked];
            if (!VirtualProtect(patch.address, patch.size, PAGE_EXECUTE_READWRITE, &patch.protection))
                break;
        }

        if (unlocked == count)
        {
            for (std::size_t index = 0; index < count; ++index)
            {
                const auto& patch = patches[index];
                std::memcpy(patch.address, patch.bytes, patch.size);
                FlushInstructionCache(GetCurrentProcess(), patch.address, patch.size);
            }
        }

        while (unlocked)
        {
            auto& patch = patches[--unlocked];
            DWORD unused = 0;
            VirtualProtect(patch.address, patch.size, patch.protection, &unused);
        }
    }

    bool IsSupportedEdition(const BYTE* image)
    {
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
        if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < sizeof(IMAGE_DOS_HEADER) ||
            dos->e_lfanew > 0x1000 - sizeof(IMAGE_NT_HEADERS32))
            return false;

        const auto* pe = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image + dos->e_lfanew);
        return pe->Signature == IMAGE_NT_SIGNATURE && pe->FileHeader.Machine == IMAGE_FILE_MACHINE_I386 &&
               pe->FileHeader.TimeDateStamp == GameTimestamp &&
               pe->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC &&
               pe->OptionalHeader.SizeOfImage == GameImageSize;
    }
}

extern "C" __declspec(dllexport) void InitializeASI()
{
    auto* image = reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr));
    if (!image || !IsSupportedEdition(image))
        return;

    gameImage = image;
    BYTE* site = At(MainEndScene);
    if (std::memcmp(site, OriginalEndScene, sizeof(OriginalEndScene)) ||
        std::memcmp(At(IssenSelector), SelectorThunk, sizeof(SelectorThunk)) ||
        std::memcmp(At(WorldToScreen), ProjectionThunk, sizeof(ProjectionThunk)) ||
        std::memcmp(At(CommitCallSite), OriginalCommitCall, sizeof(OriginalCommitCall)) ||
        std::memcmp(At(IssenCommit), CommitThunk, sizeof(CommitThunk)))
        return;

    wchar_t iniPath[MAX_PATH];
    if (SiblingIniPath(iniPath, L"Onimusha3.IssenCue.ini"))
        settings = ReadCueSettings(iniPath);
    configuredMinimumFrames = ReadMinimumFrames();
    PrepareCircle();

    // Replace the game's final COM call with an ABI-compatible call that draws
    // first and returns the original HRESULT. ESI holds the device at this site.
    BYTE replacement[sizeof(OriginalEndScene)];
    std::memset(replacement, 0x90, sizeof(replacement));
    replacement[0] = 0x56; // push esi
    const auto renderCall = MakeCall(site + 1, reinterpret_cast<std::uintptr_t>(&EndSceneWithCue));
    std::memcpy(replacement + 1, renderCall.data(), renderCall.size());

    BYTE* inputSite = At(PlayerInputSampleSite);
    const bool inputSupported = (settings.direct || settings.directMiss || settings.directRejected) &&
        !std::memcmp(inputSite, OriginalPlayerInputSample, sizeof(OriginalPlayerInputSample)) &&
        !std::memcmp(At(ActorDistance), ActorDistanceThunk, sizeof(ActorDistanceThunk));
    BYTE* selectorSite = At(InputSelectCallSite);
    observesInputSelection = inputSupported &&
        !std::memcmp(selectorSite, OriginalInputSelectCall, sizeof(OriginalInputSelectCall));
    canProbeCommonEvaluator =
        !std::memcmp(At(CommonIssenEvaluator), CommonIssenThunk, sizeof(CommonIssenThunk)) &&
        !std::memcmp(At(CommonIssenEvaluatorBody), CommonIssenEntry, sizeof(CommonIssenEntry));
    canReadBazuRoll = !std::memcmp(At(BazuIssenEvaluator), BazuIssenEntry, sizeof(BazuIssenEntry));

    BYTE* commitSite = At(CommitCallSite);
    BYTE* bindSite = At(BindTargetCallSite);
    const bool bindSupported =
        !std::memcmp(bindSite, OriginalBindTargetCall, sizeof(OriginalBindTargetCall)) &&
        !std::memcmp(At(NativeBindTarget), BindTargetThunk, sizeof(BindTargetThunk));
    const auto bindCall = MakeCall(bindSite, reinterpret_cast<std::uintptr_t>(&BindTargetWithCue));
    const auto inputCall = MakeCall(inputSite, reinterpret_cast<std::uintptr_t>(&SamplePlayerInputWithCue));
    const auto selectorCall = MakeCall(selectorSite, reinterpret_cast<std::uintptr_t>(&SelectFromInput));
    const auto commitCall = MakeCall(commitSite, reinterpret_cast<std::uintptr_t>(&CommitWithCue));
    BYTE* chainSetupSite = At(ChainSetupThunk);
    BYTE* playerTimerSite = At(PlayerTimerCallSite);
    BYTE* chainInputSite = At(ChainInputCallSite);
    nativeChainInput = At(NativeChainInput);
    auto chainSetupJump = MakeCall(chainSetupSite, reinterpret_cast<std::uintptr_t>(&SetupChainCue));
    chainSetupJump[0] = 0xe9;
    const auto playerTimerCall = MakeCall(playerTimerSite, reinterpret_cast<std::uintptr_t>(&UpdateChainCue));
    const auto chainInputCall = MakeCall(chainInputSite, reinterpret_cast<std::uintptr_t>(&ChainInputWithCue));
    const bool chainSupported = (settings.chain || (settings.chainMiss && settings.missFrames)) &&
        !std::memcmp(chainSetupSite, OriginalChainSetupThunk, sizeof(OriginalChainSetupThunk)) &&
        !std::memcmp(playerTimerSite, OriginalPlayerTimerCall, sizeof(OriginalPlayerTimerCall)) &&
        !std::memcmp(chainInputSite, OriginalChainInputCall, sizeof(OriginalChainInputCall));

    BYTE* ouijaSite = At(OuijaUpdateCallSite);
    nativeOuijaUpdate = At(NativeOuijaUpdate);
    const auto ouijaCall = MakeCall(ouijaSite, reinterpret_cast<std::uintptr_t>(&OuijaUpdateWithCue));
    const bool ouijaSupported = (settings.direct || inputSupported || settings.directRejected) &&
        !std::memcmp(ouijaSite, OriginalOuijaUpdateCall, sizeof(OriginalOuijaUpdateCall));

    BYTE* gyaranSite = At(GyaranHitSite);
    BYTE* nuraSite = At(NuraRootContactSite);
    BYTE gyaranPatch[sizeof(OriginalGyaranHit)];
    BYTE nuraPatch[sizeof(OriginalNuraRootContact)];
    std::memset(gyaranPatch, 0x90, sizeof(gyaranPatch));
    std::memset(nuraPatch, 0x90, sizeof(nuraPatch));
    const auto gyaranCall = MakeCall(gyaranSite, reinterpret_cast<std::uintptr_t>(&GyaranHitWithCue));
    const auto nuraCall = MakeCall(nuraSite, reinterpret_cast<std::uintptr_t>(&NuraRootContactWithCue));
    std::memcpy(gyaranPatch, gyaranCall.data(), gyaranCall.size());
    std::memcpy(nuraPatch, nuraCall.data(), nuraCall.size());

    Patch patches[11] = {
        {site, replacement, sizeof(replacement), 0},
        {commitSite, commitCall.data(), commitCall.size(), 0},
    };
    std::size_t patchCount = 2;
    if (inputSupported)
        patches[patchCount++] = {inputSite, inputCall.data(), inputCall.size(), 0};
    if (observesInputSelection)
        patches[patchCount++] = {selectorSite, selectorCall.data(), selectorCall.size(), 0};
    if (bindSupported)
        patches[patchCount++] = {bindSite, bindCall.data(), bindCall.size(), 0};
    if (chainSupported)
    {
        patches[patchCount++] = {chainSetupSite, chainSetupJump.data(), chainSetupJump.size(), 0};
        patches[patchCount++] = {playerTimerSite, playerTimerCall.data(), playerTimerCall.size(), 0};
        patches[patchCount++] = {chainInputSite, chainInputCall.data(), chainInputCall.size(), 0};
    }
    if (ouijaSupported)
        patches[patchCount++] = {ouijaSite, ouijaCall.data(), ouijaCall.size(), 0};
    if (settings.direct && !std::memcmp(gyaranSite, OriginalGyaranHit, sizeof(OriginalGyaranHit)))
        patches[patchCount++] = {gyaranSite, gyaranPatch, sizeof(gyaranPatch), 0};
    if ((settings.direct || inputSupported || settings.directRejected) &&
        !std::memcmp(nuraSite, OriginalNuraRootContact, sizeof(OriginalNuraRootContact)))
        patches[patchCount++] = {nuraSite, nuraPatch, sizeof(nuraPatch), 0};
    ApplyPatches(patches, patchCount);
}

BOOL WINAPI DllMain(HMODULE instance, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
        cueModule = instance;
    return TRUE;
}
