#include <stdio.h>
#include "raylib.h"
#include "game.h"
#include "particles.h"
#include "utils.h"
#include <math.h>

typedef enum {
    MENU,
    PLAYING,
    GAMEOVER
} GameState;

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Click the Target");
    InitAudioDevice();
    SetTargetFPS(60);

    Sound hitSound = LoadSound("hit.wav");

    Target target;
    float minRadius = 10.0f;
    float maxRadius = 30.0f;
    float startTime = 0.0f;
    int score = 0;
    int totalClicks = 0;
    bool wasHit = false;

    int highScore = LoadHighScore();
    bool newHighScore = false;

    GameState gameState = MENU;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        float currentTime = GetTime();
        float timeLeft = 30.0f - (currentTime - startTime);
        if (timeLeft < 0) timeLeft = 0;

        float progress = 1.0f - (timeLeft / 30.0f);
        target.radius = maxRadius - (maxRadius - minRadius) * progress;
        if (target.radius < minRadius) target.radius = minRadius;

        UpdateParticles(dt);

        // INPUT
        if (gameState == MENU && IsKeyPressed(KEY_ENTER)) {
            gameState = PLAYING;
            ResetGame(&target, &score, &totalClicks, &startTime, maxRadius, screenWidth, screenHeight);
            newHighScore = false;
        }

        if (gameState == PLAYING) {
            UpdateGame(&target, &score, &totalClicks, hitSound, maxRadius, screenWidth, screenHeight, &wasHit);
            if (timeLeft <= 0.0f) {
                gameState = GAMEOVER;
                if (score > highScore) {
                    highScore = score;
                    newHighScore = true;
                    SaveHighScore(highScore);
                }
            }
        }

        if (gameState == GAMEOVER && IsKeyPressed(KEY_R)) {
            gameState = MENU;
        }

        // DRAWING
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawParticles();

        if (gameState == MENU) {
            DrawText("CLICK THE TARGET", screenWidth / 2 - 190, screenHeight / 2 - 60, 40, DARKBLUE);
            DrawText("Press ENTER to start", screenWidth / 2 - 140, screenHeight / 2, 25, GRAY);
        }
        else if (gameState == PLAYING) {
            DrawCircleV(target.position, target.radius, target.color);
            DrawText("Click the red circle!", 10, 10, 20, DARKGRAY);
            DrawHUD(score, timeLeft);
        }
        else if (gameState == GAMEOVER) {
            DrawText("GAME OVER", screenWidth / 2 - 100, screenHeight / 2 - 100, 40, RED);

            char finalScore[64];
            sprintf(finalScore, "Final Score: %d", score);
            DrawText(finalScore, screenWidth / 2 - 100, screenHeight / 2 - 50, 30, DARKBLUE);

            float accuracy = (totalClicks > 0) ? ((float)score / totalClicks) * 100.0f : 0.0f;
            char accuracyText[64];
            sprintf(accuracyText, "Accuracy: %.1f%%", accuracy);
            DrawText(accuracyText, screenWidth / 2 - 100, screenHeight / 2 - 15, 25, DARKPURPLE);

            char highScoreText[64];
            sprintf(highScoreText, "High Score: %d", highScore);
            DrawText(highScoreText, screenWidth / 2 - 100, screenHeight / 2 + 20, 25, DARKGREEN);

            if (newHighScore) {
                DrawText("New High Score!", screenWidth / 2 - 100, screenHeight / 2 + 50, 20, ORANGE);
            }

            DrawText("Press R to return to menu", screenWidth / 2 - 120, screenHeight / 2 + 80, 20, GRAY);
            DrawText("Press ESC to exit", screenWidth / 2 - 100, screenHeight / 2 + 105, 20, GRAY);
        }

        EndDrawing();
    }

    UnloadSound(hitSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
