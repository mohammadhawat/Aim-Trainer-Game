#include "particles.h"
#include <math.h>

#define MAX_PARTICLES 100

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float alpha;
    float lifespan;
    Color color;
    bool active;
} Particle;

static Particle particles[MAX_PARTICLES] = { 0 };

void SpawnParticles(Vector2 origin) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) {
            float angle = GetRandomValue(0, 360) * DEG2RAD;
            float speed = GetRandomValue(100, 300) / 100.0f;
            particles[i].position = origin;
            particles[i].velocity = (Vector2){ cosf(angle) * speed, sinf(angle) * speed };
            particles[i].alpha = 1.0f;
            particles[i].lifespan = 0.5f;
            particles[i].color = (Color){ GetRandomValue(100, 255), GetRandomValue(100, 255), GetRandomValue(100, 255), 255 };
            particles[i].active = true;
        }
    }
}

void UpdateParticles(float dt) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].active) {
            particles[i].position.x += particles[i].velocity.x;
            particles[i].position.y += particles[i].velocity.y;
            particles[i].lifespan -= dt;
            particles[i].alpha -= dt * 2.0f;
            if (particles[i].lifespan <= 0.0f || particles[i].alpha <= 0.0f) {
                particles[i].active = false;
            }
        }
    }
}

void DrawParticles(void) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].active) {
            Color c = particles[i].color;
            c.a = (unsigned char)(particles[i].alpha * 255);
            DrawCircleV(particles[i].position, 4, c);
        }
    }
}
