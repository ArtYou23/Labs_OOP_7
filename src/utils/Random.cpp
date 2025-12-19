#include "Random.hpp"
#include <random>
#include <chrono>

static std::mt19937 gen(std::chrono::system_clock::now().time_since_epoch().count());

int Random::range(int min, int max) {
    std::uniform_int_distribution<> dist(min, max);
    return dist(gen);
}

bool Random::chance(int percentage) {
    return range(1, 100) <= percentage;
}