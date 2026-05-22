#include "Player.h"
#include "Platform.h"
#include "Collision.h"

Player::Player() {
    position = { 400, 500 };
    velocity = { 0, 0 };
}

void Player::SetTexture(const Texture2D& tex) {
    texture = tex;   // Copia simple (Texture2D es un struct pequeño)
}

void Player::HandleInput() {
    velocity.x = 0.0f;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  velocity.x = -320.0f;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) velocity.x = 320.0f;

    if ((IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP)) && canJump) {
        velocity.y = -420.0f;
        canJump = false;
    }
}

void Player::ApplyGravity(float dt) {
    velocity.y += 980.0f * dt;
}

void Player::CheckCollisions(const std::vector<Platform>& platforms) {
    canJump = false;
    Rectangle playerRect = GetRect();

    for (const auto& plat : platforms) {
        // Solo chequeamos colisión si hay overlap
        if (!CheckCollisionRecs(playerRect, plat.GetRect())) {
            continue;
        }

        if (plat.hasDoor) continue;

        if (plat.isOneWay) {
            // Solo colisionamos desde arriba
            if (velocity.y >= 0) {                    // Está cayendo o quieto
                float playerBottomPrev = position.y - velocity.y * GetFrameTime();

                // Solo aterrizamos si antes estaba arriba de la plataforma
                if (playerBottomPrev <= plat.rect.y + 5.0f) {   // pequeño umbral
                    position.y = plat.rect.y - height;
                    velocity.y = 0.0f;
                    canJump = true;
                }
            }
        }
    }
}

void Player::Update(float dt, const std::vector<Platform>& platforms) {
    HandleInput();
    ApplyGravity(dt);

    // Movimiento horizontal
    position.x += velocity.x * dt;

    const float leftWall = 340.0f;
    const float rightWall = 940.0f;

    if (position.x < leftWall) {
        position.x = leftWall;
        velocity.x = 0;
    }
    if (position.x + width > rightWall) {
        position.x = rightWall - width;
        velocity.x = 0;
    }

    position.y += velocity.y * dt;

    CheckCollisions(platforms);

    if (position.y > GetScreenHeight() + 50) {
        position = { (leftWall + rightWall) / 2 - 20, 550 };
        velocity = { 0, 0 };
    }
}

void Player::Draw() const {
    if (texture.id != 0) {  // Si tiene textura cargada
        DrawTexturePro(texture,
            { 0, 0, (float)texture.width, (float)texture.height },
            { position.x, position.y, width, height },
            { 0, 0 }, 0.0f, WHITE);
    }
    else {

        DrawRectangleRec(GetRect(), PURPLE);
    }
}

Rectangle Player::GetRect() const {
    return { position.x, position.y, width, height };
}