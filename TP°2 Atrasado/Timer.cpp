#include "Timer.h"

Timer::Timer(float initialSeconds)
    : timeRemaining(initialSeconds), initialTime(initialSeconds) {
}

void Timer::Update(float dt) {
    if (timeRemaining > 0) {
        timeRemaining -= dt;
    }
}

void Timer::Draw() const {
    int minutes = (int)timeRemaining / 60;
    int seconds = (int)timeRemaining % 60;

    Color timeColor = WHITE;
    if (timeRemaining < 10.0f) {
        timeColor = RED;
    }

    DrawText("Tiempo:", GetScreenWidth() - 250, 15, 35, WHITE);
    DrawText(TextFormat("%02d", seconds),
        GetScreenWidth() - 120, 15, 50, timeColor);
}

bool Timer::IsTimeUp() const {
    return timeRemaining <= 0;
}

float Timer::GetTimeRemaining() const {
    return timeRemaining;
}

void Timer::Reset(float seconds) {
    timeRemaining = seconds;
    initialTime = seconds;
}