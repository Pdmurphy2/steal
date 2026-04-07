#include "Game.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <SDL2/SDL.h>
#include "Global.h"
#include "Level.hpp"

using namespace std;

Game::Game() {}

Game::~Game() {
    cleanup();
}

int Game::error(const string& s) {
    cerr << s << "! SDL Error: " << SDL_GetError() << endl;
    return -1;
}

int Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        return error("SDL could not initialize");

    window = SDL_CreateWindow("STEAL!", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_W, SCREEN_H, SDL_WINDOW_SHOWN);
    if (window == NULL)
        return error("Window could not be created");

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL)
        return error("Renderer could not be created");

    return 0;
}

void Game::cleanup() {
    level.reset();  // Unique ptr reset

    if (renderer != nullptr) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if (window != nullptr) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    SDL_Quit();
}

int Game::loadLevel(const string& filePath) {
    level.reset(); // Unique ptr reset

    try {
        level = make_unique<Level>(renderer, filePath);
    } 
    catch (const exception& e) {
        return error(e.what());
    }

    return 0;
}

void Game::handleEvents() {
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
            break;
        }

        level->handleEvent(event);
    }
}

void Game::update() {
    level->update(DELTA_TIME);
}

void Game::draw() {
    SDL_SetRenderDrawColor(renderer, BLACK, 0xFF);
    SDL_RenderClear(renderer);

    level->draw();

    SDL_RenderPresent(renderer);
}

int Game::run() {
    if (init() != 0)
        return -1;

    if (loadLevel("levels/level1.txt") != 0)
        return -1;

    running = true;

    while (running) {
        handleEvents();
        update();
        draw();
        SDL_Delay(1000 / 60);
    }

    return 0;
}
