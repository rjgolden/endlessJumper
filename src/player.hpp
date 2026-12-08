#pragma once
#include <vector>
#include <raylib.h>

#include "animationConsts.hpp"
#include "globals.hpp"

class Floor;
class GameCamera;
class SoundSystem;

class Player {

    public:

        Player();
        ~Player();

        void update(Floor& floor, GameCamera& gameCamera, float deltaTime);
        void updateMovement(float deltaTime);
        void updateMovementDebug(float deltaTime);
        void checkCollisions(Floor& floor, GameCamera& gameCamera);
        void shootBullets(float deltaTime);
        void checkBulletCollisions(Floor& floor, GameCamera& gameCamera);

        void drawPlayer();
        void drawBullets();
        void updateAnimationState();
        void setAnimationState(playerState newState);

        void getShootingInputKeyboard();
        void getShootingInputController();
        void getMovementInputKeyboard();
        void getMovementInputController();
        
        Vector2 position{Globals::startingPosition}; // center of player (not sprite top-left)
        Vector2 velocity{};

        bool debugMovement{false};
        bool inDoorArea{};

    private:

        float width{32.0f};
        float height{32.0f};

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
        const float maxJumpHoldTime{14.0f / Globals::referenceFPS};
        const float jumpHoldForce{0.6f};
        
        std::vector<Projectile> bullets;
        std::vector<Rectangle> bulletRects;
        float bulletRotation{};
        float fireRate{4.0f};
        float shootTimer{};
        float angleStrength{0.5f};
        
        bool shootingLeft{};
        bool shootingRight{};
        bool shootingUp{};
        bool shootingDown{};
        bool shootingNE{};
        bool shootingSE{};
        bool shootingSW{};
        bool shootingNW{};

        bool jumpRequested{};
        bool canExtendJump{};
        bool isInAir{};
        bool isOnGround{};
        bool jumpPressed{};
        bool jumpButtonHeld{};
        bool jumpReleased{};
        bool isWallJumping{};
        
        bool lastDirection{}; // false = left, true = right
        bool touchingDoor{};
        bool movingLeft{};
        bool movingRight{};
        bool movingDown{};
        bool movingUp{};
        bool isSlidingLeft{};
        bool isSlidingRight{};
        bool leftWallJumped{true};
        bool rightWallJumped{true};

        playerState currentState{playerState::IDLE_RIGHT};
};
