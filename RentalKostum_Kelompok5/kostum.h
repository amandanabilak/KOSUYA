#ifndef KOSTUM_H
#define KOSTUM_H

#include <iostream>
#include <string>
using namespace std;

// List Child (Kostum) - penanggung jawab: Dhya Maulinda
// Tiap node = satu variasi kostum (model, ukuran, warna) dengan stok sendiri.

struct infoKostum {
    string idKostum;
    string model;
    string ukuran;
    string warna;
    int stok;
    int hargaSewa;   // rupiah per transaksi
};

typedef struct elmKostum *adrKostum;

struct elmKostum {
    infoKostum info;
    adrKostum next;
};

struct ListKostum {
    adrKostum first;
};

void createListKostum(ListKostum &L);
adrKostum alokasiKostum(infoKostum x);
bool insertKostum(ListKostum &L, infoKostum x);         // spesifikasi b
adrKostum findKostum(ListKostum L, string id);          // spesifikasi h
void showAllKostum(ListKostum L);                       // spesifikasi k

#endif
