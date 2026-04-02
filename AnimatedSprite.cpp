#include <SDL2/SDL.h>
#include <string>
#include "AnimatedSprite.hpp"
#include "MediaManager.hpp"
#include "Math.hpp"

AnimatedSprite::AnimatedSprite(SDL_Renderer* _renderer, std::vector<std::string> filenames, bool _animated, int _framerate) : Sprite(_renderer, filenames[0]), advanceFrame(60 / _framerate){
    for (std::string filename : filenames) {
        textures.push_back(MediaManager::GetInstance().Read(renderer, filename.c_str(), src.w, src.h));
    }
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
    SDL_RenderCopy(renderer, textures[frame], &src, &dst);
}

void AnimatedSprite::Set(int _frame) {
    frame = _frame % textures.size();
}

void AnimatedSprite::Play() {
    animated = true;
}

void AnimatedSprite::Pause() {
    animated = false;
}
