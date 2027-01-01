#pragma once
#include <raylib.h>

#include "globals.hpp"

class GameCamera {

    public:
    
        GameCamera();
        Camera2D camera = {};
        void follow(Vector2 playerPosition, float playerVelocityY, bool debugMovement, bool inDoorArea, float endHeight, float deltaTime);
        void shakeCamera(float deltaTime);
        void resetCamera();

        bool ascending{true};
        float biggestY{static_cast<int>(Globals::startingPosition.y)};

    private:

        float shakeTimer{};
        float shakeDuration{0.5f};
        float shakeIntensity{8.0f};
        float shakeTime{};

        Vector2 cameraShakeOffset{};
        Vector2 middle = {Globals::startingPosition};

};