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
        ~Doors();
        void generateDoors();
        void drawDoors();
    
        std::array<Door, 2> doorArr;

};