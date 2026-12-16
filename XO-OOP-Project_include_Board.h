#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <vector>

class Board {
private:
    std::vector<std::vector<char>> grid;
    int size;

public:
    Board(int boardSize = 3);
    ~Board();

    void reset();
    void display() const;
    bool isCellEmpty(int row, int col) const;
    bool placeMark(int row, int col, char mark);
    bool checkWin(char mark) const;
    bool isFull() const;
    int getSize() const;
    char getCell(int row, int col) const;
};

#endif
