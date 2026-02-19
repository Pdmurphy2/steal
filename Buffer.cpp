#pragma once

#include "Physics.hpp"
#include "Buffer.hpp"

Buffer::Buffer(int _length) {
    length = _length;
}

void Buffer::Set(bool status) {
    if (status)
        startFrame = Physics::GetInstance().frame;
    else startFrame = 0;
}

bool Buffer::Get() {
    return startFrame + length >= Physics::GetInstance().frame;
}
