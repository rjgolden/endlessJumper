#include "projectile.hpp"
#include <cmath>

void homingProjectile(Projectile& projectile, Vector2 position, float deltaTime){
    float dx = position.x - projectile.position.x;
    float dy = position.y - projectile.position.y;
    float length = std::sqrt(dx*dx + dy*dy);
    if (length > 0) {
        dx /= length;
        dy /= length;
    } 
    projectile.velocity.x += dx * deltaTime;
    projectile.velocity.y += dy * deltaTime;

}