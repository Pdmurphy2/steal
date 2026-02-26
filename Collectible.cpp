#include "Collectible.hpp"
#include <SDL2/SDL.h>
#include "Camera.hpp"
#include "RigidBody.hpp"

Collectible::Collectible(SDL_Renderer* renderer, const std::string& spriteName, int worldX, int worldY)
    : sprite(renderer, spriteName), worldBounds{worldX, worldY, 0, 0} {
    Vector2 spriteSize = sprite.Size();
    worldBounds.w = (int)spriteSize.x;
    worldBounds.h = (int)spriteSize.y;
}

void Collectible::Update(RigidBody& playerBody) {
    if (isCollected) return;

    SDL_Rect playerRect = playerBody.GetRect();
    if (SDL_HasIntersection(&worldBounds, &playerRect)) {
        isCollected = true;
    }
}

void Collectible::Draw(const Camera& cam) {
    if (isCollected) return;

    sprite.Move(cam.convertWorldCoordinates((float)worldBounds.x), worldBounds.y);
    sprite.Draw();
}

bool Collectible::IsCollected() const {
    return isCollected;
}
