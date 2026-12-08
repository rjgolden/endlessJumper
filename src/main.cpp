#include "game.hpp"

int main() {
    InitWindow(Globals::screenWidth, Globals::screenHeight, "meatJumpShooter");
    ChangeDirectory(GetApplicationDirectory());
    SetTargetFPS(144);
    InitAudioDevice();
        Game game;
        game.run();
    Assets::UnloadSounds();
    Assets::UnloadAssets();
    CloseAudioDevice(); 
    CloseWindow();
}