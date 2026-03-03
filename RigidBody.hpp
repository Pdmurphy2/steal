#pragma once
#include "Math.hpp"
#include "Collision.hpp"
#include <SDL2/SDL.h>

class Collision;

class RigidBody {
private:
    const float FRICTION = 3.0;
    const float PUSH_FORCE = 100.0;
    Vector2 PredictedPosition = {0, 0};
    Vector2 offset(Vector2 normal);

public:
    float Height;
    float Width;
    Vector2 Position = {0, 0};
    Vector2 Velocity = {0, 0};
    bool Grounded = false;
    RigidBody* Floor = nullptr;
    bool Static = false;

    RigidBody(Vector2 position, float width, float height, bool _static, bool metal);
    bool operator==(RigidBody& other);
    Vector2 GetOverlap(const RigidBody& other);
    bool IsColliding(const RigidBody& other);
    Collision GetCollision(const RigidBody& other);
    void AddForce(Vector2 Force);
    void Update(float delta);
    SDL_Rect GetRect();
};
