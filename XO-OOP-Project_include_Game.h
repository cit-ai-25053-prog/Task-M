#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"

class Game {
private:
    Board board;
    Player* player1;
    Player* player2;
    Player* currentPlayer;

    void switchTurn();
    void setupPlayers(int mode);

public:
    Game(int mode = 1, int boardSize = 3);
    ~Game();

    void start();
};

#endif
