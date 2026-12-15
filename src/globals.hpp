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

    constexpr int collectibleCount{5};
    constexpr int flyerCount{25};
    constexpr int walkerCount{25};
    constexpr int enemyCount{flyerCount+walkerCount};

    constexpr Vector2 startingPosition{static_cast<float>(screenWidth/2.0f), static_cast<float>(floorY-32.0f)};
};