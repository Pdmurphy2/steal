#include "Physics.hpp"
#include "Buffer.hpp"

Buffer::Buffer(int _length) {
    length = _length;
    startFrame = -length;
}

void Buffer::Set(bool status) {
    if (status)
        startFrame = Physics::GetInstance().frame;
    else startFrame = -length;
}

bool Buffer::Get() {
    return startFrame + length >= Physics::GetInstance().frame;
}
