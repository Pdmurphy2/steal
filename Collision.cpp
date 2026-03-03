#include "Collision.hpp"
#include "Math.hpp"
#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <vector>

Collision Collision::GetCollision(Line first, Line other) {
    // calculate the distance to intersection point

    //If lines are parallel: they can never collide
    Vector2 dirA = first.Start.DirectionTo(first.End);
    Vector2 dirB = other.Start.DirectionTo(other.End);
    if (abs(dirA.x - dirB.x) == 0.0 && abs(dirA.y - dirB.y) == 0.0) {
        return {false, {0, 0}, {0, 0}};
    }

    Vector2 deltaA = first.End - first.Start;
    Vector2 deltaB = other.End - other.Start;
    float denominator = ((deltaB.y)*(deltaA.x) - (deltaB.x)*(deltaA.y));

    //Get the scalar values of where on the line they collide
    float uA = ((deltaB.x)*(first.Start.y-other.Start.y) - (deltaB.y)*(first.Start.x-other.Start.x)) / denominator;
    float uB = ((deltaA.x)*(first.Start.y-other.Start.y) - (deltaA.y)*(first.Start.x-other.Start.x)) / denominator;
        
    // if uA and uB are not between 0-1, they collide outside their lengths: i.e., they do not collide
    if ((uA <= 0.0 || uA >= 1.0) || (uB <= 0.0 || uB >= 1.0) || denominator == 0.0) 
        return {false, {0,0}, {0,0}};

    Vector2 point = first.Start + ((first.End - first.Start) * uA);

    //Define the normal of dirB as a dirB rotated 90 degrees (arbitrary)
    Vector2 normal = Vector2(dirB.y, -dirB.x).Normalized();
    //If the line starts from the same side as the normal, flip the normal such that every collision is against the normal.
    if (dirA.Dot(normal) > 0) normal = -normal;

    return Collision({true, point, normal});
}

Collision Collision::GetCollision(Line first, const RigidBody& other) {
    //Check if this line is overlapping with any of the sides of the rectangle.
    std::vector<Collision*> collisions;

    //Line from top-left to bottom-left
    Collision tl_bl_collision = GetCollision(first, {other.Position, other.Position + Vector2(0, other.Height)});
    if (tl_bl_collision.CollisionOccurred) collisions.push_back(&tl_bl_collision);
    //Line from top-left to top-right
    Collision tl_tr_collision = GetCollision(first, {other.Position, other.Position + Vector2(other.Width, 0)});
    if (tl_tr_collision.CollisionOccurred) collisions.push_back(&tl_tr_collision);
    //Line from bottom-left to bottom-right
    Collision bl_br_collision = GetCollision(first, {other.Position + Vector2(0, other.Height), other.Position + Vector2(other.Width, other.Height)});
    if (bl_br_collision.CollisionOccurred) collisions.push_back(&bl_br_collision);
    //Line from top-right to bottom-right
    Collision tr_br_collision = GetCollision(first, {other.Position + Vector2(other.Width, 0), other.Position + Vector2(other.Width, other.Height)});
    if (tr_br_collision.CollisionOccurred) collisions.push_back(&tr_br_collision);

    //No collisions:
    if (collisions.size() == 0) return {false, {0, 0}, {0, 0}};
    //Only one collision
    if (collisions.size() == 1) return *collisions[0];

    //More than one: return the closest point
    std::nth_element(collisions.begin(), collisions.begin() + 0, collisions.end(), 
        [first](Collision* a, Collision* b) -> bool {
            return a->Point.DistanceTo(first.Start) < b->Point.DistanceTo(first.Start);
        }
    ); 
    return *collisions[0];
}

Collision Collision::GetCollision(Line first, const RigidBody& other, Vector2 dimension) {
    // Check if a line from the furthest extents of the rect would have collided:
    Collision collision = GetCollision(first, other); //top left
    if (collision.CollisionOccurred) return collision;
    collision = GetCollision(Line({first.Start + Vector2(dimension.x, 0), first.End + Vector2(dimension.x, 0)}), other); //top right
    if (collision.CollisionOccurred) return collision;
    collision = GetCollision(Line({first.Start + Vector2(0, dimension.y), first.End + Vector2(0, dimension.y)}), other); //bottom left
    if (collision.CollisionOccurred) return collision;
    collision = GetCollision(Line({first.Start + Vector2(dimension.x, dimension.y), first.End + Vector2(dimension.x, dimension.y)}), other); //bottom right
    if (collision.CollisionOccurred) return collision;

    // //Check if the center collides
    // collision = GetCollision(Line({first.Start + dimension, first.End + dimension}), other);
    // if (collision.CollisionOccurred) return collision;

    return {false, {0,0}, {0,0}};
}

Vector2 Collision::GetOverlap(const RigidBody& first, const RigidBody& other) {
    Vector2 topLeft = {std::max(first.Position.x, other.Position.x), std::max(first.Position.y, other.Position.y)};
    Vector2 bottomRight = {std::min(first.Position.x + first.Width, other.Position.x + other.Width), std::min(first.Position.y + first.Height, other.Position.y + other.Height)};
    return bottomRight - topLeft;
}
