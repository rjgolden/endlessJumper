#pragma once
#include <raylib.h>


class Clock {

    public:
        Clock();
        ~Clock();
        void UpdateClock(float deltaTime); // Update clock time
        void UpdateClockLocalTime(); // Update clock time
        void DrawClock(Vector2 position, int fontSize, float scale, Color color);
    
    private:
        int second{};   // Clock hand for seconds
        int minute{};   // Clock hand for minutes
        int hour{};     // Clock hand for hour
};