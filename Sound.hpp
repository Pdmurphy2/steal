#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

class Player {
public:
    Player();
    ~Player();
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

void Player::loadSounds() {
    pullSound = Mix_LoadWAV("resources/audio/magnetPull_final.wav");
    pushSound = Mix_LoadWAV("resources/audio/magnet repel_final.wav");
    jumpSound = Mix_LoadWAV("resources/audio/jump.wav");
}

void Player::unloadSounds() {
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

void Player::playPullSound() {
    if (pullSound == nullptr || pullChannel != -1)
        return;

    pullChannel = Mix_PlayChannel(-1, pullSound, -1);
}

void Player::playPushSound() {
    if (pushSound == nullptr || pushChannel != -1)
        return;

    pushChannel = Mix_PlayChannel(-1, pushSound, -1);
}

void Player::playJumpSound() {
    if (jumpSound == nullptr)
        return;

    Mix_PlayChannel(-1, jumpSound, 0);
}

void Player::stopPullSound() {
    if (pullChannel == -1)
        return;

    Mix_HaltChannel(pullChannel);
    pullChannel = -1;
}

void Player::stopPushSound() {
    if (pushChannel == -1)
        return;

    Mix_HaltChannel(pushChannel);
    pushChannel = -1;
}