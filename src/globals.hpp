#pragma once

namespace Globals {  
    constexpr int screenWidth{640};
    constexpr int screenHeight{360};
    constexpr int halfScreenWidth{320};
    constexpr int halfScreenHeight{180};
    constexpr int platformCount{40};
    constexpr int collectibleCount{5};
    constexpr int enemyCount{1};
    constexpr float referenceFPS{60.0f};
    constexpr float floorHeight{20.0f};
    constexpr float floorY{screenHeight - floorHeight};
    constexpr float leftEdge{96.0f};
    constexpr float rightEdge{544.0f};
    constexpr float edgeWidth{leftEdge};
    constexpr float middleWidth{rightEdge - leftEdge};  
    constexpr float ceilingHeight{-3600.0f};
    constexpr Vector2 startingPosition{screenWidth/2, floorY-32.0f};
    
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
    };
};
