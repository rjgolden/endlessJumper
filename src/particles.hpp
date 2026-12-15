#pragma once
#include <array>
#include "raylib.h"

#include "platforms.hpp"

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
};

class Particles {

    public:

        Particles();
        ~Particles();

        void updateParticles(Platforms& platform, float deltaTime);
        void drawParticles();
        void clearParticles();
        void explodeNuggets(Vector2 position, Color tint, int textureIndex, int amount);

        std::array<Particle, 1000> particlesArr;
        bool debug{};

    private:
    
        float gravity{300.0f};
        int nuggetDropCount{10};
        static constexpr int goldTextureCount{1};
        
};