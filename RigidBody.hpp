#pragma once
#include "Math.hpp"
#include <SDL2/SDL.h>

class RigidBody {
private:
    const float FRICTION = 3.0;
    const float PUSH_FORCE = 100.0;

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
    Vector2 GetOverlap(RigidBody other);
    bool IsColliding(RigidBody other);
    Vector2 GetNormal(RigidBody other);
    Vector2 GetPoint(RigidBody other, Vector2 normal);
    void AddForce(Vector2 Force);
    void ReactToCollision(RigidBody& other, Vector2 point, Vector2 normal, float delta);
    void Update(float delta);
    Vector2 Center();
    Vector2 Center(Vector2 position);
    SDL_Rect GetRect();
};