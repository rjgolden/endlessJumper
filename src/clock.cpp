#include "clock.hpp"
#include <time.h>

Clock::Clock() {}
Clock::~Clock() {}

void Clock::UpdateClockLocalTime(){
    time_t rawtime;
    struct tm *timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    // Updating time data
    second = timeinfo->tm_sec;
    minute = timeinfo->tm_min;
    hour = timeinfo->tm_hour;
} 


void Clock::UpdateClock(float deltaTime)
{
    static float elapsed = 0.0f;

    elapsed += deltaTime;
    if (elapsed < 1.0f)
        return;
    elapsed -= 1.0f;

    second++;

    if (second >= 60){
        second = 0;
        minute++;

        if (minute >= 60){
            minute = 0;
            hour++;

            if (hour >= 24)
                hour = 0;
        }
    }
}

void Clock::DrawClock(Vector2 position, int fontSize, float scale, Color color){
    // Draw clock using default raylib font
    // Get pointer to formated clock time string
    // WARNING: Pointing to an internal static string that is reused between TextFormat() calls
    const char *clockTime = TextFormat("%02i:%02i:%02i", hour, minute, second);
    DrawText(clockTime, position.x*scale, position.y*scale, fontSize*scale, color);
}