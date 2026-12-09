
#include "raylib.h"
#include <vector>
#include <cstdlib>

struct Asteroid {
    Vector2 position;
    float speed;
    float radius;
};

struct Crystal {
    Vector2 position;
    float speed;
    bool collected;
};

int main() {

    const int screenWidth = 1000;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "SPACE EXPLORER");
    SetTargetFPS(60);

    // Player spaceship
    Vector2 player = {500, 570};
    float playerSpeed = 350;

    int score = 0;
    int lives = 3;

    bool gameStarted = false;
    bool gameOver = false;

    // Background stars
    std::vector<Vector2> stars;

    for (int i = 0; i < 100; i++) {
        stars.push_back({
            (float)GetRandomValue(0, screenWidth),
            (float)GetRandomValue(0, screenHeight)
        });
    }

    // Asteroids
    std::vector<Asteroid> asteroids;

    for (int i = 0; i < 8; i++) {
        asteroids.push_back({
            {(float)GetRandomValue(0, screenWidth),
             (float)GetRandomValue(-1000, 0)},
            (float)GetRandomValue(150, 300),
            (float)GetRandomValue(15, 25)
        });
    }

    // Space crystals
    std::vector<Crystal> crystals;

    for (int i = 0; i < 5; i++) {
        crystals.push_back({
            {(float)GetRandomValue(30, screenWidth - 30),
             (float)GetRandomValue(-1500, -100)},
            160,
            false
        });
    }

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        // Start screen
        if (!gameStarted && !gameOver) {

            if (IsKeyPressed(KEY_ENTER)) {
                gameStarted = true;
            }
        }

        // Game logic
        else if (gameStarted && !gameOver) {

            // Player movement
            if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
                player.x += playerSpeed * dt;

            if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
                player.x -= playerSpeed * dt;

            if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
                player.y -= playerSpeed * dt;

            if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
                player.y += playerSpeed * dt;

            // Keep player inside screen
            if (player.x < 20) player.x = 20;
            if (player.x > screenWidth - 20)
                player.x = screenWidth - 20;

            if (player.y < 40) player.y = 40;
            if (player.y > screenHeight - 30)
                player.y = screenHeight - 30;

            // Move asteroids
            for (auto &a : asteroids) {

                a.position.y += a.speed * dt;

                if (a.position.y > screenHeight + 30) {
                    a.position.y = -30;
                    a.position.x =
                        GetRandomValue(20, screenWidth - 20);
                }

                // Collision with spaceship
                if (CheckCollisionCircles(
                    player, 18,
                    a.position, a.radius)) {

                    lives--;

                    a.position.y = -50;
                    a.position.x =
                        GetRandomValue(20, screenWidth - 20);

                    if (lives <= 0) {
                        gameOver = true;
                    }
                }
            }

            // Move and collect crystals
            for (auto &c : crystals) {

                if (c.collected) continue;

                c.position.y += c.speed * dt;

                if (c.position.y > screenHeight + 20) {
                    c.position.y = -GetRandomValue(100, 700);
                    c.position.x =
                        GetRandomValue(30, screenWidth - 30);
                }

                if (CheckCollisionCircles(
                    player, 18,
                    c.position, 12)) {

                    c.collected = true;
                    score += 10;
                }
            }

            // Respawn collected crystals
            for (auto &c : crystals) {
                if (c.collected) {
                    c.position.y = -GetRandomValue(100, 600);
                    c.position.x =
                        GetRandomValue(30, screenWidth - 30);
                    c.collected = false;
                }
            }
        }

        // Drawing
        BeginDrawing();

        ClearBackground({5, 5, 25, 255});

        // Draw stars
        for (auto star : stars) {
            DrawCircleV(star, 2, WHITE);
        }

        if (!gameStarted && !gameOver) {

            DrawText("SPACE EXPLORER",
                     260, 220, 55, SKYBLUE);

            DrawText("Explore the galaxy",
                     370, 300, 25, LIGHTGRAY);

            DrawText("Press ENTER to start",
                     350, 430, 25, GOLD);

            DrawText("Use WASD or ARROW KEYS to move",
                     300, 480, 20, WHITE);
        }

        else if (gameStarted && !gameOver) {

            // Draw asteroids
            for (auto a : asteroids) {
                DrawCircleV(a.position, a.radius, GRAY);
                DrawCircleLines(
                    (int)a.position.x,
                    (int)a.position.y,
                    a.radius,
                    LIGHTGRAY
                );
            }

            // Draw crystals
            for (auto c : crystals) {
                if (!c.collected) {
                    DrawPoly(
                        c.position,
                        4,
                        12,
                        45,
                        SKYBLUE
                    );
                }
            }

            // Draw spaceship
            DrawTriangle(
                {player.x, player.y - 25},
                {player.x - 20, player.y + 20},
                {player.x + 20, player.y + 20},
                SKYBLUE
            );

            DrawTriangleLines(
                {player.x, player.y - 25},
                {player.x - 20, player.y + 20},
                {player.x + 20, player.y + 20},
                WHITE
            );

            // HUD
            DrawText(
                TextFormat("SCORE: %d", score),
                20, 20, 25, GOLD
            );

            DrawText(
                TextFormat("LIVES: %d", lives),
                820, 20, 25, RED
            );

            DrawText(
                "COLLECT BLUE CRYSTALS - AVOID ASTEROIDS",
                220, 660, 18, WHITE
            );
        }

        else if (gameOver) {

            DrawText("GAME OVER",
                     330, 230, 60, RED);

            DrawText(
                TextFormat("FINAL SCORE: %d", score),
                365, 330, 30, GOLD
            );

            DrawText(
                "Close the window to exit",
                335, 430, 22, WHITE
            );
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}