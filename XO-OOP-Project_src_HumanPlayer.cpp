#include "../include/HumanPlayer.h"
#include <iostream>
#include <limits>

HumanPlayer::HumanPlayer(const std::string& playerName, char playerSymbol)
    : Player(playerName, playerSymbol) {}

HumanPlayer::~HumanPlayer() {}

void HumanPlayer::makeMove(Board& board) {
    int row, col;
    while (true) {
        std::cout << name << " (" << symbol << "), enter row and column (1-"
                  << board.getSize() << "): ";
        if (std::cin >> row >> col) {
            if (board.placeMark(row - 1, col - 1, symbol)) {
                break;
            } else {
                std::cout << "Invalid or occupied cell. Try again.\n";
            }
        } else {
            std::cout << "Invalid input. Please enter numbers.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
