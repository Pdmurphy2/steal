#include "Math.hpp"
#include "Physics.hpp"
#include "RigidBody.hpp"
#include "Player.hpp"
#include "Camera.hpp"
#include "Sprite.hpp"
#include "AnimatedSprite.hpp"
#include <SDL2/SDL.h>
#include <string>

Player::Player(std::string filename, SDL_Renderer* renderer) : Character(renderer, filename) {
    Body = new RigidBody({0, 400}, Character.Size().x, Character.Size().y, false, false);
}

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
        else if (key == SDLK_LSHIFT || key == SDLK_j)
            MetalPush = true;
        else if (key == SDLK_LCTRL || key == SDLK_k)
            MetalPull = true;
        else if (key == SDLK_w || key == SDLK_UP || key == SDLK_SPACE)
            Jump();
    } else if (event.type == SDL_KEYUP) {
        if (key == SDLK_a || key == SDLK_LEFT)
            MoveLeft = false;
        else if (key == SDLK_d || key == SDLK_RIGHT)
            MoveRight = false;
        else if (key == SDLK_LSHIFT || key == SDLK_j)
            MetalPush = false;
        else if (key == SDLK_LCTRL || key == SDLK_k)
            MetalPull = false;
    }
}

void Player::Move(float delta) {
    //Do not slow the player down if they want to go in the same direction
    if ((Body->Velocity.x > MAX_SPEED && MovementDirection().x > 0) || (Body->Velocity.x < -MAX_SPEED && MovementDirection().x < 0))
        return; //Allow the player to coast on their current speed

    if (!Body->Grounded && MovementDirection() == Vector2(0, 0))
        return; //Don't allow the player to decelerate mid-air

    //Move velocity towards where the player wants to go
    Body->Velocity.x = Vector2(Body->Velocity.x, 0).Lerp(MovementDirection() * MAX_SPEED, delta).x;
    Body->Velocity.x = Vector2(Body->Velocity.x, 0).MoveTowards(MovementDirection() * MAX_SPEED, delta * ACCELERATION).x;
}

void Player::Update(float delta) {
    Move(delta);

    //If pull OR push but not both are held
    if ((MetalPull || MetalPush) && MetalPull != MetalPush) {
        //Add force to objects
        Vector2 forceApplied = {0, 0};

        //Opposite for pull
        float polarity = 1.0;
        if (MetalPull) polarity = -1.0;

        for (RigidBody* rbp : Physics::GetInstance().MetalObjects) {
            Vector2 force = Body->Center().DirectionTo(rbp->Center()) * PUSH_FORCE * polarity * delta;
            force /= Body->Center().DistanceTo(rbp->Center());
            forceApplied += force;
            rbp->AddForce(force);
        }

        //Add the opposite force to the player
        Body->AddForce(-forceApplied);
    }

    //Start grounded buffer if grounded (for coyote time)
    if (Body->Grounded)
        Grounded.Set(true);

    //If grounded and jump buffers are active
    if (Jumping.Get() && Grounded.Get()) {
        //Disable buffers
        Grounded.Set(false);
        Body->Grounded = false;
        Jumping.Set(false);

        Body->Velocity += Vector2(0, -1) * JUMP_FORCE;

        //If the floor can move, push it back
        if (Body->Floor != nullptr && !Body->Floor->Static)
            Body->Floor->AddForce(Vector2(0, 1) * JUMP_FORCE);
    }
}

void Player::Draw(Camera* cam) {
    Character.Move(cam->worldToScreenX(Body->Position.x), (int)Body->Position.y);
    Character.Draw();
}

void Player::Jump() {
    //Start the jump buffer
    Jumping.Set(true);
}
