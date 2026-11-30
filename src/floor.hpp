#pragma once
#include "platforms.hpp"
#include "gameCamera.hpp"
#include "globals.hpp"
#include "collectibles.hpp"
#include "functions.hpp"
#include "enemies.hpp"
#include "particles.hpp"
#include "doors.hpp"
#include "soundSystem.hpp"

class Player;
class GameCamera;

class Floor {

    public:

        Floor();
        ~Floor();

        void drawBackground(GameCamera& gameCamera);
        void resetGame(Player &player, GameCamera &gameCamera);
        void update(Player& player, GameCamera& gameCamera, SoundSystem &soundSystem);
        void drawCompleteZone();
        float getEndHeight();

        float score{0};
        float biggestY{440.0f};
        int deaths{0};
        bool ascending{true};

        Platforms platforms;
        Collectibles collectibles;
        Enemies enemies;
        Particles particles;
        Doors doors;
        //hazards hazards;

        RenderTexture2D lightMap;
        RenderTexture2D target;

    private:

        int currentFloor{0};
        float endHeight{-500.0f};
        float startingY{440.0f};
       
        Rectangle completeZone{0, endHeight, Globals::screenWidth, 64.0f};
        Texture2D background1;
        Texture2D background2;
        Texture2D shopBackground;
        Texture2D wallTile;

};