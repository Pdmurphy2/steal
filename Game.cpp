#include "Game.hpp"

#include <filesystem>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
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

bool Game::isConfirmInput(SDL_Keycode key) {
    return key == SDLK_RETURN || key == SDLK_KP_ENTER;
}

int Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0)
        return error("SDL could not initialize");

    window = SDL_CreateWindow("STEAL!", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_W, SCREEN_H, SDL_WINDOW_SHOWN);
    if (window == NULL)
        return error("Window could not be created");

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL)
        return error("Renderer could not be created");

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        cerr << "SDL_mixer could not initialized. SDL_mixer Error: " << Mix_GetError() << endl;
        return -1;
    }

    // Later, once the menu is set up, we will wait till start is selected or pause when the game is paused
    backgroundMusic = Mix_LoadMUS("resources/audio/BackgroundMusic.ogg");
    if (backgroundMusic == nullptr) {
        cerr << "Background music canoot be loaded. SDL_mixer Error: " << Mix_GetError() << endl;
        return -1;
    }

    if (Mix_PlayMusic(backgroundMusic, -1) < 0) {
        cerr << "Background music wouldn't play. SDL_mixer Error: " << Mix_GetError() << endl;
        return -1;
    }

    Mix_VolumeMusic(BACKGROUND_MUSIC_VOLUME);

    return 0;
}

void Game::cleanup() {
    level.reset();  // Unique ptr reset

    if (backgroundMusic != nullptr) {
        Mix_HaltMusic();
        Mix_FreeMusic(backgroundMusic);
        backgroundMusic = nullptr;
    }

    Mix_CloseAudio();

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

int Game::loadLevelFiles() {
    const string levelsDirectory = "levels";
    const string prefix = "level";

    currentLevelIndex = 0;
    selectedLevelIndex = 0;
    levelFiles.clear();

    try {
        // Store by level number so level10.txt does not come before level2.txt
        map<int, string> levels;

        for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(levelsDirectory)) {
            if (!entry.is_regular_file())
                continue;

            const std::filesystem::path filePath = entry.path();
            if (filePath.extension() != ".txt")
                continue;

            const string fileStem = filePath.stem().string();
            if (fileStem.size() < prefix.size())
                continue;

            // The file name must start with "level"
            const string filePrefix = fileStem.substr(0, prefix.size());
            if (filePrefix != prefix)
                continue;

            // Everything after "level" should be a number: (ex: '1')
            const string levelNumberText = fileStem.substr(prefix.size());
            if (levelNumberText.empty())
                continue;

            bool isNumber = true;
            for (char ch : levelNumberText) {
                if (ch < '0' || ch > '9') {
                    isNumber = false;
                    break;
                }
            }

            if (!isNumber)
                continue;

            int levelNumber = stoi(levelNumberText);
            levels[levelNumber] = filePath.string();
        }

        if (levels.empty())
            return error("No level files named level#.txt were found in the levels folder");

        for (const pair<const int, string>& discoveredLevel : levels) {
            levelFiles.push_back(discoveredLevel.second);
        }
    }
    catch (const std::filesystem::filesystem_error& e) {
        return error(e.what());
    }

    return 0;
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

int Game::loadCurrentLevel() {
    return loadLevel(levelFiles[currentLevelIndex]);
}

int Game::restartCurrentLevel() {
    return loadCurrentLevel();
}

void Game::clearCurrentLevelInput() {
    if (level != nullptr)
        level->clearPlayerInput();
}

bool Game::startGame() {
    if (level == nullptr && loadCurrentLevel() != 0)
        return false;

    clearCurrentLevelInput();

    gameState = GameState::Playing;
    Mix_ResumeMusic();
    return true;
}

bool Game::startSelectedLevel() {
    if (levelFiles.empty())
        return false;

    currentLevelIndex = selectedLevelIndex;
    if (loadCurrentLevel() != 0)
        return false;

    clearCurrentLevelInput();

    gameState = GameState::Playing;
    Mix_ResumeMusic();
    return true;
}

void Game::openLevelSelect(GameState returnState) {
    selectedLevelIndex = currentLevelIndex;
    levelSelectReturnState = returnState;
    clearCurrentLevelInput();
    gameState = GameState::LevelSelect;
}

void Game::pauseGame() {
    if (gameState != GameState::Playing)
        return;

    clearCurrentLevelInput();

    gameState = GameState::Paused;
    Mix_PauseMusic();
}

void Game::resumeGame() {
    if (gameState != GameState::Paused)
        return;

    clearCurrentLevelInput();

    gameState = GameState::Playing;
    Mix_ResumeMusic();
}

void Game::handleEvents() {
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
            break;
        }

        switch (gameState) {
            case GameState::Menu:
                handleMenuEvent(event);
                break;
            case GameState::LevelSelect:
                handleLevelSelectEvent(event);
                break;
            case GameState::Playing:
                handlePlayingEvent(event);
                break;
            case GameState::Paused:
                handlePausedEvent(event);
                break;
        }
    }
}

