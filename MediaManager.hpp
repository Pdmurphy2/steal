#pragma once

#include <map>
#include <string>
#include <SDL2/SDL.h>

class MediaManager{
    std::map<std::string, SDL_Texture*> images;

public:
    MediaManager();
    static MediaManager& GetInstance();
    SDL_Texture* Read(SDL_Renderer* renderer, std::string fileName, int& w, int& h);
    ~MediaManager();
};
