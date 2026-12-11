#include <cmath>

#include "enemies.hpp"
#include "floor.hpp"

Enemies::Enemies(){}
Enemies::~Enemies(){}

void Enemies::generateEnemies(const std::vector<Platform>& platforms, Rng& rng) {
    for(int i{}; i<Globals::enemyCount; i++){
        float x = (rng.range(Globals::leftEdge + 32.0f, Globals::rightEdge - 32.0f));
        float y = (rng.range(0, Globals::halfScreenHeight));
        enemyArr[i].position.x = x;
        enemyArr[i].position.y = y;
        enemyArr[i].currentState = enemyState::IDLE;
        enemyArr[i].currentHealth = enemyArr[i].maxHealth;
        enemyArr[i].healthBarRect = {x-16.0f, y-32.0f, 32.0f, 10.0f};
        enemyArr[i].animator.play(Assets::enemyAnimations[0]);
    }
}

void Enemies::chasePlayer(Vector2 &playerPosition, float deltaTime){
     for (Enemy& enemy : enemyArr) {

        if(enemy.currentState == enemyState::DEAD) continue;

        float dx = playerPosition.x - enemy.position.x;
        float dy = playerPosition.y - enemy.position.y;
        float length = std::sqrt(dx*dx + dy*dy);
        if (length > 0) {
            dx /= length;
            dy /= length;
        } 

        bool check = CheckCollisionCircleRec(enemy.position, enemy.attackRadius, {playerPosition.x-16.0f, playerPosition.y-16.0f, 32.0f, 32.0f}); 
        if(check) enemy.currentState = enemyState::CHASE;
        else enemy.currentState = enemyState::IDLE;

        if(enemy.currentState == enemyState::CHASE){
            enemy.position.x += (dx * enemy.velocity.x) * deltaTime;
            enemy.position.y += (dy * enemy.velocity.y) * deltaTime;
        }

        // Apply knockback
        enemy.position.x += (enemy.knockbackVelocity.x) * deltaTime;
        enemy.position.y += (enemy.knockbackVelocity.y) * deltaTime;

        // Knockback decay
        float decay = std::exp(-8.0f * deltaTime);
        enemy.knockbackVelocity.x *= decay;
        enemy.knockbackVelocity.y *= decay; 

    }
}

void Enemies::drawEnemies(){
   
    for (Enemy& enemy : enemyArr) {
         if(enemy.currentState == enemyState::DEAD) continue;
        
         AnimationClip& clip = Assets::enemyAnimations[static_cast<int>(enemy.currentState)];
        if (clip.texture && clip.texture->id != 0 && clip.frameCount > 0) {
            float frameWidth = clip.texture->width / clip.frameCount;
            float frameHeight = clip.texture->height;
            enemy.animator.draw({enemy.position.x - frameWidth/2, enemy.position.y - (frameHeight/2)});
        }

         drawHealthBars(enemy);
         //DrawCircleLines(enemy.position.x, enemy.position.y, enemy.radius, RED); // hitbox
         DrawCircleLines(enemy.position.x, enemy.position.y, enemy.attackRadius, BLUE); // attack radius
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

void Enemies::updateAnimationState() {
    for(Enemy& enemy : enemyArr){
        if (enemy.currentState == enemyState::DEAD) continue;
        enemyState next = enemyState::CHASE;
        //set states here s
        setAnimationState(next, enemy);
        enemy.animator.update(GetFrameTime());
    }
}

void Enemies::setAnimationState(enemyState newState, Enemy& enemy) {
    if (newState == enemy.currentState) return;
    enemy.currentState = newState;
    enemy.animator.play(Assets::enemyAnimations[static_cast<std::size_t>(newState)]);
}

void Enemies::update(Vector2 &playerPosition, float deltaTime){
    chasePlayer(playerPosition, deltaTime);
    updateAnimationState(); 
}
