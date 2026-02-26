#include "Collectible.hpp"
#include <SDL2/SDL.h>
#include "Camera.hpp"
#include "RigidBody.hpp"

Collectible::Collectible(SDL_Renderer* renderer, const std::string& spriteName, int worldX, int worldY)
    : visual(renderer, spriteName), worldRect{worldX, worldY, 0, 0}, collected(false) {
    Vector2 size = visual.Size();
    worldRect.w = (int)size.x;
    worldRect.h = (int)size.y;
}

void Collectible::Update(RigidBody& playerBody) {
    if (collected) return;

    SDL_Rect playerRect = playerBody.GetRect();
    if (SDL_HasIntersection(&worldRect, &playerRect)) {
        collected = true;
    }
}

void Collectible::Draw(const Camera& cam) {
    if (collected) return;

    visual.Move(cam.applyX((float)worldRect.x), worldRect.y);
    visual.Draw();
}

bool Collectible::IsCollected() const {
    return collected;
}
