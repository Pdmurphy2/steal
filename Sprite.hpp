#pragma once

#include <SDL2/SDL.h>
#include <string>
#include "Math.hpp"

class Sprite{
protected:
    SDL_Texture* texture;
    SDL_Rect src, dst;
    SDL_Renderer* renderer;

public:
    Sprite(SDL_Renderer* _renderer, std::string name);
    void Draw();
    void Move(int x, int y);
    void SetSize(int width, int height);
    Vector2 Size();
};
