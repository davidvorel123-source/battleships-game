#ifndef GAME_H
#define GAME_H

#include "Player.h"

class Game {
private:
    Player* p1;
    Player* p2;
    Player* currentPlayer;
    Player* opponent;

    void clearScreen() const;
    void waitForKey() const;
    void getPlayerInput(int& x, int& y) const;
    bool parseCoordinate(const std::string& input, int& x, int& y) const;

public:
    Game();
    ~Game();

    void init();
    void play();
};

#endif
