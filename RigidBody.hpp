#pragma once
#include "Math.hpp"
#include <SDL2/SDL.h>
#include <string>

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
    bool Kinematic = false;
    std::string type;
    bool BlocksMagnetism = true;

    RigidBody(Vector2 position, float width, float height, bool _static, std::string type = "", bool blocksMagnetism = true);
    bool operator==(RigidBody& other);
    Vector2 GetOverlap(RigidBody other);
    bool IsColliding(RigidBody other);
    Vector2 GetNormal(RigidBody other);
    void AddForce(Vector2 Force);
    void Update(float delta);
    Vector2 Center() const;
    SDL_Rect GetRect() const;
};
