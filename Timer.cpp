#include "Physics.hpp"
#include "Timer.hpp"

Timer::Timer(int length) {
    this->length = length;
    startFrame = -length;
}

void Timer::Set(int length) {
    this->length = length;
    Restart();
}

void Timer::Restart() {
    startFrame = Physics::GetInstance().frame;
}

bool Timer::Get() const {
    return Physics::GetInstance().frame > startFrame + length;
}
