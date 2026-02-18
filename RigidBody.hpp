#pragma once
#include "Math.hpp"
#include <SDL2/SDL.h>

class RigidBody {
public:
    float Height;
    float Width;
    Vector2 Position = {0, 0};
    Vector2 Velocity = {0, 0};
    bool Grounded = false;
    bool Static = false;

    RigidBody(Vector2 position, float width, float height, bool _static = false);
    bool operator==(RigidBody& other);
    Vector2 GetOverlap(RigidBody other);
    bool IsColliding(RigidBody other);
    Vector2 GetNormal(RigidBody other);
    void Update(float delta);
    SDL_Rect GetRect();
};