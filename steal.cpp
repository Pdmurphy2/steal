#include <iostream>
#include <SDL2/SDL.h>
#include "Player.hpp"
#include "Camera.hpp"
#include "RigidBody.hpp"
#include "Physics.hpp"
#include "ArrowIndicator.hpp"

using namespace std;

const int LEVEL_W = 3000;
const int LEVEL_H = 480;

const int SCREEN_W = 640;
const int SCREEN_H = 480;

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
    RigidBody box = RigidBody({200, 390}, 80, 40, true, false);
    RigidBody floor = RigidBody({0, LEVEL_H - 10}, LEVEL_W, 10, true, false);
    RigidBody leftWall = RigidBody({0, 0}, 10, LEVEL_H, true, false);
    RigidBody rightWall = RigidBody({LEVEL_W - 10, 0}, 10, LEVEL_H, true, false);
    RigidBody MetalObjects[] = {
        RigidBody({100, 0}, 25, 25, false, true), //Can
        RigidBody({450, 300}, 10, 10, true, true) //Post
    };

    if (init(window, renderer, 640, 480) != 0)
        return -1;

    Camera cam(SCREEN_W, SCREEN_H); // Camera screen size (pixels)
    cam.setWorldSize(LEVEL_W, LEVEL_H); // World boundaries to keep camera inside level (pixels)
    cam.setMaxSpeed(player.getMaxSpeed()); // Set player max speed (pixel/second) for look ahead scaling
    ArrowIndicator arrowIndicator;

    SDL_Surface* surface = SDL_LoadBMP("player.bmp");
    if (surface == NULL) return error("Could not read image.bmp file");
    SDL_Texture* character = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (character == NULL) return error("Failed to create character texture");
    SDL_Rect src = {0, 0, 32, 32};
    SDL_Rect dst = {0, 0, src.w, src.h};

    // Blocks to show that side scrolling works
    SDL_Rect blocksWorld[] = {
        { 200,  390, 80, 40 },
        { 500,  360, 80, 80 },
        { 900,  420, 120, 20 },
        { 1400, 340, 160, 100 },
        { 2200, 410,  90, 30 },
        { 2700, 320, 200, 120 },
        { 0, LEVEL_H - 10, LEVEL_W, 10}, //floor
        { 0, 0, 10, LEVEL_H}, //left wall
        { LEVEL_W - 10, 0, 10, LEVEL_H}, //right wall
    };

    // Main loop
    bool running = true;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
                break;
            }
            player.Input(event);
        }

        Physics::GetInstance().Update(1.0/60.0);
        player.Update(1.0/60.0);
        cam.update(player.Body->Position.x + 16.0f, player.Body->Velocity.x, 1.0/60.0); // + 16.0f is to account for player's 32 width

        SDL_SetRenderDrawColor(renderer, 150, 0, 0, 0xFF);
        SDL_RenderClear(renderer);

        // Draw blocks in the level
        for (const auto &blockWorldRect : blocksWorld) {
            // Convert block from world space to screen space using the cam.apply()
            SDL_Rect blockScreenRect = cam.apply(blockWorldRect);
            
            // Skip drawing if the block is fully off screen
            if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W) continue;
            
            // Reset fill color for the block
            SDL_SetRenderDrawColor(renderer, 160, 160, 170, 255);
            SDL_RenderFillRect(renderer, &blockScreenRect);

            // Draw a black outline on edges
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderDrawRect(renderer, &blockScreenRect);
        }
        // Draw metal objects
        for (RigidBody rb : MetalObjects) {
            // Convert block from world space to screen space using the cam.apply()
            SDL_Rect blockScreenRect = cam.apply(rb.GetRect());
            
            // Skip drawing if the block is fully off screen
            if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W) continue;
            
            // Reset fill color for the block
            SDL_SetRenderDrawColor(renderer, 55, 55, 55, 255);
            SDL_RenderFillRect(renderer, &blockScreenRect);

            // Draw a black outline on edges
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderDrawRect(renderer, &blockScreenRect);
        }

        arrowIndicator.DrawMagnetArrows(renderer, cam, player, Physics::GetInstance().MetalObjects);

        dst.x = cam.applyX(player.Body->Position.x);
        dst.y = (int)player.Body->Position.y;

        SDL_RenderCopy(renderer, character, &src, &dst);

        // Present renderer
        SDL_RenderPresent(renderer);
        SDL_Delay(1000/60); //ms per second / frames per second = ms per frame
    }

    SDL_DestroyTexture(character);
    cleanup(window, renderer);

    return 0;
}
