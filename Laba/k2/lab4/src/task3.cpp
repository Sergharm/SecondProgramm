#include "input.hpp"

#include <algorithm>
#include <condition_variable>
#include <iostream>
#include <latch>
#include <mutex>
#include <shared_mutex>
#include <stdexcept>
#include <string_view>
#include <syncstream>
#include <thread>
#include <vector>

namespace {

class SharedAccess {
public:
    explicit SharedAccess(bool writersFirst) : writersFirst_(writersFirst) {}

    void lock_shared()
    {
        std::unique_lock lock(mutex_);
        ++waitingReaders_;
        changed_.notify_all();
        changed_.wait(lock, [&] { return !writing_ && (!writersFirst_ || waitingWriters_ == 0); });
        --waitingReaders_;
        ++readers_;
    }

    void unlock_shared()
    {
        std::lock_guard lock(mutex_);
        if (--readers_ == 0) {
            changed_.notify_all();
        }
    }

    void lock()
    {
        std::unique_lock lock(mutex_);
        ++waitingWriters_;
        changed_.notify_all();
        changed_.wait(lock, [&] {
            return !writing_ && readers_ == 0 && (writersFirst_ || waitingReaders_ == 0);
        });
        --waitingWriters_;
        writing_ = true;
    }

    void unlock()
    {
        std::lock_guard lock(mutex_);
        writing_ = false;
        changed_.notify_all();
    }

    // Queue observations let the example establish the order without delays.
    void waitForQueue(std::size_t writers, std::size_t readers = 0)
    {
        std::unique_lock lock(mutex_);
        changed_.wait(lock, [&] { return waitingWriters_ >= writers && waitingReaders_ >= readers; });
    }

private:
    const bool writersFirst_;
    std::mutex mutex_;
    std::condition_variable changed_;
    std::size_t readers_ = 0;
    std::size_t waitingReaders_ = 0;
    std::size_t waitingWriters_ = 0;
    bool writing_ = false;
};

void demonstrate(bool writersFirst, std::size_t readerCount, std::size_t writerCount)
{
    SharedAccess access(writersFirst);
    std::size_t value = 0;
    const std::size_t firstLateId = readerCount > 2 ? 3 : 2;
    std::vector<std::size_t> lateValues(readerCount - firstLateId + 1);
    const auto write = [&](std::size_t id) {
        std::unique_lock lock(access);
        const auto before = value++;
        std::osyncstream(std::cout) << "Писатель " << id << " изменил " << before << " -> " << value << '\n';
    };
    const auto read = [&](std::size_t id) {
        std::shared_lock lock(access);
        std::osyncstream(std::cout) << "Читатель " << id << " прочитал " << value << '\n';
        return value;
    };

    std::cout << (writersFirst ? "Приоритет писателей\n" : "Приоритет читателей\n");
    {
        std::latch firstReading(1), finishFirstReader(1);
        std::vector<std::jthread> writers, lateReaders;
        writers.reserve(writerCount);
        lateReaders.reserve(lateValues.size());
        std::jthread firstReader([&] {
            std::shared_lock lock(access);
            std::osyncstream(std::cout) << "Читатель 1 начал чтение. Значение: " << value << '\n';
            firstReading.count_down();
            finishFirstReader.wait();
            std::osyncstream(std::cout) << "Читатель 1 завершил чтение.\n";
        });

        try {
            firstReading.wait();
            if (readerCount > 2) {
                std::jthread(read, 2).join();
            }

            for (std::size_t index = 0; index < writerCount; ++index) {
                writers.emplace_back(write, index + 1);
            }
            access.waitForQueue(writerCount);
            std::cout << "Писателей в очереди: " << writerCount << '\n';

            for (std::size_t index = 0; index < lateValues.size(); ++index) {
                lateReaders.emplace_back([&, index] {
                    lateValues[index] = read(firstLateId + index);
                });
            }
            if (writersFirst) {
                access.waitForQueue(writerCount, lateValues.size());
                std::cout << "Читателей в очереди за писателями: " << lateValues.size() << '\n';
            } else {
                for (auto& reader : lateReaders) {
                    reader.join();
                }
            }
        } catch (...) {
            finishFirstReader.count_down();
            throw;
        }
        finishFirstReader.count_down();
    }

    const auto expected = writersFirst ? writerCount : 0;
    if (value != writerCount ||
        !std::all_of(lateValues.begin(), lateValues.end(), [expected](auto observed) {
            return observed == expected;
        })) {
        throw std::logic_error("Нарушен порядок доступа к ресурсу.");
    }
    std::cout << "Итоговое значение: " << value << '\n';
}

} // namespace

int main(int argc, char* argv[])
{
    const std::string_view mode = argc > 1 ? argv[1] : "both";
    std::size_t readers = 3;
    std::size_t writers = 2;
    if ((argc != 1 && argc != 2 && argc != 4) ||
        (mode != "readers" && mode != "writers" && mode != "both") ||
        (argc == 4 && (!readSize(argv[2], readers) || !readSize(argv[3], writers) ||
                       readers < 2 || writers < 1))) {
        std::cerr << "Запуск: task3_readers_writers [readers|writers|both [читатели писатели]]\n"
                  << "Укажите хотя бы 2 читателей и 1 писателя.\n";
        return 1;
    }

    try {
        if (mode != "writers") {
            demonstrate(false, readers, writers);
        }
        if (mode != "readers") {
            if (mode == "both") {
                std::cout << '\n';
            }
            demonstrate(true, readers, writers);
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
