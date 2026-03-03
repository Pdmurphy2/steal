#include "Math.hpp"
#include "Physics.hpp"
#include "RigidBody.hpp"
#include "Collision.hpp"
#include "Global.h"
#include <SDL2/SDL.h>

RigidBody::RigidBody(Vector2 position, float width, float height, bool _static, bool metal) {
    Width = width;
    Height = height;
    Position = position;
    Static = _static;
    Physics::GetInstance().AddRigidBody(this);
    if (metal)
        Physics::GetInstance().AddMetalObject(this);
}

bool RigidBody::operator==(RigidBody& other) {
    return this == &other;
}

bool RigidBody::IsColliding(const RigidBody& other) {
    //Check if a spherecast between where we are and where will we collides:
    return Collision::GetCollision(Line({Position, PredictedPosition}), other, {Width, Height}).CollisionOccurred;
}

Collision RigidBody::GetCollision(const RigidBody& other) {
    return Collision::GetCollision(Line({Position, PredictedPosition}), other, {Width, Height});
}

void RigidBody::AddForce(Vector2 Force) {
    //Add force to velocity. Not physically accurate.
    Velocity += Force;
}

Vector2 RigidBody::offset(Vector2 normal) {
    //Because calculations assume our position starts from the center, we have to add an offset to one side of the body 
    float xOffset = 0;
    float yOffset = 0;

    if (normal.x < 0)
        xOffset = -Width;
    if (normal.y < 0)
        yOffset = -Height;

    return {xOffset, yOffset};
}


void RigidBody::Update(float delta) {
    //Apply gravity
    Velocity.y += 1000.0f * delta; 

    //Apply velocity
    PredictedPosition = Position + (Velocity * delta);

    //Check collision
    Grounded = false;
    Floor = nullptr;
    if (PredictedPosition != Position) { //do not bother looking for collisions if the player does not move
        for (RigidBody* prb : Physics::GetInstance().Objects) {
            if (prb == this) continue;
            Collision col = GetCollision(*prb);
            if (col.CollisionOccurred) {
                std::cout << "Collision occurred at: " << col.Point << " facing " << col.Normal << '\n';
                //if normal is upwards
                if (col.Normal.Dot({0, -1}) > 0.5) {
                    Grounded = true;
                    Floor = prb;
                }
                if (Velocity.Normalized().Dot(col.Normal) < 0) {
                    Velocity -= Velocity.Project(col.Normal);
                }

                PredictedPosition += ((col.Point + offset(col.Normal)) - PredictedPosition).Project(col.Normal);
                PredictedPosition += col.Normal * LENIENCE_DISTANCE;

                //If the other object is not static: push them away
                if (!prb->Static)
                    prb->AddForce(-col.Normal * PUSH_FORCE * delta);
            }
        }

        Position = PredictedPosition;
    }

    //If grounded: apply friction
    if (Grounded)
        Velocity = Velocity.Lerp({0, 0}, delta * FRICTION);
}

SDL_Rect RigidBody::GetRect() {
    return {(int)Position.x, (int)Position.y, (int)Width, (int)Height};
}