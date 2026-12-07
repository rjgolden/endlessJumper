#include "floor.hpp"
#include "assets.hpp"
#include "palette.hpp"
#include "player.hpp"
#include "assets.hpp"
#include <cmath>

Floor::Floor(){}

Floor::~Floor(){}

void Floor::drawBackground(){
    ClearBackground(BLACK);
    DrawTextureEx(Assets::shopBackground, {-Globals::screenWidth, 0}, 0.0f, 1.0f, WHITE);
    float backgroundPlacement = Globals::ceilingHeight;
    for(int i{0}; i<Globals::screensPerFloor+2; i++){
        DrawTextureEx(Assets::background1, {0, backgroundPlacement}, 0.0f, 1.0f, WHITE);
        DrawTextureEx(Assets::background2, {0, backgroundPlacement}, 0.0f, 1.0f, WHITE);
        backgroundPlacement += Globals::screenHeight;
    }
    DrawRectangle(Globals::leftEdge, Globals::floorY, Globals::middleWidth, Globals::floorHeight*10, BLACK);  // Floor
}

void Floor::resetGame(Player& player, GameCamera& gameCamera){
    platforms.resetPlatforms();
    collectibles.resetCollectibles();
    enemies.resetEnemies();
    particles.resetParticles();

    player.position = Globals::startingPosition;
    gameCamera.camera.target = Globals::startingPosition;
    score = 0.0f;
    biggestY = Globals::startingPosition.y;
    deaths += 1;
    ascending = true;
}

void Floor::update(Player& player, GameCamera& gameCamera, float deltaTime){

    // Match camera speed to player velocity
    float speed = fabs(player.velocity.y);
    float followSpeed = 1.55f + speed * 0.15f;
    //followSpeed = std::clamp(followSpeed, 1.55f, 160.0f);

    // Get biggest current y for camera to follow
    float targetY = ascending ? biggestY : player.position.y;
    if(player.position.y < biggestY) biggestY = player.position.y;

    // Check if player reached top (or current boundary)
    if(player.position.y < getEndHeight() + 64.0f) ascending = false;
    
    // Check for death boundary (bottom of screen)
    Vector2 playerScreenPos = GetWorldToScreen2D(player.position, gameCamera.camera);
    if(playerScreenPos.y > Globals::screenHeight && ascending && !player.debugMovement) {
            resetGame(player, gameCamera);
    }

    enemies.update(player.position, deltaTime);
    particles.updateParticles(platforms, deltaTime);    
    // Follow target or player 
    if(player.debugMovement){
        gameCamera.camera.target.x += (player.position.x - gameCamera.camera.target.x) * deltaTime;
        gameCamera.camera.target.y += (player.position.y - gameCamera.camera.target.y) * deltaTime;
    }
    else if(!player.inDoorArea)  gameCamera.camera.target.y += ((targetY+128.0f) - gameCamera.camera.target.y) * (followSpeed * deltaTime);
}

float Floor::getEndHeight(){
    return endHeight;
}

void Floor::drawCompleteZone(){
    DrawRectangleRec(completeZone, {50, 205, 50, 178});      
}