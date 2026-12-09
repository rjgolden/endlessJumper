#pragma once
#include <vector>
#include "raylib.h"

struct Platform {
    Rectangle rect{};
    bool onPlatform{};
    bool falsePlatform{};
};

class Platforms {

    public: 
    
        Platforms();
        ~Platforms();
        void generatePlatforms();
        void drawPlatforms();
        
        Rectangle generatePlatform(const Rectangle& previous);
        std::vector<Platform> platformArr;

    private:

        float horizantleSpacing{40.0f};
        float platformHeight{16.0f};
        Color platformColor{};

};
