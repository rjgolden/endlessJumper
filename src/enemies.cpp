#include <cmath>

#include "enemies.hpp"
#include "floor.hpp"
#include "globals.hpp"

Enemies::Enemies(){}
Enemies::~Enemies(){}

void Enemies::generateEnemies(const std::vector<Platform>& platforms, Rng& rng) {
    float backgroundY = Globals::ceilingHeight;
    for(int i{0}; i<Globals::screensPerFloor; i++){
        bool flyerChance = rng.chance(.6f);
        bool shooterChance = rng.chance(.4f);
        bool walkerChance = rng.chance(1.0f);
        if(flyerChance) generateFlyer(rng, static_cast<int>(backgroundY));
        if(shooterChance) generateShooter(platforms, rng, static_cast<int>(backgroundY));
        if(walkerChance) generateWalker(platforms, rng, static_cast<int>(backgroundY));
        backgroundY += Globals::screenHeight;
    }
    TraceLog(LOG_INFO, TextFormat("Enemy count: %d", static_cast<int>(enemyArr.size())));
}

void Enemies::generateFlyer(Rng& rng, int currentBackgroundY){
    float x = rng.range(Globals::leftEdge + 32.0f, Globals::rightEdge - 32.0f);
    float y = rng.range(currentBackgroundY, currentBackgroundY+Globals::screenHeight);
    Rectangle healthBar = {x-16.0f, y-32.0f, 32.0f, 10.0f};
    Enemy flyer = {x, y, healthBar, enemyType::FLYER, 0.0f, 0.0f, enemyState::IDLE};
    enemyArr.push_back(flyer);
    enemyArr.back().animator.play(Assets::enemyFlyerAnimations[0]);
}

void Enemies::generateWalker(const std::vector<Platform>& platforms, Rng& rng, int currentBackgroundY){
    int randomPlatformIndex = rng.range(0, static_cast<int>(platforms.size()-1));
    Platform spawnPlatform = platforms[randomPlatformIndex];
    while(spawnPlatform.rect.y < currentBackgroundY || spawnPlatform.rect.y > currentBackgroundY+Globals:: screenHeight){
        randomPlatformIndex = rng.range(0, static_cast<int>(platforms.size()-1));
        spawnPlatform = platforms[randomPlatformIndex];
    }
    //Platform spawnPlatform = platforms[0]; // First for testing
    float platformLeftEdge = spawnPlatform.rect.x;
    float platformRightEdge = spawnPlatform.rect.x + spawnPlatform.rect.width;
    float x = rng.range(platformLeftEdge, platformRightEdge);
    float y = spawnPlatform.rect.y;
    Rectangle healthBar = {x-16.0f, y-32.0f, 32.0f, 10.0f};
    Enemy walker = {x, y-16.0f, healthBar, enemyType::WALKER, platformLeftEdge, platformRightEdge, enemyState::WALK_RIGHT, y};
    enemyArr.push_back(walker);
    enemyArr.back().animator.play(Assets::enemyWalkerAnimations[1]);
}

void Enemies::generateShooter(const std::vector<Platform>& platforms, Rng& rng, int currentBackgroundY){
    int randomPlatformIndex = rng.range((static_cast<int>(platforms.size()/2)), static_cast<int>(platforms.size()-1));
    Platform spawnPlatform = platforms[randomPlatformIndex];
    while(spawnPlatform.rect.y < currentBackgroundY || spawnPlatform.rect.y > currentBackgroundY+Globals:: screenHeight){
        randomPlatformIndex = rng.range(0, static_cast<int>(platforms.size()-1));
        spawnPlatform = platforms[randomPlatformIndex];
    }
    //Platform spawnPlatform = platforms[0]; // First for testing
    float platformLeftEdge = spawnPlatform.rect.x;
    float platformRightEdge = spawnPlatform.rect.x + spawnPlatform.rect.width;
    float x = rng.range(platformLeftEdge, platformRightEdge);
    float y = spawnPlatform.rect.y;
    Rectangle healthBar = {x-16.0f, y-32.0f, 32.0f, 10.0f};
    Enemy shooter = {x, y-16.0f, healthBar, enemyType::SHOOTER, platformLeftEdge, platformRightEdge, enemyState::WALK_RIGHT, y};
    enemyArr.push_back(shooter);
    enemyArr.back().animator.play(Assets::enemyWalkerAnimations[1]);
}

