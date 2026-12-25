#include "MLL.h"

int main() {
    ListPlayer L;
    createListPlayer(L);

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
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        getline(cin, pilihan);

        if (pilihan == "1") {
            string nama, rank;
            cout << "Nama player : ";
            getline(cin, nama);
            cout << "Rank        : ";
            getline(cin, rank);

            if (searchPlayer(L, nama) != NULL) {
                cout << "Player sudah ada!" << endl;
            } else {
                addPlayer(L, createPlayer(nama, rank));
                cout << "Player berhasil ditambahkan." << endl;
            }
        } else if (pilihan == "2") {
            string namaPlayer;
            cout << "Nama player : ";
            getline(cin, namaPlayer);
            adrPlayer p = searchPlayer(L, namaPlayer);

            if (p == NULL) {
                cout << "Player tidak ditemukan." << endl;
            } else if (countPokemon(p) >= 6) {
                cout << "Party sudah penuh (maksimal 6)." << endl;
            } else {
                string nama, tipe;
                int level;
                cout << "Nama pokemon : ";
                getline(cin, nama);
                cout << "Tipe         : ";
                getline(cin, tipe);
                cout << "Level        : ";
                cin >> level;
                cin.clear();
                cin.ignore(1000, '\n');

                if (level < 1 || level > 100) {
                    cout << "Level harus angka 1-100." << endl;
                } else if (searchPokemon(p, nama) != NULL) {
                    cout << "Pokemon sudah ada di party!" << endl;
                } else {
                    addPokemon(p, createPokemon(nama, tipe, level));
                    cout << "Pokemon berhasil ditambahkan." << endl;
                }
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
        } else if (pilihan == "4") {
            string namaPlayer, nama;
            cout << "Nama player  : ";
            getline(cin, namaPlayer);
            cout << "Nama pokemon : ";
            getline(cin, nama);
            adrPokemon q = searchPokemon(searchPlayer(L, namaPlayer), nama);

            if (q == NULL) {
                cout << "Player atau Pokemon tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan: " << q->info.nama << " | "
                     << q->info.tipe << " | Lv." << q->info.level << endl;
            }
        } else if (pilihan == "5") {
            printAll(L);
        } else if (pilihan == "6" || pilihan == "7" || pilihan == "9") {
            string namaPlayer;
            cout << "Nama player : ";
            getline(cin, namaPlayer);
            adrPlayer p = searchPlayer(L, namaPlayer);

            if (p == NULL) {
                cout << "Player tidak ditemukan." << endl;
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
            } else {
                printPokemon(p);
            }
        } else if (pilihan == "8") {
            printPlayer(L);
            cout << "Total: " << countPlayer(L) << " player" << endl;
        } else if (pilihan != "0") {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    cout << "Program selesai." << endl;
    return 0;
}
