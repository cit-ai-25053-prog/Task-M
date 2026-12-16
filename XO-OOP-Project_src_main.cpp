#include <iostream>
#include "../include/Game.h"

int main() {
    int mode = 1;
    std::cout << "==============================\n";
    std::cout << "   X-O Game (C++ OOP Project) \n";
    std::cout << "==============================\n";
    std::cout << "1. Player vs Player\n";
    std::cout << "2. Player vs AI\n";
    std::cout << "Choose mode: ";
    std::cin >> mode;

    Game game(mode, 3);
    game.start();

    return 0;
}
