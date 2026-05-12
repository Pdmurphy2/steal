#include "Math.hpp"
#include "Physics.hpp"
#include "RigidBody.hpp"
#include <algorithm>
#include <SDL2/SDL.h>
#include <string>

RigidBody::RigidBody(Vector2 position, float width, float height, bool _static, std::string type /* = "" */, bool blocksMagnetism /* = true */) {
    bool isMetal = type.find("metal") != std::string::npos; // Check if "metal" appears anywhere in the type string

    Width = width;
    Height = height;
    Position = position;
    Static = _static;
    this->type = type;
    if (isMetal)
        BlocksMagnetism = false;
    else
        BlocksMagnetism = blocksMagnetism;
    Physics::GetInstance().AddRigidBody(this);

    // Metal objects can be pushed/pulled by magnatism
    if (isMetal) { Physics::GetInstance().AddMetalObject(this); }

    // Check if "hazard" appears anywhere in the type string.
    if (type.find("hazard") != std::string::npos) { Physics::GetInstance().AddHazardObject(this); }

    if (type.find("moving_platform") != std::string::npos) { Kinematic = true; }
}

bool RigidBody::operator==(RigidBody& other) {
    return this == &other;
}

Vector2 RigidBody::GetOverlap(RigidBody other) {
    Vector2 topLeft = {std::max(Position.x, other.Position.x), std::max(Position.y, other.Position.y)};
    Vector2 bottomRight = {std::min(Position.x + Width, other.Position.x + other.Width), std::min(Position.y + Height, other.Position.y + other.Height)};
    return bottomRight - topLeft;
}

bool RigidBody::IsColliding(RigidBody other) {
    //Get overlap between two colliders
    Vector2 overlap = GetOverlap(other);
    //If there the overlap zero or more: they are colliding
    if (overlap.x <= 0)
        return false;
    if (overlap.y <= 0)
        return false;
    return true;
}

Vector2 RigidBody::GetNormal(RigidBody other) {
    Vector2 overlap = GetOverlap(other);
    //If overlap is mostly horizontal
    if (overlap.x < overlap.y) {
        //If other object is to the right: the normal is to the left
        if (Position.x < other.Position.x)
            return {-1, 0};
        //If other object is to the left: the normal is to the right
        return {1, 0};
    }
    //Otherwise: overlap is mostly vertical
    //If other object is below: the normal is upwards
    if (Position.y < other.Position.y)
        return {0, -1};
    //If other object is above: the normal is downwards
    return {0, 1};
}

void RigidBody::AddForce(Vector2 Force) {
    //Add force to velocity. Not physically accurate.
    Velocity += Force;
}

void RigidBody::Update(float delta) {
    //Apply gravity

    if (!Kinematic && !Static && Grounded && Floor != nullptr && Floor->Kinematic)
        Position += Floor->Velocity * delta;
    if (!Kinematic) { Velocity.y += 1000.0f * delta; }
    //Apply velocity
    Position += Velocity * delta;

    //Check collision
    Grounded = false;
    Floor = nullptr;
    for (RigidBody* prb : Physics::GetInstance().Objects) {
        if (prb == this) continue;
        if (IsColliding(*prb)) {
            Vector2 normal = GetNormal(*prb);
            //if not static AND not kinematic: move away
            if (!Static && !Kinematic) {
                //if normal is upwards
                if (normal.Equals({0, -1})) {
                    Grounded = true;
                    Floor = prb;
                    if (Velocity.y > 0) Velocity.y = 0;
                    Position = {Position.x, prb->Position.y - Height};
                }
                //if normal is downwards
                if (normal.Equals({0, 1})) {
                    if (Velocity.y < 0) Velocity.y = 0;
                    Position = {Position.x, prb->Position.y + prb->Height};
                }
                //if normal is to the right
                if (normal.Equals({1, 0})) {
                    if (Velocity.x < 0) Velocity.x = 0;
                    Position = {prb->Position.x + prb->Width, Position.y};
                }
                //if normal is to the right
                if (normal.Equals({-1, 0})) {
                    if (Velocity.x > 0) Velocity.x = 0;
                    Position = {prb->Position.x - Width, Position.y};
                }
            }

            //If the other object is not static AND not kinematic: push them away
            if (!prb->Static && !prb->Kinematic)
                prb->AddForce(-normal * PUSH_FORCE * delta);
        }    
    }

    //If grounded AND not kinematic: apply friction
    if (Grounded && !Kinematic)
        Velocity = Velocity.Lerp({0, 0}, delta * FRICTION);
}

Vector2 RigidBody::Center() const {
    return Position + Vector2(Width/2.0, Height/2.0);
}

SDL_Rect RigidBody::GetRect() const {
    return {(int)Position.x, (int)Position.y, (int)Width, (int)Height};
}
