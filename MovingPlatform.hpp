#pragma once

#include <SDL2/SDL.h>
#include "RigidBody.hpp"

class MovingPlatform {
public:
    // Takes the constructed rigid body and the world coordinates for the start and end of the track
    MovingPlatform(RigidBody* body, SDL_Point startCenter, SDL_Point endCenter);

    void Update(float delta);
    
    // Getters so the Level can still draw the tracks and bodies
    RigidBody* GetBody() const { return body; }
    SDL_Point GetStart() const { return worldStart; }
    SDL_Point GetEnd() const { return worldEnd; }

private:
    RigidBody* body = nullptr;
    SDL_Point worldStart;
    SDL_Point worldEnd;

    // Tweakable constants
    float speed = 60.0f;           // Pixels per second
    float pauseDuration = 1.5f;    // Seconds to wait at either end
    float pauseTimer = 0.0f;

    enum class State {
        MovingToEnd,
        WaitingAtEnd,
        MovingToStart,
        WaitingAtStart
    };

    State currentState;
};