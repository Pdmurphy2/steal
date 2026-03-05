#include <iostream>
#include <cmath>
#include "Math.hpp"

Vector2::Vector2(float _x, float _y) {
    x = _x;
    y = _y;
}

//Helper Functions
float Vector2::Dot(Vector2 To) {
    float product = 0;
    product += x * To.x;
    product += y * To.y;
    return product;
}
float Vector2::AngleTo(Vector2 Other) {
    return atan2(x * Other.y - y * Other.x, x * Other.x + y * Other.y);
}
Vector2 Vector2::Project(Vector2 On) {
    float dot = Dot(On);
    float scale = dot / (On.Magnitude() * On.Magnitude());
    return On * scale;
}
Vector2 Vector2::Lerp(Vector2 From, Vector2 To, float T) const {
    return From + (To - From) * T;
}
Vector2& Vector2::Lerp(Vector2 To, float T) {
    *this = Lerp(*this, To, T);
    return *this;
}
float Vector2::Magnitude() {
    return std::sqrt(x * x + y * y);
}
float Vector2::Length() {return Magnitude();}
Vector2 Vector2::Normalized() {
    float mag = Magnitude();
    if (mag == 0) mag = 1.0; //{0, 0} normalized is {0, 0}. Avoid division by 0
    return *this / mag;
}
float Vector2::DistanceTo(Vector2 target) const {
    return (*this - target).Length();
}
Vector2 Vector2::DirectionTo(Vector2 target) const {
    Vector2 delta = target - *this;
    return delta.Normalized();
}
Vector2& Vector2::MoveTowards(Vector2 target, float delta) {
    Vector2 toMove = DirectionTo(target) * delta;
    //if we would overshoot: snap to the target
    if (toMove.Magnitude() > DistanceTo(target)) 
        *this = target;
    else //otherwise: continue moving
        *this += toMove;
    return *this;
}
bool Vector2::Equals(Vector2 other) {
    return x == other.x && y == other.y;
}

//Operator overrides
Vector2 Vector2::operator*(const Vector2& other) const {
    return {x*other.x, y*other.y};
}
Vector2 Vector2::operator*(const float& other) const {
    return {x*other, y*other};
}
Vector2 Vector2::operator/(const Vector2& other) const {
    return {x/other.x, y/other.y};
}
Vector2 Vector2::operator/(const float& other) const {
    return {x/other, y/other};
}
Vector2 Vector2::operator+(const Vector2& other) const {
    return {x+other.x, y+other.y};
}
Vector2 Vector2::operator-(const Vector2& other) const {
    return {x-other.x, y-other.y};
}
Vector2 Vector2::operator-() const {
    return {-x, -y};
}
Vector2& Vector2::operator*=(const Vector2& other) {
    *this = *this * other;
    return *this;
}
Vector2& Vector2::operator*=(const float& other) {
    *this = *this * other;
    return *this;
}
Vector2& Vector2::operator/=(const Vector2& other) {
    *this = *this / other;
    return *this;
}
Vector2& Vector2::operator/=(const float& other) {
    *this = *this / other;
    return *this;
}
Vector2& Vector2::operator+=(const Vector2& other) {
    *this = *this + other;
    return *this;
}
Vector2& Vector2::operator-=(const Vector2& other) {
    *this = *this - other;
    return *this;
}
bool Vector2::operator==(const Vector2& other) {
    return Equals(other);
}
bool Vector2::operator!=(const Vector2& other) {
    return !Equals(other);
}

std::ostream& operator<<(std::ostream& os, const Vector2& vect) {
    os << "{" << vect.x << ", " << vect.y << "}";
    return os;
}

float MoveTowards(float from, float to, float delta) {
    Vector2 _from = {from, 0};
    _from.MoveTowards({to, 0}, delta);  
    return _from.x;  
}

Point::Point(int _x, int _y) {
    x = _x;
    y = _y;
}

Point::Point(Vector2 vector) {
    x = (int)vector.x;
    y = (int)vector.y;
}

Point Point::SnapToInterval(int intervalLength) {
    int _x = x / intervalLength;
    int _y = y / intervalLength;
    return Point(_x * intervalLength, _y * intervalLength);
}
