// Space Invaders Raylib - Game State Header
#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#define SCREEN_W 800
#define SCREEN_H 600

#define PLAYER_W 50
#define PLAYER_H 30
#define PLAYER_SPEED 6.0f

#define BULLET_W 4
#define BULLET_H 15
#define BULLET_SPEED 8.0f
#define ENEMY_BULLET_SPEED 5.0f

#define ALIEN_COLS 8
#define ALIEN_ROWS 4
#define ALIEN_W 35
#define ALIEN_H 25
#define ALIEN_GAP_X 10
#define ALIEN_GAP_Y 8
#define ALIEN_START_Y 80
#define ALIEN_STEP_X 3
#define ALIEN_STEP_Y 20

#define MAX_BULLETS 20
#define MAX_ENEMY_BULLETS 10
#define MAX_ALIENS (ALIEN_COLS * ALIEN_ROWS)

#define EXPLOSION_DURATION 0.5f

typedef struct {
    float x, y;
    float dx, dy;
    bool active;
    bool isEnemy;
    bool explosion;
    float explosionTimer;
} Bullet;

typedef struct {
    float x, y;
    bool alive;
    int type; // 0,1,2 row type
    int row, col;
    bool explosion;
    float explosionTimer;
} Alien;

typedef struct {
    float x, y;
    int lives;
    int score;
    float shootCooldown;
} Player;

typedef struct {
    Player player;
    Alien aliens[ALIEN_ROWS][ALIEN_COLS];
    Bullet bullets[MAX_BULLETS];
    Bullet enemyBullets[MAX_ENEMY_BULLETS];
    int aliveCount;
    int wave;
    float moveTimer;
    float moveInterval;
    bool gameOver;
    bool victory;
    bool paused;
    float scoreDisplay;
    float waveMsgTimer;
    char waveMsg[32];
} Game;

void initGame(Game* g);
void updateGame(Game* g, float dt);
void fireBullet(Game* g);
void fireEnemyBullet(Game* g);
bool checkCollision(float ax, float ay, float aw, float ah,
                   float bx, float by, float bw, float bh);

#endif // GAME_H
