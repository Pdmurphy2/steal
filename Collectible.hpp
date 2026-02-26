#pragma once

#include <string>
#include "Sprite.hpp"

class Camera;
class RigidBody;

class Collectible {
public:
    Collectible(SDL_Renderer* renderer, const std::string& spriteName, int worldX, int worldY);

    void Update(RigidBody& playerBody);
    void Draw(const Camera& cam);
    bool IsCollected() const;

private:
    Sprite visual;
    SDL_Rect worldRect;
    bool collected;
};
