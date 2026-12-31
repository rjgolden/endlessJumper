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
    inline const size_t soundCount{5};
    extern std::array<Sound, soundCount> sounds;
    extern std::array<Music, 1> musicTracks;

    extern std::array<Texture2D, playerAnimationCount> playerTextures;
    extern std::array<AnimationClip, playerAnimationCount> playerAnimations;

    extern std::array<Texture2D, enemyFlyerAnimationCount> enemyFlyerTextures;
    extern std::array<AnimationClip, enemyFlyerAnimationCount> enemyFlyerAnimations;
    extern std::array<Texture2D, enemyWalkerAnimationCount> enemyWalkerTextures;
    extern std::array<AnimationClip, enemyWalkerAnimationCount> enemyWalkerAnimations;

    extern std::array<Texture2D, deathPoofCount> deathPoofTextures;
    extern std::array<AnimationClip, deathPoofCount> deathPoofAnimations;

    extern std::array<Texture2D, goldTextureCount> goldNuggetTextures;

    extern RenderTexture2D lightMap;
    extern RenderTexture2D target;
    extern Texture2D bulletTexture;
    extern Texture2D enemyBulletTexture;
    extern Texture2D background1;
    extern Texture2D background2;
    extern Texture2D shopBackground;
    extern Texture2D wallTile;
    extern Texture2D startScreen;
    extern Texture2D pauseScreen;
    extern Texture2D gameOverScreen;
    extern Texture2D winScreen;
    extern Shader hitShader;
    extern Shader chargeShader;
    extern Shader crtShader;
    extern int crtShaderLoc;

}