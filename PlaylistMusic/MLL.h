#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct elmPlaylist *adrPlaylist;
typedef struct elmLagu *adrLagu;


struct PlayLIst {

    int idPlayList;
    string nama;

};

struct Lagu {

    int idLagu;
    string judul;
    string artis;
    int durasi;

};

struct elmPlaylist {

    PlayLIst info;
    adrPlaylist next;
    adrPlaylist prev;
    adrLagu nextLagu;

};

struct elmLagu {

    Lagu info;
    adrLagu next;
    adrLagu prev;

};

struct ListPlaylist {

    adrPlaylist first;
    adrPlaylist last;

};

void createListPlaylist(ListPlaylist &L);
bool isEmptyPlaylist(ListPlaylist L);
bool isEmptyLagu(adrPlaylist p);
adrPlaylist createElemenPlaylist(int idPlaylist, string nama);
adrLagu createElemenLagu(int idLagu, string judul, string artis, int durasi);
void addPlaylist(ListPlaylist &L, adrPlaylist p);
void addLagu(adrPlaylist &p, adrLagu q);
adrPlaylist searchPlaylist(ListPlaylist &L, string nama);
adrLagu searhLagu(adrPlaylist &p, string judul);
void displayList(ListPlaylist L);

#endif // MLL_H_INCLUDED
