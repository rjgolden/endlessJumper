#include <algorithm>
#include <cmath>

#include "player.hpp"
#include "raymath.h"
#include "collectibles.hpp"
#include "platforms.hpp"
#include "assets.hpp"

Player::Player(){}
Player::~Player(){}

// calls all update functions
void Player::update(std::vector<Platform>& platforms, float deltaTime) {
    resetGame = false;
    if(debugMovement) {
        updateMovementDebug(deltaTime);
    }   
    else{
        updateMovement(deltaTime);
        checkCollisions(platforms);
    }
    
    getShootingInputKeyboard();
    if (IsGamepadAvailable(0)) getShootingInputController();

    shootBullets(deltaTime);
    updateAnimationState(); 
    playerAnimator.update(deltaTime);
}

// update stuff
void Player::updateMovementDebug(float deltaTime){
    getMovementInputKeyboard();
    if(movingLeft) position.x -= 500.0f * deltaTime;
    if(movingRight) position.x += 500.0 * deltaTime;
    if(movingUp) position.y -= 500.0f * deltaTime;
    if(movingDown) position.y += 500.0f * deltaTime;
}

void Player::updateMovement(float deltaTime){

    if(invincibleTimer > 0.0f) invincibleTimer -= deltaTime;
    const float frameScale = deltaTime * Globals::referenceFPS;
    Vector2 appliedForces = {0.0f, gravity};

    // ================== //
    // INPUT              //
    // ================== //
    
    getMovementInputKeyboard();
    if(IsGamepadAvailable(0)) getMovementInputController();
    
    // ================== //
    // L+R KEY HOLD TIMES //
    // ================== //

    if (movingRight) {rightHoldTime += deltaTime; lastDirection = true;}
    else rightHoldTime = 0.0f;

    if (movingLeft) {leftHoldTime += deltaTime; lastDirection = false;}
    else leftHoldTime = 0.0f;

    // ================== //
    // JUMP INPUT         //
    // ================== // 

    if (jumpPressed)
    {
        if (isOnGround || isSlidingLeft || isSlidingRight)
        {
            canExtendJump = true;
            jumpHoldTime = 0.0f;
            jumpRequested = true;
        }
    }

    if (canExtendJump && jumpButtonHeld) jumpHoldTime += deltaTime;
    if (jumpReleased) canExtendJump = false;
    
    // ================== //
    // INITIAL JUMP       //
    // ================== //

    if (jumpRequested)
    {
        // Ground jump
        if (!isInAir && !isSlidingLeft && !isSlidingRight) velocity.y = -6.0f;
          
        // Double Jump
        //if (isInAir && !isGlidingLeft && !isGlidingRight && ) velocity.y = -6.0f;

        // Left wall jump
        else if (isSlidingLeft  && leftWallJumped)
        {
            velocity.y = -16.0f;
            velocity.x += 12.0f;

            leftWallJumped = false;
            rightWallJumped = true;
            isWallJumping = true;
            
            airFriction = 0.99f;
        }

        // Right wall jump
        else if (isSlidingRight && rightWallJumped)
        {
            velocity.y = -16.0f;
            velocity.x -= 12.0f;

            rightWallJumped = false;
            leftWallJumped = true;
            isWallJumping = true;
            
            airFriction = 0.99f;
        }

        isInAir = true;
        isOnGround = false;
        jumpRequested = false;

    }

    // ================== //
    // DNYMC JUMP HEIGHT  //
    // ================== //

    if (canExtendJump && (jumpHoldTime <maxJumpHoldTime) && isInAir && (velocity.y < 0.0f) && !isWallJumping)
    {
        appliedForces.y -= jumpHoldForce;
    }

    // ================== //
    // GROUND CONTROL     //
    // ================== //

    if (movingRight && (rightHoldTime > movementPressDelay) && !isSlidingRight && isOnGround)
    {
        appliedForces.x += groundAcceleration;
        isSlidingLeft = false;
    }

    if (movingLeft && (leftHoldTime > movementPressDelay) && !isSlidingLeft && isOnGround)
    {
        appliedForces.x -= groundAcceleration;
        isSlidingRight = false;
    }

    // ================== //
    // AIR CONTROL        //
    // ================== //

    if (movingRight && (rightHoldTime > movementPressDelay) && !isSlidingRight && !isOnGround)
    {
        if(isWallJumping) appliedForces.x += airAcceleration - airFriction;
        appliedForces.x += airAcceleration;
        isSlidingLeft = false;
    }

    if (movingLeft && (leftHoldTime > movementPressDelay) && !isSlidingLeft && !isOnGround)
    {   
        if(isWallJumping) appliedForces.x -= airAcceleration - airFriction;
        appliedForces.x -= airAcceleration;
        isSlidingRight = false;
    }

    // ================== //
    // APPLY FORCES       //
    // ================== //

    // applied forces twice; similar to meatboy physics behavior.
    velocity.x += 2.0f * appliedForces.x * frameScale;
    velocity.y += 2.0f * appliedForces.y * frameScale;

    // ================== //
    // FRICTION           //
    // ================== //

    float horizontalFriction = isOnGround ? groundFriction : airFriction;
    float verticalFriction = 1.0f;

    if (isSlidingLeft || isSlidingRight)
    {
        if (velocity.y <= 0.0f)
        {
            verticalFriction = wallRiseFriction;
        }
        else
        {
            verticalFriction = wallFallFriction;
        }
    }

    // pow(friction, frameScale) instead preserves the friction rate over real time.
    const float scaledHorizontalFriction = std::pow(horizontalFriction, frameScale);
    const float scaledVerticalFriction = std::pow(verticalFriction, frameScale);

    velocity.x *= scaledHorizontalFriction;
    velocity.y *= scaledVerticalFriction;

    // ================== //
    // MOVE               //
    // ================== //

    if (appliedForces.x == 0.0f && std::abs(velocity.x) < 1.0f) velocity.x = 0.0f;

    if(velocity.x > maxHorizontalVelocity) velocity.x = maxHorizontalVelocity;
    if(velocity.x < -maxHorizontalVelocity) velocity.x = -maxHorizontalVelocity;
    if(velocity.y > maxDownVelocity) velocity.y = maxDownVelocity;
    if(velocity.y < -maxDownVelocity) velocity.y = -maxDownVelocity;

    previousY = position.y;
    position.x += velocity.x * frameScale;
    position.y += velocity.y * frameScale;
    
    position.x += (knockbackVelocity.x) * deltaTime;
    position.y += (knockbackVelocity.y) * deltaTime;
    float decay = std::exp(-8.0f * deltaTime);
    knockbackVelocity.x *= decay;
    knockbackVelocity.y *= decay; 

}

