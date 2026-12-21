#pragma once
#include <vector>
#include "player.hpp"
#include "platforms.hpp"
#include "collectibles.hpp"
#include "enemies.hpp"
#include "particles.hpp"
#include "doors.hpp"

struct Floor {
    Platforms platforms;
    Enemies enemies;
    Collectibles collectibles;
    Doors doors;
    Particles particles;
};

Floor generateFloor(Rng& rng);
