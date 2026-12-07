#pragma once
#include "player.hpp"
#include "floor.hpp"
#include "gameCamera.hpp"

class Game {
public:
    void run();
private:
    void update(float deltaTime);
    void draw();
    void drawUI(); 

    Player player;
    Floor floor;
    GameCamera gameCamera;
    float scale{1.0f};
    float offsetX{};
    float offsetY{};
    
};