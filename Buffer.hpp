#pragma once

class Buffer {
private:
    long int startFrame = 0;
    int length = 7;

public:
    Buffer(int _length);
    void Set(bool status);
    bool Get();
};
