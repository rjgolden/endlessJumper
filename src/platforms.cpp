#include <algorithm>

#include "platforms.hpp"
#include "globals.hpp"

Platforms::Platforms(){}
Platforms::~Platforms(){}

void Platforms::generatePlatforms(Rng &rng) {
    platformArr.clear();
    platformArr.push_back({
        Globals::leftEdge + 32.0f,
        200.0f,  // starting y value
        Globals::middleWidth - 64.0f, // starting width
        platformHeight,
        false,
        false
    });

    Rectangle previous = platformArr.back().rect;
    while (previous.y > Globals::ceilingHeight + horizantleSpacing) {
        Rectangle next = generatePlatform(previous, rng);
        platformArr.push_back({next,false,false});
        previous = next;
    }
}

Rectangle Platforms::generatePlatform(const Rectangle& previous, Rng& rng) {
    float x = rng.range(Globals::leftEdge + 64.0f, Globals::rightEdge - 128.0f);
    float y = previous.y - (rng.range(90.0f, 100.0f));
    float width = rng.range(80.0f, 100.0f);
    
    // Keep horizontal distance from the previous platform
    if (std::abs(x - previous.x) < horizantleSpacing) x = previous.x + (x >= previous.x ? horizantleSpacing : -horizantleSpacing);
    x = std::clamp(x, Globals::leftEdge + 64.0f, Globals::rightEdge - 128.0f);

    return {x, y, width, platformHeight};
}

void Platforms::drawPlatforms(){
    for (Platform& platform : platformArr) {
        //if(platform.falsePlatform) platformColor = WHITE;
        DrawRectangleLinesEx(platform.rect, 2.0f, platform.onPlatform ? RED : GRAY);
    }
}
