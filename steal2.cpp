#include <iostream>
#include <SDL2/SDL.h>
#include "Player.hpp"
#include "Camera.hpp"
#include "RigidBody.hpp"
#include "Physics.hpp"
#include "ArrowIndicator.hpp"
#include "Collectible.hpp"
#include "Global.h"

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
    
    if (init(window, renderer, 640, 480) != 0)
        return -1;

    SDL_Event event;
    Player player = Player("SpritesPlayer.bmp", renderer);
    RigidBody box = RigidBody({200, 390}, 80, 40, true);
    RigidBody box1 = RigidBody({500, 360}, 80, 80, true);
    RigidBody box2 = RigidBody({900, 420}, 120, 20, true);
    RigidBody floor = RigidBody({0, LEVEL_H - 10}, LEVEL_W, 10, true);
    RigidBody leftWall = RigidBody({0, 0}, 10, LEVEL_H, true);
    RigidBody rightWall = RigidBody({LEVEL_W - 10, 0}, 10, LEVEL_H, true);
    RigidBody MetalObjects[] = {
        RigidBody({100, 0}, 25, 25, false, "metal"), //Can
        RigidBody({450, 300}, 10, 10, true, "metal") //Post
    };
    RigidBody HazardObjects[] = {
        RigidBody({0, 100}, 100, 100, false, "hazard")
    };

    Camera cam(SCREEN_W, SCREEN_H); // Camera screen size (pixels)
    cam.setWorldSize(LEVEL_W, LEVEL_H); // World boundaries to keep camera inside level (pixels)
    cam.setMaxLookAheadSpeed(player.getMaxSpeed()); // Set player max speed (pixel/second) for look ahead scaling
    ArrowIndicator arrowIndicator;
    Collectible crown(renderer, "crown.bmp", 250, 320);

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
        crown.checkCollectedBy(*player.Body);
        float playerCenterX = player.Body->Position.x + (player.Body->Width * 0.5f);
        cam.update(playerCenterX, player.Body->Velocity.x, 1.0/60.0);

        SDL_SetRenderDrawColor(renderer, BLACK, 0xFF);
        SDL_RenderClear(renderer);

        // Draw blocks in the level
        for (const auto &blockWorldRect : blocksWorld) {
            // Convert block from world space to screen space using camera conversion.
            SDL_Rect blockScreenRect = cam.worldToScreenRect(blockWorldRect);
            
            // Skip drawing if the block is fully off screen
            if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W) continue;
            
            // Reset fill color for the block
            SDL_SetRenderDrawColor(renderer, GRAY, 255);
            SDL_RenderFillRect(renderer, &blockScreenRect);
        }
        // Draw metal objects
        for (RigidBody rb : MetalObjects) {
            // Convert block from world space to screen space using camera conversion.
            SDL_Rect blockScreenRect = cam.worldToScreenRect(rb.GetRect());
            
            // Skip drawing if the block is fully off screen
            if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W) continue;
            
            // Reset fill color for the block
            SDL_SetRenderDrawColor(renderer, WHITE, 255);
            SDL_RenderFillRect(renderer, &blockScreenRect);

            // Draw a black outline on edges
            SDL_SetRenderDrawColor(renderer, GRAY, 255);
            SDL_RenderDrawRect(renderer, &blockScreenRect);
        }

        // Draw hazard objects
        for (RigidBody rb : HazardObjects) {
            // Convert block from world space to screen space using camera conversion
            SDL_Rect blockScreenRect = cam.worldToScreenRect(rb.GetRect());

            // Skip drawing if block is fully off screen
            if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W) continue;

            // Reset fill color for the block
            SDL_SetRenderDrawColor(renderer, RED, 255);
            SDL_RenderFillRect(renderer, &blockScreenRect);

            // Draw a black outline on edges
            SDL_SetRenderDrawColor(renderer, GRAY, 255);
            SDL_RenderDrawRect(renderer, &blockScreenRect);
        }

        arrowIndicator.drawMagnetArrows(renderer, cam, player, Physics::GetInstance().MetalObjects);
        crown.draw(cam);
        player.Draw(&cam);

        // Present renderer
        SDL_RenderPresent(renderer);
        SDL_Delay(1000/60); //ms per second / frames per second = ms per frame
    }

    cleanup(window, renderer);

    return 0;
}
