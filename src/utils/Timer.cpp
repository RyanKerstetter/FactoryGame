#include "Timer.h"


Timer::Timer(double duration, bool loop) 
: duration(duration),remaining(duration), loop(loop) {}

void Timer::Tick(double deltaTime){
    if(!running)
        return;
    remaining -= deltaTime;

    while(loop && remaining <= 0){
        remaining += duration;
        finishedLoops += 1;
    }

    if(!loop && remaining <= 0){
        finishedLoops += 1;
        running = false;
    }
}