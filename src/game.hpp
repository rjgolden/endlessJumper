#pragma once
#include "player.hpp"
#include "floor.hpp"
#include "gameCamera.hpp"
#include "clock.hpp"

struct RunStats {
    int gold{};
    int deaths{};
};

struct Run {
    Player player;
    Floor floor;
    GameCamera gameCamera;
    RunStats stats;
};

enum class GameState { TITLE, PLAYING, PAUSED, DEAD, WIN };

class Game {
    public:
        Game();
        void run();
        
    private:
        void update(float deltaTime);

        void handlePickups();
        void handleDoors();
        void handleEnemyContact();
        void handleSpikeContact();

        void cullPlayerBullets();
        void handleBulletHits();
        void cullEnemyBullets();
        void handleEnemyBulletHits();

        void handleExtraControls(float deltaTime);

        void handleAudio();

        void resetGame();

        void drawBackground();
        void draw();
        void drawUI(); 

        Rng rng{};
        Run currentRun{};
        unsigned seed{1234u};

        Clock clock;

        Rectangle endZone{0, Globals::ceilingHeight, Globals::screenWidth, 64.0f};
        float scale{1.0f};
        float offsetX{};
        float offsetY{};

        GameState state{GameState::TITLE};

        float crtShaderResolution[2] = {};
        bool crtActive{};
 
};