#include "player.h"

void initPlayer(Player& p) {
    p.x = 3;
    p.y = HEIGHT / 2;
    p.hp = 6;
    p.maxHp = 6;
    p.tearDmg = 1;
    p.gameOver = false;
}

void movePlayer(Player& p, const Room& room, int dx, int dy) {
    int nx = p.x + dx;
    int ny = p.y + dy;

    if (nx <= 0 || ny <= 0 || nx >= WIDTH - 1 || ny >= HEIGHT - 1) {
        return;
    }
    if (room.map[ny][nx] == '#') {
        return;
    }

    p.x = nx;
    p.y = ny;
}