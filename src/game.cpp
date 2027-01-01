#include <algorithm>
#include <cmath>
#include <iostream>
#include <raylib.h>

#include "game.hpp"
#include "assets.hpp"
#include "palette.hpp"
#include "globals.hpp"
#include "functions.hpp"
#include "projectile.hpp"

Game::Game(){
    rng.gen.seed(rng.rd()); // random seed
    //rng.gen.seed(seed); // set seed
    currentRun.floor = generateFloor(rng);
}

void Game::run(){ // main loop that runs every frame
    //Functions::toggleFullscreenWindow();
    while (!WindowShouldClose()) {   
        float deltaTime = GetFrameTime();                 // ALL deltaTime derived from this line
        deltaTime = std::min(GetFrameTime(), 0.05f);
        update(deltaTime);
        draw();
    }
}

void Game::resetGame(){
    if(currentRun.player.resetGame){
        currentRun.player.resetGame = false;
        //rng.gen.seed(rng.rd()); // random seed
        rng.gen.seed(seed); // set seed
        currentRun = Run{};
        currentRun.floor = generateFloor(rng);
    }
}

void Game::update(float deltaTime){
    // ======================================================= //
    // FIRST PASS - GAME LOGIC + EXTRA CONTROLS                //
    // ======================================================= //
    switch(state){
        case(GameState::TITLE): {
            if(IsKeyPressed(KEY_ENTER)) state = GameState::PLAYING;
            break;
        }
        case(GameState::PLAYING): {

            clock.UpdateClock(deltaTime);
            currentRun.floor.particles.updateParticles(currentRun.floor.platforms, deltaTime);  
            currentRun.floor.enemies.update(currentRun.player.position, deltaTime);
            currentRun.player.update(currentRun.floor.platforms.platformArr, deltaTime);
            Vector2 playerScreenPos = GetWorldToScreen2D(currentRun.player.position, currentRun.gameCamera.camera);
            if(playerScreenPos.y > Globals::screenHeight && currentRun.gameCamera.ascending && !currentRun.player.debugMovement) {
                    currentRun.player.resetGame = true;
                    currentRun.stats.deaths += 1;
                    state = GameState::DEAD;
            }
            if(currentRun.player.health <= 0) state = GameState::DEAD;
            if(!currentRun.player.debugMovement && (currentRun.player.position.y < (endZone.y + endZone.height))) state = GameState::WIN;

            handlePickups();
            handleDoors();
            handleEnemyContact();
            handleSpikeContact();

            cullPlayerBullets();
            handleBulletHits();
            cullEnemyBullets();
            handleEnemyBulletHits();

            handleAudio();
            std::erase_if(currentRun.player.getBullets(), [](const Projectile& bullet) { return bullet.remove; });
            std::erase_if(currentRun.floor.enemies.getEnemyBullets(), [](const Projectile& bullet) { return bullet.remove; });
            std::erase_if(currentRun.floor.enemies.getEnemyArr(), [](const Enemy& enemy) { return enemy.currentState == enemyState::DEAD; });

            handleExtraControls(deltaTime);
            currentRun.gameCamera.follow(currentRun.player.position, currentRun.player.velocity.y, currentRun.player.debugMovement, currentRun.player.inDoorArea, endZone.y, deltaTime);
            break;
        }
        case(GameState::PAUSED): {
            // for pause
            handleAudio();
            if(IsKeyPressed(KEY_P)){
                state = GameState::PLAYING;
            }
            break;
        }
        case(GameState::DEAD): {
            handleAudio();
            if(IsKeyPressed(KEY_ENTER)) {
                currentRun.player.resetGame = true;
                resetGame();
                state = GameState::TITLE;
            }
            break;
        }
        case(GameState::WIN) : {
            handleAudio();
            if(IsKeyPressed(KEY_ENTER)) {
                currentRun.player.resetGame = true;
                resetGame();
                state = GameState::TITLE;
            }
            break;
        }
    }
}

