#pragma once
#include <random>

struct Rng {
    std::random_device rd;
    std::mt19937 gen;
    unsigned seed;
    int range(int lo, int hi)     { return std::uniform_int_distribution<int>(lo, hi)(gen); }
    float range(float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(gen); }
    bool  chance(float p)           { return range(0.0f, 1.0f) < p; }
};