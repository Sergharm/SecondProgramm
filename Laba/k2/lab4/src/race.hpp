#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

enum class RaceMode { Race, Mutex, Semaphore, Barrier, SpinLock, SpinWait, Monitor };

inline constexpr std::array<std::string_view, 7> raceNames{
    "Race", "Mutex", "Semaphore", "Barrier", "SpinLock", "SpinWait", "Monitor"
};
inline constexpr std::size_t maxRaceThreads = 256;
inline constexpr std::size_t maxRaceCharacters = 100'000'000;

struct RaceResult {
    std::size_t length;
    std::string sample;
};

RaceResult runRace(RaceMode mode, std::size_t threads, std::size_t charsPerThread);

extern "C" std::uint64_t lab4_run_race(int mode, int threads, int charsPerThread) noexcept;
