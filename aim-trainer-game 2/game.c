#include <math.h>
#include <stdio.h>
#include "game.h"
#include "particles.h"

void InitGame(Target *target, int screenWidth, int screenHeight, float maxRadius) {
    target->radius = maxRadius;
    target->color = RED;
    target->position = (Vector2){
        GetRandomValue(target->radius, screenWidth - target->radius),
        GetRandomValue(target->radius, screenHeight - target->radius)
    };
}

void ResetGame(Target *target, int *score, int *totalClicks, float *startTime, float maxRadius, int screenWidth, int screenHeight) {
    *score = 0;
    *totalClicks = 0;
    *startTime = GetTime();
    target->radius = maxRadius;
    target->color = RED;
    target->position = (Vector2){
        GetRandomValue(target->radius, screenWidth - target->radius),
        GetRandomValue(target->radius, screenHeight - target->radius)
    };
}

void UpdateGame(Target *target, int *score, int *totalClicks, Sound hitSound, float maxRadius, int screenWidth, int screenHeight, bool *wasHit) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        (*totalClicks)++;
        Vector2 mouse = GetMousePosition();
        float dx = mouse.x - target->position.x;
        float dy = mouse.y - target->position.y;
        float dist = sqrtf(dx * dx + dy * dy);

        if (dist <= target->radius) {
            PlaySound(hitSound);
            (*score)++;
            target->color = GREEN;
            *wasHit = true;
            SpawnParticles(target->position);
        }
    }

    if (*wasHit) {
        *wasHit = false;
        target->color = RED;
        target->position = (Vector2){
            GetRandomValue(target->radius, screenWidth - target->radius),
            GetRandomValue(target->radius, screenHeight - target->radius)
        };
    }
}

void DrawHUD(int score, float timeLeft) {
    char scoreText[32];
    sprintf(scoreText, "Score: %d", score);
    DrawText(scoreText, 10, 40, 20, DARKBLUE);

    char timeText[32];
    sprintf(timeText, "Time: %.0f", timeLeft);
    DrawText(timeText, 650, 10, 20, DARKGREEN);
}
