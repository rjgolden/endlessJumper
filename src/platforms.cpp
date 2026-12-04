#include <algorithm> 
#include "platforms.hpp"

Platforms::Platforms() {
    resetPlatforms();
}

void Platforms::resetPlatforms() {

    platformArr[0].rect = {
        static_cast<float>(GetRandomValue(Globals::leftEdge + 32.0f, Globals::rightEdge - 110.0f)),  // x
        static_cast<float>(GetRandomValue(175, 200)),  // y
        static_cast<float>(GetRandomValue(90, 100)),  // w
        platformHeight                                 // h
    };

    for (size_t i{1}; i < platformArr.size(); i++) {
        platformArr[i].rect = generatePlatform(platformArr[i-1].rect);
        platformArr[i].onPlatform = false;
        platformArr[i].falsePlatform = false;
        platformArr[i].goldNuggetsOnPlatform = false;
        //if(GetRandomValue(1, 10) == 1) platformArr[i].falsePlatform = true; // 10% chances
    }

}

Rectangle Platforms::generatePlatform(const Rectangle& previous) {
    float x{static_cast<float>(GetRandomValue(Globals::leftEdge + 16.0f, Globals::rightEdge - 132.0f))};
    float y{previous.y - static_cast<float>(GetRandomValue(90, 100))};
    float width{static_cast<float>(GetRandomValue(90, 100))};
    
    // Keep horizontal distance from the previous platform
    if (std::abs(x - previous.x) < horizantleSpacing) {
        x = previous.x + (x >= previous.x ? horizantleSpacing : -horizantleSpacing);
    }

    x = std::clamp(x, 170.0f, 740.0f);

    return {x, y, width, platformHeight};
}

void Platforms::drawPlatforms(){
    for (auto& platform : platformArr) {
        if(platform.falsePlatform) platformColor = WHITE;
        else if(platform.goldNuggetsOnPlatform || platform.onPlatform) platformColor = RED;
        else platformColor = GRAY;
        DrawRectangleLinesEx(platform.rect, 2.0f, platformColor);
    }
}
