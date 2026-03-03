#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"

class RigidBody;

struct Collision {
    bool CollisionOccurred = false; 
    Vector2 Point = {0, 0};
    Vector2 Normal = {0, 0};

    static Collision GetCollision(Line first, Line other);
    static Collision GetCollision(Line first, const RigidBody& other);
    static Collision GetCollision(Line first, const RigidBody& other, Vector2 dimension);

    static Vector2 GetOverlap(const RigidBody& first, const RigidBody& other);
};
