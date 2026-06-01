#include "Player.h"
#include <iostream>
#include <cstdlib>

Player::Player(std::string playerName, bool isComp) : name(playerName), isComputer(isComp) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            myBoard[i][j] = CellState::EMPTY;
            shotBoard[i][j] = CellState::EMPTY;
        }
    }
}

std::string Player::getName() const { return name; }
bool Player::getIsComputer() const { return isComputer; }

void Player::printBoards() const {
    std::cout << name << "'s Turn\n";
    std::cout << "    Moje Lode                      Moje Strely\n";
    std::cout << "  0 1 2 3 4 5 6 7 8 9            0 1 2 3 4 5 6 7 8 9\n";
    
    for (int i = 0; i < BOARD_SIZE; ++i) {
        std::cout << (char)('A' + i) << " ";
        for (int j = 0; j < BOARD_SIZE; ++j) {
            char c = '~';
            if (myBoard[i][j] == CellState::SHIP) c = 'S';
            else if (myBoard[i][j] == CellState::HIT) c = 'X';
            else if (myBoard[i][j] == CellState::MISS) c = 'o';
            std::cout << c << " ";
        }
        std::cout << "         " << (char)('A' + i) << " ";
        for (int j = 0; j < BOARD_SIZE; ++j) {
            char c = '~';
            if (shotBoard[i][j] == CellState::HIT) c = 'X';
            else if (shotBoard[i][j] == CellState::MISS) c = 'o';
            std::cout << c << " ";
        }
        std::cout << "\n";
    }
}

bool Player::placeShip(int x, int y, int length, bool isHorizontal) {
    if (isHorizontal) {
        if (x + length > BOARD_SIZE) return false;
        for (int i = 0; i < length; ++i) {
            if (myBoard[y][x + i] != CellState::EMPTY) return false;
        }
        for (int i = 0; i < length; ++i) {
            myBoard[y][x + i] = CellState::SHIP;
        }
    } else {
        if (y + length > BOARD_SIZE) return false;
        for (int i = 0; i < length; ++i) {
            if (myBoard[y + i][x] != CellState::EMPTY) return false;
        }
        for (int i = 0; i < length; ++i) {
            myBoard[y + i][x] = CellState::SHIP;
        }
    }
    ships.push_back(Ship(x, y, length, isHorizontal));
    return true;
}

void Player::placeShipsRandomly() {
    int shipLengths[] = {5, 4, 3, 3, 2};
    for (int len : shipLengths) {
        bool placed = false;
        while (!placed) {
            int x = rand() % BOARD_SIZE;
            int y = rand() % BOARD_SIZE;
            bool isHorizontal = rand() % 2 == 0;
            placed = placeShip(x, y, len, isHorizontal);
        }
    }
}

bool Player::receiveShot(int x, int y) {
    if (myBoard[y][x] == CellState::SHIP) {
        myBoard[y][x] = CellState::HIT;
        updateShipState(x, y);
        return true; 
    } else if (myBoard[y][x] == CellState::EMPTY) {
        myBoard[y][x] = CellState::MISS;
        return false; 
    }
    return false;
}

void Player::updateShipState(int x, int y) {
    for (auto& ship : ships) {
        if (ship.isHorizontal) {
            if (y == ship.y && x >= ship.x && x < ship.x + ship.length) {
                ship.hits++;
                if (ship.hits == ship.length && !ship.isSunk) {
                    ship.isSunk = true;
                    std::cout << "\n>> Potopena lod (delka " << ship.length << ")! <<\n";
                }
                return;
            }
        } else {
            if (x == ship.x && y >= ship.y && y < ship.y + ship.length) {
                ship.hits++;
                if (ship.hits == ship.length && !ship.isSunk) {
                    ship.isSunk = true;
                    std::cout << "\n>> Potopena lod (delka " << ship.length << ")! <<\n";
                }
                return;
            }
        }
    }
}

void Player::recordShot(int x, int y, bool hit) {
    if (hit) {
        shotBoard[y][x] = CellState::HIT;
    } else {
        shotBoard[y][x] = CellState::MISS;
    }
}

bool Player::allShipsSunk() const {
    for (const auto& ship : ships) {
        if (!ship.isSunk) return false;
    }
    return true;
}

bool Player::isValidShot(int x, int y) const {
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) return false;
    if (shotBoard[y][x] != CellState::EMPTY) return false;
    return true;
}

void Player::getComputerShot(int& x, int& y) const {
    do {
        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;
    } while (shotBoard[y][x] != CellState::EMPTY);
}
