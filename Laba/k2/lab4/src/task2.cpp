#include "input.hpp"
#include "workers.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

namespace calendar = std::chrono;

struct Training {
    calendar::sys_days date;
    std::string time;
    std::string coach;
};

std::size_t number(std::string_view text)
{
    std::size_t value;
    if (!readSize(text, value)) {
        throw std::invalid_argument("Ожидалось целое неотрицательное число.");
    }
    return value;
}

Training parseTraining(const std::string& line)
{
    std::istringstream input(line);
    std::string date, time, coach;
    if (!(input >> date >> time) || !std::getline(input >> std::ws, coach) ||
        date.size() != 10 || date[4] != '-' || date[7] != '-' ||
        time.size() != 5 || time[2] != ':') {
        throw std::invalid_argument("Ожидается запись в формате ГГГГ-ММ-ДД ЧЧ:ММ ФИО.");
    }

    const std::string_view iso = date;
    const auto year = number(iso.substr(0, 4));
    const auto month = number(iso.substr(5, 2));
    const auto day = number(iso.substr(8, 2));
    const auto calendarDate = calendar::year(static_cast<int>(year)) /
                              static_cast<unsigned>(month) / static_cast<unsigned>(day);
    const std::string_view clock = time;
    if (year == 0 || !calendarDate.ok() || number(clock.substr(0, 2)) > 23 ||
        number(clock.substr(3, 2)) > 59) {
        throw std::invalid_argument("В записи указаны недопустимые дата или время.");
    }
    if (coach.back() == '\r') {
        coach.pop_back();
    }
    return {calendar::sys_days(calendarDate), std::move(time), std::move(coach)};
}

// Each worker writes to a separate range. Use byte flags so adjacent entries are independent.
std::vector<unsigned char> filter(const std::vector<Training>& trainings, std::size_t day,
                                  std::size_t workers)
{
    std::vector<unsigned char> matches(trainings.size());
    const auto scan = [&](std::size_t first, std::size_t last) {
        for (auto index = first; index < last; ++index) {
            matches[index] = calendar::weekday(trainings[index].date).iso_encoding() == day;
        }
    };

    if (workers == 0) {
        scan(0, trainings.size());
    } else {
        runWorkers(workers, [&](std::size_t index) {
            scan(trainings.size() * index / workers, trainings.size() * (index + 1) / workers);
        });
    }
    return matches;
}

} // namespace

int main(int argc, char* argv[])
{
    const bool summary = argc > 1 && std::string_view(argv[argc - 1]) == "--summary";
    const int argumentCount = argc - summary;
    const bool generate = argumentCount == 5 && std::string_view(argv[1]) == "--generate";
    if (argumentCount != 1 && !generate) {
        std::cerr << "Запуск: task2_training [--generate N потоки день] [--summary]\n";
        return 1;
    }

    try {
        std::string countText, threadsText, dayText;
        if (generate) {
            countText = argv[2];
            threadsText = argv[3];
            dayText = argv[4];
        } else {
            std::string line, extra;
            std::getline(std::cin, line);
            std::istringstream header(line);
            if (!(header >> countText >> threadsText >> dayText) || header >> extra) {
                throw std::invalid_argument("Первая строка должна содержать N, число потоков и день недели.");
            }
        }

        const auto count = number(countText);
        const auto threads = number(threadsText);
        const auto day = number(dayText);
        if (count > 5'000'000 || threads < 1 || threads > 256 || day < 1 || day > 7) {
            throw std::invalid_argument("Ожидаются N (0–5000000), потоки (1–256) и день недели (1–7).");
        }

        std::vector<Training> trainings;
        trainings.reserve(count);
        if (generate) {
            const auto start = calendar::sys_days(calendar::year(2026) / 1 / 1);
            std::mt19937 generator(42);
            std::uniform_int_distribution<int> dates(0, 364);
            for (std::size_t i = 0; i < count; ++i) {
                trainings.push_back({start + calendar::days(dates(generator)), "09:00", "Иванов И. С."});
            }
        } else {
            std::string line;
            for (std::size_t i = 0; i < count; ++i) {
                if (!std::getline(std::cin, line)) {
                    throw std::invalid_argument("Не хватает записей о тренировках.");
                }
                trainings.push_back(parseTraining(line));
            }
        }

        const auto workers = std::min(threads, trainings.size());
        const auto start = calendar::steady_clock::now();
        const auto sequential = filter(trainings, day, 0);
        const auto middle = calendar::steady_clock::now();
        const auto parallel = filter(trainings, day, workers);
        const auto end = calendar::steady_clock::now();
        if (sequential != parallel) {
            throw std::logic_error("Результаты последовательного и параллельного поиска различаются.");
        }

        constexpr std::array weekdays{"понедельник", "вторник", "среда", "четверг",
                                      "пятница", "суббота", "воскресенье"};
        using Milliseconds = calendar::duration<double, std::milli>;
        std::cout << "День недели: " << weekdays[day - 1]
                  << ", тренировок во входных данных: " << count << '\n'
                  << std::fixed << std::setprecision(6)
                  << "Последовательно: " << Milliseconds(middle - start).count() << " мс\n"
                  << "Параллельно (потоков: " << workers << "): "
                  << Milliseconds(end - middle).count() << " мс\n"
                  << "Найдено: " << std::count(parallel.begin(), parallel.end(), 1)
                  << ". Результаты совпали.\n";
        if (!summary) {
            for (std::size_t i = 0; i < count; ++i) {
                if (parallel[i]) {
                    const auto& training = trainings[i];
                    std::cout << calendar::year_month_day(training.date) << ' ' << training.time
                              << ' ' << training.coach << '\n';
                }
            }
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
