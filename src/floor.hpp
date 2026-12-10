#pragma once
#include "assets.hpp"
#include "player.hpp"
#include "platforms.hpp"
#include "gameCamera.hpp"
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
    Rectangle exitZone{};
};

Floor generateFloor(Rng& rng);
