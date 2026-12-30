#include "MLL.h"

int main() {
    List L;
    int pilihan = -1;
    int idKopi = 1;
    int idJenis = 1;

    createList(L);

    while (pilihan != 0) {
        cout << "\n===== MENU BIJI KOPI =====\n";
        cout << "1. Tambah biji kopi\n";
        cout << "2. Tambah jenis minuman ke biji kopi\n";
        cout << "3. Hapus biji kopi\n";
        cout << "4. Hapus jenis minuman\n";
        cout << "5. Cari biji kopi\n";
        cout << "6. Cari jenis minuman\n";
        cout << "7. Tampilkan semua data\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            string nama, daerah, varietas, roast;

            cout << "Nama kopi     : ";
            getline(cin, nama);
            cout << "Daerah asal   : ";
            getline(cin, daerah);
            cout << "Varietas      : ";
            getline(cin, varietas);
            cout << "Roast level   : ";
            getline(cin, roast);

            adrBKopi P = allocateBKopi(idKopi, nama, daerah, varietas, roast);
            insertBKopi(L, P);
            cout << "Biji kopi berhasil ditambahkan dengan ID " << idKopi << ".\n";
            idKopi++;

        } else if (pilihan == 2) {
            string namaKopi, minuman, method, grind, flavor;
            int waktu;

            cout << "Nama kopi (parent) : ";
            getline(cin, namaKopi);
            adrBKopi P = findBKopi(L, namaKopi);

            if (P == nullptr) {
                cout << "Biji kopi tidak ditemukan.\n";
            } else {
                cout << "Nama minuman       : ";
                getline(cin, minuman);
                cout << "Brewing method     : ";
                getline(cin, method);
                cout << "Grind size         : ";
                getline(cin, grind);
                cout << "Flavor notes       : ";
                getline(cin, flavor);
                cout << "Brewing time (detik): ";
                cin >> waktu;
                cin.ignore();

                adrJKopi C = allocateJKopi(idJenis, minuman, method, grind, flavor, waktu);
                insertJKopi(P, C);
                cout << "Jenis minuman berhasil ditambahkan dengan ID " << idJenis << ".\n";
                idJenis++;
            }

        } else if (pilihan == 3) {
            string namaKopi;

            cout << "Nama kopi yang dihapus: ";
            getline(cin, namaKopi);

            if (findBKopi(L, namaKopi) == nullptr) {
                cout << "Biji kopi tidak ditemukan.\n";
            } else {
                deleteBKopi(L, namaKopi);
                cout << "Biji kopi beserta jenis minumannya berhasil dihapus.\n";
            }

        } else if (pilihan == 4) {
            string namaKopi, minuman;

            cout << "Nama kopi (parent)      : ";
            getline(cin, namaKopi);
            adrBKopi P = findBKopi(L, namaKopi);

            if (P == nullptr) {
                cout << "Biji kopi tidak ditemukan.\n";
            } else {
                cout << "Nama minuman yang dihapus: ";
                getline(cin, minuman);

                if (findJKopi(P, minuman) == nullptr) {
                    cout << "Jenis minuman tidak ditemukan.\n";
                } else {
                    deleteJKopi(P, minuman);
                    cout << "Jenis minuman berhasil dihapus.\n";
                }
            }

        } else if (pilihan == 5) {
            string namaKopi;

            cout << "Nama kopi yang dicari: ";
            getline(cin, namaKopi);
            adrBKopi P = findBKopi(L, namaKopi);

            if (P == nullptr) {
                cout << "Biji kopi tidak ditemukan.\n";
            } else {
                cout << "Ditemukan: [ID " << P->idKopi << "] " << P->namaKopi << " | " << P->daerahAsal
                     << " | " << P->varietas << " | " << P->roastLevel << "\n";
            }

        } else if (pilihan == 6) {
            string minuman;

            cout << "Nama minuman yang dicari: ";
            getline(cin, minuman);
            adrJKopi C = findJKopi(L.first, minuman);

            if (C == nullptr) {
                cout << "Jenis minuman tidak ditemukan.\n";
            } else {
                cout << "Ditemukan: [ID " << C->idJenis << "] " << C->namaMinuman << " | " << C->brewingMethod
                     << " | " << C->grindSize << " | " << C->flavorNotes
                     << " | " << C->brewingTime << " detik\n";
            }

        } else if (pilihan == 7) {
            showAll(L);

        } else if (pilihan == 0) {
            cout << "Program selesai.\n";

        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    return 0;
}
