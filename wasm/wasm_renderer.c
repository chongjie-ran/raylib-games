// Space Invaders WASM Renderer - Emscripten exports
// 2026-03-31 08:20 - Fixed: uses initGame, updateGame, fireBullet from game.c
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <emscripten/emscripten.h>

#define SCREEN_W 800
#define SCREEN_H 600
#define PLAYER_W 50
#define PLAYER_H 30
#define BULLET_W 4
#define BULLET_H 15
#define ALIEN_COLS 8
#define ALIEN_ROWS 4
#define ALIEN_W 35
#define ALIEN_H 25
#define ALIEN_GAP_X 10
#define ALIEN_GAP_Y 8
#define ALIEN_START_Y 80
#define MAX_BULLETS 20
#define MAX_ENEMY_BULLETS 10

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
    int type;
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

// These are in game.c - non-static, so linker can find them
void initGame(Game* g);
void updateGame(Game* g, float dt);
void fireBullet(Game* g);

// WASM state
static Game game;
static float playerX = 0; // 0=none, 1=left, 2=right

EMSCRIPTEN_KEEPALIVE
void init_game() {
    memset(&game, 0, sizeof(Game));
    initGame(&game);
    playerX = 0;
}

EMSCRIPTEN_KEEPALIVE
void update_game(float dt) {
    // Handle player movement input
    if (playerX == 1) { // left
        game.player.x -= 6.0f * 60.0f * dt;
        if (game.player.x < 10) game.player.x = 10;
    } else if (playerX == 2) { // right
        game.player.x += 6.0f * 60.0f * dt;
        if (game.player.x + PLAYER_W > SCREEN_W - 10) game.player.x = SCREEN_W - 10 - PLAYER_W;
    }
    playerX = 0;
    updateGame(&game, dt);
}

EMSCRIPTEN_KEEPALIVE
int get_game_state() { return game.victory ? 2 : (game.gameOver ? 1 : 0); }
EMSCRIPTEN_KEEPALIVE
int get_score() { return game.player.score; }
EMSCRIPTEN_KEEPALIVE
int get_lives() { return game.player.lives; }
EMSCRIPTEN_KEEPALIVE
int get_wave() { return game.wave; }
EMSCRIPTEN_KEEPALIVE
int get_alive_count() { return game.aliveCount; }
EMSCRIPTEN_KEEPALIVE
float get_player_x() { return game.player.x; }
EMSCRIPTEN_KEEPALIVE
float get_player_y() { return game.player.y; }

EMSCRIPTEN_KEEPALIVE
int get_bullet_count() { return MAX_BULLETS; }
EMSCRIPTEN_KEEPALIVE
float get_bullet_x(int i) { return (i>=0&&i<MAX_BULLETS) ? game.bullets[i].x : 0; }
EMSCRIPTEN_KEEPALIVE
float get_bullet_y(int i) { return (i>=0&&i<MAX_BULLETS) ? game.bullets[i].y : 0; }
EMSCRIPTEN_KEEPALIVE
int get_bullet_active(int i) { return (i>=0&&i<MAX_BULLETS) ? (game.bullets[i].active?1:0) : 0; }

EMSCRIPTEN_KEEPALIVE
int get_enemy_bullet_count() { return MAX_ENEMY_BULLETS; }
EMSCRIPTEN_KEEPALIVE
float get_enemy_bullet_x(int i) { return (i>=0&&i<MAX_ENEMY_BULLETS) ? game.enemyBullets[i].x : 0; }
EMSCRIPTEN_KEEPALIVE
float get_enemy_bullet_y(int i) { return (i>=0&&i<MAX_ENEMY_BULLETS) ? game.enemyBullets[i].y : 0; }
EMSCRIPTEN_KEEPALIVE
int get_enemy_bullet_active(int i) { return (i>=0&&i<MAX_ENEMY_BULLETS) ? (game.enemyBullets[i].active?1:0) : 0; }

EMSCRIPTEN_KEEPALIVE
int get_alien_count() { return ALIEN_ROWS * ALIEN_COLS; }
EMSCRIPTEN_KEEPALIVE
float get_alien_x(int idx) { int r=idx/ALIEN_COLS,c=idx%ALIEN_COLS; return game.aliens[r][c].x; }
EMSCRIPTEN_KEEPALIVE
float get_alien_y(int idx) { int r=idx/ALIEN_COLS,c=idx%ALIEN_COLS; return game.aliens[r][c].y; }
EMSCRIPTEN_KEEPALIVE
int get_alien_alive(int idx) { int r=idx/ALIEN_COLS,c=idx%ALIEN_COLS; return game.aliens[r][c].alive?1:0; }
EMSCRIPTEN_KEEPALIVE
int get_alien_type(int idx) { int r=idx/ALIEN_COLS,c=idx%ALIEN_COLS; return game.aliens[r][c].type; }
EMSCRIPTEN_KEEPALIVE
int get_alien_exploding(int idx) { int r=idx/ALIEN_COLS,c=idx%ALIEN_COLS; return game.aliens[r][c].explosion?1:0; }

EMSCRIPTEN_KEEPALIVE
void move_left() { playerX = 1; }
EMSCRIPTEN_KEEPALIVE
void move_right() { playerX = 2; }
EMSCRIPTEN_KEEPALIVE
void shoot() { fireBullet(&game); }
EMSCRIPTEN_KEEPALIVE
void reset_game() { init_game(); }

EMSCRIPTEN_KEEPALIVE
int get_screen_w() { return SCREEN_W; }
EMSCRIPTEN_KEEPALIVE
int get_screen_h() { return SCREEN_H; }
EMSCRIPTEN_KEEPALIVE
int get_player_w() { return PLAYER_W; }
EMSCRIPTEN_KEEPALIVE
int get_player_h() { return PLAYER_H; }
EMSCRIPTEN_KEEPALIVE
int get_alien_w() { return ALIEN_W; }
EMSCRIPTEN_KEEPALIVE
int get_alien_h() { return ALIEN_H; }
EMSCRIPTEN_KEEPALIVE
int get_alien_rows() { return ALIEN_ROWS; }
EMSCRIPTEN_KEEPALIVE
int get_alien_cols() { return ALIEN_COLS; }
