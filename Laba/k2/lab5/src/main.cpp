#include "simulation.hpp"

#include <charconv>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

struct Options {
    std::string inputPath;
    std::string outputPath;
    std::optional<std::uint32_t> seed;
    bool generate = false;
    bool visualize = false;
    bool subspecies = false;
    bool help = false;
};

std::uint32_t parseSeed(std::string_view value) {
    std::uint32_t seed;
    const auto end = value.data() + value.size();
    const auto parsed = std::from_chars(value.data(), end, seed);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw std::invalid_argument("Для --seed требуется целое число от 0 до 4294967295");
    }
    return seed;
}

Options parseOptions(int argc, char* argv[]) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--random") {
            options.generate = true;
        } else if (arg == "--vis") {
            options.visualize = true;
        } else if (arg == "--subspecies") {
            options.subspecies = true;
        } else if (arg == "--help") {
            options.help = true;
        } else if (arg == "--in" || arg == "--out" || arg == "--seed") {
            if (i + 1 == argc || std::string_view(argv[i + 1]).substr(0, 2) == "--" ||
                argv[i + 1][0] == '\0') {
                throw std::invalid_argument("Требуется значение для " + std::string(arg));
            }
            const std::string_view value = argv[++i];
            if (arg == "--in") {
                options.inputPath = value;
            } else if (arg == "--out") {
                options.outputPath = value;
            } else {
                options.seed = parseSeed(value);
            }
        } else {
            throw std::invalid_argument("Неизвестный параметр " + std::string(arg));
        }
    }
    return options;
}

void printHelp() {
    std::cout << "Использование: predator_prey [--in файл] [--out файл]\n"
                 "       [--random] [--vis] [--subspecies] [--seed число]\n"
                 "Вход: N M T, затем R W и R+W строк x y d k.\n"
                 "Направления d: 0 — вверх, 1 — вправо, 2 — вниз, 3 — влево.\n"
                 "При --random вводятся только N M T и R W.\n"
                 "При --vis этапы выводятся в консоль, --out сохраняет итоговое поле.\n";
}

void run(const Options& options) {
    std::ifstream inputFile;
    if (!options.inputPath.empty()) {
        inputFile.open(options.inputPath);
        if (!inputFile) {
            throw std::runtime_error("Не удалось открыть входной файл " + options.inputPath);
        }
    }
    std::istream& input = options.inputPath.empty() ? std::cin : inputFile;

    int width, height, turns, preyCount, predatorCount;
    if (!(input >> width >> height >> turns >> preyCount >> predatorCount) ||
        width <= 0 || height <= 0 || turns < 0 || preyCount < 0 || predatorCount < 0) {
        throw std::invalid_argument("Ожидаются N M T и R W: N, M > 0, T, R, W >= 0");
    }

    Simulation simulation(width, height);
    std::mt19937 random;
    if (options.seed) {
        random.seed(*options.seed);
    } else if (options.generate || options.subspecies) {
        random.seed(std::random_device{}());
    }
    std::uniform_int_distribution<int> randomX(0, width - 1);
    std::uniform_int_distribution<int> randomY(0, height - 1);
    std::uniform_int_distribution<int> randomDirection(0, 3);
    std::uniform_int_distribution<int> randomPeriod(1, 5);
    std::uniform_int_distribution<int> randomSpecies(0, 2);

    const auto addAnimal = [&](Species species) {
        AnimalStart start{};
        int direction;
        if (options.generate) {
            start.x = randomX(random);
            start.y = randomY(random);
            direction = randomDirection(random);
            start.turnPeriod = randomPeriod(random);
        } else if (!(input >> start.x >> start.y >> direction >> start.turnPeriod)) {
            throw std::invalid_argument("Ожидается описание зверя: x y d k");
        }
        if (direction < 0 || direction > 3) {
            throw std::invalid_argument("Направление d должно быть от 0 до 3");
        }
        start.direction = static_cast<Direction>(direction);
        simulation.add(AnimalFactory::create(species, start));
    };

    for (int i = 0; i < preyCount; ++i) {
        addAnimal(Species::hare);
    }
    constexpr Species predators[] = {Species::wolf, Species::tiger, Species::bear};
    for (int i = 0; i < predatorCount; ++i) {
        Species species = Species::wolf;
        if (options.subspecies) {
            const int index = options.generate ? randomSpecies(random) : i % 3;
            species = predators[index];
        }
        addAnimal(species);
    }

    simulation.run(turns, random, options.visualize ? &std::cout : nullptr);
    if (options.visualize) {
        std::cout << "Итоговое поле\n";
    }
    simulation.printResult(std::cout);
    std::cout.flush();
    if (!std::cout) {
        throw std::runtime_error("Не удалось вывести результат в консоль");
    }

    if (!options.outputPath.empty()) {
        std::ofstream outputFile(options.outputPath);
        if (!outputFile) {
            throw std::runtime_error(
                "Не удалось открыть выходной файл " + options.outputPath);
        }
        simulation.printResult(outputFile);
        outputFile.close();
        if (!outputFile) {
            throw std::runtime_error(
                "Не удалось записать результат в файл " + options.outputPath);
        }
    }
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        const auto options = parseOptions(argc, argv);
        if (options.help) {
            printHelp();
        } else {
            run(options);
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
