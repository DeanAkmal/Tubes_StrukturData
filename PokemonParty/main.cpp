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
        cout << "\n===== POKEMON PARTY =====" << endl;
        cout << "1. Tambah Player" << endl;
        cout << "2. Tambah Pokemon" << endl;
        cout << "3. Cari Player" << endl;
        cout << "4. Cari Pokemon" << endl;
        cout << "5. Tampilkan Semua Data" << endl;
        cout << "6. Hapus Pokemon" << endl;
        cout << "7. Hapus Player" << endl;
        cout << "8. Tampilkan Daftar Player" << endl;
        cout << "9. Tampilkan Pokemon Milik Player" << endl;
        cout << "10. Trade Pokemon" << endl;
        cout << "11. Urutkan Pokemon (Level Tertinggi)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        if (!getline(cin, pilihan)) {
            break; // berhenti jika input habis
        }

        if (pilihan == "1") {
            string nama, rank;
            cout << "Nama player : ";
            getline(cin, nama);
            cout << "Rank        : ";
            getline(cin, rank);

            if (nama == "" || rank == "") {
                cout << "Nama dan rank tidak boleh kosong." << endl;
            } else if (searchPlayer(L, nama) != NULL) {
                cout << "Player sudah ada!" << endl;
            } else {
                addPlayer(L, createPlayer(nama, rank));
                cout << "Player berhasil ditambahkan." << endl;
            }
        } else if (pilihan == "2" || pilihan == "4" || pilihan == "6" ||
                   pilihan == "7" || pilihan == "9" || pilihan == "11") {
            string namaPlayer;
            cout << "Nama player : ";
            getline(cin, namaPlayer);
            adrPlayer p = searchPlayer(L, namaPlayer);

            if (p == NULL) {
                cout << "Player tidak ditemukan." << endl;
            } else if (pilihan == "2") {
                if (countPokemon(p) >= 6) {
                    cout << "Party sudah penuh (maksimal 6)." << endl;
                } else {
                    string nama, tipe;
                    int level = 0;
                    cout << "Nama pokemon : ";
                    getline(cin, nama);
                    cout << "Tipe         : ";
                    getline(cin, tipe);
                    cout << "Level        : ";
                    cin >> level;
                    cin.clear();
                    cin.ignore(1000, '\n');

                    if (nama == "" || tipe == "") {
                        cout << "Nama dan tipe tidak boleh kosong." << endl;
                    } else if (level < 1 || level > 100) {
                        cout << "Level harus angka 1-100." << endl;
                    } else if (searchPokemon(p, nama) != NULL) {
                        cout << "Pokemon sudah ada di party!" << endl;
                    } else {
                        addPokemon(p, createPokemon(nama, tipe, level));
                        cout << "Pokemon berhasil ditambahkan." << endl;
                    }
                }
            } else if (pilihan == "4") {
                string nama;
                cout << "Nama pokemon : ";
                getline(cin, nama);
                adrPokemon q = searchPokemon(p, nama);
                if (q == NULL) {
                    cout << "Pokemon tidak ditemukan." << endl;
                } else {
                    cout << "Ditemukan: " << q->info.nama << " | "
                         << q->info.tipe << " | Lv." << q->info.level << endl;
                }
            } else if (pilihan == "6") {
                string nama;
                cout << "Nama pokemon : ";
                getline(cin, nama);
                if (searchPokemon(p, nama) == NULL) {
                    cout << "Pokemon tidak ada di party." << endl;
                } else {
                    deletePokemon(p, nama);
                    cout << "Pokemon dihapus." << endl;
                }
            } else if (pilihan == "7") {
                deletePlayer(L, namaPlayer);
                cout << "Player dihapus." << endl;
            } else if (pilihan == "9") {
                printPokemon(p);
            } else {
                sortPokemonByLevel(p);
                printPokemon(p);
            }
        } else if (pilihan == "3") {
            string nama;
            cout << "Nama player : ";
            getline(cin, nama);
            adrPlayer p = searchPlayer(L, nama);

            if (p == NULL) {
                cout << "Player tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan: " << p->info.nama
                     << " (Rank: " << p->info.rank << ")" << endl;
            }
        } else if (pilihan == "5") {
            printAll(L);
        } else if (pilihan == "8") {
            printPlayer(L);
            cout << "Total: " << countPlayer(L) << " player" << endl;
        } else if (pilihan == "10") {
            string player1, player2, poke1, poke2;
            cout << "Nama player 1    : ";
            getline(cin, player1);
            cout << "Pokemon player 1 : ";
            getline(cin, poke1);
            cout << "Nama player 2    : ";
            getline(cin, player2);
            cout << "Pokemon player 2 : ";
            getline(cin, poke2);
            tradePokemon(searchPlayer(L, player1), poke1,
                         searchPlayer(L, player2), poke2);
        } else if (pilihan != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    cout << "Program selesai." << endl;
    return 0;
}
