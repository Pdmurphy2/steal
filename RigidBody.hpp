#pragma once
#include "Math.hpp"
#include "Physics.hpp"
#include <algorithm>

class RigidBody;
class Physics;

class RigidBody {
public:
    float Height;
    float Width;
    Vector2 Position = {0, 0};
    Vector2 Velocity = {0, 0};
    bool Grounded = false;
    bool Static = false;

    RigidBody(Vector2 position, float width, float height, bool _static = false) {
        Width = width;
        Height = height;
        Position = position;
        Static = _static;
        Physics::GetInstance().AddRigidBody(this);
    }
    bool operator==(RigidBody& other) {
        return this == &other;
    }

    Vector2 GetOverlap(RigidBody other) {
        Vector2 topLeft = {std::max(Position.x, other.Position.x), std::max(Position.y, other.Position.y)};
        Vector2 bottomRight = {std::min(Position.x + Width, other.Position.x + other.Width), std::min(Position.y + Height, other.Position.y + other.Height)};
        return bottomRight - topLeft;
    }

    bool IsColliding(RigidBody other) {
        //Get overlap between two colliders
        Vector2 overlap = GetOverlap(other);
        //If there the overlap is more than zero: they are colliding
        if (overlap.x < 0)
            return false;
        if (overlap.y < 0)
            return false;
        return true;
    }

    Vector2 GetNormal(RigidBody other) {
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

    void Update(float delta) {
        //Apply velocity
        Position += Velocity * delta;

        //Check collision
        Grounded = false;
        for (RigidBody* prb : Physics::GetInstance().Objects) {
            if (prb == this) continue;
            if (IsColliding(*prb)) {
                std::cout << "is colliding\n";
                Vector2 normal = GetNormal(*prb);
                std::cout << "normal: " << normal << '\n';
                //if not static: move away
                if (!Static) {
                    //if normal is upwards
                    if (normal.Equals({0, -1})) {
                        Grounded = true;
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
            }
        }
    }
};