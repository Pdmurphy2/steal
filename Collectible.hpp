#pragma once

#include <string>
#include "Sprite.hpp"

class Camera;
class RigidBody;

class Collectible {
public:
    Collectible(SDL_Renderer* renderer, const std::string& spriteName, int worldX, int worldY);

    // Marks the collectible as collected when the player touches its bounds.
    void Update(RigidBody& playerBody);
    // Draws the collectible only while it is still active.
    void Draw(const Camera& cam);
    bool IsCollected() const;

private:
    Sprite sprite;
    SDL_Rect worldBounds;
    bool isCollected = false;
};
