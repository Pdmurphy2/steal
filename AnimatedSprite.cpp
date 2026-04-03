#include <SDL2/SDL.h>
#include <string>
#include "AnimatedSprite.hpp"
#include "MediaManager.hpp"
#include "Math.hpp"

AnimatedSprite::AnimatedSprite(SDL_Renderer* _renderer, std::string spritesheet, bool _animated, int _framerate) : Sprite(_renderer, spritesheet), advanceFrame(60 / _framerate){
    animated = _animated;
    framerate = _framerate;
}

void AnimatedSprite::Draw() {
    if (animated && advanceFrame.Get()) {
        //Advance the frame
        Set(frame + 1);
        //Reset the timer
        advanceFrame.Restart();
    }
    src.x = frame * 16;
    src.y = 3 * 16;
    SDL_RenderCopy(renderer, texture, &src, &dst);
}

void AnimatedSprite::Set(int _frame) {
    frame = _frame % 4;
}

void AnimatedSprite::Play() {
    animated = true;
}

void AnimatedSprite::Pause() {
    animated = false;
}
