#pragma once
#include "Timer.hpp"

class Buffer : public Timer {
public:
    Buffer(int _length);
    void Set(bool status);
    bool Get();
};
