#pragma once

#include <memory>
#include <string>
#include <SDL2/SDL.h>

class Level;

class Game {
public:
    Game();
    ~Game();

    int run();

private:
    static constexpr float DELTA_TIME = 1.0f / 60.0f;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Event event = {};
    bool running = false;
    std::unique_ptr<Level> level;

    int error(const std::string& s);
    int init();
    void cleanup();
    int loadLevel(const std::string& filePath);
    void handleEvents();
    void update();
    void draw();
};
