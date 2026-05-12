#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

class Sound
{
    public:
        Sound();
        ~Sound();
        void loadSounds();
        void unloadSounds();
        void playPullSound();
        void playPushSound();
        void playJumpSound();
        void stopPullSound();
        void stopPushSound();
    private:
        Mix_Chunk* pullSound = nullptr;
        Mix_Chunk* pushSound = nullptr;
        Mix_Chunk* jumpSound = nullptr;
        int pullChannel = -1;
        int pushChannel = -1;
};
