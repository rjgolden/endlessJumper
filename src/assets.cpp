#include "assets.hpp"
#include "globals.hpp"

namespace Assets {

    SoundSystem soundSystem{};
    std::array<Sound, soundCount> sounds{};
    std::array<Music, 1> musicTracks{};

    std::array<Texture2D, playerAnimationCount> playerTextures{};
    std::array<AnimationClip, playerAnimationCount> playerAnimations{};

    std::array<Texture2D, enemyFlyerAnimationCount> enemyFlyerTextures{};
    std::array<AnimationClip, enemyFlyerAnimationCount> enemyFlyerAnimations{};
    std::array<Texture2D, enemyWalkerAnimationCount> enemyWalkerTextures{};
    std::array<AnimationClip, enemyWalkerAnimationCount> enemyWalkerAnimations{};

    std::array<Texture2D, deathPoofCount> deathPoofTextures{};
    std::array<AnimationClip, deathPoofCount> deathPoofAnimations{};

    std::array<Texture2D, goldTextureCount> goldNuggetTextures{};

    RenderTexture2D target{};
    RenderTexture2D lightMap{};
    Texture2D bulletTexture{};
    Texture2D enemyBulletTexture{};
    Texture2D wallTile{};
    Texture2D shopBackground{};
    Texture2D background1{};
    Texture2D background2{};
    Texture2D startScreen{};
    Texture2D pauseScreen{};
    Texture2D gameOverScreen{};
    Texture2D winScreen{};
    Shader hitShader{};
    Shader chargeShader{};
    Shader crtShader{};
    int crtShaderLoc{};

}

