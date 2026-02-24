#include "Physics.hpp"
#include "Buffer.hpp"
#include <iostream>

Buffer::Buffer(int _length) : Timer(_length) {
}

void Buffer::Set(bool status) {
    if (status) {
        Timer::Set(length);
    }
    else {
        startFrame = -length*2;
    }
}

bool Buffer::Get() {
    //Buffer is true when the timer is not up
    return !Timer::Get();
}
