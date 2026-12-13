#pragma once
#include <vector>
#include <raylib.h>

#include "animationConsts.hpp"
#include "globals.hpp"
#include "platforms.hpp"
#include "projectile.hpp"
#include "animator.hpp"

class Player {

    public:

        Player();
        ~Player();

        // update logic
        void update(std::vector<Platform>& platforms, float deltaTime); 
        void updateMovement(float deltaTime);
        void updateMovementDebug(float deltaTime);
        void checkCollisions(std::vector<Platform>& platforms);
        void shootBullets(float deltaTime);
        bool takeDamage(int amount, Vector2 from);

        // draw/animate
        void drawPlayer();
        void drawBullets();
        void updateAnimationState();
        void setAnimationState(playerState newState);

        // input
        void getShootingInputKeyboard();
        void getShootingInputController();
        void getMovementInputKeyboard();
        void getMovementInputController();

        Rectangle getHitbox() const; 
        std::vector<Projectile>& getBullets();

        // width/height for both collisions and textures (currently)
        static constexpr float width{32.0f}; 
        static constexpr float height{32.0f};
        
        // public posision/velocity for ease of access
        Vector2 position{Globals::startingPosition}; // center of player (not sprite top-left)
        Vector2 velocity{};

        int health{100};

        // public flags
        bool firedThisFrame{};
        bool movingLeft{};
        bool movingRight{};
        bool debugMovement{};
        bool touchingDoor{};
        bool inDoorArea{};
        bool resetGame{};

    private:

        // movement values
        float maxHorizontalVelocity{7.5f};
        float maxDownVelocity{10.0f};
        float leftHoldTime{};
        float rightHoldTime{};
        float jumpHoldTime{};
        float previousY{};
        float airFriction{0.85f};
        float airAcceleration{0.6f};
        Vector2 knockbackVelocity{};
        static constexpr float gravity{0.5f};
        static constexpr float groundAcceleration{0.7f};
        static constexpr float groundFriction{0.75f};
        static constexpr float wallRiseFriction{1.00f};
        static constexpr float wallFallFriction{0.70f};
        static constexpr float movementPressDelay{5.0f / Globals::referenceFPS}; // 5 frames/sec
        static constexpr float maxJumpHoldTime{14.0f / Globals::referenceFPS}; // 14 frames/sec
        static constexpr float jumpHoldForce{0.6f};

        // bullets
        std::vector<Projectile> bullets;
        float bulletRotation{};
        float fireRate{4.0f};
        float shootTimer{};
        float angleStrength{0.5f};

        // health stuff
        int maxHealth{3};
        float invincibleTimer{};
        bool hurtThisFrame{};

        // shooting flags
        bool shootingLeft{};
        bool shootingRight{};
        bool shootingUp{};
        bool shootingDown{};
        bool shootingNE{};
        bool shootingSE{};
        bool shootingSW{};
        bool shootingNW{};

        // jump flags
        bool jumpRequested{};
        bool canExtendJump{};
        bool isInAir{};
        bool isOnGround{};
        bool jumpPressed{};
        bool jumpButtonHeld{};
        bool jumpReleased{};
        bool isWallJumping{};
        
        // direction flags
        bool lastDirection{}; // false = left, true = right
        bool movingDown{};
        bool movingUp{};
        bool isSlidingLeft{};
        bool isSlidingRight{};
        bool leftWallJumped{true};
        bool rightWallJumped{true};

        Animator playerAnimator{};
        playerState currentState{playerState::IDLE_RIGHT};
};
