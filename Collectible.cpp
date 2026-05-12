#include "Collectible.hpp"
#include <SDL2/SDL.h>
#include "Camera.hpp"
#include "RigidBody.hpp"

Collectible::Collectible(SDL_Renderer* renderer, const std::string& spriteName, int worldX, int worldY)
    : sprite(renderer, spriteName), rect{worldX, worldY, 0, 0}, collected(false) {
    Vector2 spriteSize = sprite.Size();

    // For SDL_HasIntersection
    rect.w = (int)spriteSize.x;
    rect.h = (int)spriteSize.y;
}

void Collectible::checkCollectedBy(RigidBody& playerBody) {
    if (collected) return;

    SDL_Rect playerRect = playerBody.GetRect();
    if (SDL_HasIntersection(&rect, &playerRect)) {
        collected = true;
    }
}

void Collectible::draw(const Camera& cam) {
    if (collected) return;

    sprite.Move(cam.worldToScreenX((float)rect.x), cam.worldToScreenY((float)rect.y)); // Place before drawing
    sprite.Draw();
}

bool Collectible::isCollected() const {
    return collected;
}
