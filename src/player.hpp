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
        void reset();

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
        const float width{32.0f}; 
        const float height{32.0f};
        
        // public posision/velocity for ease of access
        Vector2 position{Globals::startingPosition}; // center of player (not sprite top-left)
        Vector2 velocity{};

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
        const float gravity{0.5f};
        const float groundAcceleration{0.7f};
        const float groundFriction{0.75f};
        const float wallRiseFriction{1.00f};
        const float wallFallFriction{0.70f};
        const float movementPressDelay{5.0f / Globals::referenceFPS}; // 5 frames/sec
        const float maxJumpHoldTime{14.0f / Globals::referenceFPS}; // 14 frames/sec
        const float jumpHoldForce{0.6f};

        // bullets
        std::vector<Projectile> bullets;
        float bulletRotation{};
        float fireRate{4.0f};
        float shootTimer{};
        float angleStrength{0.5f};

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
