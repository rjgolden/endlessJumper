#include <algorithm>
#include <cmath>
#include "raylib.h"

#include "game.hpp"
#include "assets.hpp"
#include "palette.hpp"
#include "globals.hpp"
#include "functions.hpp"
#include "projectile.hpp"

Game::Game(){
    floor.platforms.generatePlatforms();
    floor.collectibles.generateCollectibles(floor.platforms.platformArr);
    floor.enemies.generateEnemies(floor.platforms.platformArr);
    floor.particles.clearParticles();
    floor.doors.generateDoors();
    floor = generateFloor(0);
}

void Game::run(){ // main loop that runs every frame
    while (!WindowShouldClose()) {   
        float deltaTime = GetFrameTime();                 // ALL deltaTime derived from this line
        deltaTime = std::min(GetFrameTime(), 0.05f);
        update(deltaTime);
        draw();
    }
}
void Game::resetGame(){
    if(player.resetGame){
        floor.platforms.generatePlatforms();
        floor.collectibles.generateCollectibles(floor.platforms.platformArr);
        floor.enemies.generateEnemies(floor.platforms.platformArr);
        floor.particles.clearParticles();
        score = 0.0f;
        deaths += 1;
        player.position = Globals::startingPosition;
        gameCamera.camera.target = Globals::startingPosition; 
        gameCamera.biggestY = Globals::startingPosition.y;   
        gameCamera.ascending = true;
    }
}

void Game::update(float deltaTime){

    // ======================================================= //
    // FIRST PASS - GAME LOGIC + EXTRA CONTROLS                //
    // ======================================================= //
    floor.enemies.update(player.position, deltaTime);
    floor.particles.updateParticles(floor.platforms, deltaTime);  
    player.update(floor.platforms.platformArr, deltaTime);

    Vector2 playerScreenPos = GetWorldToScreen2D(player.position, gameCamera.camera);
    if(playerScreenPos.y > Globals::screenHeight && gameCamera.ascending && !player.debugMovement) {
            player.resetGame = true;
            resetGame();
    }

    handlePickups();
    handleDoors();

    cullPlayerBullets();
    handleBulletHits();
    handleAudio();
    std::erase_if(player.getBullets(), [](const Projectile& b) { return b.remove; });

    handleExtraControls();
    gameCamera.follow(player.position, player.velocity.y, player.debugMovement, player.inDoorArea, -640.0f, deltaTime);
}

void Game::handlePickups(){
    for(Collectible& collectible : floor.collectibles.collectibleArr){
        if(collectible.collected) continue;
        bool check = CheckCollisionCircleRec(collectible.position, collectible.radius, player.getHitbox()); 
        if(check){
            //TraceLog(LOG_INFO, "Collected!");
            score += 10;
            collectible.collected = true;
        }
    }

    for (Particle& particle : floor.particles.particlesArr) {
        if (particle.life <= 0.0f) continue;
        bool check = CheckCollisionCircleRec(particle.position, particle.radius*particle.scale, player.getHitbox());
        if(check) {
            //TraceLog(LOG_INFO, "Gold Collected!");
            particle.life = 0.0f;
            score += 2 * particle.scale;
        }
    }
}

void Game::handleDoors(){
    // entry door
    bool enter = CheckCollisionRecs(floor.doors.doorArr[0].hitbox, player.getHitbox());
    if(enter) {
        if(player.movingLeft) {
            player.position.x = floor.doors.doorArr[1].hitbox.x - (player.width*0.5f);
            gameCamera.camera.target.x -= Globals::screenWidth;
            gameCamera.camera.target.y = Globals::startingPosition.y;
            player.inDoorArea = true;
        }
        floor.doors.doorArr[0].color = GREEN;
        player.touchingDoor = true;
    }
    else {
        floor.doors.doorArr[0].color = RED;
        player.touchingDoor = false;
    }

    // exit door
    bool exit = CheckCollisionRecs(floor.doors.doorArr[1].hitbox, player.getHitbox());                             
    if(exit) {
        if(player.movingRight) {
            player.position.x = floor.doors.doorArr[0].hitbox.x + (player.width*0.5f);
            gameCamera.camera.target.x += Globals::screenWidth;
            gameCamera.camera.target.y = Globals::startingPosition.y;
            player.inDoorArea = false;
        }
        floor.doors.doorArr[1].color = GREEN;
        player.touchingDoor = true;
    }
    else {
        floor.doors.doorArr[1].color = RED;
        player.touchingDoor = false;
    }
}


