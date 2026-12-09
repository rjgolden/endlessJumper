#pragma once
#include "player.hpp"
#include "floor.hpp"
#include "gameCamera.hpp"

class Game {
    public:
        Game();
        void run();
        
    private:
        void update(float deltaTime);

        void handlePickups();
        void handleDoors();

        void cullPlayerBullets();
        void handleBulletHits();

        void handleExtraControls();

        void handleAudio();

        void resetGame();

        void drawBackground();
        void draw();
        void drawUI(); 

        Player player;
        Floor floor;
        GameCamera gameCamera;

        Rectangle endZone{};
        float scale{1.0f};
        float offsetX{};
        float offsetY{};
        float score{0};
        int deaths{0};
};