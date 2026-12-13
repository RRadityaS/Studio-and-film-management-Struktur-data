#ifndef FILMSTD_H_INCLUDED
#define FILMSTD_H_INCLUDED
#include <iostream>

using namespace std;

struct Studio {
    string namaStudio;
    string negaraAsal;
    int tahunBerdiri;
};

struct Film {
    string judulFilm;
    string genre;
    int tahunRilis;
    float rating;
};

typedef struct elmParent* adrParent;
typedef struct elmChild* adrChild;

struct elmChild {
    Film info;
    adrChild next;
};

struct elmParent {
    Studio info;
    adrParent next;
    adrChild firstChild;
};

struct ListStudio {
    adrParent first;
};

void createList(ListStudio &L);
adrParent createParent(string nama, string asal, int tahun);
void insertParent(ListStudio &L, adrParent P);
adrParent findParent(ListStudio L, string namaStudio);
void deleteAllChild(adrParent P);
bool deleteParent(ListStudio &L, string namaStudio);
void printParent(ListStudio L);

adrChild createChild(string judul, string genre, int tahun, float rating);
bool insertChild(adrParent P, adrChild C);
adrChild findChild(adrParent P, string judulFilm);
bool deleteChild(adrParent P, string judulFilm);
void printChild(adrParent P);

void printAll(ListStudio L);
void statistikStudio(ListStudio L, string namaStudio);
void cariFilmByGenre(ListStudio L, string targetGenre);


#endif // FILMSTD_H_INCLUDED
