#ifndef ROOM_H
#define ROOM_H

#include "enemy.h"

const int WIDTH = 28;
const int HEIGHT = 14;

struct Room {
    char map[HEIGHT][WIDTH];
    Enemy enemies[MAX_ENEMIES];
};

void buildStartRoom(Room& room);

#endif