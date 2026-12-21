#ifndef PLAYER_H
#define PLAYER_H

#include "Board.h"
#include <string>

class Player {
protected:
    std::string name;
    char symbol;
    int score;

public:
    Player(const std::string& playerName, char playerSymbol);
    virtual ~Player();

    virtual void makeMove(Board& board) = 0;

    // Function Overloading
    void printInfo() const;
    void printInfo(bool showScore) const;

    void addWin();
    char getSymbol() const;
    std::string getName() const;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(const std::string& playerName, char playerSymbol);
    ~HumanPlayer() override;

    void makeMove(Board& board) override;
};

class AIPlayer : public Player {
public:
    AIPlayer(const std::string& playerName, char playerSymbol);
    ~AIPlayer() override;

    void makeMove(Board& board) override;
};

#endif
