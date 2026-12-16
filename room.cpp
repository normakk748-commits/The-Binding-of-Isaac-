#include "room.h"

void buildStartRoom(Room& room) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || y == 0 || x == WIDTH - 1 || y == HEIGHT - 1) {
                room.map[y][x] = '#';
            }
            else {
                room.map[y][x] = '.';
            }
        }
    }

    clearEnemies(room.enemies);
    int count = 0;
    addEnemy(room.enemies, count, WIDTH - 6, 4, 3);
    addEnemy(room.enemies, count, WIDTH - 6, HEIGHT - 5, 3);
}