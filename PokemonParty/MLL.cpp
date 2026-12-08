#include "mll.h"

void createListPlayer(ListPlayer &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmptyPlayer(ListPlayer L) {
    return L.first == NULL;
}

bool isEmptyPokemon(adrPlayer p) {
    return p->nextPokemon == NULL;
}

adrPlayer createElemenPlayer(string nama, string rank) {
    adrPlayer p = new elmPlayer;
    p->info.nama = nama;
    p->info.rank = rank;
    p->nextPokemon = NULL;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

adrPokemon createElemenPokemon(string nama, string tipe, int level) {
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
void addPokemon(adrPlayer &p, adrPokemon q) {
    if (isEmptyPokemon(p)) {
        p->nextPokemon = q;
    } else {
        adrPokemon t = p->nextPokemon;
        while (t->next != NULL) {
            t = t->next;
        }
        t->next = q;
        q->prev = t;
    }
}

adrPlayer searchPlayer(ListPlayer L, string nama) {
    adrPlayer p = L.first;
    while (p != NULL) {
        if (p->info.nama == nama) return p;
        p = p->next;
    }
    return NULL;
}

adrPokemon searchPokemon(adrPlayer p, string nama) {
    adrPokemon q = p->nextPokemon;
    while (q != NULL) {
        if (q->info.nama == nama) return q;
        q = q->next;
    }
    return NULL;
}

void displayList(ListPlayer L) {
    adrPlayer p = L.first;
    while (p != NULL) {
        cout << "Player: " << p->info.nama << " (Rank: " << p->info.rank << ")" << endl;
        adrPokemon q = p->nextPokemon;
        if (q == NULL) cout << "  (party kosong)" << endl;
        while (q != NULL) {
            cout << "  - " << q->info.nama << " | " << q->info.tipe
                 << " | Lv." << q->info.level << endl;
            q = q->next;
        }
        p = p->next;
    }
}
