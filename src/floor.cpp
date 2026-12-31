
#include "floor.hpp"
#include "rng.hpp"

Floor generateFloor(Rng& rng) {
    Floor floor;    
    floor.platforms.generatePlatforms(rng);
    floor.hazards.generateHazards(floor.platforms.platformArr, rng);
    floor.doors.generateDoors();
    //floor.enemies.generateEnemies(floor.platforms.platformArr, rng);
    floor.collectibles.generateCollectibles(floor.platforms.platformArr, rng);
    floor.particles.clearParticles();
    return floor;
}