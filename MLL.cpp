#include "MLL.h"

void createList(List &L) {
    L.first = nullptr;
}

adrBKopi allocateBKopi(int idKopi, string namaKopi, string daerahAsal, string varietas, string roastLevel) {
    adrBKopi P = new BijiKopi;

    P->idKopi = idKopi;
    P->namaKopi = namaKopi;
    P->daerahAsal = daerahAsal;
    P->varietas = varietas;
    P->roastLevel = roastLevel;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrJKopi allocateJKopi(int idJenis, string namaMinuman, string brewingMethod, string grindSize, string flavorNotes, int brewingTime) {
    adrJKopi C = new JenisKopi;

    C->idJenis = idJenis;
    C->namaMinuman = namaMinuman;
    C->brewingMethod = brewingMethod;
    C->grindSize = grindSize;
    C->flavorNotes = flavorNotes;
    C->brewingTime = brewingTime;
    C->next = nullptr;
    return C;
}

void insertBKopi(List &L, adrBKopi P) {
    adrBKopi Q;

    if (L.first == nullptr) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertJKopi(adrBKopi P, adrJKopi C) {
    adrJKopi Q;

    if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        Q = P->firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

void deleteBKopi(List &L, string namaKopi) {
    adrBKopi P, Prec;
    adrJKopi C;

    P = L.first;
    Prec = nullptr;
    while (P != nullptr && P->namaKopi != namaKopi) {
        Prec = P;
        P = P->next;
    }

    if (P != nullptr) {
        if (Prec == nullptr) {
            L.first = P->next;
        } else {
            Prec->next = P->next;
        }

        while (P->firstChild != nullptr) {
            C = P->firstChild;
            P->firstChild = C->next;
            delete C;
        }
        delete P;
    }
}

void deleteJKopi(adrBKopi P, string namaMinuman) {
    adrJKopi Prec, C;

    if (P->firstChild != nullptr) {
        if (P->firstChild->namaMinuman == namaMinuman) {
            C = P->firstChild;
            P->firstChild = C->next;
            C->next = nullptr;
            delete C;
        } else {
            Prec = P->firstChild;
            while (Prec->next != nullptr && Prec->next->namaMinuman != namaMinuman) {
                Prec = Prec->next;
            }

            if (Prec->next != nullptr) {
                C = Prec->next;
                Prec->next = C->next;
                C->next = nullptr;
                delete C;
            }
        }
    }
}

adrBKopi findBKopi(List L, string namaKopi) {
    adrBKopi P;

    P = L.first;
    while (P != nullptr && P->namaKopi != namaKopi) {
        P = P->next;
    }
    return P;
}

adrJKopi findJKopi(adrBKopi P, string namaMinuman) {
    adrJKopi C, hasil;

    hasil = nullptr;
    while (P != nullptr && hasil == nullptr) {
        C = P->firstChild;
        while (C != nullptr && C->namaMinuman != namaMinuman) {
            C = C->next;
        }
        hasil = C;
        P = P->next;
    }
    return hasil;
}

void showAll(List L) {
    adrBKopi P;
    adrJKopi C;
    int no;

    if (L.first == nullptr) {
        cout << "Data biji kopi kosong\n";
    } else {
        P = L.first;
        no = 1;
        while (P != nullptr) {
            cout << no << ". [ID " << P->idKopi << "] " << P->namaKopi << " | " << P->daerahAsal << " | " << P->varietas << " | " << P->roastLevel << "\n";

            if (P->firstChild == nullptr) {
                cout << "   (belum ada jenis minuman)\n";
            }

            C = P->firstChild;
            while (C != nullptr) {
                cout << "   ID Jenis : " << C->idJenis << "\n";
                cout << "   Jenis Minuman : " << C->namaMinuman << "\n";
                cout << "   Method : " << C->brewingMethod << "\n";
                cout << "   Grind Size : " << C->grindSize << "\n";
                cout << "   Flavor Notes : " << C->flavorNotes << "\n";
                cout << "   Brewing Time : " << C->brewingTime << " detik\n\n";
                C = C->next;
            }

            P = P->next;
            no++;
        }
    }
}
