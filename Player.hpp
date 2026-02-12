#pragma once
#include "Math.hpp"

class Player {
public:
    bool MoveLeft = false;
    bool MoveRight = false;
    bool Grounded = false;
    Vector2 Position = {0, 0};
    Vector2 Velocity = {0, 0};

    float getMaxSpeed() const {return MAX_SPEED;} // Get max speed for camera

private:
    const float MAX_SPEED = 400;
    const float ACCELERATION = 1200;
    const float JUMP_FORCE = 300;
    Vector2 surfaceNormal = {0, -1};

    Vector2 MovementDirection() {
        //If SOCD or no input: don't move
        if (MoveRight == MoveLeft) 
            return {0, 0};
        if (MoveRight) return {1, 0};
        if (MoveLeft) return {-1, 0};
        return {0, 0};
    }

    void ClampSpeed() {
        if (Velocity.x > MAX_SPEED) Velocity.x = MAX_SPEED;
        if (Velocity.x < -MAX_SPEED) Velocity.x = -MAX_SPEED;
    }

    void ClampPosition(int MaxX, int MaxY) {
        if (Position.x < 0) {
            Position.x = 0; 
            Velocity.x = 0;
        } if (Position.x > MaxX) {
            Position.x = MaxX;
            Velocity.x = 0;
        }
        if (Position.y > MaxY) {
            Position.y = MaxY;
            if (Velocity.y > 0)
                Velocity.y = 0;
        }
    }

public:
    void Move(float delta, int worldWidth, int worldHeight) { // Added world bound args
        //Move velocity towards where the player wants to go
        Velocity.x = Vector2(Velocity.x, 0).Lerp(MovementDirection() * MAX_SPEED, delta).x;
        Velocity.x = Vector2(Velocity.x, 0).MoveTowards(MovementDirection() * MAX_SPEED, delta * ACCELERATION).x;

        //Apply gravity
        Velocity.y += 1000.0f * delta; 
        
        //Apply velocity
        Position += Velocity * delta;

        Grounded = (Position.y >= worldHeight - 32);

        ClampSpeed();
        ClampPosition(worldWidth - 32, worldHeight - 32);
    }
    void Jump() {
        if (Grounded)
            Velocity += surfaceNormal * JUMP_FORCE;
    }
};