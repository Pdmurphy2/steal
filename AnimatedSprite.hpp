#pragma once

#include <SDL2/SDL.h>
#include <string>
#include <vector>
#include "Math.hpp"
#include "Timer.hpp"
#include "Sprite.hpp"

class AnimatedSprite : public Sprite {
protected:
    std::vector<SDL_Texture*> textures;
    int frame = 0;
    bool animated = false;
    int framerate = 12;
    Timer advanceFrame;

public:
    AnimatedSprite(SDL_Renderer* _renderer, std::vector<std::string> filenames, bool _animated = true, int _framerate = 12);
    void Draw();
    void Play();
    void Pause();
    void Set(int _frame);
};
