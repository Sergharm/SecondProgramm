#pragma once

#include <cstddef>
#include <latch>
#include <thread>
#include <vector>

template <typename Work>
void runWorkers(std::size_t count, Work work)
{
    std::latch start(1);
    bool cancelled = false;
    std::vector<std::jthread> workers;
    workers.reserve(count);
    try {
        for (std::size_t index = 0; index < count; ++index) {
            workers.emplace_back([&, index] {
                start.wait();
                if (!cancelled) {
                    work(index);
                }
            });
        }
    } catch (...) {
        cancelled = true;
        start.count_down();
        throw;
    }

    start.count_down();
}
