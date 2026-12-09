#include <algorithm>
#include <cmath>
#include "gameCamera.hpp"

GameCamera::GameCamera(){
    camera = {0};
    camera.target = middle;
    camera.offset = middle;
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
}

void GameCamera::resetCamera(){
    biggestY = Globals::startingPosition.y;
    ascending = true;
}

void GameCamera::follow(Vector2 playerPosition, float playerVelocityY,  bool debugMovement, bool inDoorArea, float endHeight, float deltaTime){
     // Match camera speed to player velocity
    float speed = std::fabs(playerVelocityY);
    float followSpeed = 1.55f + speed * 0.15f;
    //followSpeed = std::clamp(followSpeed, 1.55f, 160.0f);

    // Get biggest current y for camera to follow
    float targetY = ascending ? biggestY : playerPosition.y;
    if(playerPosition.y < biggestY) biggestY = playerPosition.y;

    // Check if player reached top (or current boundary)
    if(playerPosition.y < (endHeight + 64.0f)) ascending = false;
    
    // Follow target or player 
    if(debugMovement){
        camera.target.x += (playerPosition.x - camera.target.x) * deltaTime;
        camera.target.y += (playerPosition.y- camera.target.y) * deltaTime;
    }
    else if(!inDoorArea)  camera.target.y += ((targetY+128.0f) - camera.target.y) * (followSpeed * deltaTime);
}

void GameCamera::shakeCamera(){
    shakeTimer = 0.5f;        // Lasts 0.5 seconds
    float deltaTime = GetFrameTime();
    deltaTime = std::min(deltaTime, 0.05f);

    // camera shake
    Vector2 cameraShakeOffset = { 0.0f, 0.0f };
    if (shakeTimer > 0.0f) {
        shakeTimer -= deltaTime;
        float currentIntensity = shakeIntensity * (shakeTimer / 0.5f);
        cameraShakeOffset.x = (GetRandomValue(-100, 100) / 100.0f) * currentIntensity;
        cameraShakeOffset.y = (GetRandomValue(-100, 100) / 100.0f) * currentIntensity;
        camera.target = (Vector2){ middle.x + cameraShakeOffset.x, middle.y + cameraShakeOffset.y };
    }
}