#include "mll.h"

int main() {
    ListPlayer L;
    createListPlayer(L);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n===== POKEMON PARTY =====" << endl;
        cout << "1. Tambah Player" << endl;
        cout << "2. Tambah Pokemon ke Player" << endl;
        cout << "3. Cari Player" << endl;
        cout << "4. Cari Pokemon" << endl;
        cout << "5. Tampilkan semua data" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            string nama, rank;
            cout << "Nama player : ";
            getline(cin, nama);
            cout << "Rank        : ";
            getline(cin, rank);

            if (searchPlayer(L, nama) != NULL) {
                cout << "Player sudah ada!" << endl;
            } else {
                addPlayer(L, createElemenPlayer(nama, rank));
                cout << "Player berhasil ditambahkan." << endl;
            }

        } else if (pilihan == 2) {
            string namaPlayer, nama, tipe;
            int level;
            cout << "Nama player tujuan : ";
            getline(cin, namaPlayer);
            adrPlayer p = searchPlayer(L, namaPlayer);

            if (p == NULL) {
                cout << "Player tidak ditemukan!" << endl;
            } else {
                cout << "Nama pokemon : ";
                getline(cin, nama);
                cout << "Tipe         : ";
                getline(cin, tipe);
                cout << "Level        : ";
                cin >> level;
                cin.ignore();

                addPokemon(p, createElemenPokemon(nama, tipe, level));
                cout << "Pokemon berhasil ditambahkan ke party." << endl;
            }

        } else if (pilihan == 3) {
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

        } else if (pilihan == 4) {
            string namaPlayer, nama;
            cout << "Nama player  : ";
            getline(cin, namaPlayer);
            adrPlayer p = searchPlayer(L, namaPlayer);

            if (p == NULL) {
                cout << "Player tidak ditemukan." << endl;
            } else {
                cout << "Nama pokemon : ";
                getline(cin, nama);
                adrPokemon q = searchPokemon(p, nama);

                if (q == NULL) {
                    cout << "Pokemon tidak ada di party." << endl;
                } else {
                    cout << "Ditemukan: " << q->info.nama << " | "
                         << q->info.tipe << " | Lv." << q->info.level << endl;
                }
            }

        } else if (pilihan == 5) {
            if (isEmptyPlayer(L)) {
                cout << "Data masih kosong." << endl;
            } else {
                displayList(L);
            }

        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    cout << "Program selesai." << endl;
    return 0;
}
