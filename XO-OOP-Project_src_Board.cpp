#include "../include/Board.h"

Board::Board(int boardSize) : size(boardSize) {
    reset();
}

Board::~Board() {
}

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
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (grid[i][j] == ' ') return false;
        }
    }
    return true;
}

int Board::getSize() const {
    return size;
}

char Board::getCell(int row, int col) const {
    return grid[row][col];
}
