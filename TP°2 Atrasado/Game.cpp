#include "Game.h"
#include "raylib.h"

Game::Game() {
    Init();
}

Game::~Game() {
    UnloadSound(jumpSound);
    UnloadSound(backgroundSound);
    UnloadSound(winSound);
}

void Game::Init() {
    const int screenW = 1280;
    const int screenH = 720;
    InitWindow(screenW, screenH, "Ralsei Platformer - Unidad 2");
    SetTargetFPS(60);

    InitAudioDevice();

    playerTexture = LoadTexture("assets/Ralsei.png");
    if (playerTexture.id == 0) {
        Image img = GenImageColor(32, 45, PURPLE);
        playerTexture = LoadTextureFromImage(img);
        UnloadImage(img);
    }
    player.SetTexture(playerTexture);

    // Cargar sonidos
    jumpSound = LoadSound("assets/jump.wav");
    backgroundSound = LoadSound("assets/background.wav");
    winSound = LoadSound("assets/win.wav");

    // CONFIGURACIÓN DEL NIVEL
    const float leftWall = 340.0f;
    const float rightWall = 940.0f;
    const float playWidth = rightWall - leftWall;

    platforms.emplace_back(leftWall, 650, playWidth, 70, 0);

    // Plataformas 1 a 7
    platforms.emplace_back(leftWall, 569, playWidth, 15, 1);
    platforms.emplace_back(leftWall, 488, playWidth, 15, 2);
    platforms.emplace_back(leftWall, 407, playWidth, 15, 3);
    platforms.emplace_back(leftWall, 326, playWidth, 15, 4);
    platforms.emplace_back(leftWall, 245, playWidth, 15, 5);
    platforms.emplace_back(leftWall, 164, playWidth, 15, 6);
    platforms.emplace_back(leftWall, 83, playWidth, 15, 7);

    platforms.emplace_back(leftWall + playWidth / 2 - 35, 25, 70, 55, 0);
    platforms.back().hasDoor = true;

    player.position = { (leftWall + rightWall) / 2 - 16, 580 };

    enemyManager.Init(leftWall, rightWall, platforms);

    gameTimer.Reset(30.0f);

    PlaySound(backgroundSound);
    SetSoundVolume(backgroundSound, 1.0f);
    backgroundPlaying = true;
}

void Game::Update() {
    if (gameWon || gameLost) return;

    if (!IsSoundPlaying(backgroundSound)) {
        PlaySound(backgroundSound);
    }

    gameTimer.Update(GetFrameTime());

    Vector2 previousVelocity = player.velocity;
    player.Update(GetFrameTime(), platforms);

    if (previousVelocity.y >= 0 && player.velocity.y < 0) {
        PlaySound(jumpSound);
    }

    enemyManager.Update(GetFrameTime());
    enemyManager.CheckCollisionWithPlayer(player);

    CheckWinCondition();

    if (gameTimer.IsTimeUp()) {
        gameLost = true;
        StopSound(backgroundSound);
    }
}

void Game::CheckWinCondition() {
    Rectangle playerRect = player.GetRect();
    for (const auto& p : platforms) {
        if (p.hasDoor && CheckCollisionRecs(playerRect, p.GetRect())) {
            gameWon = true;
            StopSound(backgroundSound);
            PlaySound(winSound);
            break;
        }
    }
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground({ 20, 20, 50, 255 });

    DrawRectangle(0, 0, 340, GetScreenHeight(), { 40, 30, 25, 255 });
    DrawRectangle(940, 0, 340, GetScreenHeight(), { 40, 30, 25, 255 });

    for (const auto& plat : platforms) {
        plat.Draw();
    }

    enemyManager.Draw();
    player.Draw();

    gameTimer.Draw();

    if (gameWon) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.75f));
        DrawText("¡GANASTE!", 480, 280, 60, GOLD);
        DrawText("Presiona R para reiniciar", 460, 360, 25, WHITE);
    }

    if (gameLost) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.75f));
        DrawText("¡PERDISTE!", 480, 280, 60, RED);
        DrawText("Se acabó el tiempo", 460, 360, 25, WHITE);
        DrawText("Presiona R para reiniciar", 460, 410, 25, WHITE);
    }

    DrawFPS(10, 10);
    EndDrawing();
}

void Game::Run() {
    while (!WindowShouldClose()) {
        Update();
        Draw();

        if ((gameWon || gameLost) && IsKeyPressed(KEY_R)) {
            gameWon = false;
            gameLost = false;
            player.position = { (340.0f + 940.0f) / 2 - 16, 580 };
            player.velocity = { 0, 0 };
            gameTimer.Reset(30.0f);

            StopSound(backgroundSound);
            PlaySound(backgroundSound);
            backgroundPlaying = true;
        }
    }

    UnloadTexture(playerTexture);
    CloseWindow();
}