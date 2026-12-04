#include "collectibles.hpp"

Collectibles::Collectibles(){
    resetCollectibles();
}

void Collectibles::resetCollectibles(){
    float currentY = Globals::ceilingHeight + 1080.0f;
    for(int i{}; i<Globals::collectibleCount; i++){
        float x{static_cast<float>(GetRandomValue(Globals::leftEdge + 32.0f, Globals::rightEdge - 32.0f))};
        float y{currentY - static_cast<float>(GetRandomValue(80, 100))};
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
