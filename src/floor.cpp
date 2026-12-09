
#include "floor.hpp"
#include "palette.hpp"
#include "globals.hpp"

Floor generateFloor(int seed) {
    Floor floor;
    floor.seed = seed;
    floor.platforms.generatePlatforms();
    floor.doors.generateDoors();
    floor.enemies.generateEnemies(floor.platforms.platformArr);
    floor.collectibles.generateCollectibles(floor.platforms.platformArr);
    floor.exitZone = {0, -640.0f, Globals::screenWidth, 64.0f};
    return floor;
}