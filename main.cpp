#include "Game.h"
#include <cstdlib>
#include <ctime>

int main() {
    srand((unsigned int)time(NULL));
    Game game;
    game.init();
    game.play();
    return 0;
}
