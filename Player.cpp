#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"
#include <SDL2/SDL.h>
#include "Player.hpp"

Vector2 Player::MovementDirection() {
    //If SOCD or no input: don't move
    if (MoveRight == MoveLeft) 
        return {0, 0};
    if (MoveRight) return {1, 0};
    if (MoveLeft) return {-1, 0};
    return {0, 0};
}

void Player::ClampSpeed() {
    if (Body->Velocity.x > MAX_SPEED) Body->Velocity.x = MAX_SPEED;
    if (Body->Velocity.x < -MAX_SPEED) Body->Velocity.x = -MAX_SPEED;
}

float Player::getMaxSpeed() const {return MAX_SPEED;} // Get max speed for camera

void Player::Input(SDL_Event event) {
    SDL_Keycode key = event.key.keysym.sym;
    if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
        if (key == SDLK_a || key == SDLK_LEFT)
            MoveLeft = true;
        else if (key == SDLK_d || key == SDLK_RIGHT)
            MoveRight = true;
        else if (key == SDLK_w || key == SDLK_UP || key == SDLK_SPACE)
            Jump();
    } else if (event.type == SDL_KEYUP) {
        if (key == SDLK_a || key == SDLK_LEFT)
            MoveLeft = false;
        else if (key == SDLK_d || key == SDLK_RIGHT)
            MoveRight = false;
    }
}

void Player::Move(float delta) {
    //Move velocity towards where the player wants to go
    Body->Velocity.x = Vector2(Body->Velocity.x, 0).Lerp(MovementDirection() * MAX_SPEED, delta).x;
    Body->Velocity.x = Vector2(Body->Velocity.x, 0).MoveTowards(MovementDirection() * MAX_SPEED, delta * ACCELERATION).x;

    ClampSpeed();
}

void Player::Jump() {
    if (Body->Grounded)
        Body->Velocity += Vector2(0, -1) * JUMP_FORCE;
}
