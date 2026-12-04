#include <cmath>
#include "particles.hpp"
#include "globals.hpp"
#include "floor.hpp"

Particles::Particles(){
    particleTextures[0] = (LoadTexture("src/resources/goldNugget.png"));
    //particleTextures[1] = (LoadTexture("src/resources/blood2.png"));
    //particleTextures[2] = (LoadTexture("src/resources/blood3.png"));
}

Particles::~Particles(){
    UnloadTexture(particleTextures[0]);
    //UnloadTexture(particleTextures[1]);
    //UnloadTexture(particleTextures[2]);
}

void Particles::explodeNuggets(Vector2 pos, Color tint, int textureIndex) {
    for (int i{0}; i < 10; i++) {
        for (Particle& particle : particlesArr) {
            if (particle.life <= 0.0f) {
                particle = {pos, {static_cast<float>(GetRandomValue(-100,100)), static_cast<float>(GetRandomValue(-100,100))}, tint, 1.0f, static_cast<float>(GetRandomValue(0, 360)), static_cast<float>(GetRandomValue(1,2)), textureIndex};
                particle.previousY = particle.pos.y;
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

            Texture2D& texture = particleTextures[particle.textureIndex];
            float halfWidth = texture.width/2;
            float halfHeight = texture.height/2;
            particle.vel.y += gravity * deltaTime;
            particle.pos.x += particle.vel.x * deltaTime;
            particle.pos.y += particle.vel.y * deltaTime;
            particle.rotation += particle.vel.x * deltaTime;

            if(particle.vel.x > 0.0f) particle.vel.x -= 0.5f;
            if(particle.vel.x < 0.0f) particle.vel.x += 0.5f;
    
            if(particle.pos.y >= Globals::floorY) {
                particle.pos.y = Globals::floorY; 
                //particle.life -= deltaTime / 5.0f;
                //particle.tint.a = std::max(0.0f, particle.tint.a - 51.0f * deltaTime);
            }

            if (particle.pos.x - halfWidth <= Globals::leftEdge)
            {
                particle.pos.x = Globals::leftEdge +  halfWidth;
                particle.vel.x = 0.0f;
            }

            if (particle.pos.x + halfWidth >= Globals::rightEdge)
            {
                particle.pos.x = Globals::rightEdge - halfWidth;
                particle.vel.x = 0.0f;

            }
            
            for (Platform& platform : floor.platforms.platformArr) {

                if(platform.falsePlatform) continue;

                float platformTop = platform.rect.y;
                float particleBottom = particle.pos.y + halfHeight;
                float previousParticleBottom = particle.previousY + halfHeight;

                bool horizontalCollision = (particle.pos.x + halfHeight > platform.rect.x) && (particle.pos.x  - halfWidth < platform.rect.x + platform.rect.width);
                bool crossedPlatform = (previousParticleBottom <= platformTop) && (particleBottom >= platformTop);
                bool falling = particle.vel.y > 0.0f;

                if (horizontalCollision && crossedPlatform && falling && particle.life > 0.0f) {   
                    particle.pos.y = platformTop - halfHeight;
                    particle.vel.y = 0.0f;
                    //particle.life -= deltaTime / 5.0f;
                    //particle.tint.a = std::max(0.0f, particle.tint.a - 51.0f * deltaTime);
                }
            }

            particle.previousY = particle.pos.y;
            particle.source = {0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height)};
            particle.dest = {particle.pos.x, particle.pos.y, texture.width * particle.scale, texture.height * particle.scale};
            particle.origin = {texture.width * particle.scale * 0.5f, texture.height * particle.scale * 0.5f};
            DrawTexturePro(texture, particle.source, particle.dest, particle.origin, particle.rotation, particle.tint);
            DrawCircleLines(particle.dest.x, particle.dest.y, particle.radius*particle.scale, YELLOW);

        }
    }
}