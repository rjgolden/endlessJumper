#pragma once
#include <array>
#include <vector>
#include <raylib.h>

#include "assets.hpp"
#include "globals.hpp"
#include "animator.hpp"
#include "platforms.hpp"
#include "rng.hpp"

struct Enemy {
    Vector2 position{};
    Vector2 velocity{75.0f, 75.0f};
    Vector2 knockbackVelocity{};
    Rectangle healthBarRect{};
    enemyState currentState{enemyState::CHASE}; 
    float radius{16.0f};
    float attackRadius{270.0f};
    float maxHealth{20.0f};
    float currentHealth{};
    Animator animator;
};

class Enemies {

    public: 
    
        Enemies();
        ~Enemies();
        void update(Vector2 &playerPosition, float deltaTime);
        void generateEnemies(const std::vector<Platform>& platforms, Rng& rng);
        void chasePlayer(Vector2 &playerPosition, float deltaTime);
        void drawEnemies();
        void drawHealthBars(Enemy& enemy);
        
        std::array<Enemy, Globals::enemyCount> enemyArr{};

        void updateAnimationState();
        void setAnimationState(enemyState newState, Enemy& enemy);
};
