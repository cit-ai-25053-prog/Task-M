#ifndef AIPLAYER_H
#define AIPLAYER_H

#include "Player.h"

class AIPlayer : public Player {
public:
    AIPlayer(const std::string& playerName, char playerSymbol);
    ~AIPlayer() override;

    void makeMove(Board& board) override;
};

#endif
