#ifndef SHIP_H
#define SHIP_H

struct Ship {
    int x, y; // Pocatocni pozice (levej horni roh lodi)
    int length;
    bool isHorizontal;
    int hits;
    bool isSunk;

    Ship(int startX, int startY, int len, bool horizontal) 
        : x(startX), y(startY), length(len), isHorizontal(horizontal), hits(0), isSunk(false) {}
    
    Ship() : x(0), y(0), length(0), isHorizontal(true), hits(0), isSunk(false) {}
};

#endif
