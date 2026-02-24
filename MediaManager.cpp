#include <map>
#include <string>
#include <SDL2/SDL.h>
#include <iostream>
#include "MediaManager.hpp"

MediaManager::MediaManager() {
    
}

MediaManager& MediaManager::GetInstance() {
    static MediaManager instance; 
    return instance;
} 

SDL_Texture* MediaManager::Read(SDL_Renderer* renderer, std::string fileName, int& w, int& h) {
    //If the image has not already been added
    if (images.find(fileName)==images.end()) {
        SDL_Surface* bitmap = SDL_LoadBMP(("resources/sprites/" + fileName).c_str());
        if (!bitmap) {
            std::cerr << SDL_GetError() << '\n';
            throw "Could not read " + fileName + " file";
        }

        SDL_Texture* text = SDL_CreateTextureFromSurface(renderer, bitmap);
        SDL_FreeSurface(bitmap);
        if (!text) {
            std::cerr << SDL_GetError() << '\n';
            throw "Failed to create texture";
        }

        images[fileName] = text;
    }
    SDL_Texture* result = images[fileName];
    SDL_QueryTexture(result, NULL, NULL, &w, &h);
    return result;
}

MediaManager::~MediaManager() {
    for (auto entry:images) SDL_DestroyTexture(entry.second);
}
