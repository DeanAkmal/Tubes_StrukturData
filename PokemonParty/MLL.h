#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct elmPlayer *adrPlayer;
typedef struct elmPokemon *adrPokemon;

struct infotypePlayer {
    string nama;
    string rank;
};

struct infotypePokemon {
    string nama;
    string tipe;
    int level;
};


struct elmPlayer {
    adrPlayer prev;
    infotypePlayer info;
    adrPokemon nextPokemon;
    adrPlayer next;
};

struct elmPokemon {
    infotypePokemon info;
    adrPokemon next;
    adrPokemon prev;
};

struct ListPlayer {
    adrPlayer first;
    adrPlayer last;
};

void createListPlayer(ListPlayer &L);
bool isEmptyPlayer(ListPlayer L);
bool isEmptyPokemon(adrPlayer p);
adrPlayer createElemenPlayer(string nama, string rank);
adrPokemon createElemenPokemon(string nama, string tipe, int level);
void addPlayer(ListPlayer &L, adrPlayer p);
void addPokemon(adrPlayer &p, adrPokemon q);
adrPlayer searchPlayer(ListPlayer L, string nama);
adrPokemon searchPokemon(adrPlayer p, string nama);
void displayList(ListPlayer L);

#endif // MLL_H_INCLUDED
