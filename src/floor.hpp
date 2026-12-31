#pragma once
#include <vector>
#include "player.hpp"
#include "platforms.hpp"
#include "collectibles.hpp"
#include "enemies.hpp"
#include "particles.hpp"
#include "doors.hpp"
#include "hazards.hpp"

struct Floor {
    Platforms platforms;
    Enemies enemies;
    Collectibles collectibles;
    Doors doors;
    Particles particles;
    Hazards hazards;
};

Floor generateFloor(Rng& rng);
