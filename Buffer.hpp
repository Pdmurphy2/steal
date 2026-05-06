#pragma once
#include "Timer.hpp"

class Buffer : public Timer {
public:
    Buffer(int length);
    void Set(bool isActive);
    bool isActive() const; // True while buffer is still active
};
