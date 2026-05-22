#include "Enemy.h"

Enemy::Enemy(float x, float y, int floor, bool startRight)
    : position{ x, y }, currentFloor(floor), movingRight(startRight) {
}

void Enemy::SetTexture(const Texture2D& tex) {
    texture = tex;
}

Texture2D Enemy::GetTexture() const {
    return texture;
}

void Enemy::Update(float dt, float leftWall, float rightWall) {
    if (!isActive) return;

    if (movingRight) {
        position.x += speed * dt;
        if (position.x + width >= rightWall) {
            position.x = rightWall - width;
        }
    }
    else {
        position.x -= speed * dt;
        if (position.x <= leftWall) {
            position.x = leftWall;
        }
    }
}

void Enemy::Draw() const {
    if (!isActive) return;

    if (texture.id != 0) {
        DrawTexturePro(texture,
            { 0, 0, (float)texture.width, (float)texture.height },
            { position.x, position.y, width, height },
            { 0, 0 }, 0.0f, WHITE);
    }
    else {
        DrawRectangleRec(GetRect(), RED);
        DrawText("E", (int)position.x + 12, (int)position.y + 10, 18, WHITE);
    }
}

void Enemy::Draw(Color tint, float scaleWidth, float scaleHeight) const {
    if (!isActive) return;

    float drawWidth = (scaleWidth > 0) ? scaleWidth : width;
    float drawHeight = (scaleHeight > 0) ? scaleHeight : height;

    if (texture.id != 0) {
        DrawTexturePro(texture,
            { 0, 0, (float)texture.width, (float)texture.height },
            { position.x, position.y, drawWidth, drawHeight },
            { 0, 0 }, 0.0f, tint);
    }
    else {
        DrawRectangleRec({ position.x, position.y, drawWidth, drawHeight }, tint);
    }
}

Rectangle Enemy::GetRect() const {
    return { position.x, position.y, width, height };
}