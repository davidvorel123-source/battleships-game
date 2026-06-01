#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

const int VELIKOST_POLE = 10;
const int POCET_LODI = 5;

// Struktura pro lod
struct Lod {
    int x, y;
    int delka;
    bool horizontalni;
    int zasahy;
    bool potopena;
};

// Struktura pro hrace
struct Hrac {
    string jmeno;
    char mojePole[VELIKOST_POLE][VELIKOST_POLE];
    char strelyPole[VELIKOST_POLE][VELIKOST_POLE];
    Lod lode[POCET_LODI];
    bool pocitac;
};

// --- Oddělené funkce (dle zadani) ---

void inicializaceHrace(Hrac& hrac, string jmeno, bool jePocitac) {
    hrac.jmeno = jmeno;
    hrac.pocitac = jePocitac;
    for(int i = 0; i < VELIKOST_POLE; i++) {
        for(int j = 0; j < VELIKOST_POLE; j++) {
            hrac.mojePole[i][j] = '~'; // voda
            hrac.strelyPole[i][j] = '~';
        }
    }
}

// Pomocna funkce pro nahodne umisteni lodi
void umistiLodeNahodne(Hrac& hrac) {
    int delkyLodi[POCET_LODI] = {5, 4, 3, 3, 2};
    for(int i = 0; i < POCET_LODI; i++) {
        hrac.lode[i].delka = delkyLodi[i];
        hrac.lode[i].zasahy = 0;
        hrac.lode[i].potopena = false;
        
        bool umisteno = false;
        while(!umisteno) {
            int x = rand() % VELIKOST_POLE;
            int y = rand() % VELIKOST_POLE;
            bool horizontalni = (rand() % 2 == 0);
            
            // kontrola, jestli nevycniva z pole
            if(horizontalni && x + delkyLodi[i] > VELIKOST_POLE) continue;
            if(!horizontalni && y + delkyLodi[i] > VELIKOST_POLE) continue;
            
            // kontrola prekryvani s jinou lodi
            bool kolize = false;
            for(int j = 0; j < delkyLodi[i]; j++) {
                if(horizontalni) {
                    if(hrac.mojePole[y][x + j] != '~') kolize = true;
                } else {
                    if(hrac.mojePole[y + j][x] != '~') kolize = true;
                }
            }
            if(kolize) continue;
            
            // zapis lodi do pole znakem 'L'
            for(int j = 0; j < delkyLodi[i]; j++) {
                if(horizontalni) {
                    hrac.mojePole[y][x + j] = 'L';
                } else {
                    hrac.mojePole[y + j][x] = 'L';
                }
            }
            
            hrac.lode[i].x = x;
            hrac.lode[i].y = y;
            hrac.lode[i].horizontalni = horizontalni;
            umisteno = true;
        }
    }
}

void inicializaceHry(Hrac& hrac1, Hrac& hrac2) {
    cout << "=== HRA LODE ===\n";
    cout << "1 - Hrac vs Hrac\n";
    cout << "2 - Hrac vs Pocitac\n";
    cout << "Vyber rezim: ";
    int volba;
    cin >> volba;
    
    string jmeno1, jmeno2;
    cout << "Zadej jmeno Hraca 1: ";
    cin >> jmeno1;
    inicializaceHrace(hrac1, jmeno1, false);
    umistiLodeNahodne(hrac1);
    
    if(volba == 1) {
        cout << "Zadej jmeno Hraca 2: ";
        cin >> jmeno2;
        inicializaceHrace(hrac2, jmeno2, false);
    } else {
        inicializaceHrace(hrac2, "Pocitac", true);
    }
    umistiLodeNahodne(hrac2);
}

void vykresliPoloHrace(const Hrac& hrac) {
    cout << "\nTah hrace: " << hrac.jmeno << "\n";
    cout << "    Moje lode                       Moje strely\n";
    cout << "  0 1 2 3 4 5 6 7 8 9             0 1 2 3 4 5 6 7 8 9\n";
    for(int i = 0; i < VELIKOST_POLE; i++) {
        cout << (char)('A' + i) << " ";
        // vykresleni vlastniho pole
        for(int j = 0; j < VELIKOST_POLE; j++) {
            cout << hrac.mojePole[i][j] << " ";
        }
        cout << "          " << (char)('A' + i) << " ";
        // vykresleni pole strel
        for(int j = 0; j < VELIKOST_POLE; j++) {
            cout << hrac.strelyPole[i][j] << " ";
        }
        cout << "\n";
    }
}

