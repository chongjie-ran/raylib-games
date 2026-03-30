// Space Invaders Raylib - Rendering
#include "draw.h"
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Colors
#define CLR_BG        (Color){10, 10, 30, 255}
#define CLR_ALIEN0    (Color){255, 80, 80, 255}   // top row - red
#define CLR_ALIEN1    (Color){255, 160, 60, 255}  // 2nd row - orange
#define CLR_ALIEN2    (Color){80, 255, 120, 255}  // 3rd row - green
#define CLR_ALIEN3    (Color){80, 200, 255, 255} // bottom row - cyan
#define CLR_PLAYER    (Color){80, 255, 200, 255}
#define CLR_BULLET    (Color){255, 255, 100, 255}
#define CLR_ENBULLET  (Color){255, 100, 100, 255}
#define CLR_EXPLOSION (Color){255, 200, 50, 255}
#define CLR_UI_TEXT   WHITE
#define CLR_WAVE      (Color){255, 220, 80, 255}

static Color alienColor(int type) {
    if (type == 0) return CLR_ALIEN0;
    if (type == 1) return CLR_ALIEN1;
    if (type == 2) return CLR_ALIEN2;
    return CLR_ALIEN3;
}

// Draw classic Space Invaders style alien
static void drawAlienShape(float x, float y, float w, float h, int type) {
    Color col = alienColor(type);

    // Body - center rectangle
    float cx = x + w * 0.25f;
    float cw = w * 0.5f;
    DrawRectangle((int)cx, (int)(y + h * 0.2f), (int)cw, (int)(h * 0.5f), col);

    // Eyes
    Color eyeCol = (Color){20, 20, 20, 255};
    float eyeY = y + h * 0.25f;
    float eyeW = w * 0.1f;
    float eyeH = h * 0.15f;
    DrawRectangle((int)(cx + w * 0.1f), (int)eyeY, (int)eyeW, (int)eyeH, eyeCol);
    DrawRectangle((int)(cx + cw - w * 0.1f - eyeW), (int)eyeY, (int)eyeW, (int)eyeH, eyeCol);

    // Legs (different per type)
    if (type == 0) {
        // Squid type - 2 legs
        DrawRectangle((int)(x + w * 0.15f), (int)(y + h * 0.7f), (int)(w * 0.2f), (int)(h * 0.25f), col);
        DrawRectangle((int)(x + w * 0.65f), (int)(y + h * 0.7f), (int)(w * 0.2f), (int)(h * 0.25f), col);
    } else if (type == 1) {
        // Crab type - 4 legs
        DrawRectangle((int)(x + w * 0.0f), (int)(y + h * 0.55f), (int)(w * 0.18f), (int)(h * 0.3f), col);
        DrawRectangle((int)(x + w * 0.82f), (int)(y + h * 0.55f), (int)(w * 0.18f), (int)(h * 0.3f), col);
        DrawRectangle((int)(x + w * 0.2f), (int)(y + h * 0.75f), (int)(w * 0.12f), (int)(h * 0.25f), col);
        DrawRectangle((int)(x + w * 0.68f), (int)(y + h * 0.75f), (int)(w * 0.12f), (int)(h * 0.25f), col);
    } else {
        // Octopus type - rounded bottom
        DrawRectangle((int)(x + w * 0.1f), (int)(y + h * 0.6f), (int)(w * 0.15f), (int)(h * 0.35f), col);
        DrawRectangle((int)(x + w * 0.75f), (int)(y + h * 0.6f), (int)(w * 0.15f), (int)(h * 0.35f), col);
    }

    // Antennae for top row
    if (type == 0) {
        DrawRectangle((int)(x + w * 0.2f), (int)(y + h * 0.05f), (int)(w * 0.08f), (int)(h * 0.2f), col);
        DrawRectangle((int)(x + w * 0.72f), (int)(y + h * 0.05f), (int)(w * 0.08f), (int)(h * 0.2f), col);
    }
}

void drawAlien(Alien* a) {
    if (!a->alive && !a->explosion) return;

    if (a->explosion) {
        float progress = 1.0f - (a->explosionTimer / EXPLOSION_DURATION);
        drawExplosion(a->x + ALIEN_W / 2.0f, a->y + ALIEN_H / 2.0f, progress);
        return;
    }

    drawAlienShape(a->x, a->y, ALIEN_W, ALIEN_H, a->type);
}

