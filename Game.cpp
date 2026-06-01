#include "Game.h"
#include <iostream>
#include <limits>
#include <string>

Game::Game() : p1(nullptr), p2(nullptr), currentPlayer(nullptr), opponent(nullptr) {}

Game::~Game() {
    delete p1;
    delete p2;
}

void Game::clearScreen() const {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Game::waitForKey() const {
    std::cout << "Stisknete Enter pro pokracovani...";
    std::cin.get();
}

void Game::init() {
    clearScreen();
    std::cout << "=== LODE (BATTLESHIPS) ===\n";
    std::cout << "1. Hrac vs Hrac (Hot-seat)\n";
    std::cout << "2. Hrac vs Pocitac\n";
    std::cout << "Vyberte rezim (1/2): ";
    
    int choice;
    while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Neplatna volba, zadejte 1 nebo 2: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string name1, name2;
    std::cout << "Zadejte jmeno Hraca 1: ";
    std::getline(std::cin, name1);
    if(name1.empty()) name1 = "Hrac 1";
    p1 = new Player(name1);
    p1->placeShipsRandomly(); // Urychleni: automaticke rozmistenie lodi

    if (choice == 1) {
        std::cout << "Zadejte jmeno Hraca 2: ";
        std::getline(std::cin, name2);
        if(name2.empty()) name2 = "Hrac 2";
        p2 = new Player(name2);
    } else {
        p2 = new Player("Pocitac", true);
    }
    p2->placeShipsRandomly();

    currentPlayer = p1;
    opponent = p2;
}

bool Game::parseCoordinate(const std::string& input, int& x, int& y) const {
    if (input.length() < 2 || input.length() > 3) return false;
    
    char rowChar = toupper(input[0]);
    if (rowChar < 'A' || rowChar > 'J') return false;
    y = rowChar - 'A';

    try {
        x = std::stoi(input.substr(1));
    } catch (...) {
        return false;
    }
    
    if (x < 0 || x > 9) return false;

    return true;
}

void Game::getPlayerInput(int& x, int& y) const {
    std::string input;
    bool valid = false;
    while (!valid) {
        std::cout << "Zadejte souradnice (napr. A5, J9): ";
        std::getline(std::cin, input);
        if (parseCoordinate(input, x, y)) {
            if (currentPlayer->isValidShot(x, y)) {
                valid = true;
            } else {
                std::cout << "Na tyto souradnice jste jiz strileli, nebo jsou mimo!\n";
            }
        } else {
            std::cout << "Neplatny format! Zadejte pismeno A-J a cislo 0-9.\n";
        }
    }
}

void Game::play() {
    while (true) {
        if (!currentPlayer->getIsComputer()) {
            clearScreen();
            std::cout << "Hraje " << currentPlayer->getName() << ". Predejte pocitac a stisknete Enter.\n";
            waitForKey();
            
            clearScreen();
            currentPlayer->printBoards();
            
            int x, y;
            getPlayerInput(x, y);

            bool hit = opponent->receiveShot(x, y);
            currentPlayer->recordShot(x, y, hit);

            clearScreen();
            currentPlayer->printBoards();
            
            if (hit) {
                std::cout << "\nZASAH!\n";
            } else {
                std::cout << "\nMINUL!\n";
            }
            waitForKey();
        } else {
            int x, y;
            currentPlayer->getComputerShot(x, y);
            bool hit = opponent->receiveShot(x, y);
            currentPlayer->recordShot(x, y, hit);
            
            std::cout << "\nPocitac strilel na " << (char)('A' + y) << x;
            if (hit) {
                std::cout << " a ZASAHL vasi lod!\n";
            } else {
                std::cout << " a MINUL!\n";
            }
            waitForKey();
        }

        if (opponent->allShipsSunk()) {
            clearScreen();
            std::cout << "====================================\n";
            std::cout << "HRA SKONCILA!\n";
            std::cout << "Vitez: " << currentPlayer->getName() << "!\n";
            std::cout << "====================================\n";
            break;
        }

        std::swap(currentPlayer, opponent);
    }
}
