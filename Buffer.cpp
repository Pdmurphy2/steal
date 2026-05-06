#include "Physics.hpp"
#include "Buffer.hpp"

Buffer::Buffer(int length) : Timer(length) {
}

void Buffer::Set(bool isActive) {
    if (isActive) {
        Timer::Restart();
        return;
    }

    startFrame = -length * 2;
}

bool Buffer::isActive() const {
    // Active until timer elapses
    return !Timer::Get();
}