// Zpracovani tahu pomoci predavani reference na oba hrace
bool zpracujTah(Hrac& utocnik, Hrac& obrance) {
    int x, y;
    
    if(utocnik.pocitac) {
        // Jednoduchy nahodny tah pocitace
        do {
            x = rand() % VELIKOST_POLE;
            y = rand() % VELIKOST_POLE;
        } while(utocnik.strelyPole[y][x] != '~');
        cout << "\nPocitac strili na " << (char)('A' + y) << x << "...\n";
    } else {
        bool platne = false;
        while(!platne) {
            cout << "Zadej souradnice pro strelbu (napr. A5): ";
            string vstup;
            cin >> vstup;
            
            if(vstup.length() >= 2) {
                char radek = vstup[0];
                if(radek >= 'a' && radek <= 'z') radek = radek - 32; // prevod na velke pismeno
                
                y = radek - 'A';
                x = vstup[1] - '0';
                
                // kontrola, jestli je to cislo 10
                if(vstup.length() == 3 && vstup[1] == '1' && vstup[2] == '0') {
                    x = 10; // coz bude mimo pole, osetri to dalsi if
                }
                
                if(y >= 0 && y < VELIKOST_POLE && x >= 0 && x < VELIKOST_POLE) {
                    if(utocnik.strelyPole[y][x] == '~') {
                        platne = true;
                    } else {
                        cout << "Tam uz jsi strilel!\n";
                    }
                } else {
                    cout << "Mimo hraci pole!\n";
                }
            } else {
                cout << "Spatny format zadani.\n";
            }
        }
    }
    
    // Vyhodnoceni strely
    if(obrance.mojePole[y][x] == 'L') {
        cout << "ZASAH!\n";
        obrance.mojePole[y][x] = 'X'; // X jako zasah
        utocnik.strelyPole[y][x] = 'X';
        
        // Zjisteni potopeni cele lodi
        for(int i = 0; i < POCET_LODI; i++) {
            Lod& l = obrance.lode[i];
            if(!l.potopena) {
                if(l.horizontalni && y == l.y && x >= l.x && x < l.x + l.delka) {
                    l.zasahy++;
                    if(l.zasahy == l.delka) {
                        l.potopena = true;
                        cout << ">> Potopil jsi celou lod! (delka " << l.delka << ") <<\n";
                    }
                } else if(!l.horizontalni && x == l.x && y >= l.y && y < l.y + l.delka) {
                    l.zasahy++;
                    if(l.zasahy == l.delka) {
                        l.potopena = true;
                        cout << ">> Potopil jsi celou lod! (delka " << l.delka << ") <<\n";
                    }
                }
            }
        }
        return true;
    } else {
        cout << "VODA!\n";
        obrance.mojePole[y][x] = 'O'; // O jako vedle
        utocnik.strelyPole[y][x] = 'O';
        return false;
    }
}

// Kontrola konce hry
bool kontrolaKonceHry(const Hrac& obrance) {
    for(int i = 0; i < POCET_LODI; i++) {
        if(!obrance.lode[i].potopena) {
            return false;
        }
    }
    return true; // Vsechny lode obrance potopeny
}

void smazObrazovku() {
    // Jednoduche smazani obrazovky
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    srand((unsigned int)time(NULL)); // inicializace nahodnych cisel
    
    Hrac hrac1, hrac2;
    inicializaceHry(hrac1, hrac2);
    
    Hrac* hraje = &hrac1;
    Hrac* ceka = &hrac2;
    
    bool konec = false;
    while(!konec) {
        if(!hraje->pocitac) {
            cout << "\nPredej klavesnici a stiskni Enter pro zacatek tahu...";
            cin.ignore(10000, '\n'); // vycisteni bufferu
            cin.get();
            smazObrazovku();
            
            vykresliPoloHrace(*hraje);
        }
        
        zpracujTah(*hraje, *ceka);
        
        if(!hraje->pocitac) {
            vykresliPoloHrace(*hraje);
        }
        
        if(kontrolaKonceHry(*ceka)) {
            cout << "\n================================\n";
            cout << "KONEC HRY! Vitez: " << hraje->jmeno << "\n";
            cout << "================================\n";
            konec = true;
        } else {
            // Vymena hracu pomoci ukazatelu
            Hrac* docasny = hraje;
            hraje = ceka;
            ceka = docasny;
        }
    }
    
    // Zastaveni pred ukoncenim programu
    cout << "Stiskni cokoliv pro ukonceni programu.";
    cin.ignore(10000, '\n');
    cin.get();
    
    return 0;
}
