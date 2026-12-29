#include <iostream>
#include "MLL.h"
using namespace std;


void dataPlayer(ListPlayer &L) {
    adrPlayer ash = createPlayer("Ash", "Gold");
    adrPlayer misty = createPlayer("Misty", "Silver");
    adrPlayer brock = createPlayer("Brock", "Bronze");

    addPlayer(L, ash);
    addPlayer(L, misty);
    addPlayer(L, brock);

    addPokemon(ash, createPokemon("Pikachu", "Electric", 25));
    addPokemon(ash, createPokemon("Charizard", "Fire", 60));
    addPokemon(ash, createPokemon("Bulbasaur", "Grass", 18));
    addPokemon(ash, createPokemon("Snorlax", "Normal", 45));

    addPokemon(misty, createPokemon("Staryu", "Water", 20));
    addPokemon(misty, createPokemon("Gyarados", "Water", 55));
    addPokemon(misty, createPokemon("Psyduck", "Water", 30));

    addPokemon(brock, createPokemon("Onix", "Rock", 35));
    addPokemon(brock, createPokemon("Geodude", "Rock", 15));
    addPokemon(brock, createPokemon("Vulpix", "Fire", 40));
}

int main() {
    ListPlayer L;
    createListPlayer(L);
    dataPlayer(L);

    string pilihan;
    while (pilihan != "0") {
        cout << "=====================================================" << endl;
        cout << "                                                     " << endl;
        cout << "       _____   ____   _____ _  ________ _______      " << endl;
        cout << "      |  __ \\ / __ \\ / ____| |/ /  ____|__   __|     " << endl;
        cout << "      | |__) | |  | | |    | ' /| |__     | |        " << endl;
        cout << "      |  ___/| |  | | |    |  < |  __|    | |        " << endl;
        cout << "      | |    | |__| | |____| . \\| |____   | |        " << endl;
        cout << "      |_|     \\____/ \\_____|_|\\_\\______|  |_|        " << endl;
        cout << "                                                     " << endl;
        cout << "                                                     " << endl;
        cout << "                POKEMON PARTY MANAGER             " << endl;
        cout << "                                                   " << endl;
        cout << "=====================================================" << endl;
        cout << "[1] Tambah Player" << endl;
        cout << "[2] Tambah Pokemon" << endl;
        cout << "[3] Cari Player" << endl;
        cout << "[4] Cari Pokemon" << endl;
        cout << "[5] Tampilkan Semua Data" << endl;
        cout << "[6] Hapus Pokemon" << endl;
        cout << "[7] Hapus Player" << endl;
        cout << "[8] Tampilkan Daftar Player" << endl;
        cout << "[9] Tampilkan Pokemon Milik Player" << endl;
        cout << "[10] Trade Pokemon" << endl;
        cout << "[11] Urutkan Pokemon (Level Tertinggi)" << endl;
        cout << "[12] Update Player" << endl;
        cout << "[13] Update Pokemon" << endl;
        cout << "[0] Keluar" << endl;
        cout << "-> Pilihan [0-13]: ";
        if (!getline(cin, pilihan)) {
            break;
        }

        if (pilihan == "1") {
            string nama, rank;
            cout << "-> Nama Player : ";
            getline(cin, nama);
            cout << "-> Rank        : ";
            getline(cin, rank);

            if (nama == "" || rank == "") {
                cout << "[!] Nama dan Rank Tidak Boleh Kosong." << endl;
            } else if (searchPlayer(L, nama) != NULL) {
                cout << "[!] Player Sudah Ada!" << endl;
            } else {
                addPlayer(L, createPlayer(nama, rank));
                cout << "[!] Player berhasil Ditambahkan." << endl;
            }
        } else if (pilihan == "2" || pilihan == "4" || pilihan == "6" ||
                   pilihan == "7" || pilihan == "9" || pilihan == "11" ||
                   pilihan == "12" || pilihan == "13") {
            string namaPlayer;
            cout << "-> Nama Player : ";
            getline(cin, namaPlayer);
            adrPlayer p = searchPlayer(L, namaPlayer);

            if (p == NULL) {
                cout << "[!] Player Tidak Ditemukan." << endl;
            } else if (pilihan == "2") {
                if (countPokemon(p) >= 6) {
                    cout << "[!] Party Sudah Penuh (Maksimal 6)." << endl;
                } else {
                    string nama, tipe;
                    int level = 0;
                    cout << "-> Nama Pokemon : ";
                    getline(cin, nama);
                    cout << "-> Tipe         : ";
                    getline(cin, tipe);
                    cout << "-> Level        : ";
                    cin >> level;
                    cin.clear();
                    cin.ignore(1000, '\n');

                    if (nama == "" || tipe == "") {
                        cout << "[!] Nama dan Tipe Tidak Boleh Kosong." << endl;
                    } else if (level < 1 || level > 100) {
                        cout << "[!] Level Harus Angka 1-100." << endl;
                    } else if (searchPokemon(p, nama) != NULL) {
                        cout << "[!] Pokemon Sudah Ada di Party!" << endl;
                    } else {
                        addPokemon(p, createPokemon(nama, tipe, level));
                        cout << "[!] Pokemon Berhasil Ditambahkan." << endl;
                    }
                }
            } else if (pilihan == "4") {
                string nama;
                cout << "-> Nama Pokemon : ";
                getline(cin, nama);
                adrPokemon q = searchPokemon(p, nama);
                if (q == NULL) {
                    cout << "[!] Pokemon Tidak Ditemukan." << endl;
                } else {
                    cout << "[!] Pokemon Ditemukan: " << q->info.nama << " | "
                         << q->info.tipe << " | Lv." << q->info.level << endl;
                }
            } else if (pilihan == "6") {
                string nama;
                cout << "-> Nama Pokemon : ";
                getline(cin, nama);
                if (searchPokemon(p, nama) == NULL) {
                    cout << "[!] Pokemon Tidak Ada di Party." << endl;
                } else {
                    deletePokemon(p, nama);
                    cout << "[!] Pokemon Dihapus." << endl;
                }
            } else if (pilihan == "7") {
                deletePlayer(L, namaPlayer);
                cout << "[!] Player Dihapus." << endl;
            } else if (pilihan == "9") {
                printPokemon(p);
            } else if (pilihan == "12") {
                string namaBaru, rankBaru;
                cout << "-> Nama Baru : ";
                getline(cin, namaBaru);
                cout << "-> Rank Baru : ";
                getline(cin, rankBaru);
                adrPlayer lain = searchPlayer(L, namaBaru);

                if (namaBaru == "" || rankBaru == "") {
                    cout << "[!] Nama dan Rank Tidak Boleh Kosong." << endl;
                } else if (lain != NULL && lain != p) {
                    cout << "[!] Nama Player Sudah Dipakai!" << endl;
                } else {
                    updatePlayer(L, namaPlayer, namaBaru, rankBaru);
                    cout << "[!] Player Berhasil Diupdate." << endl;
                }
            } else if (pilihan == "13") {
                string nama;
                cout << "-> Nama Pokemon : ";
                getline(cin, nama);
                adrPokemon q = searchPokemon(p, nama);

                if (q == NULL) {
                    cout << "[!] Pokemon Tidak Ditemukan." << endl;
                } else {
                    string namaBaru, tipeBaru;
                    int levelBaru = 0;
                    cout << "-> Nama Baru  : ";
                    getline(cin, namaBaru);
                    cout << "-> Tipe Baru  : ";
                    getline(cin, tipeBaru);
                    cout << "-> Level Baru : ";
                    cin >> levelBaru;
                    cin.clear();
                    cin.ignore(1000, '\n');
                    adrPokemon lain = searchPokemon(p, namaBaru);

                    if (namaBaru == "" || tipeBaru == "") {
                        cout << "[!] Nama dan Tipe Tidak Boleh Kosong." << endl;
                    } else if (levelBaru < 1 || levelBaru > 100) {
                        cout << "[!] Level Harus Angka 1-100." << endl;
                    } else if (lain != NULL && lain != q) {
                        cout << "[!] Pokemon Sudah Ada di Party!" << endl;
                    } else {
                        updatePokemon(p, nama, namaBaru, tipeBaru, levelBaru);
                        cout << "[!] Pokemon Berhasil Diupdate." << endl;
                    }
                }
            } else {
                sortPokemonByLevel(p);
                printPokemon(p);
            }
        } else if (pilihan == "3") {
            string nama;
            cout << "-> Nama Player : ";
            getline(cin, nama);
            adrPlayer p = searchPlayer(L, nama);

            if (p == NULL) {
                cout << "[!] Player Tidak Ditemukan." << endl;
            } else {
                cout << "[!] Player Ditemukan: " << p->info.nama
                     << " (Rank: " << p->info.rank << ")" << endl;
            }
        } else if (pilihan == "5") {
            printAll(L);
        } else if (pilihan == "8") {
            printPlayer(L);
            cout << "[!] Total: " << countPlayer(L) << " player" << endl;
        } else if (pilihan == "10") {
            string player1, player2, poke1, poke2;
            cout << "-> Nama Player 1    : ";
            getline(cin, player1);
            cout << "-> Pokemon Player 1 : ";
            getline(cin, poke1);
            cout << "-> Nama Player 2    : ";
            getline(cin, player2);
            cout << "-> Pokemon Player 2 : ";
            getline(cin, poke2);
            tradePokemon(searchPlayer(L, player1), poke1,
                         searchPlayer(L, player2), poke2);
        } else if (pilihan != "0") {
            cout << "[!] Pilihan Tidak Valid." << endl;
        }
    }

    cout << "[!] Program Selesai." << endl;
    return 0;
}
