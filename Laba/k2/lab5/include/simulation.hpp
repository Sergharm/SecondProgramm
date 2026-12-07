#pragma once

#include "animal.hpp"

#include <iosfwd>
#include <random>
#include <vector>

class Simulation {
public:
    Simulation(int width, int height);

    void add(std::unique_ptr<Animal> animal);
    void run(int turns, std::mt19937& random, std::ostream* trace);
    void printResult(std::ostream& out) const;

private:
    void feed(std::mt19937& random);
    void reproduce();
    void removeDead();
    void renderStage(std::ostream& out, int turn, const char* stage) const;

    int width_;
    int height_;
    std::vector<std::unique_ptr<Animal>> animals_;
};
