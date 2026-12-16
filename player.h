#ifndef PLAYER_H
#define PLAYER_H

#include "room.h"

struct Player {
    int x;
    int y;
    int hp;
    int maxHp;
    int tearDmg;
    bool gameOver;
};

void initPlayer(Player& p);
void movePlayer(Player& p, const Room& room, int dx, int dy);

#endif