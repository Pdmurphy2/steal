#include "Physics.hpp"
#include "Timer.hpp"

Timer::Timer(int _length) {
    length = _length;
    startFrame = -length;
}

void Timer::Set(int _length) {
    length = _length;
    Set();
}

void Timer::Set() {
    startFrame = Physics::GetInstance().frame;
}

bool Timer::Get() {
    return Physics::GetInstance().frame >= startFrame + length;
}
