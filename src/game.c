// Space Invaders Raylib - Game Logic
#include "game.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

void initGame(Game* g) {
    memset(g, 0, sizeof(Game));
    g->player.x = SCREEN_W / 2.0f - PLAYER_W / 2.0f;
    g->player.y = SCREEN_H - PLAYER_H - 15;
    g->player.lives = 3;
    g->player.score = 0;
    g->player.shootCooldown = 0;

    // Init aliens
    float startX = (SCREEN_W - (ALIEN_COLS * (ALIEN_W + ALIEN_GAP_X))) / 2.0f;
    for (int r = 0; r < ALIEN_ROWS; r++) {
        for (int c = 0; c < ALIEN_COLS; c++) {
            Alien* a = &g->aliens[r][c];
            a->x = startX + c * (ALIEN_W + ALIEN_GAP_X);
            a->y = ALIEN_START_Y + r * (ALIEN_H + ALIEN_GAP_Y);
            a->alive = true;
            a->type = r; // 0=top, 3=bottom
            a->row = r;
            a->col = c;
            a->explosion = false;
            a->explosionTimer = 0;
        }
    }
    g->aliveCount = ALIEN_COLS * ALIEN_ROWS;
    g->wave = 1;
    g->moveTimer = 0;
    g->moveInterval = 0.8f;
    g->gameOver = false;
    g->victory = false;
    g->paused = false;
    g->scoreDisplay = 0;
    g->waveMsgTimer = 0;
    snprintf(g->waveMsg, sizeof(g->waveMsg), "WAVE %d", g->wave);
}

static void initWave(Game* g, int wave) {
    g->wave = wave;
    g->moveInterval = fmaxf(0.15f, 0.8f - (wave - 1) * 0.07f);
    float startX = (SCREEN_W - (ALIEN_COLS * (ALIEN_W + ALIEN_GAP_X))) / 2.0f;
    for (int r = 0; r < ALIEN_ROWS; r++) {
        for (int c = 0; c < ALIEN_COLS; c++) {
            Alien* a = &g->aliens[r][c];
            a->x = startX + c * (ALIEN_W + ALIEN_GAP_X);
            a->y = ALIEN_START_Y + r * (ALIEN_H + ALIEN_GAP_Y);
            a->alive = true;
            a->explosion = false;
            a->explosionTimer = 0;
        }
    }
    g->aliveCount = ALIEN_COLS * ALIEN_ROWS;
    snprintf(g->waveMsg, sizeof(g->waveMsg), "WAVE %d", g->wave);
    g->waveMsgTimer = 2.0f;
}

void fireBullet(Game* g) {
    if (g->player.shootCooldown > 0) return;
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].active) {
            g->bullets[i].x = g->player.x + PLAYER_W / 2.0f - BULLET_W / 2.0f;
            g->bullets[i].y = g->player.y;
            g->bullets[i].dy = -BULLET_SPEED;
            g->bullets[i].dx = 0;
            g->bullets[i].active = true;
            g->bullets[i].isEnemy = false;
            g->bullets[i].explosion = false;
            g->player.shootCooldown = 0.25f;
            break;
        }
    }
}

void fireEnemyBullet(Game* g) {
    // Find bottom-most alien in each column
    int bottomAliens[ALIEN_COLS];
    for (int c = 0; c < ALIEN_COLS; c++) bottomAliens[c] = -1;
    for (int r = ALIEN_ROWS - 1; r >= 0; r--) {
        for (int c = 0; c < ALIEN_COLS; c++) {
            if (g->aliens[r][c].alive && bottomAliens[c] == -1) {
                bottomAliens[c] = r;
            }
        }
    }
    // Pick random bottom alien to shoot
    int candidates = 0;
    for (int c = 0; c < ALIEN_COLS; c++) if (bottomAliens[c] != -1) candidates++;
    if (candidates == 0) return;
    int pick = rand() % candidates;
    int col = -1;
    for (int c = 0; c < ALIEN_COLS; c++) {
        if (bottomAliens[c] != -1) {
            if (pick == 0) { col = c; break; }
            pick--;
        }
    }
    if (col == -1) return;
    int row = bottomAliens[col];
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
        if (!g->enemyBullets[i].active) {
            g->enemyBullets[i].x = g->aliens[row][col].x + ALIEN_W / 2.0f - BULLET_W / 2.0f;
            g->enemyBullets[i].y = g->aliens[row][col].y + ALIEN_H;
            g->enemyBullets[i].dy = ENEMY_BULLET_SPEED;
            g->enemyBullets[i].dx = 0;
            g->enemyBullets[i].active = true;
            g->enemyBullets[i].isEnemy = true;
            g->enemyBullets[i].explosion = false;
            break;
        }
    }
}

bool checkCollision(float ax, float ay, float aw, float ah,
                   float bx, float by, float bw, float bh) {
    return ax < bx + bw && ax + aw > bx &&
           ay < by + bh && ay + ah > by;
}