void Player::checkCollisions(std::vector<Platform>& platforms) {
    // ======================//
    // RESET COLLISION STATE //
    // ======================//

    isOnGround = false;
    isSlidingLeft = false;
    isSlidingRight = false;

    const float halfWidth = width / 2.0f;
    const float halfHeight = height / 2.0f;

    // ================== //
    // PLATFORM COLLISION //
    // ================== //

    for (Platform& platform : platforms) {

        if(platform.falsePlatform) printf("false platform at y=%f\n", platform.rect.y);
        if(platform.falsePlatform) continue;
        if(movingDown) continue;

        float playerBottom = position.y + halfHeight;
        float previousBottom = previousY + halfHeight;
        float platformTop = platform.rect.y;

        static float landingTolerance = 0.1f;
        bool horizontalCollision = (position.x + halfWidth > platform.rect.x) && (position.x - halfWidth < platform.rect.x + platform.rect.width);
        bool crossedPlatform = (previousBottom <= platformTop + landingTolerance) && (playerBottom >= platformTop);
        bool falling = velocity.y > 0.0f;

        if (horizontalCollision && crossedPlatform && falling){
            position.y = platformTop - halfHeight;
            velocity.y = 0.0f;

            isInAir = false;
            isOnGround = true;

            leftWallJumped = true;
            rightWallJumped = true;
            isWallJumping = false;
            platform.onPlatform = true;

            airFriction = 0.85f;
        }
        else{
            if(!isOnGround) platform.onPlatform = false;
        }
    }

    // ================== //
    // FLOOR COLLISION    //
    // ================== //

    if (position.y + halfHeight >= Globals::floorY)
    {
        position.y = Globals::floorY - halfHeight;
        velocity.y = 0.0f;

        isInAir = false;
        isOnGround = true;

        leftWallJumped = true;
        rightWallJumped = true;
        isWallJumping = false;

        canExtendJump = false;
        jumpHoldTime = 0.0f;

        airFriction = 0.85;
    }

    // ================== //
    // LEFT WALL          //
    // ================== //
    
    if (position.x - halfWidth <= Globals::leftEdge && !touchingDoor && !inDoorArea)
    {
        position.x = Globals::leftEdge + halfWidth;
        velocity.x = 0.0f;

        if (!isOnGround) isSlidingLeft = true;
    }

    // ================== //
    // RIGHT WALL         //
    // ================== //

    if (position.x + halfWidth >= Globals::rightEdge)
    {
        position.x = Globals::rightEdge - halfWidth;
        velocity.x = 0.0f;

        if (!isOnGround) isSlidingRight = true;
    }

    // ================== //
    // CEILING            //
    // ================== //

    if (position.y <= Globals::ceilingHeight)
    {
        position.y = Globals::ceilingHeight;
        if (velocity.y < 0.0f) velocity.y = 0.0f;
    }
}

