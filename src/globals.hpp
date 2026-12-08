#pragma once

namespace Globals {  
    constexpr int screenWidth{640};
    constexpr int screenHeight{360};
    constexpr int halfScreenWidth{320};
    constexpr int halfScreenHeight{180};
    constexpr int screensPerFloor{5};
    
    constexpr int referenceFPS{60};

    constexpr int floorHeight{20};
    constexpr int floorY{screenHeight - floorHeight};
    constexpr int leftEdge{96}; 
    constexpr int rightEdge{screenWidth - leftEdge}; 
    constexpr int edgeWidth{leftEdge};
    constexpr int middleWidth{rightEdge - leftEdge};  
    constexpr int ceilingHeight{-(screenHeight*screensPerFloor)};

    constexpr int platformCount{(screensPerFloor*4) + 1};
    constexpr int collectibleCount{5};
    constexpr int enemyCount{1};

    constexpr Vector2 startingPosition{static_cast<float>(screenWidth/2.0f), static_cast<float>(floorY-32.0f)};
};

struct Projectile { 
    Vector2 position;
    Vector2 direction;
    Vector2 velocity{};
    float rotation{};
    float radius{10.0f};
    float knockbackStrength{300.0f};
    float damage{10.0f};
    float gravity{30.0f};
    float shotSpeed{300.0f};
    bool remove{false};
};