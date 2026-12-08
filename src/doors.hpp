#pragma once 
#include <array>
#include <raylib.h>

struct Door {
    Rectangle hitbox;
    Color color{};
};

class Doors {
    
    public: 
    
        Doors();
        void resetDoors();
        void drawDoors();
    
        std::array<Door, 2> doorArr;

};