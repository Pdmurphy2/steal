#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "MenuRenderer.hpp"

class Level;

class Game {
public:
    Game();
    ~Game();

    int run();

private:
    static constexpr float DELTA_TIME = 1.0f / 60.0f;
    static constexpr float NORMAL_CAMERA_ZOOM = 1.0f;
    static constexpr float ZOOMED_CAMERA_ZOOM = 1.30f;
    static const int BACKGROUND_MUSIC_VOLUME = 24;

    enum class GameState {
        Menu,
        LevelSelect,
        Playing,
        Paused
    };

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Event event = {};
    bool running = false;
    Mix_Music* backgroundMusic = nullptr;
    SDL_Texture* parallaxBackgroundTexture = nullptr;
    SDL_Texture* parallaxFarBuildingsTexture = nullptr;
    SDL_Texture* parallaxBuildingsTexture = nullptr;
    SDL_Texture* parallaxForegroundTexture = nullptr;
    std::size_t currentLevelIndex = 0;
    std::size_t selectedLevelIndex = 0;
    std::vector<std::string> levelFiles;
    std::unique_ptr<Level> level;
    MenuRenderer menuRenderer;
    GameState gameState = GameState::Menu;
    GameState levelSelectReturnState = GameState::Menu;
    float cameraZoom = NORMAL_CAMERA_ZOOM;

    int error(const std::string& s);
    static bool isConfirmInput(SDL_Keycode key);
    SDL_Texture* loadTexture(const std::string& filePath);
    int loadParallaxTextures();
    void destroyParallaxTextures();
    int init();
    void cleanup();
    int loadLevelFiles();
    int loadLevel(const std::string& filePath);
    int loadCurrentLevel();
    int restartCurrentLevel();
    void clearCurrentLevelInput();
    bool startGame();
    bool startSelectedLevel();
    void openLevelSelect(GameState returnState);
    void setCameraZoom(float zoom);
    bool handleCameraZoomInput(SDL_Keycode key);
    void pauseGame();
    void resumeGame();
    void handleEvents();
    void handleMenuEvent(const SDL_Event& event);
    void handleLevelSelectEvent(const SDL_Event& event);
    void handlePlayingEvent(const SDL_Event& event);
    void handlePausedEvent(const SDL_Event& event);
    void update();
    void drawMenuOverlay();
    void drawLevelSelectOverlay();
    void drawPauseOverlay();
    void drawParallaxLayer(SDL_Texture* texture, float cameraX, float scrollFactor);
    void drawParallaxBackground();
    void draw();
};
