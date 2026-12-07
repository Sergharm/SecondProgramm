#include "simulation.hpp"

#include <algorithm>
#include <map>
#include <ostream>
#include <stdexcept>
#include <utility>

namespace {

using CellPosition = std::pair<int, int>;

CellPosition cellOf(const Animal& animal) {
    return {animal.y(), animal.x()};
}

struct FeedingCell {
    std::vector<Animal*> prey;
    std::vector<Animal*> predators;
};

struct CellView {
    std::size_t prey = 0;
    std::size_t predators = 0;
    char symbol = '*';
};

char symbolFor(Species species) {
    switch (species) {
    case Species::hare:  return 'R';
    case Species::wolf:  return 'W';
    case Species::tiger: return 'T';
    case Species::bear:  return 'B';
    }
    throw std::logic_error("Неизвестный вид зверя");
}

} // namespace

Simulation::Simulation(int width, int height) : width_(width), height_(height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Размеры поля должны быть положительными");
    }
}

void Simulation::add(std::unique_ptr<Animal> animal) {
    if (!animal || animal->x() < 0 || animal->x() >= width_ ||
        animal->y() < 0 || animal->y() >= height_) {
        throw std::invalid_argument("Координаты зверя выходят за пределы поля");
    }
    animals_.push_back(std::move(animal));
}

void Simulation::run(int turns, std::mt19937& random, std::ostream* trace) {
    if (turns < 0) {
        throw std::invalid_argument("Количество ходов должно быть неотрицательным");
    }
    if (trace) {
        renderStage(*trace, 0, "Начальное состояние");
    }
    for (int step = 0; step < turns; ++step) {
        const int turn = step + 1;
        const auto show = [&](const char* stage) {
            if (trace) {
                renderStage(*trace, turn, stage);
            }
        };

        for (auto& animal : animals_) {
            animal->move(width_, height_);
        }
        show("Движение");

        feed(random);
        show("Питание");

        for (auto& animal : animals_) {
            animal->ageOneTurn();
        }
        show("Старение");

        reproduce();
        show("Размножение");

        for (auto& animal : animals_) {
            if (animal->age() >= animal->lifespan()) {
                animal->kill();
            }
        }
        removeDead();
        show("Вымирание");
    }
}

void Simulation::feed(std::mt19937& random) {
    std::map<CellPosition, FeedingCell> occupied;
    for (auto& animal : animals_) {
        auto& cell = occupied[cellOf(*animal)];
        auto& group = animal->isPredator() ? cell.predators : cell.prey;
        group.push_back(animal.get());
    }

    std::bernoulli_distribution fight(0.5);
    for (auto& entry : occupied) {
        auto& cell = entry.second;
        if (cell.predators.empty()) {
            continue;
        }
        cell.predators.front()->feed(cell.prey.size());
        for (auto* prey : cell.prey) {
            prey->kill();
        }
        const auto firstSpecies = cell.predators.front()->species();
        const auto sameSpecies = [firstSpecies](const Animal* animal) {
            return animal->species() == firstSpecies;
        };
        if (std::all_of(cell.predators.begin(), cell.predators.end(), sameSpecies)) {
            continue;
        }
        for (std::size_t i = 0; i < cell.predators.size(); ++i) {
            auto* first = cell.predators[i];
            if (!first->alive()) {
                continue;
            }
            for (std::size_t j = i + 1; j < cell.predators.size(); ++j) {
                auto* second = cell.predators[j];
                if (second->alive() && first->species() != second->species() &&
                    fight(random)) {
                    second->kill();
                }
            }
        }
    }
    removeDead();
}

void Simulation::reproduce() {
    const auto parentCount = animals_.size();
    for (std::size_t i = 0; i < parentCount; ++i) {
        if (auto child = animals_[i]->reproduce()) {
            animals_.push_back(std::move(child));
        }
    }
}

void Simulation::removeDead() {
    const auto firstDead = std::remove_if(animals_.begin(), animals_.end(),
        [](const auto& animal) { return !animal->alive(); });
    animals_.erase(firstDead, animals_.end());
}

void Simulation::renderStage(std::ostream& out, int turn, const char* stage) const {
    std::map<CellPosition, CellView> occupied;
    std::size_t prey = 0;
    std::size_t predators = 0;
    for (const auto& animal : animals_) {
        auto& cell = occupied[cellOf(*animal)];
        if (animal->isPredator()) {
            ++cell.predators;
            ++predators;
        } else {
            ++cell.prey;
            ++prey;
        }
        cell.symbol = cell.prey + cell.predators == 1 ? symbolFor(animal->species()) : '!';
    }

    out << "Ход " << turn << " — " << stage
        << " (жертв: " << prey << ", хищников: " << predators << ")\n";
    auto cell = occupied.begin();
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (cell != occupied.end() && cell->first == CellPosition{y, x}) {
                out << cell->second.symbol;
                ++cell;
            } else {
                out << '*';
            }
        }
        out << '\n';
    }
    out << '\n';
}

void Simulation::printResult(std::ostream& out) const {
    std::map<CellPosition, CellView> occupied;
    for (const auto& animal : animals_) {
        auto& cell = occupied[cellOf(*animal)];
        if (animal->isPredator()) {
            ++cell.predators;
        } else {
            ++cell.prey;
        }
    }

    auto cell = occupied.begin();
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (cell == occupied.end() || cell->first != CellPosition{y, x}) {
                out << '*';
                continue;
            }
            if (cell->second.predators != 0) {
                out << '-' << cell->second.predators;
            } else {
                out << '+' << cell->second.prey;
            }
            ++cell;
        }
        out << '\n';
    }
}
