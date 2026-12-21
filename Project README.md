# X-O (Tic-Tac-Toe) — C++ OOP Project

## Project Title & Description
A console-based **X-O (Tic-Tac-Toe)** game developed in C++ using Object-Oriented Programming (OOP) principles. It supports both **Player vs. Player** and **Player vs. AI** modes with score tracking across rounds.

## Project Structure (4 Files)
```text
XO-OOP-4Files/
├── Board.h      # Board class declaration (Encapsulation)
├── Player.h     # Player, HumanPlayer, and AIPlayer declarations (Inheritance & Polymorphism)
├── Game.h       # Game class declaration
├── main.cpp     # Full implementation of all classes and main entry point
└── README.md    # Project documentation
```

## Project Objectives
- Apply core C++ OOP principles in a practical interactive application.
- Separate class declarations (header files) from implementation (`main.cpp`).
- Provide input validation and multi-round match support with score tracking.

## OOP Concepts Applied
- **Classes & Objects:** `Board`, `Player`, `HumanPlayer`, `AIPlayer`, and `Game`.
- **Encapsulation:** Private attributes (`grid`, `size`, `board`) accessed through controlled public methods.
- **Access Modifiers:** `private`, `protected` (`name`, `symbol`, `score` in `Player`), and `public`.
- **Constructors & Destructors:** Parameterized constructors for initialization and destructors (including `virtual ~Player()`) to manage dynamic memory safely.
- **Inheritance:** `HumanPlayer` and `AIPlayer` inherit publicly from `Player`.
- **Polymorphism:** Pure virtual `makeMove(Board&)` overridden differently for human input and AI moves, invoked via `Player*`.
- **Function Overloading:** `Player::printInfo()` and `Player::printInfo(bool showScore)`.

## Compile & Run Instructions
Using `g++` (C++17):
```bash
g++ -std=c++17 main.cpp -o xo_game
./xo_game
```