#pragma once
#include <cstddef>

enum class playerState {IDLE_LEFT, IDLE_RIGHT, MOVE_LEFT, MOVE_RIGHT, 
                        ATTACK_UP, ATTACK_LEFT, ATTACK_RIGHT, ATTACK_DOWN,
                        SLIDE_LEFT, SLIDE_RIGHT,
                        JUMP_LEFT, JUMP_RIGHT,
                        FALL_LEFT, FALL_RIGHT,
                        COUNT};

static constexpr std::size_t playerAnimationCount = static_cast<std::size_t>(playerState::COUNT);

enum class enemyState {IDLE, CHASE, WALK_LEFT, WALK_RIGHT, SHOOT, DYING, DEAD, COUNT};
enum class enemyType {FLYER, WALKER, SHOOTER, COUNT};
constexpr std::size_t enemyFlyerAnimationCount{1};
constexpr std::size_t enemyWalkerAnimationCount{2};

enum class Sfx {BULLET_THROW, BULLET_BREAK, COUNT};

static constexpr int goldTextureCount{1};
static constexpr int deathPoofCount{1};
