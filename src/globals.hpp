#pragma once

namespace Globals {  
    // screen stuff
    inline constexpr int screenWidth{640};
    inline constexpr int screenHeight{360};
    inline constexpr int halfScreenWidth{320};
    inline constexpr int halfScreenHeight{180};

    // game stuff
    inline constexpr int screensPerFloor{5};
    inline constexpr int referenceFPS{60};
    inline constexpr int floorHeight{20};
    inline constexpr int floorY{screenHeight - floorHeight};
    inline constexpr int leftEdge{96}; 
    inline constexpr int rightEdge{screenWidth - leftEdge}; 
    inline constexpr int edgeWidth{leftEdge};
    inline constexpr int middleWidth{rightEdge - leftEdge};  
    inline constexpr int ceilingHeight{-(screenHeight*screensPerFloor)};

    // entity counts
    inline constexpr int collectibleCount{5};
    inline constexpr int flyerCount{10};
    inline constexpr int walkerCount{10};
    inline constexpr int shooterCount{10};
    inline constexpr int enemyCount{flyerCount+walkerCount+shooterCount};

    // player
    inline constexpr Vector2 startingPosition{static_cast<float>(screenWidth/2.0f), static_cast<float>(floorY-32.0f)};
};