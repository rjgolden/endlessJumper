#pragma once
#include <array>
#include <raylib.h>

#include "animationConsts.hpp"
#include "animator.hpp"
#include "soundSystem.hpp"

namespace Assets {

    void LoadAssets();
    void LoadAudio();
    void UnloadAssets();
    void UnloadAudio();

    extern SoundSystem soundSystem;
    extern std::array<Sound, 2> sounds;
    extern std::array<Music, 1> musicTracks;

    extern std::array<Texture2D, playerAnimationCount> playerTextures;
    extern std::array<AnimationClip, playerAnimationCount> playerAnimations;

    extern std::array<Texture2D, enemyAnimationCount> enemyTextures;
    extern std::array<AnimationClip, enemyAnimationCount> enemyAnimations;

    extern std::array<Texture2D, goldTextureCount> goldNuggetTextures;

    extern RenderTexture2D lightMap;
    extern RenderTexture2D target;
    extern Texture2D bulletTexture;
    extern Texture2D background1;
    extern Texture2D background2;
    extern Texture2D shopBackground;
    extern Texture2D wallTile;
    extern Texture2D startScreen;
    extern Texture2D pauseScreen;
    extern Texture2D gameOverScreen;
    extern Texture2D winScreen;
}