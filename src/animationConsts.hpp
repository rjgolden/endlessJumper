#pragma once
#include <cstddef>

enum class playerState {IDLE_LEFT, IDLE_RIGHT, MOVE_LEFT, MOVE_RIGHT, 
                        ATTACK_UP, ATTACK_LEFT, ATTACK_RIGHT, ATTACK_DOWN,
                        SLIDE_LEFT, SLIDE_RIGHT,
                        JUMP_LEFT, JUMP_RIGHT,
                        FALL_LEFT, FALL_RIGHT,
                        COUNT};

static constexpr std::size_t playerAnimationCount = static_cast<std::size_t>(playerState::COUNT);

enum class enemyState {IDLE, CHASE, DEAD, COUNT};
static constexpr std::size_t enemyAnimationCount = static_cast<std::size_t>(enemyState::COUNT);

enum class Sfx {BULLET_THROW, BULLET_BREAK, COUNT};

 static constexpr int goldTextureCount{1};