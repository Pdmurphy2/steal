#include <SDL2/SDL.h>
#include <string>
#include "Sprite.hpp"
#include "MediaManager.hpp"
#include "Global.h"
#include "Math.hpp"

Sprite::Sprite(SDL_Renderer* _renderer, std::string name) {
    renderer = _renderer;
    texture = MediaManager::GetInstance().Read(renderer, name.c_str(), src.w, src.h);
    src.x=0; 
    src.y=0;
    // src.w *= PIXEL_SCALING;
    // src.h *= PIXEL_SCALING;
    src.w = 16;
    src.h = 16;
    dst.w=src.w;
    dst.h=src.h;
}

void Sprite::Draw() {
    SDL_RenderCopy(renderer, texture, &src, &dst);
}

void Sprite::Move(int x, int y) {
    dst.x = x;
    dst.y = y;
}

void Sprite::SetSize(int width, int height) {
    dst.w = width;
    dst.h = height;
}

Vector2 Sprite::Size() {
    return Vector2(dst.w, dst.h);
}
