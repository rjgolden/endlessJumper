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
    camera.target = middle;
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
        camera.target.x += std::round((playerPosition.x-camera.target.x));
        camera.target.y += std::round((playerPosition.y-camera.target.y));
    }
    else if(!inDoorArea) {
        float step = std::clamp(followSpeed * deltaTime, 0.0f, 1.0f);
        camera.target.y += std::round(((targetY + 128.0f) - camera.target.y) * step);
    }
}

void GameCamera::shakeCamera(float deltaTime) {

    cameraShakeOffset = { 0.0f, 0.0f };
    shakeTimer = 0.5;
    
    if (shakeTimer > 0.0f) {

        shakeTimer -= deltaTime;
        shakeTime += deltaTime;

        // Fade out shake over time
        float strength = shakeTimer / shakeDuration;

        // Sine wave movement
        cameraShakeOffset.x = sin(shakeTime * 35.0f) * shakeIntensity * strength;
        cameraShakeOffset.y = sin(shakeTime * 45.0f) * shakeIntensity * strength;
        camera.target = (Vector2){ middle.x + cameraShakeOffset.x, biggestY + cameraShakeOffset.y };
    }
}