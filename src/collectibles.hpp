#pragma once
#include <array>
#include <vector>
#include <raylib.h>

#include "globals.hpp"
#include "platforms.hpp"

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
        void generateCollectibles(const std::vector<Platform>& platforms);
        std::array<Collectible, Globals::collectibleCount> collectibleArr{};
        std::array<Vector2, Globals::collectibleCount> collectiblePositions{};

};