void Enemies::update(Vector2 &playerPosition, float deltaTime){
    for (size_t i{0}; i < enemyArr.size(); i++) {

        enemyArr[i].hitFlash -= deltaTime * 8.0f;
        if (enemyArr[i].hitFlash < 0.0f) enemyArr[i].hitFlash = 0.0f;

        if(enemyArr[i].currentState == enemyState::DYING || enemyArr[i].currentState == enemyState::DEAD) {
            continue;
        }
        else if (enemyArr[i].type == enemyType::FLYER) {
            updateFlyer(playerPosition, enemyArr[i], deltaTime);
            resolveEnemyCollisions(i);
        }
        else if(enemyArr[i].type == enemyType::WALKER) {
            updateWalker(enemyArr[i], deltaTime);
            }
        else if(enemyArr[i].type == enemyType::SHOOTER) {
            udpateShooter(playerPosition, enemyArr[i], deltaTime);
            updateEnemyBulletPositions(deltaTime);
        }
    }
    updateAnimationState(deltaTime); 
}

void Enemies::updateFlyer(Vector2 &playerPosition, Enemy &enemy, float deltaTime){
    enemyState newState = enemy.currentState;
    float halfWidth = 8.0f;
    float dx = playerPosition.x - enemy.position.x;
    float dy = playerPosition.y - enemy.position.y;
    float length = std::sqrt(dx*dx + dy*dy);
    if (length > 0) {
        dx /= length;
        dy /= length;
    } 

    bool check = CheckCollisionCircleRec(enemy.position, enemy.attackRadius, {playerPosition.x-16.0f, playerPosition.y-16.0f, 32.0f, 32.0f}); 
    if(check) newState = enemyState::CHASE;
    else newState = enemyState::IDLE;

    if(enemy.currentState == enemyState::CHASE){
        enemy.position.x += (dx * enemy.velocity.x) * deltaTime;
        enemy.position.y += (dy * enemy.velocity.y) * deltaTime;
    }

    if (enemy.position.x - halfWidth <= Globals::leftEdge){
        enemy.position.x = Globals::leftEdge + halfWidth;
    }

    if (enemy.position.x + halfWidth >= Globals::rightEdge){
        enemy.position.x = Globals::rightEdge - halfWidth;
    }

    // Apply knockback
    enemy.position.x += (enemy.knockbackVelocity.x) * deltaTime;
    enemy.position.y += (enemy.knockbackVelocity.y) * deltaTime;

    // Knockback decay
    float decay = std::exp(-8.0f * deltaTime);
    enemy.knockbackVelocity.x *= decay;
    enemy.knockbackVelocity.y *= decay; 

    setAnimationState(newState, enemy);
}

void Enemies::updateWalker(Enemy &enemy, float deltaTime) {
    enemyState newState = enemy.currentState;
    float halfWidth = 8.0f;
    enemy.velocity.y += 300.0f * deltaTime;
    enemy.position.x += enemy.direction * enemy.velocity.x * deltaTime;
    enemy.position.y += enemy.velocity.y * deltaTime;

    if(enemy.position.x >= enemy.platformRightEdge){
        newState = enemyState::WALK_LEFT;
        enemy.direction = -1.0f;
    }
    if(enemy.position.x <= enemy.platformLeftEdge){
        newState = enemyState::WALK_RIGHT;
        enemy.direction = 1.0f;
    }

    if(enemy.position.y + halfWidth >= enemy.platformCollisionY){
        enemy.position.y = enemy.platformCollisionY - halfWidth;
        enemy.velocity.y = 0.0f;
    }
  
    if (enemy.position.x - halfWidth <= Globals::leftEdge){
        enemy.position.x = Globals::leftEdge + halfWidth;
    }

    if (enemy.position.x + halfWidth >= Globals::rightEdge){
        enemy.position.x = Globals::rightEdge - halfWidth;
    
    }

    // Apply knockback
    enemy.position.x += (enemy.knockbackVelocity.x) * deltaTime;
    enemy.position.y += (enemy.knockbackVelocity.y) * deltaTime;

    // Knockback decay
    float decay = std::exp(-halfWidth * deltaTime);
    enemy.knockbackVelocity.x *= decay;
    enemy.knockbackVelocity.y *= decay; 

    setAnimationState(newState, enemy);
    //position.x += direction * speed * deltaTime
}

