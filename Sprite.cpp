#include <SDL2/SDL.h>
#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include "Sprite.hpp"
#include "MediaManager.hpp"

Sprite::Sprite(SDL_Renderer* _renderer, int count, std::string fName, std::string extension) {
    std::stringstream ss;
    ss << fName << 0 << extension;
    textures.push_back(MediaManager::GetInstance().Read(renderer, ss.str().c_str(), src.w, src.h));
    src.x=0; 
    src.y=0;
    dst.w=src.w; dst.h=src.h;
    renderer = _renderer;
}

void Sprite::Draw() {
    SDL_RenderCopy(renderer, textures[0], &src, &dst);
}

void Sprite::Move(int x, int y) {
    dst.x = x;
    dst.y = y;
}