bool Player::takeDamage(int amount, Vector2 from){
    if(invincibleTimer > 0.0f || debugMovement) return false;
    health -= amount;
    invincibleTimer = 1.0f;
    hurtThisFrame = true;
    // Direction away from player
    Vector2 direction = {position.x - from.x, position.y - from.y};
    float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
    if (length > 0.001f) {direction.x /= length; direction.y /= length;} 
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    if(isInAir) {
        knockbackVelocity.x = direction.x * 900.0f;
        knockbackVelocity.y = direction.y * 900.0f;
    }
    else{
        knockbackVelocity.x = direction.x * 300.0f;
        knockbackVelocity.y = direction.y * 300.0f;
    }
    return true;
}

void Player::shootBullets(float deltaTime){

    firedThisFrame = false;
    shootTimer -= deltaTime;
    Vector2 center{position.x, position.y};

    if (shootTimer <= 0.0f) {
        Vector2 direction{0.0f, 0.0f};

        if (shootingUp){
            direction = {0.0f, -1.0f};
        }
        else if (shootingDown){
            direction = {0.0f, 1.0f};
        }
        else if (shootingLeft){
            lastDirection = false;
            direction = {-1.0f, 0.0f};
        }
        else if (shootingRight){
            lastDirection = true;
            direction = {1.0f, 0.0f};
        }
        else if (shootingNE){
            lastDirection = true;
            direction = {1.0f, -1.0f};
        }
        else if (shootingSE){
            lastDirection = true;
            direction = {1.0f, 1.0f};
        }
        else if (shootingSW){
            lastDirection = false;
            direction = {-1.0f, 1.0f};
        }
        else if (shootingNW){
            lastDirection = false;
            direction = {-1.0f, -1.0f};
        }

        if (Vector2Length(direction) > 0.0f) {
            direction.y += (velocity.y / 200.0f) * angleStrength;
            direction = Vector2Normalize(direction);
            bullets.push_back({center, direction, Vector2Scale(direction, 300.0f), bulletRotation});
            shootTimer = 1.0f / fireRate;
            firedThisFrame = true;
        }
    }

    for (Projectile& bullet : bullets) {
        bullet.velocity.y += bullet.gravity * deltaTime;
        bullet.position.x += bullet.velocity.x * deltaTime;
        bullet.position.y += bullet.velocity.y * deltaTime;
        bullet.rotation += 720.0f * deltaTime;          
    }
}

// input
void Player::getMovementInputKeyboard(){
    movingLeft = IsKeyDown(KEY_A);
    movingRight = IsKeyDown(KEY_D);
    movingDown = IsKeyDown(KEY_S);
    movingUp = IsKeyDown(KEY_W);
    jumpPressed = IsKeyPressed(KEY_SPACE);
    jumpButtonHeld = IsKeyDown(KEY_SPACE);
    jumpReleased =  IsKeyReleased(KEY_SPACE);
}

void Player::getMovementInputController(){
    if(!movingLeft) movingLeft = IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT);
    if(!movingRight) movingRight = IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT);
    if(!movingDown) movingDown = IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
    if(!jumpPressed) jumpPressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
    if(!jumpButtonHeld) jumpButtonHeld = IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
    if(!jumpReleased) jumpReleased =  IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);

    // left stick movement
    float axisX = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
    if (std::fabs(axisX) > 0.1f) {
        if(axisX > 0.3f) movingRight = true;
        else if(axisX < -0.3f) movingLeft = true;       
    }
}

