#include "MovingPlatform.hpp"
#include <cmath>

MovingPlatform::MovingPlatform(RigidBody* body, SDL_Point startCenter, SDL_Point endCenter)
    : body(body), worldStart(startCenter), worldEnd(endCenter), currentState(State::WaitingAtStart) {
    // Starts off immediately heading toward the end destination
}

void MovingPlatform::Update(float delta) {
    if (!body) return;

    // Handle the Waiting States
    if (currentState == State::WaitingAtEnd || currentState == State::WaitingAtStart) {
        body->Velocity = {0.0f, 0.0f}; // Ensure it stays completely still
        pauseTimer -= delta;
        
        if (pauseTimer <= 0.0f) {
            // Swap directions when timer expires
            if (currentState == State::WaitingAtEnd) {
                currentState = State::MovingToStart;
            } else {
                currentState = State::MovingToEnd;
            }
        }
        return;
    }

    // Handle the Moving States
    float targetX = (currentState == State::MovingToEnd) ? (float)worldEnd.x : (float)worldStart.x;
    float targetY = (currentState == State::MovingToEnd) ? (float)worldEnd.y : (float)worldStart.y;

    // Calculate current center based on the RigidBody's top-left position
    float currentX = body->Position.x + (body->Width / 2.0f);
    float currentY = body->Position.y + (body->Height / 2.0f);

    float dx = targetX - currentX;
    float dy = targetY - currentY;
    float distance = std::hypot(dx, dy); // Gets the straight-line distance

    float moveDistThisFrame = speed * delta;

    // Check if the platform will reach or overshoot its target this frame
    if (distance <= moveDistThisFrame) {
        // Snap perfectly to the target destination to prevent pixel drift over time
        body->Position.x = targetX - (body->Width / 2.0f);
        body->Position.y = targetY - (body->Height / 2.0f);
        body->Velocity = {0.0f, 0.0f};
        
        // Setup the wait timer
        pauseTimer = pauseDuration;
        if (currentState == State::MovingToEnd) {
            currentState = State::WaitingAtEnd;
        } else {
            currentState = State::WaitingAtStart;
        }
    } else {
        // We haven't arrived yet, so apply velocity towards the target.
        // Because RigidBody::Update handles Position += Velocity * delta, we just set the raw Velocity here.
        float dirX = dx / distance;
        float dirY = dy / distance;
        body->Velocity = {dirX * speed, dirY * speed};
    }
}