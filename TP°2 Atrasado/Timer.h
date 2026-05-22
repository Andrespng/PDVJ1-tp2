#pragma once
#include "raylib.h"

class Timer {
public:
    Timer(float initialSeconds = 30.0f);

    void Update(float dt);
    void Draw() const;
    void Reset(float seconds = 30.0f);

    bool IsTimeUp() const;
    float GetTimeRemaining() const;

private:
    float timeRemaining;
    float initialTime;
};