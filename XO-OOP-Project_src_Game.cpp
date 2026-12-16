#include "../include/Game.h"
#include "../include/HumanPlayer.h"
#include "../include/AIPlayer.h"
#include <iostream>

Game::Game(int mode, int boardSize)
    : board(boardSize), player1(nullptr), player2(nullptr), currentPlayer(nullptr) {
    setupPlayers(mode);
}

Game::~Game() {
    delete player1;
    delete player2;
}

void Game::setupPlayers(int mode) {
    delete player1;
    delete player2;

    player1 = new HumanPlayer("Player 1", 'X');
    if (mode == 2) {
        player2 = new AIPlayer("Smart Bot", 'O');
    } else {
        player2 = new HumanPlayer("Player 2", 'O');
    }
    currentPlayer = player1;
}

void Game::switchTurn() {
    currentPlayer = (currentPlayer == player1) ? player2 : player1;
}

void Game::start() {
    char playAgain = 'y';
    while (playAgain == 'y' || playAgain == 'Y') {
        board.reset();
        currentPlayer = player1;
        bool gameOver = false;

        std::cout << "\n=== New X-O Match ===\n";
        player1->printInfo(false);
        player2->printInfo(false);

        while (!gameOver) {
            board.display();
            currentPlayer->makeMove(board);

            if (board.checkWin(currentPlayer->getSymbol())) {
                board.display();
                std::cout << currentPlayer->getName() << " (" << currentPlayer->getSymbol() << ") wins!\n";
                currentPlayer->addWin();
                gameOver = true;
            } else if (board.isFull()) {
                board.display();
                std::cout << "It's a draw!\n";
                gameOver = true;
            } else {
                switchTurn();
            }
        }

        std::cout << "\n--- Current Scoreboard ---\n";
        player1->printInfo(true);
        player2->printInfo(true);

        std::cout << "\nPlay another round? (y/n): ";
        std::cin >> playAgain;
    }
}
