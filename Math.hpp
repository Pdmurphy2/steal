#pragma once
#include <iostream>

struct Vector2 {
    float x = 0;
    float y = 0;
    Vector2(float _x, float _y);
    Vector2(float _xy);

    //Helper Functions
    float Dot(Vector2 Other);
    float AngleTo(Vector2 Other);
    Vector2 Project(Vector2 On);
    Vector2 Lerp(Vector2 From, Vector2 To, float T) const;
    Vector2& Lerp(Vector2 To, float T);
    Vector2& Clamp(float Min, float Max);
    float Magnitude();
    float Length();
    Vector2 Normalized();
    float DistanceTo(Vector2 target) const;
    Vector2 DirectionTo(Vector2 target) const;
    Vector2& MoveTowards(Vector2 target, float delta);
    bool Equals(Vector2 other);
    bool Equals(Vector2 other, float epsilon);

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

struct Line {
    Vector2 Start = {0, 0};
    Vector2 End = {0, 0};
    friend std::ostream& operator<<(std::ostream& os, const Line& line);
};

float MoveTowards(float from, float to, float delta);
