#ifndef ENEMY_H
#define ENEMY_H

const int MAX_ENEMIES = 4;

struct Enemy {
    bool alive;
    int x;
    int y;
    int hp;
    int moveTick;
};

void clearEnemies(Enemy enemies[MAX_ENEMIES]);
void addEnemy(Enemy enemies[MAX_ENEMIES], int& count, int x, int y, int hp);
void updateMobs(Enemy enemies[MAX_ENEMIES], char map[][28], int width, int height,
    int px, int py, int& playerHp);

#endif