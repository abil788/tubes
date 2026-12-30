#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct BijiKopi *adrBKopi;
typedef struct JenisKopi *adrJKopi;

struct JenisKopi {
    int idJenis;
    string namaMinuman;
    string brewingMethod;
    string grindSize;
    string flavorNotes;
    int brewingTime;
    adrJKopi next;
};

struct BijiKopi {
    int idKopi;
    string namaKopi;
    string daerahAsal;
    string varietas;
    string roastLevel;
    adrBKopi next;
    adrJKopi firstChild;
};

struct List {
    adrBKopi first;
};

void createList(List &L);
adrBKopi allocateBKopi(int idKopi, string namaKopi, string daerahAsal, string varietas, string roastLevel);
adrJKopi allocateJKopi(int idJenis, string namaMinuman, string brewingMethod, string grindSize, string flavorNotes, int brewingTime);
void insertBKopi(List &L, adrBKopi P);
void insertJKopi(adrBKopi P, adrJKopi C);
void deleteBKopi(List &L, string namaKopi);
void deleteJKopi(adrBKopi P, string namaMinuman);
adrBKopi findBKopi(List L, string namaKopi);
adrJKopi findJKopi(adrBKopi P, string namaMinuman);
void showAll(List L);

#endif // MLL_H_INCLUDED
