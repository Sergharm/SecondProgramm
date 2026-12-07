#include "animal.hpp"

#include <stdexcept>

namespace {

int wrap(int coordinate, int shift, int limit) {
    const auto next = static_cast<long long>(coordinate) + shift;
    return static_cast<int>((next % limit + limit) % limit);
}

} // namespace

Animal::Animal(AnimalStart start) : state_(start) {
    if (start.turnPeriod <= 0 ||
        start.direction < Direction::up || start.direction > Direction::left) {
        throw std::invalid_argument("Некорректное направление или период поворота");
    }
}

void Animal::move(int width, int height) {
    constexpr int dx[] = {0, 1, 0, -1};
    constexpr int dy[] = {-1, 0, 1, 0};
    const int direction = static_cast<int>(state_.direction);
    const int distance = stride();

    state_.x = wrap(state_.x, dx[direction] * distance, width);
    state_.y = wrap(state_.y, dy[direction] * distance, height);
    if ((age_ + 1) % state_.turnPeriod == 0) {
        state_.direction = static_cast<Direction>((direction + 1) % 4);
    }
}

bool Animal::spendFood(std::size_t preyCount) {
    if (satiety_ < preyCount) {
        return false;
    }
    satiety_ -= preyCount;
    return true;
}

std::unique_ptr<Animal> Prey::reproduce() {
    if (age() == 5 || age() == 10) {
        return std::make_unique<Prey>(childStart());
    }
    return nullptr;
}

Predator::Predator(Species species, AnimalStart start) : Animal(start), species_(species) {
    if (species < Species::wolf || species > Species::bear) {
        throw std::invalid_argument("Неизвестный подвид хищника");
    }
}

std::unique_ptr<Animal> Predator::reproduce() {
    if (spendFood(2)) {
        return std::make_unique<Predator>(species_, childStart());
    }
    return nullptr;
}

std::unique_ptr<Animal> AnimalFactory::create(Species species, AnimalStart start) {
    if (species == Species::hare) {
        return std::make_unique<Prey>(start);
    }
    return std::make_unique<Predator>(species, start);
}
