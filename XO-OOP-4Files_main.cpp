#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>

// ---------------- Board Implementation ----------------
Board::Board(int boardSize) : size(boardSize) {
    reset();
}

Board::~Board() {}

void Board::reset() {
    grid.assign(size, std::vector<char>(size, ' '));
}

void Board::display() const {
    std::cout << "\n";
    for (int i = 0; i < size; ++i) {
        std::cout << " ";
        for (int j = 0; j < size; ++j) {
            std::cout << grid[i][j];
            if (j < size - 1) std::cout << " | ";
        }
        std::cout << "\n";
        if (i < size - 1) {
            for (int j = 0; j < size; ++j) {
                std::cout << "---";
                if (j < size - 1) std::cout << "+";
            }
            std::cout << "\n";
        }
    }
    std::cout << "\n";
}

bool Board::isCellEmpty(int row, int col) const {
    return row >= 0 && row < size && col >= 0 && col < size && grid[row][col] == ' ';
}

bool Board::placeMark(int row, int col, char mark) {
    if (!isCellEmpty(row, col)) return false;
    grid[row][col] = mark;
    return true;
}

bool Board::checkWin(char mark) const {
    for (int i = 0; i < size; ++i) {
        bool rowWin = true, colWin = true;
        for (int j = 0; j < size; ++j) {
            if (grid[i][j] != mark) rowWin = false;
            if (grid[j][i] != mark) colWin = false;
        }
        if (rowWin || colWin) return true;
    }

    bool mainDiag = true, antiDiag = true;
    for (int i = 0; i < size; ++i) {
        if (grid[i][i] != mark) mainDiag = false;
        if (grid[i][size - 1 - i] != mark) antiDiag = false;
    }
    return mainDiag || antiDiag;
}

bool Board::isFull() const {
    for (const auto& row : grid) {
        for (char c : row) {
            if (c == ' ') return false;
        }
    }
    return true;
}

int Board::getSize() const {
    return size;
}

// ---------------- Player Implementation ----------------
Player::Player(const std::string& playerName, char playerSymbol)
    : name(playerName), symbol(playerSymbol), score(0) {}

Player::~Player() {}

void Player::printInfo() const {
    std::cout << "Player: " << name << " [" << symbol << "]\n";
}

void Player::printInfo(bool showScore) const {
    std::cout << "Player: " << name << " [" << symbol << "]";
    if (showScore) std::cout << " | Wins: " << score;
    std::cout << "\n";
}

void Player::addWin() {
    ++score;
}

char Player::getSymbol() const {
    return symbol;
}

std::string Player::getName() const {
    return name;
}

HumanPlayer::HumanPlayer(const std::string& playerName, char playerSymbol)
    : Player(playerName, playerSymbol) {}

HumanPlayer::~HumanPlayer() {}

void HumanPlayer::makeMove(Board& board) {
    int r, c;
    while (true) {
        std::cout << name << " (" << symbol << "), enter row & col (1-"
                  << board.getSize() << "): ";
        if (std::cin >> r >> c && board.placeMark(r - 1, c - 1, symbol)) {
            break;
        }
        std::cout << "Invalid move. Try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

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
                    std::cout << name << " played at (" << r + 1 << ", " << c + 1 << ")\n";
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
    std::cout << name << " played at (" << r + 1 << ", " << c + 1 << ")\n";
}

// ---------------- Game Implementation ----------------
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
    char again = 'y';
    while (again == 'y' || again == 'Y') {
        board.reset();
        currentPlayer = player1;
        bool done = false;

        std::cout << "\n=== New X-O Match ===\n";
        player1->printInfo(false);
        player2->printInfo(false);

        while (!done) {
            board.display();
            currentPlayer->makeMove(board);

            if (board.checkWin(currentPlayer->getSymbol())) {
                board.display();
                std::cout << currentPlayer->getName() << " wins!\n";
                currentPlayer->addWin();
                done = true;
            } else if (board.isFull()) {
                board.display();
                std::cout << "Draw!\n";
                done = true;
            } else {
                switchTurn();
            }
        }

        std::cout << "\n--- Scoreboard ---\n";
        player1->printInfo(true);
        player2->printInfo(true);

        std::cout << "\nPlay again? (y/n): ";
        std::cin >> again;
    }
}

// ---------------- Entry Point ----------------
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