void Assets::LoadAssets() {

    #ifdef __EMSCRIPTEN__
        #define SHADER_DIR "src/resources/shaders/web/"
    #else
        #define SHADER_DIR "src/resources/shaders/"
    #endif

    // player 
    std::array<const char*, playerAnimationCount> playerAimationPaths = {{
            "src/resources/animations/playerIdleLeft.png",
            "src/resources/animations/playerIdleRight.png",
            "src/resources/animations/playerRunLeft.png",
            "src/resources/animations/playerRunRight.png",
            "src/resources/animations/playerAttackUp.png",
            "src/resources/animations/playerAttackLeft.png",
            "src/resources/animations/playerAttackRight.png",
            "src/resources/animations/playerAttackDown.png",
            "src/resources/animations/playerWallSlideLeft.png",
            "src/resources/animations/playerWallSlideRight.png",
            "src/resources/animations/playerJumpLeft.png",
            "src/resources/animations/playerJumpRight.png",
            "src/resources/animations/playerFallLeft.png",
            "src/resources/animations/playerFallRight.png"
    }};

    for (std::size_t i = 0; i < playerAnimationCount; i++) {
        playerTextures[i] = LoadTexture(playerAimationPaths[i]);
        int frameCount = playerTextures[i].width / 32.0f;
        playerAnimations[i] = AnimationClip{&playerTextures[i], frameCount, 12.0f, true, false};
    }   

    // enemies 
    constexpr std::array<const char*, enemyFlyerAnimationCount> enemyFlyerAnimationPaths = {{
        "src/resources/animations/flyEnemy.png"
    }};

    for (std::size_t i = 0; i < enemyFlyerAnimationCount; i++) {
        enemyFlyerTextures[i] = LoadTexture(enemyFlyerAnimationPaths[i]);
        int frameCount = enemyFlyerTextures[i].width / 16.0f;
        enemyFlyerAnimations[i] = AnimationClip{&enemyFlyerTextures[i], frameCount, 12.0f, true, false};
    }

     constexpr std::array<const char*, enemyWalkerAnimationCount> enemyWalkerAnimationPaths = {{
        "src/resources/animations/bugWalkLeft.png",
        "src/resources/animations/bugWalkRight.png"
    }};

    for (std::size_t i = 0; i < enemyWalkerAnimationCount; i++) {
        enemyWalkerTextures[i] = LoadTexture(enemyWalkerAnimationPaths[i]);
        int frameCount = enemyWalkerTextures[i].width / 16.0f;
        enemyWalkerAnimations[i] = AnimationClip{&enemyWalkerTextures[i], frameCount, 12.0f, true, false};
    }


    // death poofs
    constexpr std::array<const char*, deathPoofCount> deathPoofAnimationPaths = {{
        "src/resources/animations/deathPoof1.png",
    }};

    for (std::size_t i = 0; i < deathPoofCount; i++) {
        deathPoofTextures[i] = LoadTexture(deathPoofAnimationPaths[i]);
        int frameCount = deathPoofTextures[i].width / 64.0f;
        deathPoofAnimations[i] = AnimationClip{&deathPoofTextures[i], frameCount, 12.0f, false, false};
    }

    // gold nugget textures
    constexpr std::array<const char*, goldTextureCount> goldTexturePaths = {{
        "src/resources/goldNugget.png",
    }};

     for (std::size_t i = 0; i < goldTextureCount; i++) {
        goldNuggetTextures[i] = LoadTexture(goldTexturePaths[i]);
    }

    // render textures 
    lightMap = LoadRenderTexture(Globals::screenWidth, Globals::screenHeight);
    target = LoadRenderTexture(Globals::screenWidth, Globals::screenHeight);
    SetTextureFilter(lightMap.texture, TEXTURE_FILTER_POINT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
    SetTextureWrap(target.texture, TEXTURE_WRAP_CLAMP);

    // misc. textures
    bulletTexture = LoadTexture("src/resources/bullet.png");
    enemyBulletTexture = LoadTexture("src/resources/enemyBullet.png");
    background1 = LoadTexture("src/resources/bg1.png");
    background2 = LoadTexture("src/resources/bg2.png");
    shopBackground = LoadTexture("src/resources/shopBackground.png");
    wallTile = LoadTexture("src/resources/wallTile.png");
    startScreen = LoadTexture("src/resources/startScreen.png");
    pauseScreen = LoadTexture("src/resources/pauseScreen.png");
    gameOverScreen = LoadTexture("src/resources/gameOverScreen.png");
    winScreen = LoadTexture("src/resources/winScreen.png");

    // shaders
    hitShader = LoadShader(0, "src/resources/shaders/hitFlash.fs");
    chargeShader = LoadShader(0, "src/resources/shaders/chargeUp.fs");

    // crt
    crtShader = LoadShader(0, SHADER_DIR "crt.fs");
    crtShaderLoc = GetShaderLocation(crtShader, "resolution");

}

void Assets::LoadAudio(){
    AttachAudioMixedProcessor(soundSystem.ProcessAudio);
    constexpr std::array<const char*, soundCount> soundPaths = {{
        "src/resources/sounds/bulletThrow.wav",
        "src/resources/sounds/bulletBreak.wav",
        "src/resources/sounds/deathPoof.wav",
        "src/resources/sounds/goldPickupSound.wav",
        "src/resources/sounds/coin.wav"
    }};

    for (std::size_t i = 0; i < soundCount; i++) {
        sounds[i] = LoadSound(soundPaths[i]);
    }

    constexpr std::array<const char*, 1> musicPaths = {{
        "src/resources/music/background.wav",
    }};

    for (std::size_t i = 0; i < 1; i++) {
        musicTracks[i] = LoadMusicStream(musicPaths[i]);
        SetMusicVolume(musicTracks[0], 0.5f);
        musicTracks[i].looping = true;
        PlayMusicStream(musicTracks[i]);
    }
}

void Assets::UnloadAssets(){
    
    for (Texture2D& texture : playerTextures) {
        if (texture.id != 0) UnloadTexture(texture);
    }
    for (Texture2D& texture : enemyFlyerTextures) {
        if (texture.id != 0) UnloadTexture(texture);
    }
    for (Texture2D& texture : enemyWalkerTextures) {
        if (texture.id != 0) UnloadTexture(texture);
    }
    for (Texture2D& texture : deathPoofTextures) {
        if (texture.id != 0) UnloadTexture(texture);
    }
    for (Texture2D& texture : goldNuggetTextures) {
        if (texture.id != 0) UnloadTexture(texture);
    }
    
    if (wallTile.id != 0) UnloadTexture(wallTile);
    if (shopBackground.id != 0) UnloadTexture(shopBackground);
    if (background2.id != 0) UnloadTexture(background2);
    if (background1.id != 0) UnloadTexture(background1);
    if (bulletTexture.id != 0) UnloadTexture(bulletTexture);
    if (enemyBulletTexture.id != 0) UnloadTexture(enemyBulletTexture);
    if (target.id != 0) UnloadRenderTexture(target);
    if (lightMap.id != 0) UnloadRenderTexture(lightMap);
    if (startScreen.id != 0) UnloadTexture(startScreen);
    if (pauseScreen.id != 0) UnloadTexture(pauseScreen);
    if (gameOverScreen.id != 0) UnloadTexture(gameOverScreen);
    if (winScreen.id != 0) UnloadTexture(winScreen);
    if (hitShader.id != 0)  UnloadShader(hitShader);
    if (chargeShader.id != 0)  UnloadShader(chargeShader);
    if (crtShader.id != 0)  UnloadShader(crtShader);

}

void Assets::UnloadAudio() {
    for (Sound& sound : sounds) {
        UnloadSound(sound);
    }
    for (Music& track : musicTracks) {
        UnloadMusicStream(track);
    }
}