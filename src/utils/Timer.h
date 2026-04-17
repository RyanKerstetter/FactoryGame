#pragma once



class Timer {
public:
    double duration = 0.0f;
    double remaining = 0.0f;
    bool loop = false;
    bool running = false;
    int finishedLoops = 0;

    Timer(double duration, bool loop = false);

    void Tick(double deltaTime);
};