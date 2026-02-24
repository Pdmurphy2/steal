#pragma once

class Timer {
protected:
    long int startFrame = 0;
    int length = 0;

public:
    Timer(int _length);
    void Set(int _length);
    void Set();
    bool Get();
};
