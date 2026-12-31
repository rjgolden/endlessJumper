#include "hazards.hpp"
#include "globals.hpp"

Hazards::Hazards() {}
Hazards::~Hazards() {}

void Hazards::generateHazards(const std::vector<Platform>& platforms, Rng& rng) {
    float backgroundY = Globals::ceilingHeight;
    for(int i{0}; i<Globals::screensPerFloor; i++){
        bool spikeChance1 = rng.chance(.6f);
        bool spikeChance2 = rng.chance(.4f);
        if(spikeChance1) generatePlatformSpike(platforms, rng, backgroundY);
        if(spikeChance2) generatePlatformSpike(platforms, rng, backgroundY);
        if(spikeChance1) generateWallSpike(rng, backgroundY);
        if(spikeChance2) generateWallSpike(rng, backgroundY);
        generateWallSpike(rng, backgroundY);
        generatePlatformSpike(platforms, rng, backgroundY);
        backgroundY += Globals::screenHeight;
    }
    TraceLog(LOG_INFO, TextFormat("Spike count: %d", static_cast<int>(spikeArr.size())));
}

void Hazards::generatePlatformSpike(const std::vector<Platform>& platforms, Rng& rng, int currentBackgroundY){
    int randomPlatformIndex = rng.range(0, static_cast<int>(platforms.size()-1));
    Platform spawnPlatform = platforms[randomPlatformIndex];
    while(spawnPlatform.rect.y < currentBackgroundY || spawnPlatform.rect.y > currentBackgroundY+Globals:: screenHeight){
        randomPlatformIndex = rng.range(0, static_cast<int>(platforms.size()-1));
        spawnPlatform = platforms[randomPlatformIndex];
    }
    float platformLeftEdge = spawnPlatform.rect.x;
    float platformRightEdge = spawnPlatform.rect.x + spawnPlatform.rect.width;
    float x = rng.range(platformLeftEdge, platformRightEdge);
    float y = spawnPlatform.rect.y;
    Spike spike = {{x, y, 16.0f, 16.0f}, 8.0f, 0, false};
    spikeArr.push_back(spike);
}

void Hazards::generateWallSpike(Rng& rng, int currentBackgroundY){
    bool side = rng.chance(.5f);
    float x = side ? Globals::rightEdge : Globals::leftEdge;
    float y = rng.range(currentBackgroundY, currentBackgroundY + Globals::screenHeight);
    Spike spike = {{x, y, 16.0f, 16.0f}, 8.0f, side ? 1 : 0, true};
    spikeArr.push_back(spike);
}

void Hazards::drawSpikes(){
    for(const Spike& spike : spikeArr){
         if(spike.wallSpike) {
            if(spike.rightSide){
                Vector2 v1 = {spike.rect.x - 16.0f, spike.rect.y + 8.0f};
                Vector2 v2 = {spike.rect.x, spike.rect.y};
                Vector2 v3 = {spike.rect.x, spike.rect.y + 16.0f};
                DrawTriangle(v1, v3, v2, YELLOW);
                DrawCircleLines(spike.rect.x, spike.rect.y + 8.0f, spike.hitboxRadius, BLUE);
            }
            else{
                Vector2 v1 = {spike.rect.x + 16.0f, spike.rect.y + 8.0f};
                Vector2 v2 = {spike.rect.x, spike.rect.y};
                Vector2 v3 = {spike.rect.x, spike.rect.y + 16.0f};
                DrawTriangle(v1, v2, v3, YELLOW);
                DrawCircleLines(spike.rect.x, spike.rect.y + 8.0f, spike.hitboxRadius, BLUE);
            }
         }
         else{
            Vector2 v1 = {spike.rect.x + 8.0f, spike.rect.y - (16.0f)};
            Vector2 v2 = {spike.rect.x, spike.rect.y};
            Vector2 v3 = {spike.rect.x + 16.0f, spike.rect.y};
            DrawTriangle(v1, v2, v3, YELLOW);
            DrawCircleLines(spike.rect.x + 8.0f, spike.rect.y, spike.hitboxRadius, BLUE);
         }
    }
}