#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "room.h"

const int MAX_TEARS = 32;

struct Tear {
    bool active;
    int x;
    int y;
    int dx;
    int dy;
    int dmg;
};

struct GameState {
    Room room;
    Player player;
    Tear tears[MAX_TEARS];
};

void initGame(GameState& g);
void handleInput(GameState& g);
void updateGame(GameState& g);
void renderGame(const GameState& g);

#endif