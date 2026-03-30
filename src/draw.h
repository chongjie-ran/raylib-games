// Space Invaders Raylib - Draw Header
#ifndef DRAW_H
#define DRAW_H

#include "game.h"

void drawGame(Game* g);
void drawPlayer(Player* p);
void drawAlien(Alien* a);
void drawBullet(Bullet* b);
void drawExplosion(float x, float y, float progress);

#endif // DRAW_H