void Enemies::udpateShooter(Vector2 &playerPosition, Enemy &enemy, float deltaTime){
    updateWalker(enemy, deltaTime);

    bool check = CheckCollisionCircleRec(enemy.position, enemy.attackRadius, {playerPosition.x-16.0f, playerPosition.y-16.0f, 32.0f, 32.0f}); 
    if(check) enemy.currentState = enemyState::SHOOT;
    else enemy.currentState = enemy.currentState;

    if(enemy.currentState == enemyState::SHOOT) shootEnemyBullets(playerPosition, enemy, deltaTime);
}

void Enemies::resolveEnemyCollisions(size_t i) {
    Enemy& a = enemyArr[i];
    for(size_t j{i + 1}; j < enemyArr.size(); j++) {
        Enemy& b = enemyArr[j];
        Vector2 diff = Vector2Subtract(b.position, a.position);
        float distance = Vector2Length(diff);
        float minDistance = a.radius + b.radius;

        if (distance < minDistance && distance > 0.001f) {
            Vector2 direction = Vector2Scale(diff, 1.0f / distance);
            float overlap = minDistance - distance;
            Vector2 correction = Vector2Scale(direction, overlap * 0.5f);
            a.position = Vector2Subtract(a.position, correction);
            b.position = Vector2Add(b.position, correction);
        }
    }
}

void Enemies::shootEnemyBullets(Vector2 &target, Enemy &enemy, float deltaTime){

        enemy.firedThisFrame = false;
        enemy.shootTimer -= deltaTime;
        Vector2 center{enemy.position.x, enemy.position.y};
        
        if (enemy.shootTimer <= 0.0f) {
            Vector2 direction{0.0f, 0.0f};
            float dx = target.x - enemy.position.x;
            float dy = target.y - enemy.position.y;
            float length = std::sqrt(dx*dx + dy*dy);
            if (length > 0) {
                dx /= length;
                dy /= length;
            } 
            direction = {dx, dy};

            if (Vector2Length(direction) > 0.0f) {
                direction = Vector2Normalize(direction);
                enemyBullets.push_back({center, direction, Vector2Scale(direction, 25.0f), 0.0f});
                enemy.shootTimer = 1.0f / enemy.fireRate;
                enemy.firedThisFrame = true;
            }
        }
}

void Enemies::updateEnemyBulletPositions(float deltaTime){
    for (Projectile& bullet : enemyBullets) {
            if(bullet.remove) continue;
            //bullet.velocity.y += bullet.gravity * deltaTime;
            bullet.position.x += bullet.velocity.x * deltaTime;
            bullet.position.y += bullet.velocity.y * deltaTime;
            bullet.rotation += 90.0f * deltaTime;          
        }
}

void Enemies::drawEnemies(){
    for (Enemy& enemy : enemyArr) {
        if (enemy.currentState == enemyState::DYING) {
            AnimationClip clip = Assets::deathPoofAnimations[0];
            if (clip.texture && clip.texture->id != 0 && clip.frameCount > 0) {
                float frameWidth = clip.texture->width / clip.frameCount;
                float frameHeight = clip.texture->height;
                enemy.deathPoofAnimator.draw({enemy.position.x - frameWidth/2, enemy.position.y - (frameHeight/2)});
            }
        }
        if(enemy.currentState == enemyState::DYING || enemy.currentState == enemyState::DEAD) continue;
        AnimationClip clip{};
        switch(enemy.type) {
            case(enemyType::FLYER): {
                clip =  Assets::enemyFlyerAnimations[0];
                break;
            }
            case(enemyType::WALKER): {
                switch(enemy.currentState) {
                    case(enemyState::WALK_LEFT):{
                        clip =  Assets::enemyWalkerAnimations[0];
                        break;
                    }
                    case(enemyState::WALK_RIGHT):{
                        clip =  Assets::enemyWalkerAnimations[1];
                        break;
                    }
                } 
            }
            case(enemyType::SHOOTER): {
                switch(enemy.currentState) {
                    case(enemyState::WALK_LEFT):{
                        clip =  Assets::enemyWalkerAnimations[0];
                        break;
                    }
                    case(enemyState::WALK_RIGHT):{
                        clip =  Assets::enemyWalkerAnimations[1];
                        break;
                    }
                    case(enemyState::SHOOT):{
                        clip =  Assets::enemyWalkerAnimations[1];
                        break;
                    }
                } 
            }
        }  

        // temporary - super ugly and wrong way to get shaders into enemy type
        BeginShaderMode(Assets::hitShader);
        SetShaderValue(
            Assets::hitShader,
            GetShaderLocation(Assets::hitShader, "flashAmount"),
            &enemy.hitFlash,
            SHADER_UNIFORM_FLOAT
        );
        if (clip.texture && clip.texture->id != 0 && clip.frameCount > 0) {
            float frameWidth = clip.texture->width / clip.frameCount;
            float frameHeight = clip.texture->height;
            enemy.animator.draw({enemy.position.x - frameWidth/2, enemy.position.y - (frameHeight/2)});
        }
        EndShaderMode();

        BeginShaderMode(Assets::chargeShader);
        if(enemy.shootTimer <= 0.4f){
            SetShaderValue(
                Assets::chargeShader,
                GetShaderLocation(Assets::chargeShader, "flashAmount"),
                &enemy.shootTimer,
                SHADER_UNIFORM_FLOAT
            );
            if (clip.texture && clip.texture->id != 0 && clip.frameCount > 0) {
                float frameWidth = clip.texture->width / clip.frameCount;
                float frameHeight = clip.texture->height;
                enemy.animator.draw({enemy.position.x - frameWidth/2, enemy.position.y - (frameHeight/2)});
            }
        }
        EndShaderMode();

        // debug stuff
        if(debug){
            drawHealthBars(enemy);
            DrawCircleLines(enemy.position.x, enemy.position.y, enemy.radius, RED); // hitbox
            DrawCircleLines(enemy.position.x, enemy.position.y, enemy.attackRadius, MAGENTA); // attack radius
        }
    }
}

