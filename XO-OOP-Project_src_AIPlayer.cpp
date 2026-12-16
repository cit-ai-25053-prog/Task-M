#include "../include/AIPlayer.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

AIPlayer::AIPlayer(const std::string& playerName, char playerSymbol)
    : Player(playerName, playerSymbol) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

AIPlayer::~AIPlayer() {}

void AIPlayer::makeMove(Board& board) {
    int n = board.getSize();

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if (board.isCellEmpty(r, c)) {
                Board temp = board;
                temp.placeMark(r, c, symbol);
                if (temp.checkWin(symbol)) {
                    board.placeMark(r, c, symbol);
                    std::cout << name << " (" << symbol << ") played at (" << r + 1 << ", " << c + 1 << ")\n";
                    return;
                }
            }
        }
    }

    int r, c;
    do {
        r = std::rand() % n;
        c = std::rand() % n;
    } while (!board.isCellEmpty(r, c));

    board.placeMark(r, c, symbol);
    std::cout << name << " (" << symbol << ") played at (" << r + 1 << ", " << c + 1 << ")\n";
}
