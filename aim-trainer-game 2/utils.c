#include <stdio.h>

int LoadHighScore(void) {
    FILE *file = fopen("highscore.txt", "r");
    if (!file) return 0;
    int score = 0;
    fscanf(file, "%d", &score);
    fclose(file);
    return score;
}

void SaveHighScore(int score) {
    FILE *file = fopen("highscore.txt", "w");
    if (file) {
        fprintf(file, "%d", score);
        fclose(file);
    }
}
