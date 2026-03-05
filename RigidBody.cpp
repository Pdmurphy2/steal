#include "Global.h"
#include "Math.hpp"
#include "Physics.hpp"
#include "RigidBody.hpp"
#include "RayCast.hpp"
#include <algorithm>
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

Vector2 RigidBody::GetOverlap(RigidBody other) {
    Vector2 topLeft = {std::max(Position.x, other.Position.x), std::max(Position.y, other.Position.y)};
    Vector2 bottomRight = {std::min(Position.x + Width, other.Position.x + other.Width), std::min(Position.y + Height, other.Position.y + other.Height)};
    return bottomRight - topLeft;
}

bool RigidBody::IsColliding(RigidBody other) {
    //Get overlap between two colliders
    Vector2 overlap = GetOverlap(other);
    //If there the overlap is more than zero: they are colliding
    if (overlap.x < 0)
        return false;
    if (overlap.y < 0)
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

Vector2 RigidBody::GetPoint(RigidBody other, Vector2 normal) {
    //if normal is upwards
    if (normal.Equals({0, -1}))
        return {Position.x + Width/2.0f, other.Position.y};

    //if normal is downwards
    if (normal.Equals({0, 1}))
        return {Position.x + Width/2.0f, other.Position.y + other.Height};

    //if normal is to the right
    if (normal.Equals({1, 0}))
        return {other.Position.x + other.Width, Position.y + Height/2.0f};

    //if normal is to the left
    return {other.Position.x, Position.y + Width/2.0f};
}

void RigidBody::AddForce(Vector2 Force) {
    //Add force to velocity. Not physically accurate.
    Velocity += Force;
}

void RigidBody::ReactToCollision(RigidBody& other, Vector2 point, Vector2 normal, float delta) {
    //if normal is upwards
    if (normal.Dot({0, -1}) > 0.5) {
        Grounded = true;
        Floor = &other;
    }

    //If any of our velocity is towards the surface: zero it out.
    if (Velocity.Normalized().Dot(normal) < 0) {
        Velocity -= Velocity.Project(normal);
    } 

    //Move away from point as if we are a centered circle 
    Position = point + normal * Width/2.0f;

    //Move back to adjust for us being a square with an origin in the top-left
    Position -= {Width/2.0f, Height/2.0f};
}

void RigidBody::Update(float delta) {
    //Apply gravity
    Velocity.y += 980.0f * delta; 

    //Track previous position
    Vector2 oldPosition = Position;

    //Apply velocity
    Position += Velocity * delta;

    //Check collision
    Grounded = false;
    Floor = nullptr;
    for (RigidBody* prb : Physics::GetInstance().Objects) {
        if (prb == this) continue;

        //Check for any collisions that could have been missed between the two positions
        RayHit hit = RayCast::GetCollision(RayCast(Center(oldPosition), Center(Position)), *prb);
        if (hit == hit) { // if hit is not NAN
            ReactToCollision(*prb, hit.Point, hit.Normal, delta);
        }

        //Check if we are currently colliding with this body
        if (IsColliding(*prb)) {
            Vector2 normal = GetNormal(*prb);
            Vector2 point = GetPoint(*prb, normal);
            //if not static: move away
            if (!Static)
                ReactToCollision(*prb, point, normal, delta);

            //If the other object is not static: push them away
            if (!prb->Static)
                prb->AddForce(-normal * PUSH_FORCE * delta);
        }    
    }

    //If grounded: apply friction
    if (Grounded)
        Velocity = Velocity.Lerp({0, 0}, delta * FRICTION);
}

Vector2 RigidBody::Center() {
    return Center(Position);
}

Vector2 RigidBody::Center(Vector2 position) {
    return position + Vector2(Width/2.0, Height/2.0);
}

SDL_Rect RigidBody::GetRect() {
    return {(int)Position.x, (int)Position.y, (int)Width, (int)Height};
}