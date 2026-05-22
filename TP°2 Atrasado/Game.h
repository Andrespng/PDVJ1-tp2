#pragma once
#include "Player.h"
#include "Platform.h"
#include "EnemyManager.h"
#include "Timer.h"
#include "raylib.h"
#include <vector>

class Game {
public:
    Game();
    ~Game();
    void Run();

private:
    void Init();
    void Update();
    void Draw();
    void CheckWinCondition();

    Player player;
    EnemyManager enemyManager;
    Timer gameTimer;
    std::vector<Platform> platforms;
    Texture2D playerTexture{};

    Sound jumpSound;
    Sound backgroundSound;
    Sound winSound;

    bool gameWon = false;
    bool gameLost = false;
    bool backgroundPlaying = false;
};