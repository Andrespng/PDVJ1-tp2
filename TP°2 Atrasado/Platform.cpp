#include "Platform.h"

Platform::Platform(float x, float y, float w, float h, int num)
    : rect{ x, y, w, h }, number(num) {
    if (num == 8) hasDoor = true;
}

void Platform::Draw() const {
    if (hasDoor) {
        DrawRectangleRec(rect, BROWN);
        DrawRectangleLinesEx(rect, 6, DARKBROWN);
        DrawRectangle((int)(rect.x + rect.width - 15), (int)(rect.y + 20), 8, 20, BLACK); // manija

        DrawText("EXIT", (int)(rect.x + 8), (int)(rect.y + 8), 16, GOLD);
    }
    else {
        DrawRectangleRec(rect, DARKGRAY);
        DrawRectangleLinesEx(rect, 4, LIGHTGRAY);

        if (number > 0) {
            DrawText(TextFormat("%d", number),
                (int)(rect.x + 15), (int)(rect.y + 5), 20, WHITE);
        }
    }
}