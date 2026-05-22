#pragma once
#include "raylib.h"
#include <vector>

class Platform {
public:
    Rectangle rect;
    int number = 0;           // 1 a 7
    bool isOneWay = true;     // Plataformas que se pueden atravesar desde abajo
    bool hasDoor = false;

    Platform(float x, float y, float w, float h, int num = 0);
    void Draw() const;
    Rectangle GetRect() const { return rect; }
};