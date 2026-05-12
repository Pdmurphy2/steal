#include "Sound.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <string>

Sound::Sound() {
    loadSounds();
}

Sound::~Sound() {
    stopPullSound();
    stopPushSound();
    unloadSounds();
}

void Sound::loadSounds() {
    pullSound = Mix_LoadWAV("resources/audio/magnetPull.wav");
    pushSound = Mix_LoadWAV("resources/audio/magnetRepel.wav");
    jumpSound = Mix_LoadWAV("resources/audio/jump.wav");
}

void Sound::unloadSounds() {
    if (pullSound != nullptr) {
        Mix_FreeChunk(pullSound);
        pullSound = nullptr;
    }

    if (pushSound != nullptr) {
        Mix_FreeChunk(pushSound);
        pushSound = nullptr;
    }

    if (jumpSound != nullptr) {
        Mix_FreeChunk(jumpSound);
        jumpSound = nullptr;
    }
}

void Sound::playPullSound() {
    if (pullSound == nullptr || pullChannel != -1)
        return;

    pullChannel = Mix_PlayChannel(-1, pullSound, -1);
}

void Sound::playPushSound() {
    if (pushSound == nullptr || pushChannel != -1)
        return;

    pushChannel = Mix_PlayChannel(-1, pushSound, -1);
}

void Sound::playJumpSound() {
    if (jumpSound == nullptr)
        return;

    Mix_PlayChannel(-1, jumpSound, 0);
}

void Sound::stopPullSound() {
    if (pullChannel == -1)
        return;

    Mix_HaltChannel(pullChannel);
    pullChannel = -1;
}

void Sound::stopPushSound() {
    if (pushChannel == -1)
        return;

    Mix_HaltChannel(pushChannel);
    pushChannel = -1;
}