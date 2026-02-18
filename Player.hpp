#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"
#include <SDL2/SDL.h>

class Player {
public:
    bool MoveLeft = false;
    bool MoveRight = false;
    RigidBody* Body = new RigidBody({0, 0}, 32.0, 32.0);
private:
    const float MAX_SPEED = 400;
    const float ACCELERATION = 1200;
    const float JUMP_FORCE = 300;

    Vector2 MovementDirection();
    void ClampSpeed();

public:
    float getMaxSpeed() const;
    void Input(SDL_Event event);
    void Move(float delta);
    void Jump();
};