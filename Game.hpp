#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

class Level;

class Game {
public:
    Game();
    ~Game();

    int run();

private:
    static constexpr float DELTA_TIME = 1.0f / 60.0f;
    static const int BACKGROUND_MUSIC_VOLUME = 24;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Event event = {};
    bool running = false;
    Mix_Music* backgroundMusic = nullptr;
    std::size_t currentLevelIndex = 0;
    std::vector<std::string> levelFiles;
    std::unique_ptr<Level> level;

    int error(const std::string& s);
    int init();
    void cleanup();
    int loadLevelFiles();
    int loadLevel(const std::string& filePath);
    int loadCurrentLevel();
    void handleEvents();
    void update();
    void draw();
};
