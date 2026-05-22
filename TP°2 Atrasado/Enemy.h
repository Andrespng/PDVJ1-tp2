#pragma once
#include "raylib.h"

class Enemy {
public:
    Vector2 position;
    float width = 35.0f;
    float height = 40.0f;
    float speed = 180.0f;
    bool movingRight = true;
    bool isActive = true;
    int currentFloor = 0;

    Enemy(float x, float y, int floor, bool startRight = true);

    void SetTexture(const Texture2D& tex);
    Texture2D GetTexture() const;
    void Update(float dt, float leftWall, float rightWall);
    void Draw() const;
    void Draw(Color tint, float scaleWidth = -1.0f, float scaleHeight = -1.0f) const;  // ← NUEVO
    Rectangle GetRect() const;

private:
    Texture2D texture{};
};