void Game::cullPlayerBullets(){
     // Remove bullets at window boundaries if in main section
    if(!player.inDoorArea) {
        for (Projectile& bullet : player.getBullets()) {
            if (bullet.remove) continue;
            Vector2 bulletScreenPos = GetWorldToScreen2D(bullet.position, gameCamera.camera);
            float bulletHeight = Assets::bulletTexture.height/2;
            if (bullet.position.x - bullet.radius <= Globals::leftEdge ||
                bullet.position.x - bullet.radius >= Globals::rightEdge ||
                bullet.position.y - bulletHeight + bullet.radius <= Globals::ceilingHeight ||
                bullet.position.y - bulletHeight + bullet.radius >= Globals::floorY ||
                bulletScreenPos.y - bulletHeight + bullet.radius <= 0.0f ||
                bulletScreenPos.y - bulletHeight + bullet.radius >= Globals::screenHeight){
                    bullet.remove = true; 
                    PlaySound(Assets::sounds[1]);
                }
        }
    }
}

void Game::handleBulletHits(){
    for(Enemy& enemy : floor.enemies.enemyArr){
        if(enemy.currentState == enemyState::DEAD) continue;
        for (Projectile& bullet : player.getBullets()) {
            if (bullet.remove) continue;  
            if(CheckCollisionCircles(enemy.position, enemy.radius, {bullet.position.x - (Assets::bulletTexture.width/2), bullet.position.y}, bullet.radius)){

                // Direction away from bullet
                Vector2 direction = {enemy.position.x - bullet.position.x, enemy.position.y - bullet.position.y};
                
                // Normalize direction
                float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
                
                if (length > 0.001f) { direction.x /= length; direction.y /= length; } 
                else direction = {enemy.position.x - bullet.position.x, enemy.position.y - bullet.position.y}; 
        
                enemy.knockbackVelocity.x = direction.x * bullet.knockbackStrength;
                enemy.knockbackVelocity.y = direction.y * bullet.knockbackStrength;
                
                // Remove bullet 
                enemy.currentHealth -= bullet.damage;
                bullet.remove = true; 
                PlaySound(Assets::sounds[1]);
            
                if(enemy.currentHealth <= 0.0f) {
                    floor.particles.explodeNuggets(enemy.position, WHITE, 0);
                    enemy.currentState = enemyState::DEAD;
                    break;
                }
            }
        }
    }
}

void Game::handleExtraControls(){
    if(IsKeyPressed(KEY_F11)) Functions::toggleFullscreenWindow();
    if(IsKeyPressed(KEY_G)) gameCamera.shakeCamera();
    if(IsKeyPressed(KEY_R)) {player.resetGame = true; resetGame();}
    if(IsKeyPressed(KEY_M)) player.debugMovement = !player.debugMovement;
}

void Game::handleAudio(){
    UpdateMusicStream(Assets::musicTracks[0]);
    if(player.firedThisFrame) PlaySound(Assets::sounds[0]);
}

void Game::drawBackground(){
    ClearBackground(BLACK);
    DrawTextureEx(Assets::shopBackground, {-Globals::screenWidth, 0}, 0.0f, 1.0f, WHITE);
    float backgroundPlacement = Globals::ceilingHeight;
    for(int i{0}; i<Globals::screensPerFloor+2; i++){
        DrawTextureEx(Assets::background1, {0, backgroundPlacement}, 0.0f, 1.0f, WHITE);
        DrawTextureEx(Assets::background2, {0, backgroundPlacement}, 0.0f, 1.0f, WHITE);
        backgroundPlacement += Globals::screenHeight;
    }
    DrawRectangle(Globals::leftEdge, Globals::floorY, Globals::middleWidth, Globals::floorHeight*10, BLACK);  // Floor
    DrawRectangleRec(endZone, {50, 205, 50, 178});      // Complete zone
}

