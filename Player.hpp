#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"
#include "Buffer.hpp"
#include <SDL2/SDL.h>

class Player {
public:
    bool MoveLeft = false;
    bool MoveRight = false;
    bool MetalPush = false;
    bool MetalPull = false;
    Buffer Grounded = Buffer(7);
    Buffer Jumping = Buffer(7);
    RigidBody* Body = new RigidBody({0, 0}, 32.0, 32.0, false, false);

private:
    const float MAX_SPEED = 400.0;
    const float ACCELERATION = 1200.0;
    const float JUMP_FORCE = 300.0;
    const float PUSH_FORCE = 80000.0;

    Vector2 MovementDirection();
    void ClampSpeed();

public:
    float getMaxSpeed() const;
    void Input(SDL_Event event);
    void Update(float delta);
    void Jump();
};