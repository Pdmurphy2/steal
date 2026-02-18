#pragma once
#include <iostream>
#include <cmath>

struct Vector2 {
    float x;
    float y;

    Vector2(float _x, float _y) {
        x = _x;
        y = _y;
    }

    //Helper Functions
    Vector2 Lerp(Vector2 From, Vector2 To, float T) const {
        return From + (To - From) * T;
    }
    Vector2& Lerp(Vector2 To, float T) {
        *this = Lerp(*this, To, T);
        return *this;
    }
    float Magnitude() {
        return std::sqrt(x * x + y * y);
    }
    float Length() {return Magnitude();}
    Vector2 Normalized() {
        float mag = Magnitude();
        if (mag == 0) mag = 1.0; //{0, 0} normalized is {0, 0}. Avoid division by 0
        return *this / mag;
    }
    float DistanceTo(Vector2 target) const {
        return (*this - target).Length();
    }
    Vector2 DirectionTo(Vector2 target) const {
        Vector2 delta = target - *this;
        return delta.Normalized();
    }
    Vector2& MoveTowards(Vector2 target, float delta) {
        Vector2 toMove = DirectionTo(target) * delta;
        //if we would overshoot: snap to the target
        if (toMove.Magnitude() > DistanceTo(target)) 
            *this = target;
        else //otherwise: continue moving
            *this += toMove;
        return *this;
    }
    bool Equals(Vector2 other) {
        return x == other.x && y == other.y;
    }

    //Operator overrides
    Vector2 operator*(const Vector2& other) const {
        return {x*other.x, y*other.y};
    }
    Vector2 operator*(const float& other) const {
        return {x*other, y*other};
    }
    Vector2 operator/(const Vector2& other) const {
        return {x/other.x, y/other.y};
    }
    Vector2 operator/(const float& other) const {
        return {x/other, y/other};
    }
    Vector2 operator+(const Vector2& other) const {
        return {x+other.x, y+other.y};
    }
    Vector2 operator-(const Vector2& other) const {
        return {x-other.x, y-other.y};
    }
    Vector2& operator*=(const Vector2& other) {
        *this = *this * other;
        return *this;
    }
    Vector2& operator*=(const float& other) {
        *this = *this * other;
        return *this;
    }
    Vector2& operator/=(const Vector2& other) {
        *this = *this / other;
        return *this;
    }
    Vector2& operator/=(const float& other) {
        *this = *this / other;
        return *this;
    }
    Vector2& operator+=(const Vector2& other) {
        *this = *this + other;
        return *this;
    }
    Vector2& operator-=(const Vector2& other) {
        *this = *this - other;
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const Vector2& vect);
};

std::ostream& operator<<(std::ostream& os, const Vector2& vect) {
    os << "{" << vect.x << ", " << vect.y << "}";
    return os;
}

struct Point {
    int x;
    int y;
};

float MoveTowards(float from, float to, float delta) {
    Vector2 _from = {from, 0};
    _from.MoveTowards({to, 0}, delta);  
    return _from.x;  
}
