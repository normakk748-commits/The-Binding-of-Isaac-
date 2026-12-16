#include "enemy.h"

void clearEnemies(Enemy enemies[MAX_ENEMIES]) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].alive = false;
        enemies[i].x = 0;
        enemies[i].y = 0;
        enemies[i].hp = 0;
        enemies[i].moveTick = 0;
    }
}

void addEnemy(Enemy enemies[MAX_ENEMIES], int& count, int x, int y, int hp) {
    if (count >= MAX_ENEMIES) {
        return;
    }
    enemies[count].alive = true;
    enemies[count].x = x;
    enemies[count].y = y;
    enemies[count].hp = hp;
    enemies[count].moveTick = 0;
    count++;
}

void updateMobs(Enemy enemies[MAX_ENEMIES], char map[][28], int width, int height,
    int px, int py, int& playerHp) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy& e = enemies[i];
        if (!e.alive) {
            continue;
        }

        e.moveTick++;
        if (e.moveTick >= 4) {
            e.moveTick = 0;
            int dx = 0;
            int dy = 0;
            if (e.x < px) {
                dx = 1;
            }
            else if (e.x > px) {
                dx = -1;
            }
            else if (e.y < py) {
                dy = 1;
            }
            else if (e.y > py) {
                dy = -1;
            }

            int nx = e.x + dx;
            int ny = e.y + dy;
            if (nx > 0 && ny > 0 && nx < width - 1 && ny < height - 1 &&
                map[ny][nx] != '#') {
                e.x = nx;
                e.y = ny;
            }
        }

        if (e.x == px && e.y == py) {
            playerHp -= 1;
            e.alive = false;
        }
    }
}