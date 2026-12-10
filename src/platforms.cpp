#include <algorithm>

#include "platforms.hpp"
#include "globals.hpp"

Platforms::Platforms(){}
Platforms::~Platforms(){}

void Platforms::generatePlatforms(Rng &rng) {
    platformArr.clear();
    platformArr.push_back({
        static_cast<float>(rng.range(Globals::leftEdge + 32, Globals::rightEdge - 110)),
        rng.range(175.0f, 200.0f),
        rng.range(90.0f, 100.0f),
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
    float x = rng.range(Globals::leftEdge + 16, Globals::rightEdge - 132);
    float y = previous.y - (rng.range(90, 100));
    float width = rng.range(90, 100);
    
    // Keep horizontal distance from the previous platform
    if (std::abs(x - previous.x) < horizantleSpacing) x = previous.x + (x >= previous.x ? horizantleSpacing : -horizantleSpacing);
    x = std::clamp(x, 170.0f, 740.0f);

    return {x, y, width, platformHeight};
}

void Platforms::drawPlatforms(){
    for (auto& platform : platformArr) {
        if(platform.falsePlatform) platformColor = WHITE;
        DrawRectangleLinesEx(platform.rect, 2.0f, platform.onPlatform ? RED : GRAY);
    }
}