void Game::handleMenuEvent(const SDL_Event& currentEvent) {
    if (currentEvent.type != SDL_KEYDOWN || currentEvent.key.repeat != 0)
        return;

    const SDL_Keycode key = currentEvent.key.keysym.sym;
    if (isConfirmInput(key)) {
        if (!startGame())
            running = false;
        return;
    }

    if (key == SDLK_l) {
        openLevelSelect(GameState::Menu);
        return;
    }

    if (key == SDLK_ESCAPE)
        running = false;
}

void Game::handleLevelSelectEvent(const SDL_Event& currentEvent) {
    if (currentEvent.type != SDL_KEYDOWN || currentEvent.key.repeat != 0)
        return;

    const SDL_Keycode key = currentEvent.key.keysym.sym;
    if (key == SDLK_ESCAPE) {
        gameState = levelSelectReturnState;
        return;
    }

    if (isConfirmInput(key)) {
        if (!startSelectedLevel())
            running = false;
        return;
    }

    if (levelFiles.empty())
        return;

    // Wrap around so the player can cycle through the list in either direction
    if (key == SDLK_w || key == SDLK_UP) {
        if (selectedLevelIndex == 0)
            selectedLevelIndex = levelFiles.size() - 1;
        else
            selectedLevelIndex--;
        return;
    }

    if (key == SDLK_s || key == SDLK_DOWN) {
        selectedLevelIndex++;
        if (selectedLevelIndex >= levelFiles.size())
            selectedLevelIndex = 0;
    }
}

void Game::handlePlayingEvent(const SDL_Event& currentEvent) {
    if (currentEvent.type == SDL_KEYDOWN && currentEvent.key.repeat == 0) {
        const SDL_Keycode key = currentEvent.key.keysym.sym;
        if (key == SDLK_ESCAPE || key == SDLK_p) {
            pauseGame();
            return;
        }
    }

    if (level != nullptr)
        level->handleEvent(currentEvent);
}

void Game::handlePausedEvent(const SDL_Event& currentEvent) {
    if (currentEvent.type != SDL_KEYDOWN || currentEvent.key.repeat != 0)
        return;

    const SDL_Keycode key = currentEvent.key.keysym.sym;
    if (key == SDLK_ESCAPE || key == SDLK_p || isConfirmInput(key)) {
        resumeGame();
        return;
    }

    if (key == SDLK_l) {
        openLevelSelect(GameState::Paused);
        return;
    }

    if (key == SDLK_r) {
        if (restartCurrentLevel() != 0) {
            running = false;
            return;
        }

        gameState = GameState::Playing;
        Mix_ResumeMusic();
    }
}

void Game::update() {
    if (gameState != GameState::Playing || level == nullptr)
        return;

    level->update(DELTA_TIME);

    if (level->hasFailed()) {
        if (restartCurrentLevel() != 0)
            running = false;
        return;
    }

    if (!level->isComplete())
        return;

    currentLevelIndex++;
    if (currentLevelIndex >= levelFiles.size())
        currentLevelIndex = 0;

    if (loadCurrentLevel() != 0)
        running = false;
}

void Game::drawMenuOverlay() {
    menuRenderer.drawMainMenu(renderer);
}

void Game::drawLevelSelectOverlay() {
    menuRenderer.drawLevelSelectMenu(renderer, selectedLevelIndex, levelFiles.size());
}

void Game::drawPauseOverlay() {
    menuRenderer.drawPauseMenu(renderer);
}

void Game::draw() {
    SDL_SetRenderDrawColor(renderer, BLACK, 0xFF);
    SDL_RenderClear(renderer);

    if (level != nullptr)
        level->draw();

    if (gameState == GameState::Menu)
        drawMenuOverlay();
    else if (gameState == GameState::LevelSelect)
        drawLevelSelectOverlay();
    else if (gameState == GameState::Paused)
        drawPauseOverlay();

    SDL_RenderPresent(renderer);
}

int Game::run() {
    if (init() != 0)
        return -1;

    if (loadLevelFiles() != 0)
        return -1;

    running = true;
    gameState = GameState::Menu;

    while (running) {
        handleEvents();
        update();
        draw();
        SDL_Delay(1000 / 60);
    }

    return 0;
}
