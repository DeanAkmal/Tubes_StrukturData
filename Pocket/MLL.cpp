#include <iostream>
#include "MLL.h"
using namespace std;

void createListPlayer(ListPlayer &L) {
    L.first = NULL;
    L.last = NULL;
}

void createListPokemon(ListPokemon &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmptyPlayer(ListPlayer L) {
    return L.first == NULL;
}

bool isEmptyPokemon(ListPokemon L) {
    return L.first == NULL;
}

int countPlayer(ListPlayer L) {
    int jumlahPlayer = 0;
    adrPlayer p = L.first;
    while(p != NULL) {
        jumlahPlayer++;
        p = p->next;
    }
    return jumlahPlayer;
}

int countPokemon(adrPlayer p) {
    int jumlahPokemon = 0;
    if(p != NULL) {
        adrPokemon q = p->party.first;
        while(q != NULL) {
            jumlahPokemon++;
            q = q->next;
        }
    }
    return jumlahPokemon;
}

adrPlayer createPlayer(string nama, string rank) {
    adrPlayer p = new elmPlayer;
    p->info.nama = nama;
    p->info.rank = rank;
    createListPokemon(p->party);
    p->next = NULL;
    p->prev = NULL;
    return p;
}

adrPokemon createPokemon(string nama, string tipe, int level) {
    adrPokemon q = new elmPokemon;
    q->info.nama = nama;
    q->info.tipe = tipe;
    q->info.level = level;
    q->next = NULL;
    q->prev = NULL;
    return q;
}

// insert last Player
void addPlayer(ListPlayer &L, adrPlayer p) {
    if (isEmptyPlayer(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

// insert last Pokemon ke party milik Player p
void addPokemon(adrPlayer p, adrPokemon q) {
    if(p != NULL && q != NULL) {
        if(isEmptyPokemon(p->party)) {
            p->party.first = q;
            p->party.last = q;
        } else {
            q->prev = p->party.last;
            p->party.last->next = q;
            p->party.last = q;
        }
    }
}

adrPlayer searchPlayer(ListPlayer L, string nama) {
    adrPlayer p = L.first;
    while (p != NULL) {
        if (p->info.nama == nama) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

adrPokemon searchPokemon(adrPlayer p, string nama) {
    adrPokemon q = p->party.first;
    while (q != NULL) {
        if (q->info.nama == nama) {
            return q;
        }
        q = q->next;
    }
    return NULL;
}

void deletePokemon(adrPlayer p, string nama) {
    adrPokemon q = searchPokemon(p, nama);
    if (q != NULL) {
        if (q->prev != NULL) {
            q->prev->next = q->next;
        } else {
            p->party.first = q->next;
        }

        if (q->next != NULL) {
            q->next->prev = q->prev;
        } else {
            p->party.last = q->prev;
        }
        q->next = NULL;
        q->prev = NULL;
    }
}

void deleteAllPokemon(adrPlayer p) {
    while (p->party.first != NULL) {
        deletePokemon(p, p->party.first->info.nama);
    }
}

void deletePlayer(ListPlayer &L, string nama) {
    adrPlayer p = searchPlayer(L, nama);
    if (p != NULL) {
        deleteAllPokemon(p);
        if (p->prev != NULL) {
            p->prev->next = p->next;
        } else {
            L.first = p->next;
        }
        if (p->next != NULL) {
            p->next->prev = p->prev;
        } else {
            L.last = p->prev;
        }
        p->next = NULL;
        p->prev = NULL;
    }
}

void deleteAllPlayer(ListPlayer &L) {
    while (L.first != NULL) {
        deletePlayer(L, L.first->info.nama);
    }
}

void printPlayer(ListPlayer L) {
    if(isEmptyPlayer(L)) {
        cout << "[!] Data Player Masih Kosong!" << endl;
    }
    adrPlayer p = L.first;
    while(p != NULL) {
        cout << "Player: " << p->info.nama << " (Rank: " << p->info.rank << ")" << endl;
        p = p->next;
    }
}

void printPokemon(adrPlayer p) {
    if(p == NULL) {
        cout << "[!} Player Tidak Ditemukan!" << endl;
    } else {
        if(isEmptyPokemon(p->party)) {
            cout << "[!] Party Player (" << p->info.nama  << ") Kosong!" << endl;
        } else {
            adrPokemon q = p->party.first;
            while(q != NULL) {
                cout << " - " << q->info.nama << " | " << q->info.tipe << " | Lvl. " << q->info.level << endl;
                q = q->next;
            }
        }
    }
}

void printAll(ListPlayer L) {
    if(isEmptyPlayer(L)) {
        cout << "[!] Data Masih Kosong." << endl;
    }
    adrPlayer p = L.first;
    while(p != NULL) {
        cout << "Player: " << p->info.nama << " (Rank: " << p->info.rank << ")" << endl;
        printPokemon(p);
        p = p->next;
    }
}

void tradePokemon(adrPlayer p1, string nama1, adrPlayer p2, string nama2) {
    if (p1 == NULL || p2 == NULL) {
        cout << "[!] Player tidak ditemukan." << endl;
    } else if (p1 == p2) {
        cout << "[!} Trade Harus Antara Dua Player Berbeda." << endl;
    } else {
        adrPokemon q1 = searchPokemon(p1, nama1);
        adrPokemon q2 = searchPokemon(p2, nama2);

        if (q1 == NULL || q2 == NULL) {
            cout << "[!] Pokemon Tidak Ditemukan." << endl;
        } else if (nama1 != nama2 && (searchPokemon(p1, nama2) != NULL ||
                                      searchPokemon(p2, nama1) != NULL)) {
            cout << "[!] Trade Gagal, Akan Ada Pokemon Kembar di Party." << endl;
        } else {
            infotypePokemon temp = q1->info;
            q1->info = q2->info;
            q2->info = temp;
            cout << "[!] Trade Berhasil." << endl;
        }
    }
}

void sortPokemonByLevel(adrPlayer p) {
    if (p != NULL) {
        adrPokemon i = p->party.first;
        while (i != NULL) {
            adrPokemon maks = i;
            adrPokemon j = i->next;
            while (j != NULL) {
                if (j->info.level > maks->info.level) {
                    maks = j;
                }
                j = j->next;
            }

            infotypePokemon temp = i->info;
            i->info = maks->info;
            maks->info = temp;

            i = i->next;
        }
    }
}

void updatePlayer(ListPlayer L, string nama, string namaBaru, string rankBaru) {
    adrPlayer p = searchPlayer(L, nama);
    if (p == NULL) {
        cout << "Player " << nama << " tidak ditemukan" << endl;
        return;
    }
    p->info.nama = namaBaru;
    p->info.rank = rankBaru;
}

void updatePokemon(adrPlayer p, string nama, string namaBaru, string tipeBaru, int levelBaru) {
    if (p == NULL) {
        cout << "Player tidak ditemukan" << endl;
        return;
    }
    adrPokemon q = searchPokemon(p, nama);
    if (q == NULL) {
        cout << "Pokemon " << nama << " tidak ditemukan" << endl;
        return;
    }
    q->info.nama = namaBaru;
    q->info.tipe = tipeBaru;
    q->info.level = levelBaru;
}



