#include "game.h"
#include <iostream>
#include <windows.h>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);

    GameState game;
    initGame(game);

    while (!game.player.gameOver) {
        handleInput(game);
        updateGame(game);
        renderGame(game);
        Sleep(70);
    }

    std::cout << "\nИгра окончена!\n";
    return 0;
}