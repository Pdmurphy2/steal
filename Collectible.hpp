#pragma once

#include <string>
#include "Sprite.hpp"

class Camera;
class RigidBody;

class Collectible {
public:
    Collectible(SDL_Renderer* renderer, const std::string& spriteName, int worldX, int worldY);

    void checkCollectedBy(RigidBody& playerBody);
    void draw(const Camera& cam);
    bool isCollected() const;

private:
    Sprite sprite;
    SDL_Rect rect;
    bool collected = false;
};
