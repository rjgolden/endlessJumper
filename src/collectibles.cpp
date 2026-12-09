#include "collectibles.hpp"

Collectibles::Collectibles(){}
Collectibles::~Collectibles(){}

void Collectibles::generateCollectibles(const std::vector<Platform>& platforms){
    float currentY = Globals::ceilingHeight + 1080.0f;
    for(int i{}; i<Globals::collectibleCount; i++){
        float x = GetRandomValue(Globals::leftEdge + 32.0f, Globals::rightEdge - 32.0f);
        float y = currentY - (GetRandomValue(80, 100));
        collectiblePositions[i] = {x, y};
        collectibleArr[i].position = collectiblePositions[i];
        currentY += Globals::screenHeight;
    }
}

void Collectibles::drawCollectibles() {
    for (const auto& collectible : collectibleArr){
        if(!collectible.collected){
            DrawCircleLines(collectible.position.x, collectible.position.y, collectible.radius, collectible.collected ? RED : GREEN);
        }
    }
}
