#include <algorithm>

#include "platforms.hpp"
#include "globals.hpp"

Platforms::Platforms(){}
Platforms::~Platforms(){}

void Platforms::generatePlatforms() {
    platformArr.clear();
    platformArr.push_back({
        static_cast<float>(GetRandomValue(Globals::leftEdge + 32, Globals::rightEdge - 110)),
        static_cast<float>(GetRandomValue(175, 200)),
        static_cast<float>(GetRandomValue(90, 100)),
        platformHeight,
        false,
        false
    });

    Rectangle previous = platformArr.back().rect;
    while (previous.y > Globals::ceilingHeight + horizantleSpacing) {
        Rectangle next = generatePlatform(previous);
        platformArr.push_back({next,false,false});
        previous = next;
    }
}

Rectangle Platforms::generatePlatform(const Rectangle& previous) {
    float x = GetRandomValue(Globals::leftEdge + 16, Globals::rightEdge - 132);
    float y = previous.y - GetRandomValue(90, 100);
    float width = GetRandomValue(90, 100);
    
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
