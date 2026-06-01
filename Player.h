#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <string>
#include "Ship.h"

const int BOARD_SIZE = 10;

enum class CellState {
    EMPTY,
    SHIP,
    HIT,
    MISS
};

class Player {
private:
    std::string name;
    CellState myBoard[BOARD_SIZE][BOARD_SIZE];
    CellState shotBoard[BOARD_SIZE][BOARD_SIZE];
    std::vector<Ship> ships;
    bool isComputer;

    void updateShipState(int x, int y);

public:
    Player(std::string playerName, bool isComp = false);
    
    std::string getName() const;
    bool getIsComputer() const;

    void printBoards() const;

    bool placeShip(int x, int y, int length, bool isHorizontal);
    void placeShipsRandomly();

    bool receiveShot(int x, int y);
    void recordShot(int x, int y, bool hit);

    bool allShipsSunk() const;
    bool isValidShot(int x, int y) const;
    void getComputerShot(int& x, int& y) const;
};

#endif
