#ifndef RELASI_H
#define RELASI_H

#include "penyewa.h"
#include "kostum.h"

// List Relasi (Transaksi Penyewaan) - dikerjakan bersama
// Tanggal disimpan sebagai int berformat YYYYMMDD, contoh 20261203.

struct infoTransaksi {
    string idTransaksi;
    int tglKirim;          // dikirim ke penyewa
    int tglMulaiPakai;     // diterima penyewa & mulai dipakai
    int tglKirimBalik;     // dikirim kembali oleh penyewa
    int tglTerimaKembali;  // diterima kembali oleh rental
};

struct elmRelasi {
    infoTransaksi info;
    adrKostum kostum;      // pointer ke node Child yang disewa
    adrRelasi next;
};

adrRelasi alokasiRelasi(infoTransaksi x, adrKostum K);
string formatTanggal(int t);
bool tanggalValid(int t);
bool urutanTanggalValid(infoTransaksi x);
bool idTransaksiDipakai(ListPenyewa L, string idT);
int hitungPemakaian(ListPenyewa L, adrKostum K, int t);
bool stokTersedia(ListPenyewa L, adrKostum K, infoTransaksi x);
int insertRelasi(ListPenyewa &L, string idPenyewa, ListKostum LK,
                 string idKostum, infoTransaksi x);     // spesifikasi c
void showKostumDariPenyewa(ListPenyewa L, string idPenyewa); // spesifikasi l
bool deleteRelasi(ListPenyewa &L, string idPenyewa, string idTransaksi); // spesifikasi f
adrRelasi findRelasi(ListPenyewa L, string idPenyewa, string idTransaksi); // spesifikasi i
void showSemuaPenyewaDanKostum(ListPenyewa L);          // spesifikasi m
void showSemuaKostumDanPenyewa(ListPenyewa LP, ListKostum LK); // spesifikasi n

int hitungRelasiPenyewa(adrPenyewa P);
void showJumlahRelasiSetiapPenyewa(ListPenyewa L);      // spesifikasi p
int hitungRelasiKostum(ListPenyewa LP, adrKostum K);
void showJumlahRelasiKostum(ListPenyewa LP, ListKostum LK, string idKostum); // spesifikasi q
int hitungKostumTanpaRelasi(ListPenyewa LP, ListKostum LK); // spesifikasi r
int editRelasi(ListPenyewa &LP, ListKostum LK, string idPenyewa,
               string idTransaksi, string idKostumBaru); // spesifikasi s

// Dideklarasikan di sini karena butuh ListPenyewa dan ListKostum sekaligus
bool deleteKostum(ListKostum &LK, ListPenyewa &LP, string id);  // spesifikasi e
void showPenyewaDariKostum(ListPenyewa LP, ListKostum LK, string idKostum); // spesifikasi o

#endif
