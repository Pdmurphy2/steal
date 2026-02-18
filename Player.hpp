#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"

class Player {
public:
    bool MoveLeft = false;
    bool MoveRight = false;
    RigidBody* Body = new RigidBody({0, 0}, 32.0, 32.0);
private:
    const float MAX_SPEED = 400;
    const float ACCELERATION = 1200;
    const float JUMP_FORCE = 300;

    Vector2 MovementDirection() {
        //If SOCD or no input: don't move
        if (MoveRight == MoveLeft) 
            return {0, 0};
        if (MoveRight) return {1, 0};
        if (MoveLeft) return {-1, 0};
        return {0, 0};
    }

    void ClampSpeed() {
        if (Body->Velocity.x > MAX_SPEED) Body->Velocity.x = MAX_SPEED;
        if (Body->Velocity.x < -MAX_SPEED) Body->Velocity.x = -MAX_SPEED;
    }

public:
    float getMaxSpeed() const {return MAX_SPEED;} // Get max speed for camera

    void Move(float delta) {
        //Move velocity towards where the player wants to go
        Body->Velocity.x = Vector2(Body->Velocity.x, 0).Lerp(MovementDirection() * MAX_SPEED, delta).x;
        Body->Velocity.x = Vector2(Body->Velocity.x, 0).MoveTowards(MovementDirection() * MAX_SPEED, delta * ACCELERATION).x;

        //Apply gravity
        Body->Velocity.y += 1000.0f * delta; 

        ClampSpeed();

        Body->Update(delta);
    }

    void Jump() {
        if (Body->Grounded)
            Body->Velocity += Vector2(0, -1) * JUMP_FORCE;
    }
};