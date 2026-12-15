#include "particles.hpp"
#include "globals.hpp"
#include "assets.hpp"

Particles::Particles(){}
Particles::~Particles(){}

void Particles::explodeNuggets(Vector2 position, Color tint, int textureIndex, int amount) {
    for (int i{0}; i < amount; i++) {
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

void Particles::clearParticles(){
    for(Particle& particle : particlesArr) {
        particle.life = 0.0f;
    }
}

void Particles::updateParticles(Platforms& platforms, float deltaTime) {
    for (Particle& particle : particlesArr) {
        if (particle.life > 0.0f) {

            Texture2D& texture = Assets::goldNuggetTextures[particle.textureIndex];
            float halfWidth = texture.width/2;
            float halfHeight = texture.height/2;
            float decay = std::exp(-1.5f * deltaTime);
            particle.previousY = particle.position.y;
            particle.velocity.y += gravity * deltaTime;
            particle.position.x += particle.velocity.x * deltaTime; 
            particle.position.y += particle.velocity.y * deltaTime;
            particle.rotation += particle.velocity.x * deltaTime;
    
            if(particle.position.y >= Globals::floorY - (halfHeight * particle.scale)) {
                particle.velocity.x *= decay;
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
            
            for (Platform& platform : platforms.platformArr) {

                if(platform.falsePlatform) continue;
                if(particle.life <= 0.0f) continue;

                float platformTop = platform.rect.y;
                float particleBottom = particle.position.y + halfHeight;
                float previousParticleBottom = particle.previousY + halfHeight;

                bool horizontalCollision = (particle.position.x + halfWidth > platform.rect.x) && (particle.position.x - halfWidth < platform.rect.x + platform.rect.width);
                bool crossedPlatform = (previousParticleBottom <= platformTop) && (particleBottom >= platformTop);
                bool falling = particle.velocity.y > 0.0f;

                if (horizontalCollision && crossedPlatform && falling) {   
                    particle.position.y = platformTop - halfHeight;
                    particle.velocity.x *= decay;
                    particle.velocity.y = 0.0f;
                }
            }
        }
    }
}

void Particles::drawParticles() {
    for (Particle& particle : particlesArr) {
        if (particle.life <= 0.0f) continue;
        Texture2D& texture = Assets::goldNuggetTextures[particle.textureIndex];
        float halfWidth = texture.width / 2.0f;
        float halfHeight = texture.height / 2.0f;

        Rectangle source = {0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height)};
        Rectangle dest = {particle.position.x, particle.position.y, texture.width * particle.scale, texture.height * particle.scale};
        Vector2 origin = {halfWidth * particle.scale, halfHeight * particle.scale};
        
        DrawTexturePro(texture, source, dest, origin, particle.rotation, particle.tint);
        if(debug){
            // Collision hitbox (not rotated)
            DrawRectangleLines(particle.position.x, particle.position.y, texture.width * particle.scale, texture.height * particle.scale, RED);
            // Collectible hitbox 
            DrawCircleLines(particle.position.x, particle.position.y, particle.radius*particle.scale, YELLOW);
        }
    }
}