void Game::draw(){

    // ======================================================== //
    // SECOND PASS - CREATING LIGHT MAP                         //
    // ======================================================== //
    BeginTextureMode(Assets::lightMap);
    // {
        ClearBackground(LIGHTGRAY); // screen tint (black for complete dark, etc.)
        BeginBlendMode(BLEND_ADDITIVE); 
        // {
            Functions::drawLightCircle({GetWorldToScreen2D(player.position, gameCamera.camera)}, 115.0f, Fade(YELLOW, 0.60f), BLANK);
        // }
        EndBlendMode();
    // }
    EndTextureMode();

    // ========================================================= //
    // THIRD PASS - CREATING TARGET TEXTURE (DRAWNING to SCREEN) //
    // ========================================================= //

    BeginTextureMode(Assets::target);
    // {
        // 2D mode - where game is drawn to virtual screen
        BeginMode2D(gameCamera.camera);

            ClearBackground(BLACK);
            drawBackground();
            floor.platforms.drawPlatforms();
            floor.doors.drawDoors();
            floor.collectibles.drawCollectibles();
            floor.enemies.drawEnemies();
            floor.particles.drawParticles();
            player.drawPlayer();
            player.drawBullets();
        
        EndMode2D();
    
        // Draw light map
        BeginBlendMode(BLEND_MULTIPLIED);
        // {
            DrawTextureRec(Assets::lightMap.texture, 
                        {0.0f, 0.0f, static_cast<float>(Assets::lightMap.texture.width), 
                        -static_cast<float>(Assets::lightMap.texture.height)}, 
                        {0.0f, 0.0f}, WHITE);
        // }
        EndBlendMode();
    // }
    EndTextureMode();

    // ======================================================== //
    // FOURTH PASS - DRAW COMPLETED GAME TEXTURE                //
    // ======================================================== //

    BeginDrawing();
    // {
        ClearBackground(BLACK);

        scale = std::max(1.0f, std::min(static_cast<float>(GetRenderWidth())  / static_cast<float>(Globals::screenWidth),
                                        static_cast<float>(GetRenderHeight()) / static_cast<float>(Globals::screenHeight)));      
                                            
        offsetX = (static_cast<float>(GetRenderWidth()) - static_cast<float>(Globals::screenWidth) * scale) / 2.0f;
        offsetY = (static_cast<float>(GetRenderHeight()) - static_cast<float>(Globals::screenHeight) * scale) / 2.0f;
    
        // final draw to screen
        DrawTexturePro (
            Assets::target.texture,
            { 0.0f, 0.0f, static_cast<float>(Assets::target.texture.width), -static_cast<float>(Assets::target.texture.height) },
            { offsetX, offsetY, static_cast<float>(Globals::screenWidth) * scale, static_cast<float>(Globals::screenHeight) * scale },
            { 0.0f, 0.0f },
            0.0f,
            WHITE );
            
        drawUI();
    // }
    EndDrawing();
}

void Game::drawUI(){
    DrawText(TextFormat("Score: %d", static_cast<int>(score)), 20*scale, 20*scale, 20*scale, YELLOW);
    DrawText(TextFormat("Deaths: %d", static_cast<int>(deaths)), 20*scale, 40*scale, 20*scale, YELLOW);
    DrawText(TextFormat("Player Y: %d", static_cast<int>(player.position.y)), 20*scale, 60*scale, 20*scale, YELLOW);
    DrawText("Ascending", 20*scale, 80*scale, 20*scale, gameCamera.ascending ? GREEN : RED);
    DrawText("F11: Fullscreen", 10*scale, 100*scale, 20*scale, YELLOW);
    DrawText("Debug Mode", 20*scale, 120*scale, 20*scale, player.debugMovement ? GREEN : RED);
    DrawText(TextFormat("FPS: %.2f", GetFPS()), 20*scale, 140*scale, 20*scale, YELLOW);
}