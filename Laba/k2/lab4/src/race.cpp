#include "race.hpp"
#include "workers.hpp"

#include <algorithm>
#include <atomic>
#include <barrier>
#include <condition_variable>
#include <mutex>
#include <random>
#include <semaphore>
#include <stdexcept>

namespace {

class Unprotected {
public:
    void lock() noexcept {}
    void unlock() noexcept {}
};

class Semaphore {
public:
    void lock() { permit_.acquire(); }
    void unlock() { permit_.release(); }

private:
    std::binary_semaphore permit_{1};
};

template <bool Yield>
class SpinLock {
public:
    void lock() noexcept
    {
        unsigned spins = 0;
        while (held_.test_and_set(std::memory_order_acquire)) {
            while (held_.test(std::memory_order_relaxed)) {
                if constexpr (Yield) {
                    if (spins < 16) {
                        ++spins;
                    } else {
                        std::this_thread::yield();
                    }
                }
            }
        }
    }

    void unlock() noexcept { held_.clear(std::memory_order_release); }

private:
    std::atomic_flag held_{};
};

class Monitor {
public:
    void lock()
    {
        std::unique_lock lock(mutex_);
        available_.wait(lock, [this] { return !held_; });
        held_ = true;
    }

    void unlock()
    {
        {
            std::lock_guard lock(mutex_);
            held_ = false;
        }
        available_.notify_one();
    }

private:
    std::mutex mutex_;
    std::condition_variable available_;
    bool held_ = false;
};

template <typename Write>
void generateCharacters(std::size_t thread, std::size_t count, Write write)
{
    std::mt19937 generator(static_cast<unsigned>(42000 + thread));
    std::uniform_int_distribution<int> ascii(32, 126);
    for (std::size_t round = 0; round < count; ++round) {
        write(round, static_cast<char>(ascii(generator)));
    }
}

template <typename Lock>
std::size_t runSharedAppend(std::vector<std::atomic<char>>& output, std::size_t threads,
                            std::size_t count)
{
    Lock lock;
    std::atomic<std::size_t> tail{0};
    runWorkers(threads, [&](std::size_t thread) {
        generateCharacters(thread, count, [&](std::size_t, char symbol) {
            std::lock_guard guard(lock);
            // Separate atomic reads and writes can lose an append in the Race mode.
            const auto position = tail.load(std::memory_order_relaxed);
            output[position].store(symbol, std::memory_order_relaxed);
            tail.store(position + 1, std::memory_order_relaxed);
        });
    });
    return tail.load(std::memory_order_relaxed);
}

void runRounds(std::vector<std::atomic<char>>& output, std::size_t threads, std::size_t rounds)
{
    std::barrier phase(static_cast<std::ptrdiff_t>(threads));
    runWorkers(threads, [&](std::size_t thread) {
        generateCharacters(thread, rounds, [&](std::size_t round, char symbol) {
            output[round * threads + thread].store(symbol, std::memory_order_relaxed);
            phase.arrive_and_wait();
        });
    });
}

} // namespace

RaceResult runRace(RaceMode mode, std::size_t threads, std::size_t charsPerThread)
{
    if (threads == 0 || threads > maxRaceThreads ||
        charsPerThread == 0 || charsPerThread > maxRaceCharacters / threads) {
        throw std::invalid_argument("Недопустимое количество потоков или символов");
    }

    std::size_t length = threads * charsPerThread;
    std::vector<std::atomic<char>> output(length);
    switch (mode) {
        case RaceMode::Race:
            length = runSharedAppend<Unprotected>(output, threads, charsPerThread);
            break;
        case RaceMode::Mutex:
            length = runSharedAppend<std::mutex>(output, threads, charsPerThread);
            break;
        case RaceMode::Semaphore:
            length = runSharedAppend<Semaphore>(output, threads, charsPerThread);
            break;
        case RaceMode::Barrier:
            runRounds(output, threads, charsPerThread);
            break;
        case RaceMode::SpinLock:
            length = runSharedAppend<SpinLock<false>>(output, threads, charsPerThread);
            break;
        case RaceMode::SpinWait:
            length = runSharedAppend<SpinLock<true>>(output, threads, charsPerThread);
            break;
        case RaceMode::Monitor:
            length = runSharedAppend<Monitor>(output, threads, charsPerThread);
            break;
    }

    std::string sample;
    const auto sampleSize = std::min<std::size_t>(length, 48);
    sample.reserve(sampleSize);
    for (std::size_t index = 0; index < sampleSize; ++index) {
        sample.push_back(output[index].load(std::memory_order_relaxed));
    }
    return {length, std::move(sample)};
}

extern "C" std::uint64_t lab4_run_race(int mode, int threads, int charsPerThread) noexcept
{
    if (mode < 0 || static_cast<std::size_t>(mode) >= raceNames.size() ||
        threads <= 0 || charsPerThread <= 0) {
        return 0;
    }

    try {
        return runRace(static_cast<RaceMode>(mode), threads, charsPerThread).length;
    } catch (...) {
        return 0;
    }
}
