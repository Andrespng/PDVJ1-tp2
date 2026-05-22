#pragma once
#include "raylib.h"

struct CollisionInfo {
    bool collision = false;
    bool fromBelow = false;
};

namespace Collision {
    bool CheckRectangleRec(const Rectangle& a, const Rectangle& b);
    CollisionInfo CheckPlatform(const Rectangle& playerRect, const Rectangle& platformRect, float playerDY);
}