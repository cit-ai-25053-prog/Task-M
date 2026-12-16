#include "../include/Player.h"
#include <iostream>

Player::Player(const std::string& playerName, char playerSymbol)
    : name(playerName), symbol(playerSymbol), score(0) {}

Player::~Player() {}

void Player::printInfo() const {
    std::cout << "Player: " << name << " [" << symbol << "]\n";
}

void Player::printInfo(bool showScore) const {
    std::cout << "Player: " << name << " [" << symbol << "]";
    if (showScore) {
        std::cout << " | Wins: " << score;
    }
    std::cout << "\n";
}

void Player::addWin() {
    ++score;
}

int Player::getScore() const {
    return score;
}

char Player::getSymbol() const {
    return symbol;
}

std::string Player::getName() const {
    return name;
}
