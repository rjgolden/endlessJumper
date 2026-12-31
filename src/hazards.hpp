#pragma once

#include <raylib.h>
#include <vector>
#include "platforms.hpp"
#include "rng.hpp"

struct Spike {
    Rectangle rect;
    float hitboxRadius;
    int rightSide; // 0 left, 1 right
    bool wallSpike;
};

class Hazards {

    public:
        Hazards();
        ~Hazards();
        void generateHazards(const std::vector<Platform>& platforms, Rng& rng);
        void generateWallSpike(Rng& rng, int currentBackgroundY);
        void generatePlatformSpike(const std::vector<Platform>& platforms, Rng& rng, int currentBackgroundY);
        void drawSpikes();
        std::vector<Spike> spikeArr;

    private:
};