void drawPlayer(Player* p) {
    // Ship body
    Color bodyCol = CLR_PLAYER;
    Color darkCol = (Color){40, 180, 150, 255};

    // Main body
    float cx = p->x + PLAYER_W / 2.0f;
    DrawRectangle((int)(p->x + PLAYER_W * 0.2f), (int)(p->y + PLAYER_H * 0.3f),
                  (int)(PLAYER_W * 0.6f), (int)(PLAYER_H * 0.5f), bodyCol);

    // Cockpit
    DrawRectangle((int)(cx - PLAYER_W * 0.1f), (int)(p->y + PLAYER_H * 0.2f),
                  (int)(PLAYER_W * 0.2f), (int)(PLAYER_H * 0.3f), (Color){100, 255, 200, 255});

    // Left wing
    DrawRectangle((int)p->x, (int)(p->y + PLAYER_H * 0.5f),
                  (int)(PLAYER_W * 0.3f), (int)(PLAYER_H * 0.35f), darkCol);

    // Right wing
    DrawRectangle((int)(p->x + PLAYER_W * 0.7f), (int)(p->y + PLAYER_H * 0.5f),
                  (int)(PLAYER_W * 0.3f), (int)(PLAYER_H * 0.35f), darkCol);

    // Cannon
    DrawRectangle((int)(cx - PLAYER_W * 0.05f), (int)(p->y),
                  (int)(PLAYER_W * 0.1f), (int)(PLAYER_H * 0.35f), bodyCol);

    // Engine glow
    DrawCircle((int)(cx - PLAYER_W * 0.15f), (int)(p->y + PLAYER_H * 0.85f), 4, (Color){255, 200, 80, 255});
    DrawCircle((int)(cx + PLAYER_W * 0.15f), (int)(p->y + PLAYER_H * 0.85f), 4, (Color){255, 200, 80, 255});
}

void drawBullet(Bullet* b) {
    if (!b->active) return;

    if (b->explosion) {
        float progress = 1.0f - (b->explosionTimer / EXPLOSION_DURATION);
        drawExplosion(b->x + BULLET_W / 2.0f, b->y + BULLET_H / 2.0f, progress);
        return;
    }

    Color col = b->isEnemy ? CLR_ENBULLET : CLR_BULLET;
    DrawRectangle((int)b->x, (int)b->y, BULLET_W, BULLET_H, col);

    // Glow
    DrawRectangle((int)b->x - 1, (int)b->y - 1, BULLET_W + 2, BULLET_H + 2,
                  (Color){col.r, col.g, col.b, 80});
}

void drawExplosion(float x, float y, float progress) {
    float radius = 5.0f + progress * 25.0f;
    float alpha = 1.0f - progress;
    Color col = (Color){255, 200, 50, (unsigned char)(alpha * 255)};
    Color col2 = (Color){255, 100, 50, (unsigned char)(alpha * 200)};

    DrawCircle((int)x, (int)y, radius, col2);
    DrawCircle((int)x, (int)y, radius * 0.5f, col);

    // Spokes
    int spokes = 6;
    for (int i = 0; i < spokes; i++) {
        float angle = i * (3.14159f * 2.0f / spokes) + progress * 3.0f;
        float len = radius * 1.3f;
        int ex = (int)(x + cosf(angle) * len);
        int ey = (int)(y + sinf(angle) * len);
        DrawLine((int)x, (int)y, ex, ey, (Color){255, 150, 30, (unsigned char)(alpha * 200)});
    }
}

