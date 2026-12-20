#ifndef PENYEWA_H
#define PENYEWA_H

#include <iostream>
#include <string>
using namespace std;

// List Parent (Penyewa) - penanggung jawab: Amanda Nabila Kirania
// Setiap node Penyewa menyimpan list relasi (transaksi) miliknya sendiri.

struct infoPenyewa {
    string idPenyewa;
    string nama;
    string noTelp;
    int umur;        // usia penyewa (tahun), 1 sampai 100
};

typedef struct elmPenyewa *adrPenyewa;
typedef struct elmRelasi  *adrRelasi;   // node relasi didefinisikan di relasi.h

struct elmPenyewa {
    infoPenyewa info;
    adrPenyewa next;
    adrRelasi firstRelasi; // list relasi milik penyewa ini
};

struct ListPenyewa {
    adrPenyewa first;
};

void createListPenyewa(ListPenyewa &L);
adrPenyewa alokasiPenyewa(infoPenyewa x);
bool insertPenyewa(ListPenyewa &L, infoPenyewa x);      // spesifikasi a
adrPenyewa findPenyewa(ListPenyewa L, string id);       // spesifikasi g
void showAllPenyewa(ListPenyewa L);                     // spesifikasi j
void hapusSemuaRelasi(adrPenyewa P);
bool deletePenyewa(ListPenyewa &L, string id);          // spesifikasi d

#endif