void Enemies::drawEnemyBullets(){
    
    for (const Projectile& bullet : enemyBullets)
        DrawCircleLines(bullet.position.x - 8.0f, bullet.position.y, bullet.radius, BLUE);
    
    for (Projectile& bullet : enemyBullets) {
        //DrawTextureEx(bulletTexture, {bullet.position.x - 8.0f, bullet.position.y}, bullet.rotation, 1.0f, WHITE);
        const float bulletTextureWH = 16.0f;
        DrawTexturePro(Assets::enemyBulletTexture, {0.0f, 0.0f, bulletTextureWH, bulletTextureWH},
            {bullet.position.x - (bulletTextureWH*0.5f), bullet.position.y, bulletTextureWH, bulletTextureWH},
            {bulletTextureWH*0.5f, bulletTextureWH*0.5f},   // center of the sprite
            bullet.rotation,
            WHITE);
    }
}

void Enemies::drawHealthBars(Enemy& enemy){
        // Draw background
        DrawRectangle(enemy.position.x-16.0f, enemy.position.y-32.0f, enemy.healthBarRect.width, enemy.healthBarRect.height, GRAY);
        
        // Calculate health bar width based on current health
        float healthWidth = (enemy.currentHealth / enemy.maxHealth) * enemy.healthBarRect.width;
        
        // Draw health bar
        DrawRectangle(enemy.position.x-16.0f, enemy.position.y-32.0f, healthWidth, enemy.healthBarRect.height, RED);
        DrawRectangleLines(enemy.position.x-16.0f, enemy.position.y-32.0f, enemy.healthBarRect.width, enemy.healthBarRect.height, BLACK);
}

void Enemies::updateAnimationState(float deltaTime) {
    for(Enemy& enemy : enemyArr){
        enemy.deathPoofAnimator.update(deltaTime);
        if(enemy.currentState == enemyState::DYING || enemy.currentState == enemyState::DEAD) continue;
        enemy.animator.update(deltaTime);
    }
}

void Enemies::setAnimationState(enemyState newState, Enemy& enemy) {
    
    if (enemy.currentState == enemyState::DEAD) return;
    if (newState == enemy.currentState) return;
    
    enemy.currentState = newState;
    if(enemy.type == enemyType::FLYER){
        enemy.animator.play(Assets::enemyFlyerAnimations[0]);
    }
    
    if (enemy.type == enemyType::WALKER) {
        if (enemy.currentState == enemyState::WALK_LEFT) {
            enemy.animator.play(Assets::enemyWalkerAnimations[0]);
        }
        else if (enemy.currentState == enemyState::WALK_RIGHT) {
            enemy.animator.play(Assets::enemyWalkerAnimations[1]);
        }
    }
}

std::vector<Enemy>& Enemies::getEnemyArr(){
    return enemyArr;
}

std::vector<Projectile>& Enemies::getEnemyBullets(){
    return enemyBullets;
}