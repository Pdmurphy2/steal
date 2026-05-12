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
        level->setCameraZoom(cameraZoom);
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

void Game::setCameraZoom(float zoom) {
    cameraZoom = zoom;

    if (level != nullptr)
        level->setCameraZoom(cameraZoom);
}

bool Game::handleCameraZoomInput(SDL_Keycode key) {
    if (key == SDLK_1 || key == SDLK_KP_1) {
        setCameraZoom(NORMAL_CAMERA_ZOOM);
        return true;
    }

    if (key == SDLK_2 || key == SDLK_KP_2) {
        setCameraZoom(ZOOMED_CAMERA_ZOOM);
        return true;
    }

    return false;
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

        if (handleCameraZoomInput(key))
            return;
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

    if (handleCameraZoomInput(key))
        return;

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

        //adding parallax Background here
    SDL_Surface* bg_surface = SDL_LoadBMP("./resources/sprites/BG.bmp");
    SDL_Surface* buildings_surface = SDL_LoadBMP("./resources/sprites/BGbuildings.bmp");
    SDL_Surface* farbuildings_surface = SDL_LoadBMP("./resources/sprites/BGfarbuildings.bmp");
    SDL_Surface* foreground_surface = SDL_LoadBMP("./resources/sprites/BGforeground.bmp");

    SDL_Texture* bg_texture = SDL_CreateTextureFromSurface(renderer,bg_surface);
    SDL_Texture* buildings_texture = SDL_CreateTextureFromSurface(renderer,buildings_surface);
    SDL_Texture* farbuildings_texture = SDL_CreateTextureFromSurface(renderer,farbuildings_surface);
    SDL_Texture* foreground_texture = SDL_CreateTextureFromSurface(renderer,foreground_surface);

    SDL_FreeSurface(bg_surface);
    SDL_FreeSurface(buildings_surface);
    SDL_FreeSurface(farbuildings_surface);
    SDL_FreeSurface(foreground_surface);

    SDL_Rect bg;
    bg.x=0;
    bg.y=0;
    bg.w=640;
    bg.h=480;

    SDL_Rect bg2;
    bg2.x=-639;
    bg2.y=0;
    bg2.w=640;
    bg2.h=480;

    SDL_Rect building;
    building.x=0;
    building.y=0;
    building.w=640;
    building.h=480;

    SDL_Rect building2;
    building2.x=-639;
    building2.y=0;
    building2.w=640;
    building2.h=480;

    SDL_Rect farbuilding;
    farbuilding.x=0;
    farbuilding.y=0;
    farbuilding.w=640;
    farbuilding.h=480;

    SDL_Rect farbuilding2;
    farbuilding2.x=-639;
    farbuilding2.y=0;
    farbuilding2.w=640;
    farbuilding2.h=480;

    SDL_Rect foreground;
    foreground.x=0;
    foreground.y=0;
    foreground.w=640;
    foreground.h=480;

    SDL_Rect foreground2;
    foreground2.x=0;
    foreground2.y=0;
    foreground2.w=640;
    foreground2.h=480;

     if(bg.x >639){ bg.x = -639;}
    if(bg2.x >639){ bg2.x = -639;}

    if(building.x >639){ building.x = -639;}
    if(building2.x >639){ building2.x = -639;}

    if(farbuilding.x >639){ farbuilding.x = -639;}
    if(farbuilding2.x >639){ farbuilding2.x = -639;}

    if(foreground.x >639){ foreground.x = -639;}
    if(foreground2.x >639){ foreground2.x = -639;}

    SDL_RenderCopy(renderer, bg_texture, NULL, &bg);
    SDL_RenderCopy(renderer, bg_texture, NULL, &bg2);

    SDL_RenderCopy(renderer, farbuildings_texture, NULL, &farbuilding);
    SDL_RenderCopy(renderer, farbuildings_texture, NULL, &farbuilding2);

    SDL_RenderCopy(renderer, buildings_texture, NULL, &building);
    SDL_RenderCopy(renderer, buildings_texture, NULL, &building2);

    SDL_RenderCopy(renderer, foreground_texture, &foreground, &foreground);
    SDL_RenderCopy(renderer, foreground_texture, NULL, &foreground2);
    //end parallax background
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
