#include "Collision.h"

bool Collision::CheckRectangleRec(const Rectangle& a, const Rectangle& b) {
    return CheckCollisionRecs(a, b);
}

CollisionInfo Collision::CheckPlatform(const Rectangle& playerRect, const Rectangle& platformRect, float playerDY) {
    CollisionInfo info;

    if (!CheckCollisionRecs(playerRect, platformRect)) {
        return info;
    }

    info.collision = true;

    float playerBottomPrev = playerRect.y - playerDY;
    if (playerBottomPrev <= platformRect.y) {
        info.fromBelow = true;
    }

    return info;
}