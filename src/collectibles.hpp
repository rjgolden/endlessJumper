#pragma once
#include <array>
#include <vector>
#include <raylib.h>

#include "globals.hpp"
#include "platforms.hpp"
#include "rng.hpp"

struct Collectible {
    Vector2 position{};
    float radius{20.0f};
    int type{};
    bool collected{};
};

class Collectibles {

    public:

        Collectibles();
        ~Collectibles();
        void drawCollectibles();
        void resetCollectibles();
        void generateCollectibles(const std::vector<Platform>& platforms, Rng& rng);
        std::array<Collectible, Globals::collectibleCount> collectibleArr{};
        std::array<Vector2, Globals::collectibleCount> collectiblePositions{};

};