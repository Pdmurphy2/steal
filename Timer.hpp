#pragma once

class Timer {
protected:
    long int startFrame = 0;
    int length = 0;

public:
    Timer(int length);
    void Set(int length); // Set timer for certain length
    void Restart(); // Start timer from current frame using existing length
    bool Get() const; // True when timer is done
};