void Game::handlePickups(){

    for(Collectible& collectible : currentRun.floor.collectibles.collectibleArr){
        if(collectible.collected) continue;
        bool check = CheckCollisionCircleRec(collectible.position, collectible.radius, currentRun.player.getHitbox()); 
        if(check){
            //TraceLog(LOG_INFO, "Collected!");
            PlaySound(Assets::sounds[4]);
            currentRun.stats.gold += 10;
            collectible.collected = true;
        }
    }

    for (Particle& particle : currentRun.floor.particles.particlesArr) {
        if (particle.life <= 0.0f) continue;
        bool check = CheckCollisionCircleRec(particle.position, particle.radius*particle.scale, currentRun.player.getHitbox());
        if(check) {
            //TraceLog(LOG_INFO, "Gold Collected!");
            PlaySound(Assets::sounds[3]);
            particle.life = 0.0f;
            currentRun.stats.gold += 2 * particle.scale;
        }
    }
}

void Game::handleDoors(){
    // entry door
    bool enter = CheckCollisionRecs(currentRun.floor.doors.doorArr[0].hitbox, currentRun.player.getHitbox());
    if(enter) {
        if(currentRun.player.movingLeft) {
            currentRun.player.position.x = currentRun.floor.doors.doorArr[1].hitbox.x - (currentRun.player.width*0.5f);
            currentRun.gameCamera.camera.target.x -= Globals::screenWidth;
            currentRun.gameCamera.camera.target.y = Globals::startingPosition.y;
            currentRun.player.inDoorArea = true;
        }
        currentRun.floor.doors.doorArr[0].color = GREEN;
        currentRun.player.touchingDoor = true;
    }
    else {
        currentRun.floor.doors.doorArr[0].color = RED;
        currentRun.player.touchingDoor = false;
    }

    // exit door
    bool exit = CheckCollisionRecs(currentRun.floor.doors.doorArr[1].hitbox, currentRun.player.getHitbox());                             
    if(exit) {
        if(currentRun.player.movingRight) {
            currentRun.player.position.x = currentRun.floor.doors.doorArr[0].hitbox.x + (currentRun.player.width*0.5f);
            currentRun.gameCamera.camera.target.x += Globals::screenWidth;
            currentRun.gameCamera.camera.target.y = Globals::startingPosition.y;
            currentRun.player.inDoorArea = false;
        }
        currentRun.floor.doors.doorArr[1].color = GREEN;
        currentRun.player.touchingDoor = true;
    }
    else {
        currentRun.floor.doors.doorArr[1].color = RED;
        currentRun.player.touchingDoor = false;
    }
}

void Game::handleEnemyContact(){
    for(Enemy& enemy : currentRun.floor.enemies.getEnemyArr()){
        if(enemy.currentState == enemyState::DEAD) continue;
        if(CheckCollisionCircleRec(enemy.position, enemy.radius, currentRun.player.getHitbox())){
            currentRun.player.takeDamage(1, enemy.position);
        }
    }
}

void Game::handleSpikeContact(){
    for(const Spike& spike : currentRun.floor.hazards.spikeArr){
        Vector2 spikePosition = {spike.rect.x + 8.0f, spike.rect.y};
        if(CheckCollisionCircleRec(spikePosition, spike.hitboxRadius, currentRun.player.getHitbox())){
            currentRun.player.takeDamage(10, spikePosition);
        }
    }

}

