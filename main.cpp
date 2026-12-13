#include <iostream>
#include "filmstd.h"

using namespace std;

int main()
{
   ListStudio katalog;
    createList(katalog);

    int pilihan = -1;

    while (pilihan != 0) {
        cout << endl << "================ MENU KATALOG STUDIO & FILM ================" << endl;
        cout << "1. Tambah Studio (Parent)" << endl;
        cout << "2. Tambah Film ke Studio (Child)" << endl;
        cout << "3. Tampilkan Semua Studio (Parent)" << endl;
        cout << "4. Tampilkan Film pada Studio Tertentu (Child)" << endl;
        cout << "5. Cari Studio" << endl;
        cout << "6. Cari Film di Studio Tertentu" << endl;
        cout << "7. Hapus Film dari Studio" << endl;
        cout << "8. Hapus Studio beserta Filmnya" << endl;
        cout << "9. Tampilkan Seluruh Data MLL (Print All)" << endl;
        cout << "10. Statistik Studio (Jumlah Film & Rata-rata Rating)" << endl;
        cout << "11. Cari Film Berdasarkan Genre" << endl;
        cout << "0. Keluar" << endl;
        cout << "============================================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            string nama, asal;
            int tahun;
            cout << "Nama Studio   : ";
            cin >> nama;
            cout << "Negara Asal   : ";
            cin >> asal;
            cout << "Tahun Berdiri : ";
            cin >> tahun;
            insertParent(katalog, createParent(nama, asal, tahun));
            cout << "[OK] Studio berhasil ditambahkan." << endl;

        } else if (pilihan == 2) {
            string targetStudio;
            cout << "Masukkan Nama Studio tujuan: ";
            cin >> targetStudio;
            adrParent P = findParent(katalog, targetStudio);
            if (P == nullptr) {
                cout << "[Info] Studio tidak ditemukan." << endl;
            } else {
                string judul, genre;
                int tahun;
                float rating;
                cout << "Judul Film   : ";
                cin >> judul;
                cout << "Genre        : ";
                cin >> genre;
                cout << "Tahun Rilis  : ";
                cin >> tahun;
                cout << "Rating (0-10): ";
                cin >> rating;
                insertChild(P, createChild(judul, genre, tahun, rating));
                cout << "[OK] Film berhasil ditambahkan ke studio " << P->info.namaStudio << "." << endl;
            }

        } else if (pilihan == 3) {
            printParent(katalog);

        } else if (pilihan == 4) {
            string targetStudio;
            cout << "Masukkan Nama Studio: ";
            cin >> targetStudio;
            adrParent P = findParent(katalog, targetStudio);
            printChild(P);

        } else if (pilihan == 5) {
            string targetStudio;
            cout << "Masukkan Nama Studio yang dicari: ";
            cin >> targetStudio;
            adrParent P = findParent(katalog, targetStudio);
            if (P != nullptr) {
                cout << "[Ditemukan] Studio: " << P->info.namaStudio
                     << " | Asal: " << P->info.negaraAsal
                     << " | Berdiri: " << P->info.tahunBerdiri << endl;
            } else {
                cout << "[Tidak Ditemukan] Studio tidak ada dalam daftar." << endl;
            }

        } else if (pilihan == 6) {
            string targetStudio;
            cout << "Masukkan Nama Studio: ";
            cin >> targetStudio;
            adrParent P = findParent(katalog, targetStudio);
            if (P == nullptr) {
                cout << "[Info] Studio tidak ditemukan." << endl;
            } else {
                string targetFilm;
                cout << "Masukkan Judul Film yang dicari: ";
                cin >> targetFilm;
                adrChild C = findChild(P, targetFilm);
                if (C != nullptr) {
                    cout << "[Ditemukan] " << C->info.judulFilm
                         << " | Genre: " << C->info.genre
                         << " | Tahun: " << C->info.tahunRilis
                         << " | Rating: " << C->info.rating << "/10" << endl;
                } else {
                    cout << "[Tidak Ditemukan] Film tidak ada di studio tersebut." << endl;
                }
            }

        } else if (pilihan == 7) {
            string targetStudio;
            cout << "Masukkan Nama Studio: ";
            cin >> targetStudio;
            adrParent P = findParent(katalog, targetStudio);
            if (P == nullptr) {
                cout << "[Info] Studio tidak ditemukan." << endl;
            } else {
                string targetFilm;
                cout << "Masukkan Judul Film yang ingin dihapus: ";
                cin >> targetFilm;
                if (deleteChild(P, targetFilm)) {
                    cout << "[OK] Film berhasil dihapus dari studio." << endl;
                } else {
                    cout << "[Info] Film tidak ditemukan atau daftar film kosong." << endl;
                }
            }

        } else if (pilihan == 8) {
            string targetStudio;
            cout << "Masukkan Nama Studio yang ingin dihapus: ";
            cin >> targetStudio;
            if (deleteParent(katalog, targetStudio)) {
                cout << "[OK] Studio beserta film-filmnya berhasil dihapus." << endl;
            } else {
                cout << "[Info] Studio tidak ditemukan atau list kosong." << endl;
            }

        } else if (pilihan == 9) {
            printAll(katalog);

        } else if (pilihan == 10) {
            string targetStudio;
            cout << "Masukkan Nama Studio: ";
            cin >> targetStudio;
            statistikStudio(katalog, targetStudio);

        } else if (pilihan == 11) {
            string targetGenre;
            cout << "Masukkan Genre yang dicari: ";
            cin >> targetGenre;
            cariFilmByGenre(katalog, targetGenre);

        } else if (pilihan == 0) {
            while (katalog.first != nullptr) {
                deleteParent(katalog, katalog.first->info.namaStudio);
            }
            cout << "Program selesai." << endl;

        } else {
            cout << "[Info] Pilihan menu tidak valid." << endl;
        }
    }
    return 0;
}
