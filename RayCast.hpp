#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"

class RigidBody;

struct RayHit {
    Vector2 Point = {0, 0};
    Vector2 Normal = {0, 0};

    RayHit(Vector2 point, Vector2 normal);
    bool operator==(const RayHit& other);
    bool operator!=(const RayHit& other);
};

const RayHit NO_HIT = {{NAN, NAN}, {NAN, NAN}};

struct RayCast {
    Vector2 Start = {0, 0};
    Vector2 End = {1, 1};

    RayCast(Vector2 start, Vector2 end);
    static RayHit GetCollision(RayCast first, RayCast second);
    static RayHit GetCollision(RayCast ray, const RigidBody& rigidBody);
};