void updateGame(Game* g, float dt) {
    if (g->gameOver || g->victory) return;
    if (g->paused) return;

    // Wave message timer
    if (g->waveMsgTimer > 0) g->waveMsgTimer -= dt;

    // Player cooldown
    if (g->player.shootCooldown > 0) g->player.shootCooldown -= dt;

    // Update player bullets
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].active) continue;
        if (g->bullets[i].explosion) {
            g->bullets[i].explosionTimer -= dt;
            if (g->bullets[i].explosionTimer <= 0) g->bullets[i].active = false;
            continue;
        }
        g->bullets[i].y += g->bullets[i].dy * 60 * dt;
        if (g->bullets[i].y + BULLET_H < 0) g->bullets[i].active = false;
    }

    // Update enemy bullets
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
        if (!g->enemyBullets[i].active) continue;
        if (g->enemyBullets[i].explosion) {
            g->enemyBullets[i].explosionTimer -= dt;
            if (g->enemyBullets[i].explosionTimer <= 0) g->enemyBullets[i].active = false;
            continue;
        }
        g->enemyBullets[i].y += g->enemyBullets[i].dy * 60 * dt;
        if (g->enemyBullets[i].y > SCREEN_H) g->enemyBullets[i].active = false;
    }

    // Update alien explosions
    for (int r = 0; r < ALIEN_ROWS; r++) {
        for (int c = 0; c < ALIEN_COLS; c++) {
            Alien* a = &g->aliens[r][c];
            if (a->explosion) {
                a->explosionTimer -= dt;
                if (a->explosionTimer <= 0) {
                    a->alive = false;
                    a->explosion = false;
                }
            }
        }
    }

    // Move aliens
    g->moveTimer += dt;
    if (g->moveTimer >= g->moveInterval) {
        g->moveTimer = 0;

        // Check if any alien hit the wall
        bool hitWall = false;
        int dir = 1;
        for (int r = 0; r < ALIEN_ROWS; r++) {
            for (int c = ALIEN_COLS - 1; c >= 0; c--) {
                if (!g->aliens[r][c].alive || g->aliens[r][c].explosion) continue;
                if (g->aliens[r][c].x + ALIEN_W + ALIEN_STEP_X > SCREEN_W - 10) { hitWall = true; dir = -1; break; }
            }
        }
        for (int r = 0; r < ALIEN_ROWS; r++) {
            for (int c = 0; c < ALIEN_COLS; c++) {
                if (!g->aliens[r][c].alive || g->aliens[r][c].explosion) continue;
                if (g->aliens[r][c].x - ALIEN_STEP_X < 10) { hitWall = true; dir = 1; break; }
            }
        }

        if (hitWall) {
            // Move down
            for (int r = 0; r < ALIEN_ROWS; r++) {
                for (int c = 0; c < ALIEN_COLS; c++) {
                    if (!g->aliens[r][c].alive || g->aliens[r][c].explosion) continue;
                    g->aliens[r][c].y += ALIEN_STEP_Y;
                    // Check if reached player
                    if (g->aliens[r][c].y + ALIEN_H >= g->player.y) {
                        g->gameOver = true;
                        return;
                    }
                }
            }
        } else {
            // Move horizontally
            for (int r = 0; r < ALIEN_ROWS; r++) {
                for (int c = 0; c < ALIEN_COLS; c++) {
                    if (!g->aliens[r][c].alive || g->aliens[r][c].explosion) continue;
                    g->aliens[r][c].x += dir * ALIEN_STEP_X;
                }
            }
        }
    }

    // Enemy shooting
    static float enemyShootTimer = 0;
    enemyShootTimer += dt;
    float shootInterval = fmaxf(0.5f, 2.0f - g->wave * 0.15f);
    if (enemyShootTimer >= shootInterval) {
        enemyShootTimer = 0;
        fireEnemyBullet(g);
    }

    // Collision: player bullets vs aliens
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].active || g->bullets[i].explosion) continue;
        for (int r = 0; r < ALIEN_ROWS; r++) {
            for (int c = 0; c < ALIEN_COLS; c++) {
                Alien* a = &g->aliens[r][c];
                if (!a->alive || a->explosion) continue;
                if (checkCollision(g->bullets[i].x, g->bullets[i].y, BULLET_W, BULLET_H,
                                   a->x, a->y, ALIEN_W, ALIEN_H)) {
                    g->bullets[i].explosion = true;
                    g->bullets[i].explosionTimer = EXPLOSION_DURATION;
                    a->explosion = true;
                    a->explosionTimer = EXPLOSION_DURATION;
                    g->aliveCount--;
                    // Score by type: top=40, 2nd=20, 3rd=10, bottom=5
                    int pts = (a->type == 0) ? 40 : (a->type == 1) ? 20 : (a->type == 2) ? 10 : 5;
                    g->player.score += pts;
                    break;
                }
            }
        }
    }

    // Collision: enemy bullets vs player
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
        if (!g->enemyBullets[i].active || g->enemyBullets[i].explosion) continue;
        if (checkCollision(g->enemyBullets[i].x, g->enemyBullets[i].y, BULLET_W, BULLET_H,
                          g->player.x, g->player.y, PLAYER_W, PLAYER_H)) {
            g->enemyBullets[i].explosion = true;
            g->enemyBullets[i].explosionTimer = EXPLOSION_DURATION;
            g->player.lives--;
            if (g->player.lives <= 0) {
                g->gameOver = true;
            }
            break;
        }
    }

    // Victory check
    if (g->aliveCount <= 0) {
        // Next wave
        g->wave++;
        if (g->wave > 5) {
            g->victory = true;
        } else {
            initWave(g, g->wave);
            // Reset bullets
            for (int i = 0; i < MAX_BULLETS; i++) g->bullets[i].active = false;
            for (int i = 0; i < MAX_ENEMY_BULLETS; i++) g->enemyBullets[i].active = false;
        }
    }

    // Score display smoothing
    g->scoreDisplay += (g->player.score - g->scoreDisplay) * dt * 10;
}