void drawGame(Game* g) {
    // Background
    ClearBackground(CLR_BG);

    // Stars (static background dots)
    static bool starsInit = false;
    static Vector2 stars[100];
    if (!starsInit) {
        for (int i = 0; i < 100; i++) {
            stars[i].x = (float)(rand() % SCREEN_W);
            stars[i].y = (float)(rand() % SCREEN_H);
        }
        starsInit = true;
    }
    for (int i = 0; i < 100; i++) {
        DrawPixel((int)stars[i].x, (int)stars[i].y, (Color){150, 150, 200, 255});
    }

    // Ground line
    DrawLine(0, SCREEN_H - 5, SCREEN_W, SCREEN_H - 5, (Color){40, 40, 80, 255});
    DrawLine(0, SCREEN_H - 3, SCREEN_W, SCREEN_H - 3, (Color){30, 30, 60, 255});

    // Aliens
    for (int r = 0; r < ALIEN_ROWS; r++) {
        for (int c = 0; c < ALIEN_COLS; c++) {
            drawAlien(&g->aliens[r][c]);
        }
    }

    // Player
    drawPlayer(&g->player);

    // Player bullets
    for (int i = 0; i < MAX_BULLETS; i++) drawBullet(&g->bullets[i]);

    // Enemy bullets
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++) drawBullet(&g->enemyBullets[i]);

    // HUD
    char buf[64];

    // Score
    snprintf(buf, sizeof(buf), "SCORE: %d", (int)g->scoreDisplay);
    DrawText(buf, 20, 15, 20, CLR_UI_TEXT);

    // Lives
    snprintf(buf, sizeof(buf), "LIVES: %d", g->player.lives);
    DrawText(buf, SCREEN_W - MeasureText(buf, 20) - 20, 15, 20, (Color){255, 100, 100, 255});

    // Wave
    snprintf(buf, sizeof(buf), "WAVE: %d", g->wave);
    int waveW = MeasureText(buf, 20);
    DrawText(buf, (SCREEN_W - waveW) / 2, 15, 20, CLR_WAVE);

    // Wave message
    if (g->waveMsgTimer > 0) {
        float alpha = fminf(1.0f, g->waveMsgTimer);
        int sz = 36;
        int w = MeasureText(g->waveMsg, sz);
        DrawText(g->waveMsg, (SCREEN_W - w) / 2, SCREEN_H / 2 - 50, sz,
                 (Color){255, 220, 80, (unsigned char)(alpha * 255)});
    }

    // Game Over
    if (g->gameOver) {
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){0, 0, 0, 180});
        const char* msg = "GAME OVER";
        int sz = 60;
        int w = MeasureText(msg, sz);
        DrawText(msg, (SCREEN_W - w) / 2, SCREEN_H / 2 - 40, sz, (Color){255, 80, 80, 255});

        snprintf(buf, sizeof(buf), "FINAL SCORE: %d", g->player.score);
        int bw = MeasureText(buf, 24);
        DrawText(buf, (SCREEN_W - bw) / 2, SCREEN_H / 2 + 30, 24, WHITE);

        const char* hint = "PRESS R TO RESTART";
        int hw = MeasureText(hint, 18);
        DrawText(hint, (SCREEN_W - hw) / 2, SCREEN_H / 2 + 80, 18, (Color){180, 180, 180, 255});
    }

    // Victory
    if (g->victory) {
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){0, 0, 0, 180});
        const char* msg = "VICTORY!";
        int sz = 60;
        int w = MeasureText(msg, sz);
        DrawText(msg, (SCREEN_W - w) / 2, SCREEN_H / 2 - 40, sz, (Color){80, 255, 120, 255});

        snprintf(buf, sizeof(buf), "FINAL SCORE: %d", g->player.score);
        int bw = MeasureText(buf, 24);
        DrawText(buf, (SCREEN_W - bw) / 2, SCREEN_H / 2 + 30, 24, WHITE);

        const char* hint = "PRESS R TO RESTART";
        int hw = MeasureText(hint, 18);
        DrawText(hint, (SCREEN_W - hw) / 2, SCREEN_H / 2 + 80, 18, (Color){180, 180, 180, 255});
    }

    // Paused
    if (g->paused && !g->gameOver && !g->victory) {
        const char* msg = "PAUSED";
        int sz = 40;
        int w = MeasureText(msg, sz);
        DrawText(msg, (SCREEN_W - w) / 2, SCREEN_H / 2, sz, (Color){200, 200, 100, 255});
        const char* hint = "PRESS P TO RESUME";
        int hw = MeasureText(hint, 18);
        DrawText(hint, (SCREEN_W - hw) / 2, SCREEN_H / 2 + 50, 18, (Color){150, 150, 150, 255});
    }
}
