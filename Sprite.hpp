#pragma once

#include <SDL2/SDL.h>
#include <sstream>
#include <vector>
#include <string>

class Sprite{
private:
    std::vector<SDL_Texture*> textures;
    SDL_Rect src, dst;
    SDL_Renderer* renderer;

public:
    Sprite(SDL_Renderer* _renderer, int count, std::string name, std::string extension);
    void Draw();
    void Move(int x, int y);
};
