#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
#include <string>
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
    infotypePlayer info;
    ListPokemon party;
    adrPlayer next;
    adrPlayer prev;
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

struct ListPokemon {
    adrPokemon first;
    adrPokemon last;
};

void createListPlayer(ListPlayer &L);
void createListPokemon(ListPokemon &L);
bool isEmptyPlayer(ListPlayer L);
bool isEmptyPokemon(ListPokemon L);
int countPlayer(ListPlayer L);
int countPokemon(adrPlayer p);
adrPlayer createPlayer(string nama, string rank);
adrPokemon createPokemon(string nama, string tipe, int level);
void addPlayer(ListPlayer &L, adrPlayer p);
void addPokemon(adrPlayer p, adrPokemon q);
adrPlayer searchPlayer(ListPlayer L, string nama);
adrPokemon searchPokemon(adrPlayer p, string nama);
// Masih kurang delete
void deletePokemon(adrPlayer p, string nama);
void deleteAllPokemon(adrPlayer p);
void deletePlayer(ListPlayer &L, string nama);
void deleteAllPlayer(ListPlayer &L);

// Print kurang detail
void printPlayer(ListPlayer L);
void printPokemon(adrPlayer p);
void printAll(ListPlayer L);

#endif // MLL_H_INCLUDED
