#include <algorithm>
#include <cmath>
#include "raylib.h"
#include "palette.hpp"
#include "player.hpp"
#include "globals.hpp"
#include "floor.hpp"
#include "gameCamera.hpp"
#include "enemies.hpp"
#include "particles.hpp"
#include "soundSystem.hpp"
#include "assets.hpp"
#include "game.hpp"

void Game::run(){

    Assets::LoadAssets();
    Assets::LoadSounds();
    Player player;
    GameCamera gameCamera;
    Floor floor;

    while (!WindowShouldClose()) {   
        // ======================================================= //
        // FIRST PASS - GAME LOGIC                                 //
        // ======================================================= //

        UpdateMusicStream(Assets::musicTracks[0]);
        floor.update(player, gameCamera);
        player.update(floor, gameCamera);

        if(IsKeyPressed(KEY_F11)) Functions::toggleFullscreenWindow();
        if(IsKeyPressed(KEY_G)) gameCamera.shakeCamera();
        if(IsKeyPressed(KEY_R)) floor.resetGame(player, gameCamera);
        if(IsKeyPressed(KEY_M)) {
            if(player.debugMovement) player.debugMovement = false;
            else player.debugMovement = true;
        }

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
                floor.drawBackground();
                floor.platforms.drawPlatforms();
                floor.doors.drawDoors();
                floor.collectibles.drawCollectibles();
                floor.enemies.drawEnemies();
                floor.particles.drawParticles();
                floor.drawCompleteZone();       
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
}

void Game::drawUI(){
    // UI (temp)
    DrawText(TextFormat("Score: %d", static_cast<int>(floor.score)), 20*scale, 20*scale, 20*scale, YELLOW);
    DrawText(TextFormat("Deaths: %d", static_cast<int>(floor.deaths)), 20*scale, 40*scale, 20*scale, YELLOW);
    DrawText(TextFormat("Player Y: %d", static_cast<int>(player.position.y)), 20*scale, 60*scale, 20*scale, YELLOW);
    DrawText("Ascending", 20*scale, 80*scale, 20*scale, floor.ascending ? GREEN : RED);
    DrawText("F11: Fullscreen", 10*scale, 100*scale, 20*scale, YELLOW);
    DrawText("Debug Mode", 20*scale, 120*scale, 20*scale, player.debugMovement ? GREEN : RED);
}