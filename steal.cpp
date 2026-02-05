#include <iostream>
#include <SDL2/SDL.h>

using namespace std;

struct Player {
    bool moveLeft = false;
    bool moveRight = false;
    int direction() {
        if (moveRight == moveLeft) //SOCD or nothing
            return 0;
        if (moveRight) return 1;
        /* if (moveLeft) */ return -1;
    }
    SDL_Point position = {0, 0};
    SDL_Point velocity = {0, 0};
    int speed = 10;
};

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
    cout << "Arg[0] " << args[0] << endl;
    cout << "Arg[1] " << args[1] << endl;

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
    SDL_Rect src; src.x = 0; src.y = 0; src.w = 32; src.h = 32;
    SDL_Rect dst; dst.x = 0; dst.y = 0; dst.w = src.w; dst.h = src.h;

    // Main loop
    bool running = true;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
                break;
            }
            SDL_Keycode key = event.key.keysym.sym;
            if (event.type == SDL_KEYDOWN) {
                if (key == SDLK_a)
                    player.moveLeft = true;
                else if (key == SDLK_d)
                    player.moveRight = true;
                else if (key == SDLK_w)
                    player.velocity.y -= 15;
            } else if (event.type == SDL_KEYUP) {
                if (key == SDLK_a)
                    player.moveLeft = false;
                else if (key == SDLK_d)
                    player.moveRight = false;
            }
        }

        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 150, 0, 0, 0xFF);   

        player.velocity.x += player.direction();
        if (player.velocity.x > player.speed) player.velocity.x = player.speed;
        if (player.velocity.x < -player.speed) player.velocity.x = -player.speed;
        player.velocity.y += 1;

        dst.x += player.velocity.x;
        dst.y += player.velocity.y;

        if (dst.x < 0) {
            dst.x = 0; 
            player.velocity.x = 0;
        } if (dst.x > 640 - 32) {
            dst.x = 640 - 32;
            player.velocity.x = 0;
        }
        if (dst.y > 480 - 32) {
            dst.y = 480 - 32;
            if (player.velocity.y > 0)
                player.velocity.y = 0;
        }
        SDL_RenderCopy(renderer, character, &src, &dst);

        // Present renderer
        SDL_RenderPresent(renderer);
        SDL_Delay(1000/60); //ms per second / frames per second = ms per frame
    }

    cleanup(window, renderer);

    return 0;
}
