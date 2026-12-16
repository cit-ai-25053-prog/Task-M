#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Board.h"

class Player {
protected:
    std::string name;
    char symbol;
    int score;

public:
    Player(const std::string& playerName, char playerSymbol);
    virtual ~Player();

    virtual void makeMove(Board& board) = 0;

    void printInfo() const;
    void printInfo(bool showScore) const;

    void addWin();
    int getScore() const;
    char getSymbol() const;
    std::string getName() const;
};

#endif
