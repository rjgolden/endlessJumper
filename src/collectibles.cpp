#include "collectibles.hpp"

Collectibles::Collectibles(){}
Collectibles::~Collectibles(){}

void Collectibles::generateCollectibles(const std::vector<Platform>& platforms, Rng& rng){
    float currentY = Globals::ceilingHeight + 1080.0f;
    for(int i{}; i<Globals::collectibleCount; i++){
        float x = rng.range(Globals::leftEdge + 32.0f, Globals::rightEdge - 32.0f);
        float y = currentY - (rng.range(80.0f, 100.0f));
        collectiblePositions[i] = {x, y};
        collectibleArr[i].position = collectiblePositions[i];
        collectibleArr[i].collected = false;
        currentY += Globals::screenHeight;
    }
}

void Collectibles::drawCollectibles() {
    for (const Collectible& collectible : collectibleArr){
        if(!collectible.collected){
            DrawCircleLines(collectible.position.x, collectible.position.y, collectible.radius, collectible.collected ? RED : GREEN);
        }
    }
}
