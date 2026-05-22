#pragma once
#include "raylib.h"
#include <vector>

class Player {
public:
    Vector2 position;
    Vector2 velocity;
    float width = 23.0f;
    float height = 44.0f;
    bool canJump = false;

    Player();

    void Update(float deltaTime, const std::vector<class Platform>& platforms);
    void Draw() const;
    Rectangle GetRect() const;

    void SetTexture(const Texture2D& tex);

private:
    Texture2D texture{};

    void HandleInput();
    void ApplyGravity(float dt);
    void CheckCollisions(const std::vector<class Platform>& platforms);
};