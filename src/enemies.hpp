#pragma once
#include <vector>
#include <raylib.h>
#include <raymath.h> // has to be included here (after raylib.h) to avoid Vector2 compiler issues 

#include "assets.hpp"
#include "animator.hpp"
#include "platforms.hpp"
#include "projectile.hpp"
#include "gameCamera.hpp"
#include "rng.hpp"

struct Enemy {
    // placement matters for first position and healthBar; rest already initilized or have default value
    Vector2 position{};
    Rectangle healthBarRect{}; 
    enemyType type{};
    float platformLeftEdge{};
    float platformRightEdge{};
    enemyState currentState{};
    float platformCollisionY{};
    // values above this line manually set in generateEnemies()

    // eventually values will be decided based on enemy type; currently have default values
    Animator animator{};
    Animator deathPoofAnimator{};
    Vector2 velocity{75.0f, 75.0f};
    Vector2 knockbackVelocity{};
    Vector2 widthHeight{16.0f, 16.0f};
    float radius{8.0f};
    float attackRadius{270.0f};
    float maxHealth{20.0f};
    float currentHealth{maxHealth};
    float direction{1.0f};
    float hitFlash{};
    float shootTimer{};
    float fireRate{1.0f};
    bool firedThisFrame{false};
    int platformIndex{-1};
};

class Enemies {

    public: 
    
        Enemies();
        ~Enemies();
        void update(Vector2 &playerPosition, float deltaTime);
        void generateEnemies(const std::vector<Platform>& platforms, Rng& rng);
        void drawEnemies();
        void drawEnemyBullets();
        std::vector<Enemy>& getEnemyArr();
        std::vector<Projectile>& getEnemyBullets();
        bool debug{false};

    private:

        std::vector<Enemy> enemyArr{};
        std::vector<Projectile> enemyBullets{};
        void shootEnemyBullets(Vector2 &target, Enemy &enemy, float deltaTime);
        void updateEnemyBulletPositions(float deltaTime);
        void generateFlyer(Rng& rng, int currentBackgroundY);
        void generateWalker(const std::vector<Platform>& platforms, Rng& rng, int currentBackgroundY);
        void generateShooter(const std::vector<Platform>& platforms, Rng& rng, int currentBackgroundY);
        void updateFlyer(Vector2 &playerPosition, Enemy &enemy, float deltaTime);
        void updateWalker(Enemy &enemy, float deltaTime);
        void udpateShooter(Vector2 &playerPosition, Enemy &enemy, float deltaTime);
        void resolveEnemyCollisions(size_t i);

        void drawHealthBars(Enemy& enemy);
        void updateAnimationState(float deltaTime);
        void setAnimationState(enemyState newState, Enemy& enemy);
};