#pragma once
#include <raylib.h>

#include "globals.hpp"

class GameCamera {

    public:
        GameCamera();
        Camera2D camera;
        void follow(Vector2 playerPosition, float playerVelocityY, bool debugMovement, bool inDoorArea, float endHeight, float deltaTime);
        void shakeCamera();
        void resetCamera();

        bool ascending{true};
        float biggestY{Globals::startingPosition.y};

    private:
        float shakeTimer{0.0f};
        float shakeIntensity{16.0f};
        Vector2 middle = {Globals::startingPosition};

};