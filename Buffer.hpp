#pragma once
#include "Timer.hpp"

class Buffer : public Timer {
private:
    long int startFrame = 0;
    int length = 7;

public:
    Buffer(int _length);
    void Set(bool status);
    bool Get();
};
