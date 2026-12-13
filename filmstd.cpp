#include "filmstd.h"
void createList(ListStudio &L) {
    L.first = nullptr;
}

adrParent createParent(string nama, string asal, int tahun) {
    adrParent P = new elmParent;
    P->info.namaStudio = nama;
    P->info.negaraAsal = asal;
    P->info.tahunBerdiri = tahun;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

void insertParent(ListStudio &L, adrParent P) {
    if (P == nullptr) return;

    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrParent temp = L.first;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = P;
    }
}

adrParent findParent(ListStudio L, string namaStudio) {
    adrParent curr = L.first;
    while (curr != nullptr) {
        if (curr->info.namaStudio == namaStudio) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void deleteAllChild(adrParent P) {
    if (P == nullptr) return;

    adrChild curr = P->firstChild;
    while (curr != nullptr) {
        adrChild temp = curr;
        curr = curr->next;
        temp->next = nullptr;
        temp = nullptr;
    }
    P->firstChild = nullptr;
}

bool deleteParent(ListStudio &L, string namaStudio) {
    if (L.first == nullptr) {
        return false;
    }

    adrParent curr = L.first;
    adrParent prev = nullptr;

    while (curr != nullptr && curr->info.namaStudio != namaStudio) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    deleteAllChild(curr);

    if (prev == nullptr) {
        L.first = curr->next;
    } else {
        prev->next = curr->next;
    }

    curr->next = nullptr;
    curr = nullptr;
    return true;
}

void printParent(ListStudio L) {
    cout << endl << "=== DAFTAR STUDIO PRODUKSI (PARENT LIST) ===" << endl;
    if (L.first == nullptr) {
        cout << "[Kosong] Belum ada data studio." << endl;
        return;
    }

    adrParent curr = L.first;
    int idx = 1;
    while (curr != nullptr) {
        cout << idx++ << ". " << curr->info.namaStudio
             << " | Asal: " << curr->info.negaraAsal
             << " | Berdiri: " << curr->info.tahunBerdiri << endl;
        curr = curr->next;
    }
}

adrChild createChild(string judul, string genre, int tahun, float rating) {
    adrChild C = new elmChild;
    C->info.judulFilm = judul;
    C->info.genre = genre;
    C->info.tahunRilis = tahun;
    C->info.rating = rating;
    C->next = nullptr;
    return C;
}

bool insertChild(adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) {
        return false;
    }

    if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        adrChild temp = P->firstChild;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = C;
    }
    return true;
}

adrChild findChild(adrParent P, string judulFilm) {
    if (P == nullptr) return nullptr;

    adrChild curr = P->firstChild;
    while (curr != nullptr) {
        if (curr->info.judulFilm == judulFilm) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool deleteChild(adrParent P, string judulFilm) {
    if (P == nullptr || P->firstChild == nullptr) {
        return false;
    }

    adrChild curr = P->firstChild;
    adrChild prev = nullptr;

    while (curr != nullptr && curr->info.judulFilm != judulFilm) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    if (prev == nullptr) {
        P->firstChild = curr->next;
    } else {
        prev->next = curr->next;
    }

    curr->next = nullptr;
    curr = nullptr;
    return true;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "[Error] Studio tidak ditemukan." << endl;
        return;
    }

    cout << endl << "--- Daftar Film Studio: " << P->info.namaStudio << " ---" << endl;
    if (P->firstChild == nullptr) {
        cout << "  [Kosong] Studio ini belum memiliki film." << endl;
        return;
    }

    adrChild curr = P->firstChild;
    int idx = 1;
    while (curr != nullptr) {
        cout << "  " << idx++ << ". " << curr->info.judulFilm
             << " | Genre: " << curr->info.genre
             << " | Tahun: " << curr->info.tahunRilis
             << " | Rating: " << curr->info.rating << "/10" << endl;
        curr = curr->next;
    }
}

void printAll(ListStudio L) {
    cout << endl << "======================================================" << endl;
    cout << "        SELURUH DATA KATALOG STUDIO & FILM (MLL)      " << endl;
    cout << "======================================================" << endl;

    if (L.first == nullptr) {
        cout << "[Kosong] Seluruh data Multi Linked List masih kosong." << endl;
        return;
    }

    adrParent currP = L.first;
    int noStudio = 1;
    while (currP != nullptr) {
        cout << endl << noStudio++ << ". STUDIO: " << currP->info.namaStudio
             << " (" << currP->info.negaraAsal << ", " << currP->info.tahunBerdiri << ")" << endl;

        if (currP->firstChild == nullptr) {
            cout << " -= Belum ada film terdaftar pada studio ini." << endl;
        } else {
            adrChild currC = currP->firstChild;
            int noFilm = 1;
            while (currC != nullptr) {
                cout << " -> " << noFilm++ << ". " << currC->info.judulFilm
                     << noFilm++ << ". " << currC->info.judulFilm
                     << " (" << currC->info.genre << ", " << currC->info.tahunRilis
                     << ") - Rating: " << currC->info.rating << endl;
                currC = currC->next;
            }
        }
        currP = currP->next;
    }
}

void statistikStudio(ListStudio L, string namaStudio) {
    adrParent P = findParent(L, namaStudio);
    if (P == nullptr) {
        cout << endl << "[Info] Studio '" << namaStudio << "' tidak ditemukan." << endl;
        return;
    }

    int jumlahFilm = 0;
    float totalRating = 0.0f;
    adrChild curr = P->firstChild;

    while (curr != nullptr) {
        jumlahFilm++;
        totalRating += curr->info.rating;
        curr = curr->next;
    }

    cout << endl << "=== STATISTIK STUDIO: " << P->info.namaStudio << " ===" << endl;
    cout << "Total Film      : " << jumlahFilm << endl;
    if (jumlahFilm > 0) {
        cout << "Rata-rata Rating: " << (totalRating / jumlahFilm) << "/10" << endl;
    } else {
        cout << "Rata-rata Rating: -" << endl;
    }
}

void cariFilmByGenre(ListStudio L, string targetGenre) {
    cout << endl << "=== PENCARIAN FILM BERDASARKAN GENRE: '" << targetGenre << "' ===" << endl;
    if (L.first == nullptr) {
        cout << "[Kosong] Data list belum tersedia." << endl;
        return;
    }

    bool ditemukan = false;
    adrParent currP = L.first;
    while (currP != nullptr) {
        adrChild currC = currP->firstChild;
        while (currC != nullptr) {
            if (currC->info.genre == targetGenre) {
                cout << "- " << currC->info.judulFilm << " (" << currC->info.tahunRilis << ")"
                     << " | Rating: " << currC->info.rating
                     << " | Studio: " << currP->info.namaStudio << endl;
                ditemukan = true;
            }
            currC = currC->next;
        }
        currP = currP->next;
    }

    if (!ditemukan) {
        cout << "Tidak ada film dengan genre '" << targetGenre << "' yang ditemukan." << endl;
    }
}