void Player::getShootingInputKeyboard() {
    shootingNE = false;
    shootingSE = false; 
    shootingSW = false;
    shootingNW = false;
    shootingUp = false;
    shootingDown = false;
    shootingLeft = false;
    shootingRight = false;
    
    if (IsKeyDown(KEY_UP) && IsKeyDown(KEY_RIGHT)) shootingNE = true; // never
    else if (IsKeyDown(KEY_DOWN) && IsKeyDown(KEY_RIGHT)) shootingSE = true; // eat
    else if (IsKeyDown(KEY_DOWN) && IsKeyDown(KEY_LEFT)) shootingSW = true; // soggy
    else if (IsKeyDown(KEY_UP) && IsKeyDown(KEY_LEFT)) shootingNW = true; // waffles
    else if (IsKeyDown(KEY_UP)) shootingUp = true;
    else if (IsKeyDown(KEY_DOWN)) shootingDown = true;
    else if (IsKeyDown(KEY_LEFT)) shootingLeft = true;
    else if (IsKeyDown(KEY_RIGHT)) shootingRight = true;
}

void Player::getShootingInputController() {
    if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_UP)) shootingUp = true;
    else if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_TRIGGER_2)) shootingDown = true;
    else if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT)) shootingLeft = true;
    else if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) shootingRight = true;
}

// animation & drawing
void Player::updateAnimationState() {
    playerState next = lastDirection ? playerState::IDLE_RIGHT : playerState::IDLE_LEFT;
    if (shootingUp) next = playerState::ATTACK_UP;
    else if (shootingDown) next = playerState::ATTACK_DOWN;
    else if (isSlidingLeft) next = playerState::SLIDE_LEFT;
    else if (isSlidingRight) next = playerState::SLIDE_RIGHT;
    else if ((shootingLeft || shootingNW || shootingSW) && !isSlidingLeft) next = playerState::ATTACK_LEFT;
    else if ((shootingRight || shootingNE || shootingSE) && !isSlidingRight) next = playerState::ATTACK_RIGHT;
    else if (!lastDirection && isInAir && velocity.y >= 0.0f) next = playerState::FALL_LEFT;
    else if (lastDirection && isInAir && velocity.y >= 0.0f) next = playerState::FALL_RIGHT;
    else if(isInAir && velocity.y >= 0.0f)  next = playerState::FALL_RIGHT;
    else if (movingLeft && isInAir) next = playerState::JUMP_LEFT;
    else if (movingRight && isInAir) next = playerState::JUMP_RIGHT;
    else if (movingLeft) next = playerState::MOVE_LEFT; 
    else if (movingRight) next = playerState::MOVE_RIGHT;
    setAnimationState(next);
}

void Player::setAnimationState(playerState newState) {
    if (newState == currentState) return;

    currentState = newState;
    playerAnimator.play(Assets::playerAnimations[static_cast<std::size_t>(newState)]);
}

void Player::drawPlayer() {
    AnimationClip& clip = Assets::playerAnimations[static_cast<int>(currentState)];

    if (clip.texture && clip.texture->id != 0 && clip.frameCount > 0) {
        float frameWidth = clip.texture->width / clip.frameCount;
        float frameHeight = clip.texture->height;
        if(invincibleTimer <= 0.0f) playerAnimator.draw({position.x - frameWidth * 0.5f, position.y - frameHeight * 0.5f});
        else {if(static_cast<int>(invincibleTimer * 10) % 2) playerAnimator.draw({position.x - frameWidth * 0.5f, position.y - frameHeight * 0.5f});}
    }
    if(debugMovement){
        if(invincibleTimer <= 0.0f) DrawRectangleLines(position.x-(width/2), position.y-(height/2), width, height, RED);
        else {if(static_cast<int>(invincibleTimer * 10) % 2) DrawRectangleLines(position.x-(width/2), position.y-(height/2), width, height, RED);}
    }

}

void Player::drawBullets() {
    
    /*
    for (const Projectile& bullet : bullets)
        DrawCircleLines(bullet.position.x - 8.0f, bullet.position.y, bullet.radius, BLUE);
    */
    
    for (Projectile& bullet : bullets) {
        //DrawTextureEx(bulletTexture, {bullet.position.x - 8.0f, bullet.position.y}, bullet.rotation, 1.0f, WHITE);
        const float bulletTextureWH = 16.0f;
        DrawTexturePro(Assets::bulletTexture, {0.0f, 0.0f, bulletTextureWH, bulletTextureWH},
            {bullet.position.x - (bulletTextureWH*0.5f), bullet.position.y, bulletTextureWH, bulletTextureWH},
            {bulletTextureWH*0.5f, bulletTextureWH*0.5f},   // center of the sprite
            bullet.rotation,
            WHITE);
    }
}

// getters  
Rectangle Player::getHitbox() const {
    return Rectangle{position.x-(width*0.5f), position.y-(height*0.5f), width, height};
}

std::vector<Projectile>& Player::getBullets(){
    return bullets;
}