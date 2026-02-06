#include <iostream>
#include <SDL2/SDL.h>
#include "Player.hpp"

using namespace std;

int error(string s) {
    cerr << s << "! SDL Error: " << SDL_GetError() << endl;
    return -1;
}

int init(SDL_Window* &window, SDL_Renderer* &renderer, int width, int height) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return error("SDL could not initialize");

    // Create window
    window = SDL_CreateWindow("STEAL!", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN);
    if (window == NULL) return error("Window could not be created");

    // Create renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) return error("Renderer could not be created");

    return 0;
}

void cleanup(SDL_Window* &window, SDL_Renderer* &renderer) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(int argc, char* args[]) {
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Event event;
    Player player;

    if (init(window, renderer, 640, 480) != 0)
        return -1;

    SDL_Surface* surface = SDL_LoadBMP("image.bmp");
    if (surface == NULL) return error("Could not read image.bmp file");
    SDL_Texture* character = SDL_CreateTextureFromSurface(renderer, surface);
    if (character == NULL) return error("Failed to create character texture");
    SDL_Rect src = {0, 0, 32, 32};
    SDL_Rect dst = {0, 0, src.w, src.h};

    // Main loop
    bool running = true;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
                break;
            }
            SDL_Keycode key = event.key.keysym.sym;
            if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
                if (key == SDLK_a || key == SDLK_LEFT)
                    player.MoveLeft = true;
                else if (key == SDLK_d || key == SDLK_RIGHT)
                    player.MoveRight = true;
                else if (key == SDLK_w || key == SDLK_UP || key == SDLK_SPACE)
                    player.Jump();
            } else if (event.type == SDL_KEYUP) {
                if (key == SDLK_a || key == SDLK_LEFT)
                    player.MoveLeft = false;
                else if (key == SDLK_d || key == SDLK_RIGHT)
                    player.MoveRight = false;
            }
        }

        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 150, 0, 0, 0xFF);   

        player.Move(1.0/60.0);
        dst.x = player.Position.x;
        dst.y = player.Position.y;

        SDL_RenderCopy(renderer, character, &src, &dst);

        // Present renderer
        SDL_RenderPresent(renderer);
        SDL_Delay(1000/60); //ms per second / frames per second = ms per frame
    }

    cleanup(window, renderer);

    return 0;
}