void Game::cullPlayerBullets(){
     // Remove bullets at window boundaries if in main section
    if(!currentRun.player.inDoorArea) {
        for (Projectile& bullet : currentRun.player.getBullets()) {
            if (bullet.remove) continue;
            Vector2 bulletScreenPos = GetWorldToScreen2D(bullet.position, currentRun.gameCamera.camera);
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
    for(Enemy& enemy : currentRun.floor.enemies.getEnemyArr()){
        
        // death animation stuff
        if (enemy.currentState == enemyState::DYING) {
            if (!enemy.deathPoofAnimator.isPlaying(Assets::deathPoofAnimations[0]))
                enemy.currentState = enemyState::DEAD;      // poof finished, safe to remove
        }
        else if (enemy.currentState != enemyState::DEAD && enemy.currentHealth <= 0.0f) {
            enemy.deathPoofAnimator.playOnce(Assets::deathPoofAnimations[0]);
            PlaySound(Assets::sounds[2]); 
            currentRun.floor.particles.explodeNuggets(enemy.position, WHITE, 0, GetRandomValue(1,3));
            enemy.currentState = enemyState::DYING;
        }

        if(enemy.currentState == enemyState::DEAD) continue;
        for (Projectile& bullet : currentRun.player.getBullets()) {
            if (bullet.remove) continue;  
            if(CheckCollisionCircles(enemy.position, enemy.radius, {bullet.position.x - (Assets::bulletTexture.width/2), bullet.position.y}, bullet.radius)){

                // Direction away from bullet
                Vector2 direction = {enemy.position.x - bullet.position.x, enemy.position.y - bullet.position.y};
                
                // Normalize direction
                float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
                if (length > 0.001f) { direction.x /= length; direction.y /= length; } 
        
                enemy.knockbackVelocity.x = direction.x * bullet.knockbackStrength;
                enemy.knockbackVelocity.y = direction.y * bullet.knockbackStrength;
                
                // Remove bullet 
                enemy.currentHealth -= bullet.damage;
                enemy.hitFlash = 0.2f;
                bullet.remove = true; 
                PlaySound(Assets::sounds[1]); 
            }
        }
    }
}

void Game::cullEnemyBullets(){
     // Remove bullets at window boundaries if in main section
    for (Projectile& bullet : currentRun.floor.enemies.getEnemyBullets()) {
        if (bullet.remove) continue;
        Vector2 bulletScreenPos = GetWorldToScreen2D(bullet.position, currentRun.gameCamera.camera);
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

void Game::handleEnemyBulletHits(){
    for (Projectile& bullet : currentRun.floor.enemies.getEnemyBullets()) {
        if (bullet.remove) continue;  
        Rectangle player = {currentRun.player.position.x, currentRun.player.position.y, 32.0f, 32.0f};
        if(CheckCollisionCircleRec({bullet.position.x - (Assets::bulletTexture.width/2), bullet.position.y - (Assets::bulletTexture.height/2)}, bullet.radius, player)){
            bullet.remove = true; 
            PlaySound(Assets::sounds[1]);
            currentRun.player.takeDamage(1, bullet.position);
        }
    }

}

void Game::handleExtraControls(float deltaTime){
    if(IsKeyPressed(KEY_F11)) Functions::toggleFullscreenWindow();
    if(IsKeyPressed(KEY_G)) currentRun.gameCamera.shakeCamera(deltaTime);
    if(IsKeyPressed(KEY_R)) {currentRun.player.resetGame = true; resetGame();} // Will reset seed (temp)
    if(IsKeyPressed(KEY_F)) currentRun.floor = generateFloor(rng);
    if(IsKeyPressed(KEY_P)) state = GameState::PAUSED;
    if(IsKeyPressed(KEY_L)) currentRun.player.takeDamage(1, {1.0f, 0.0f});
    if(IsKeyPressed(KEY_C)) crtActive = !crtActive;
    if(IsKeyPressed(KEY_M)) {
        currentRun.player.debugMovement = !currentRun.player.debugMovement; 
        currentRun.floor.enemies.debug = !currentRun.floor.enemies.debug;
        currentRun.floor.particles.debug = !currentRun.floor.particles.debug;
        if(currentRun.floor.enemies.debug) {
            currentRun.gameCamera.camera.target.x = currentRun.player.position.x;
            currentRun.gameCamera.camera.target.y = currentRun.player.position.y;
        }
    }
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    TraceLog(LOG_INFO, "clicked in controls");
    }
}

void Game::handleAudio(){
    //UpdateMusicStream(Assets::musicTracks[0]);
    if(currentRun.player.firedThisFrame) PlaySound(Assets::sounds[0]);
    for(Enemy& enemy : currentRun.floor.enemies.getEnemyArr()) if(enemy.firedThisFrame) PlaySound(Assets::sounds[0]);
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
    DrawRectangle(0-Globals::screenWidth, Globals::floorY, Globals::screenWidth*2, Globals::floorHeight*10, BLACK);  // Floor
    DrawRectangleRec(endZone, {50, 205, 50, 178});      // Complete zone
}

void Game::draw(){

    // ======================================================== //
    // SECOND PASS - CREATING LIGHT MAP                         //
    // ======================================================== //
    BeginTextureMode(Assets::lightMap);
    // {
        ClearBackground(WHITE); // screen tint (black for complete dark, etc.)
        BeginBlendMode(BLEND_ADDITIVE); 
        // {
            if(state == GameState::PLAYING || state == GameState::PAUSED) Functions::drawLightCircle({GetWorldToScreen2D(currentRun.player.position, currentRun.gameCamera.camera)}, 115.0f, Fade(YELLOW, 0.60f), BLANK);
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
        BeginMode2D(currentRun.gameCamera.camera);
        switch(state){
            case(GameState::PAUSED): 
            case(GameState::PLAYING): {
                ClearBackground(BLACK);
                drawBackground();
                currentRun.floor.platforms.drawPlatforms();
                currentRun.floor.doors.drawDoors();
                currentRun.floor.hazards.drawSpikes();
                currentRun.floor.collectibles.drawCollectibles();
                currentRun.floor.enemies.drawEnemies();
                currentRun.floor.enemies.drawEnemyBullets();
                currentRun.floor.particles.drawParticles();
                currentRun.player.drawPlayer();
                currentRun.player.drawBullets();
                break;
            }
            default: break;
        }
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
                                            
        static float lastScale = -1.0f;
        if (scale != lastScale) {
            offsetX = (static_cast<float>(GetRenderWidth()) - static_cast<float>(Globals::screenWidth) * scale) / 2.0f;
            offsetY = (static_cast<float>(GetRenderHeight()) - static_cast<float>(Globals::screenHeight) * scale) / 2.0f;
            crtShaderResolution[0] = static_cast<float>(Assets::target.texture.width) * scale;
            crtShaderResolution[1] = static_cast<float>(Assets::target.texture.height) * scale;
            SetShaderValue(Assets::crtShader, Assets::crtShaderLoc, crtShaderResolution, SHADER_UNIFORM_VEC2);
            lastScale = scale;
        }  
        if(crtActive) {
            BeginShaderMode(Assets::crtShader);
                // final draw to screen
                DrawTexturePro (
                    Assets::target.texture,
                    { 0.0f, 0.0f, static_cast<float>(Assets::target.texture.width), -static_cast<float>(Assets::target.texture.height) },
                    { offsetX, offsetY, static_cast<float>(Globals::screenWidth) * scale, static_cast<float>(Globals::screenHeight) * scale },
                    { 0.0f, 0.0f },
                    0.0f,
                    WHITE );
            EndShaderMode();  
        }
        else {
            DrawTexturePro (
                    Assets::target.texture,
                    { 0.0f, 0.0f, static_cast<float>(Assets::target.texture.width), -static_cast<float>(Assets::target.texture.height) },
                    { offsetX, offsetY, static_cast<float>(Globals::screenWidth) * scale, static_cast<float>(Globals::screenHeight) * scale },
                    { 0.0f, 0.0f },
                    0.0f,
                    WHITE );
        }
        drawUI();
        
    // }
    EndDrawing();
}

void Game::drawUI(){
    switch(state){
        case(GameState::TITLE): {
            BeginShaderMode(Assets::crtShader);
            DrawTextureEx(Assets::startScreen, {0.0f, 0.0f}, 0.0f, scale, WHITE);
            EndShaderMode();
            break;
            }
        case GameState::PAUSED:
        case(GameState::PLAYING): {
            DrawText(TextFormat("Health: %d", currentRun.player.health), 20*scale, 20*scale, 20*scale, GREEN);
            DrawText(TextFormat("Gold: %d", static_cast<int>(currentRun.stats.gold)), 20*scale, 40*scale, 20*scale, YELLOW);
            DrawText(TextFormat("Deaths: %d", static_cast<int>(currentRun.stats.deaths)), 20*scale, 60*scale, 20*scale, YELLOW);
            //DrawText(TextFormat("Time: %.2f", currentRun.stats.time), 250*scale, 20*scale, 20*scale, YELLOW);
            clock.DrawClock(Vector2{250, 20}, 20, scale, WHITE);
            DrawText(TextFormat("FPS: %d", GetFPS()), 540*scale, 20*scale, 20*scale, YELLOW);
            DrawText("M: Debug Mode", 240*scale, 300*scale, 20*scale, currentRun.player.debugMovement ? GREEN : RED);
            DrawText("C: Toggle CRT", 240*scale, 320*scale, 20*scale, crtActive ? GREEN : RED);
            if(state == GameState::PAUSED) DrawTextureEx(Assets::pauseScreen, {0.0f, 0.0f}, 0.0f, scale, WHITE);
            break;
        }
        case(GameState::DEAD): {
            BeginShaderMode(Assets::crtShader);
            DrawTextureEx(Assets::gameOverScreen, {0.0f, 0.0f}, 0.0f, scale, WHITE);
            EndShaderMode();
            break;
        }
        case(GameState::WIN): {
            BeginShaderMode(Assets::crtShader);
            DrawTextureEx(Assets::winScreen, {0.0f, 0.0f}, 0.0f, scale, WHITE);
            EndShaderMode();
            break;
        }
    }
}