#pragma once
#include <raylib.h>
#include <array>

class SoundSystem {

    public:
        SoundSystem();
        ~SoundSystem() = default;

        static void ProcessAudio(void *buffer, unsigned int frames);
        std::array<Sound, 2> sounds{};
        std::array<Music, 1> musicTracks{};

    private:
        static float m_exponent;                 // Audio exponentiation value
        static float m_averageVolume[400];   // Average volume history
        static float m_volume;  // Volume multiplier (0.0 = mute, 1.0 = original volume)

};