#pragma once
#include <iostream>
#include <cmath>

struct Vector2 {
    float x;
    float y;
    Vector2(float _x, float _y);

    //Helper Functions
    float Dot(Vector2 Other);
    float AngleTo(Vector2 Other);
    Vector2 Project(Vector2 On);
    Vector2 Lerp(Vector2 From, Vector2 To, float T) const;
    Vector2& Lerp(Vector2 To, float T);
    float Magnitude();
    float Length();
    Vector2 Normalized();
    float DistanceTo(Vector2 target) const;
    Vector2 DirectionTo(Vector2 target) const;
    Vector2& MoveTowards(Vector2 target, float delta);
    bool Equals(Vector2 other);

    //Operator overrides
    Vector2 operator*(const Vector2& other) const;
    Vector2 operator*(const float& other) const;
    Vector2 operator/(const Vector2& other) const;
    Vector2 operator/(const float& other) const;
    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator-() const;
    Vector2& operator*=(const Vector2& other);
    Vector2& operator*=(const float& other);
    Vector2& operator/=(const Vector2& other);
    Vector2& operator/=(const float& other);
    Vector2& operator+=(const Vector2& other);
    Vector2& operator-=(const Vector2& other);
    bool operator==(const Vector2& other);
    bool operator!=(const Vector2& other);

    friend std::ostream& operator<<(std::ostream& os, const Vector2& vect);
};

struct Point {
    int x;
    int y;
    Point(int _x, int _y);
    Point(Vector2 vector);

    Point SnapToInterval(int intervalLength);
};

float MoveTowards(float from, float to, float delta);
