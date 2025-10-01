// game.h
#ifndef GAME_H
#define GAME_H

#include "raylib.h"

typedef struct {
    Vector2 position;
    float radius;
    Color color;
} Target;

void InitGame(Target *target, int screenWidth, int screenHeight, float maxRadius);
void UpdateGame(Target *target, int *score, int *totalClicks, Sound hitSound, float maxRadius, int screenWidth, int screenHeight, bool *wasHit);
void DrawHUD(int score, float timeLeft);
void ResetGame(Target *target, int *score, int *totalClicks, float *startTime, float maxRadius, int screenWidth, int screenHeight);

#endif
