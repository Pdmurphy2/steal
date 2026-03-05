#include "RayCast.hpp"
#include "Math.hpp"
#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <vector>

RayHit::RayHit(Vector2 point, Vector2 normal) {
    Point = point;
    Normal = normal;
}
bool RayHit::operator==(const RayHit& other) {
    return Point == other.Point && Normal == other.Normal;
}
bool RayHit::operator!=(const RayHit& other) {
    return Point != other.Point || Normal != other.Normal;
}

RayCast::RayCast(Vector2 start, Vector2 end) {
    Start = start;
    End = end;
}

RayHit RayCast::GetCollision(RayCast first, RayCast second) {
    // calculate the distance to intersection point

    //If lines are parallel: they can never collide
    Vector2 dirA = first.Start.DirectionTo(first.End);
    Vector2 dirB = second.Start.DirectionTo(second.End);
    if (abs(dirA.x - dirB.x) == 0.0 && abs(dirA.y - dirB.y) == 0.0) {
        return NO_HIT;
    }

    Vector2 deltaA = first.End - first.Start;
    Vector2 deltaB = second.End - second.Start;
    float denominator = ((deltaB.y)*(deltaA.x) - (deltaB.x)*(deltaA.y));

    //Get the scalar values of where on the line they collide
    float uA = ((deltaB.x)*(first.Start.y-second.Start.y) - (deltaB.y)*(first.Start.x-second.Start.x)) / denominator;
    float uB = ((deltaA.x)*(first.Start.y-second.Start.y) - (deltaA.y)*(first.Start.x-second.Start.x)) / denominator;
        
    // if uA and uB are not between 0-1, they collide outside their lengths: i.e., they do not collide
    if ((uA <= 0.0 || uA >= 1.0) || (uB <= 0.0 || uB >= 1.0) || denominator == 0.0) 
        return NO_HIT;

    Vector2 point = first.Start + ((first.End - first.Start) * uA);

    //Define the normal of dirB as a dirB rotated 90 degrees (arbitrary)
    Vector2 normal = Vector2(dirB.y, -dirB.x).Normalized();
    //If the line starts from the same side as the normal, flip the normal such that every collision is against the normal.
    if (dirA.Dot(normal) > 0) normal = -normal;

    return RayHit({point, normal});
}

RayHit RayCast::GetCollision(RayCast first, const RigidBody& other) {
    //Check if this line is overlapping with any of the sides of the rectangle.
    std::vector<RayHit*> collisions;

    //Line from top-left to bottom-left
    RayHit tl_bl_collision = GetCollision(first, {other.Position, other.Position + Vector2(0, other.Height)});
    if (tl_bl_collision == tl_bl_collision) collisions.push_back(&tl_bl_collision);
    //Line from top-left to top-right
    RayHit tl_tr_collision = GetCollision(first, {other.Position, other.Position + Vector2(other.Width, 0)});
    if (tl_tr_collision == tl_tr_collision) collisions.push_back(&tl_tr_collision);
    //Line from bottom-left to bottom-right
    RayHit bl_br_collision = GetCollision(first, {other.Position + Vector2(0, other.Height), other.Position + Vector2(other.Width, other.Height)});
    if (bl_br_collision == bl_br_collision) collisions.push_back(&bl_br_collision);
    //Line from top-right to bottom-right
    RayHit tr_br_collision = GetCollision(first, {other.Position + Vector2(other.Width, 0), other.Position + Vector2(other.Width, other.Height)});
    if (tr_br_collision == tr_br_collision) collisions.push_back(&tr_br_collision);

    //No collisions:
    if (collisions.size() == 0) return NO_HIT;
    
    //Only one collision
    if (collisions.size() == 1) return *collisions[0];

    //More than one: return the closest point
    std::nth_element(collisions.begin(), collisions.begin() + 0, collisions.end(), 
        [first](RayHit* a, RayHit* b) -> bool {
            return a->Point.DistanceTo(first.Start) < b->Point.DistanceTo(first.Start);
        }
    ); 
    return *collisions[0];
}
