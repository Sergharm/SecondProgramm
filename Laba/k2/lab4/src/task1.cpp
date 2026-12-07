#include "input.hpp"
#include "race.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <stdexcept>

int main(int argc, char* argv[])
{
    std::size_t threads = 4;
    std::size_t charsPerThread = 10'000;
    if ((argc != 1 && argc != 3) ||
        (argc == 3 && (!readSize(argv[1], threads) || !readSize(argv[2], charsPerThread))) ||
        threads == 0 || threads > maxRaceThreads ||
        charsPerThread == 0 || charsPerThread > maxRaceCharacters / threads) {
        std::cerr << "Запуск: task1_race [потоки(1–256) символы_на_поток]\n"
                  << "Укажите от 1 до 100 000 000 символов суммарно.\n";
        return 1;
    }

    const auto expected = threads * charsPerThread;
    std::cout << "Потоков: " << threads << ", символов на поток: " << charsPerThread
              << ", ожидаемая длина: " << expected << "\n\n";
    std::cout << std::fixed << std::setprecision(3);

    try {
        for (std::size_t index = 0; index < raceNames.size(); ++index) {
            const auto mode = static_cast<RaceMode>(index);
            const auto start = std::chrono::steady_clock::now();
            const auto result = runRace(mode, threads, charsPerThread);
            const std::chrono::duration<double, std::milli> elapsed =
                std::chrono::steady_clock::now() - start;
            if (mode != RaceMode::Race && result.length != expected) {
                throw std::runtime_error("Длина синхронизированного результата неверна");
            }

            std::cout << std::left << std::setw(11) << raceNames[index] << std::right
                      << std::setw(9) << elapsed.count() << " мс | длина " << result.length
                      << " | потеряно " << expected - result.length
                      << " | [" << result.sample << "]\n";
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
