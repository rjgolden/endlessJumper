
#include "floor.hpp"
#include "palette.hpp"
#include "globals.hpp"
#include "rng.hpp"

Floor generateFloor(Rng& rng) {
    Floor floor;    
    floor.platforms.generatePlatforms(rng);
    floor.doors.generateDoors();
    floor.enemies.generateEnemies(floor.platforms.platformArr, rng);
    floor.collectibles.generateCollectibles(floor.platforms.platformArr, rng);
    floor.particles.clearParticles();
    floor.exitZone = {0, -640.0f, Globals::screenWidth, 64.0f};
    return floor;
}