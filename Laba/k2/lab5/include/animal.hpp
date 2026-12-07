#pragma once

#include <cstddef>
#include <memory>

enum class Direction { up, right, down, left };
enum class Species { hare, wolf, tiger, bear };

struct AnimalStart {
    int x;
    int y;
    Direction direction;
    int turnPeriod;
};

class Animal {
public:
    virtual ~Animal() = default;

    virtual Species species() const = 0;
    virtual int lifespan() const = 0;
    virtual std::unique_ptr<Animal> reproduce() = 0;

    void move(int width, int height);
    void ageOneTurn() { ++age_; }
    void feed(std::size_t preyCount) { satiety_ += preyCount; }
    void kill() { alive_ = false; }

    int x() const { return state_.x; }
    int y() const { return state_.y; }
    int age() const { return age_; }
    bool alive() const { return alive_; }
    bool isPredator() const { return species() != Species::hare; }

protected:
    explicit Animal(AnimalStart start);
    AnimalStart childStart() const { return state_; }
    bool spendFood(std::size_t preyCount);
    virtual int stride() const = 0;

private:
    AnimalStart state_;
    int age_ = 0;
    std::size_t satiety_ = 0;
    bool alive_ = true;
};

class Prey final : public Animal {
public:
    explicit Prey(AnimalStart start) : Animal(start) {}
    Species species() const override { return Species::hare; }
    int lifespan() const override { return 10; }
    std::unique_ptr<Animal> reproduce() override;

private:
    int stride() const override { return 1; }
};

class Predator final : public Animal {
public:
    Predator(Species species, AnimalStart start);
    Species species() const override { return species_; }
    int lifespan() const override { return 20; }
    std::unique_ptr<Animal> reproduce() override;

private:
    int stride() const override { return 2; }
    Species species_;
};

class AnimalFactory {
public:
    static std::unique_ptr<Animal> create(Species species, AnimalStart start);
};
