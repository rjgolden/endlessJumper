#include <cmath>
#include "particles.hpp"
#include "globals.hpp"
#include "floor.hpp"

Particles::Particles(){
     constexpr std::array<const char*, goldTextureCount> goldTexturePaths = {{
        "src/resources/goldNugget.png",
    }};

     for (std::size_t i = 0; i < goldTextureCount; i++) {
        goldTextures[i] = LoadTexture(goldTexturePaths[i]);
    }
}

Particles::~Particles(){
     for (Texture2D& texture : goldTextures) {
        if (texture.id != 0) UnloadTexture(texture);
    }
}

void Particles::explodeNuggets(Vector2 position, Color tint, int textureIndex) {
    for (int i{0}; i < nuggetDropCount; i++) {
        for (Particle& particle : particlesArr) {
            if (particle.life <= 0.0f) {
                particle = {position,                                          // position
                           {static_cast<float>(GetRandomValue(-100,100)),       
                            static_cast<float>(GetRandomValue(-100,100))},     // velocity
                           tint,                                               // tint
                           1.0f,                                               // life 
                           static_cast<float>(GetRandomValue(0, 360)),         // rotation
                           static_cast<float>(GetRandomValue(1,2)),            // scale
                           10.0f,                                              // radius
                           textureIndex};                                      // textrue Index
                                                                               // rest 0 initialized
                particle.previousY = particle.position.y;
                break;
            }
        }
    }
}

void Particles::resetParticles(){
    for(Particle& particle : particlesArr) {
        particle.life = 0.0f;
    }
}

void Particles::drawParticles(Floor& floor) {
    float deltaTime = GetFrameTime();
    for (Particle& particle : particlesArr) {
        if (particle.life > 0.0f) {

            Texture2D& texture = goldTextures[particle.textureIndex];
            float halfWidth = texture.width/2;
            float halfHeight = texture.height/2;
            particle.velocity.y += gravity * deltaTime;
            particle.position.x += particle.velocity.x * deltaTime; 
            particle.position.y += particle.velocity.y * deltaTime;
            particle.rotation += particle.velocity.x * deltaTime;

            
            if(particle.velocity.x > 0.0f) particle.velocity.x -= 0.5f;
            if(particle.velocity.x < 0.0f) particle.velocity.x += 0.5f;
    
            if(particle.position.y >= Globals::floorY - (halfHeight * particle.scale)) {
                particle.position.y = Globals::floorY - (halfHeight * particle.scale); 
            }

            if (particle.position.x <= Globals::leftEdge + halfWidth)
            {
                particle.position.x = Globals::leftEdge + halfWidth;
                particle.velocity.x = 0.0f;
            }

            if (particle.position.x >= Globals::rightEdge - halfWidth)
            {
                particle.position.x = Globals::rightEdge - halfWidth;
                particle.velocity.x = 0.0f;

            }
            
            for (Platform& platform : floor.platforms.platformArr) {

                if(platform.falsePlatform) continue;

                float platformTop = platform.rect.y;
                float particleBottom = particle.position.y + halfHeight;
                float previousParticleBottom = particle.previousY + halfHeight;

                bool horizontalCollision = (particle.position.x + halfHeight > platform.rect.x) && (particle.position.x  - halfWidth < platform.rect.x + platform.rect.width);
                bool crossedPlatform = (previousParticleBottom <= platformTop) && (particleBottom >= platformTop);
                bool falling = particle.velocity.y > 0.0f;

                if (horizontalCollision && crossedPlatform && falling && particle.life > 0.0f) {   
                    particle.position.y = platformTop - halfHeight;
                    particle.velocity.y = 0.0f;
                }
            }

            particle.previousY = particle.position.y;
            particle.source = {0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height)};
            particle.dest = {particle.position.x, particle.position.y, texture.width * particle.scale, texture.height * particle.scale};
            particle.origin = {halfWidth * particle.scale, halfHeight * particle.scale};
            DrawTexturePro(texture, particle.source, particle.dest, particle.origin, particle.rotation, particle.tint);

            // Collision hitbox (not rotated)
            DrawRectangleLines(particle.dest.x, particle.dest.y, texture.width * particle.scale, texture.height * particle.scale, RED);
            // Collectible hitbox 
            DrawCircleLines(particle.dest.x, particle.dest.y, particle.radius*particle.scale, YELLOW);

        }
    }
}