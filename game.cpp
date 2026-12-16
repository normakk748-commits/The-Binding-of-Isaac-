#include "game.h"
#include <conio.h>
#include <iostream>
#include <windows.h>

namespace {

    void shootTear(GameState& g, int dx, int dy) {
        for (int i = 0; i < MAX_TEARS; i++) {
            if (!g.tears[i].active) {
                g.tears[i].active = true;
                g.tears[i].x = g.player.x + dx;
                g.tears[i].y = g.player.y + dy;
                g.tears[i].dx = dx;
                g.tears[i].dy = dy;
                g.tears[i].dmg = g.player.tearDmg;
                break;
            }
        }
    }

}

void initGame(GameState& g) {
    initPlayer(g.player);
    buildStartRoom(g.room);
    for (int i = 0; i < MAX_TEARS; i++) {
        g.tears[i].active = false;
    }
}

void handleInput(GameState& g) {
    while (_kbhit()) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int arrow = _getch();
            if (arrow == 72) {
                shootTear(g, 0, -1);
            }
            else if (arrow == 80) {
                shootTear(g, 0, 1);
            }
            else if (arrow == 75) {
                shootTear(g, -1, 0);
            }
            else if (arrow == 77) {
                shootTear(g, 1, 0);
            }
        }
        else {
            if (ch == 'w' || ch == 'W') {
                movePlayer(g.player, g.room, 0, -1);
            }
            else if (ch == 's' || ch == 'S') {
                movePlayer(g.player, g.room, 0, 1);
            }
            else if (ch == 'a' || ch == 'A') {
                movePlayer(g.player, g.room, -1, 0);
            }
            else if (ch == 'd' || ch == 'D') {
                movePlayer(g.player, g.room, 1, 0);
            }
            else if (ch == 'q' || ch == 'Q') {
                g.player.gameOver = true;
            }
        }
    }
}

void updateGame(GameState& g) {
    if (g.player.gameOver) {
        return;
    }

    for (int i = 0; i < MAX_TEARS; i++) {
        if (!g.tears[i].active) {
            continue;
        }
        g.tears[i].x += g.tears[i].dx;
        g.tears[i].y += g.tears[i].dy;

        if (g.tears[i].x <= 0 || g.tears[i].y <= 0 ||
            g.tears[i].x >= WIDTH - 1 || g.tears[i].y >= HEIGHT - 1 ||
            g.room.map[g.tears[i].y][g.tears[i].x] == '#') {
            g.tears[i].active = false;
            continue;
        }

        for (int j = 0; j < MAX_ENEMIES; j++) {
            if (g.room.enemies[j].alive &&
                g.room.enemies[j].x == g.tears[i].x &&
                g.room.enemies[j].y == g.tears[i].y) {
                g.room.enemies[j].hp -= g.tears[i].dmg;
                g.tears[i].active = false;
                if (g.room.enemies[j].hp <= 0) {
                    g.room.enemies[j].alive = false;
                }
                break;
            }
        }
    }

    updateMobs(g.room.enemies, g.room.map, WIDTH, HEIGHT,
        g.player.x, g.player.y, g.player.hp);

    if (g.player.hp <= 0) {
        g.player.hp = 0;
        g.player.gameOver = true;
    }
}

void renderGame(const GameState& g) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(hOut, pos);

    char view[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            view[y][x] = g.room.map[y][x];
        }
    }

    for (int i = 0; i < MAX_TEARS; i++) {
        if (g.tears[i].active) {
            view[g.tears[i].y][g.tears[i].x] = '*';
        }
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (g.room.enemies[i].alive) {
            view[g.room.enemies[i].y][g.room.enemies[i].x] = 'B';
        }
    }

    view[g.player.y][g.player.x] = '@';

    std::cout << "Isaac (прототип) | HP: " << g.player.hp << "/" << g.player.maxHp << "     \n";
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            std::cout << view[y][x];
        }
        std::cout << '\n';
    }
    std::cout << "WASD - идти | Стрелки - выстрел | B - враг | Q - выход\n";
}