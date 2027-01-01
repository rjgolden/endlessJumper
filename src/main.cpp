#include "game.hpp"

int main() {
    InitWindow(Globals::screenWidth, Globals::screenHeight, "meatJumpShooter");
    #if !defined (PLATFORM_WEB)
    ChangeDirectory(GetApplicationDirectory());
    #endif
    SetTargetFPS(60);
    InitAudioDevice();
    Assets::LoadAssets();
    Assets::LoadAudio();
        Game game;
        game.run();
    Assets::UnloadAudio();
    Assets::UnloadAssets();
    CloseAudioDevice(); 
    CloseWindow();
}