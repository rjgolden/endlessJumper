#pragma once
#include <array>
#include "raylib.h"
#include "globals.hpp"
#include "animator.hpp"

enum class enemyState {IDLE, CHASE, DEAD, COUNT};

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
        void update(Vector2 &playerPosition);
        void resetEnemies();
        void chasePlayer(Vector2 &playerPosition);
        void drawEnemies();
        void drawHealthBars(Enemy& enemy);
        
        Rectangle generateEnemies(const Rectangle& previous);
        std::array<Enemy, Globals::enemyCount> enemyArr{};

        static constexpr std::size_t animtationCount = static_cast<std::size_t>(enemyState::COUNT);

        void updateAnimationState();
        void setAnimationState(enemyState newState, Enemy& enemy);
        std::array<Texture2D, animtationCount> m_textures{};
        std::array<AnimationClip, animtationCount> m_animations{};
};
