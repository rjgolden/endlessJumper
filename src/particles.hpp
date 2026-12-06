#pragma once
#include "raylib.h"
#include <array>

class Floor;
class Platform;
class Platforms;

struct Particle { 
    Vector2 position{}; 
    Vector2 velocity{}; 
    Color tint{};
    float life{}; 
    float rotation{}; 
    float scale{}; 
    float radius{};
    int textureIndex{}; 
    float previousY{};
    Rectangle source{};
    Rectangle dest{};
    Vector2 origin{};
};

class Particles {

    public:

        Particles();
        ~Particles();

        void drawParticles(Floor& floor);
        void resetParticles();
        void explodeNuggets(Vector2 position, Color tint, int textureIndex);

        std::array<Texture2D, 1> goldTextures;
        std::array<Particle, 1000> particlesArr;

    private:
    
        float gravity = 300.0f;
        int nuggetDropCount = 10;
        static constexpr int goldTextureCount = 1;

};