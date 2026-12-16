#pragma once
#include <raylib.h>

struct Projectile { 
    Vector2 position;
    Vector2 direction;
    Vector2 velocity{};
    float rotation{};
    float radius{10.0f};
    float knockbackStrength{300.0f};
    float damage{10.0f};
    float gravity{30.0f};
    float shotSpeed{300.0f};
    bool remove{false};
};

void homingProjectile(Projectile& projectile, Vector2 position, float deltaTime);