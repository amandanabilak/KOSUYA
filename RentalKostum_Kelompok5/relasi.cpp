// List Relasi (Transaksi Penyewaan) - dikerjakan bersama
#include "relasi.h"

adrRelasi alokasiRelasi(infoTransaksi x, adrKostum K) {
    adrRelasi R = new elmRelasi;
    R->info = x;
    R->kostum = K;
    R->next = NULL;
    return R;
}

string formatTanggal(int t) {
    int thn = t / 10000, bln = (t / 100) % 100, hr = t % 100;
    string s = "";
    s += char('0' + hr / 10);
    s += char('0' + hr % 10);
    s += "-";
    s += char('0' + bln / 10);
    s += char('0' + bln % 10);
    s += "-";
    s += char('0' + thn / 1000);
    s += char('0' + (thn / 100) % 10);
    s += char('0' + (thn / 10) % 10);
    s += char('0' + thn % 10);
    return s;
}

// Cek format YYYYMMDD sederhana (bulan 1-12, hari sesuai bulan)
bool tanggalValid(int t) {
    int thn = t / 10000, bln = (t / 100) % 100, hr = t % 100;
    int hariMaks[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (thn < 2000 || thn > 2100 || bln < 1 || bln > 12) return false;
    bool kabisat = (thn % 4 == 0 && thn % 100 != 0) || (thn % 400 == 0);
    if (kabisat) hariMaks[2] = 29;
    return hr >= 1 && hr <= hariMaks[bln];
}

// kirim <= mulai pakai <= kirim balik <= diterima kembali
bool urutanTanggalValid(infoTransaksi x) {
    return x.tglKirim <= x.tglMulaiPakai &&
           x.tglMulaiPakai <= x.tglKirimBalik &&
           x.tglKirimBalik <= x.tglTerimaKembali;
}

// Helper: ID transaksi harus unik di seluruh list relasi
bool idTransaksiDipakai(ListPenyewa L, string idT) {
    adrPenyewa P = L.first;
    while (P != NULL) {
        adrRelasi R = P->firstRelasi;
        while (R != NULL) {
            if (R->info.idTransaksi == idT) return true;
            R = R->next;
        }
        P = P->next;
    }
    return false;
}

// Banyak unit kostum K yang sedang terpakai pada tanggal t.
// Unit dianggap terpakai dari tglKirim sampai tglTerimaKembali (inklusif).
int hitungPemakaian(ListPenyewa L, adrKostum K, int t) {
    int jumlah = 0;
    adrPenyewa P = L.first;
    while (P != NULL) {
        adrRelasi R = P->firstRelasi;
        while (R != NULL) {
            if (R->kostum == K && R->info.tglKirim <= t && t <= R->info.tglTerimaKembali) {
                jumlah++;
            }
            R = R->next;
        }
        P = P->next;
    }
    return jumlah;
}

// Stok cukup kalau di setiap titik awal pemakaian dalam periode baru,
// jumlah unit yang terpakai masih kurang dari stok.
// Titik yang dicek: tglKirim transaksi baru dan tglKirim transaksi lama
// yang jatuh di dalam periode baru (jumlah maksimum pasti terjadi di salah satunya).
bool stokTersedia(ListPenyewa L, adrKostum K, infoTransaksi x) {
    if (hitungPemakaian(L, K, x.tglKirim) >= K->info.stok) return false;
    adrPenyewa P = L.first;
    while (P != NULL) {
        adrRelasi R = P->firstRelasi;
        while (R != NULL) {
            int t = R->info.tglKirim;
            if (R->kostum == K && x.tglKirim <= t && t <= x.tglTerimaKembali) {
                if (hitungPemakaian(L, K, t) >= K->info.stok) return false;
            }
            R = R->next;
        }
        P = P->next;
    }
    return true;
}

/* Spesifikasi c: insert relasi (insert last pada list relasi milik penyewa)
   Kode hasil:
   0 = berhasil
   1 = penyewa tidak ditemukan
   2 = kostum tidak ditemukan
   3 = ID transaksi sudah dipakai
   4 = format tanggal salah
   5 = urutan tanggal salah
   6 = stok tidak cukup pada periode tersebut */
int insertRelasi(ListPenyewa &L, string idPenyewa, ListKostum LK,
                 string idKostum, infoTransaksi x) {
    adrPenyewa P = findPenyewa(L, idPenyewa);
    if (P == NULL) return 1;
    adrKostum K = findKostum(LK, idKostum);
    if (K == NULL) return 2;
    if (idTransaksiDipakai(L, x.idTransaksi)) return 3;
    if (!tanggalValid(x.tglKirim) || !tanggalValid(x.tglMulaiPakai) ||
        !tanggalValid(x.tglKirimBalik) || !tanggalValid(x.tglTerimaKembali)) return 4;
    if (!urutanTanggalValid(x)) return 5;
    if (!stokTersedia(L, K, x)) return 6;

    adrRelasi R = alokasiRelasi(x, K);
    if (P->firstRelasi == NULL) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    return 0;
}

// Spesifikasi l: tampilkan kostum yang disewa oleh penyewa tertentu
void showKostumDariPenyewa(ListPenyewa L, string idPenyewa) {
    adrPenyewa P = findPenyewa(L, idPenyewa);
    if (P == NULL) {
        cout << "Penyewa dengan ID " << idPenyewa << " tidak ditemukan.\n";
        return;
    }
    cout << "Kostum yang disewa " << P->info.nama << ":\n";
    adrRelasi R = P->firstRelasi;
    if (R == NULL) {
        cout << "  (belum ada transaksi)\n";
        return;
    }
    while (R != NULL) {
        adrKostum K = R->kostum;
        cout << "  - " << R->info.idTransaksi << " | [" << K->info.idKostum << "] "
             << K->info.model << " " << K->info.ukuran << " " << K->info.warna << "\n"
             << "    Kirim " << formatTanggal(R->info.tglKirim)
             << ", mulai pakai " << formatTanggal(R->info.tglMulaiPakai)
             << ", kirim balik " << formatTanggal(R->info.tglKirimBalik)
             << ", diterima rental " << formatTanggal(R->info.tglTerimaKembali) << "\n";
        R = R->next;
    }
}

// Spesifikasi i: cari transaksi tertentu milik seorang penyewa
adrRelasi findRelasi(ListPenyewa L, string idPenyewa, string idTransaksi) {
    adrPenyewa P = findPenyewa(L, idPenyewa);
    if (P == NULL) return NULL;
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        if (R->info.idTransaksi == idTransaksi) return R;
        R = R->next;
    }
    return NULL;
}

// Spesifikasi f: hapus satu transaksi dari list relasi milik penyewa
bool deleteRelasi(ListPenyewa &L, string idPenyewa, string idTransaksi) {
    adrPenyewa P = findPenyewa(L, idPenyewa);
    if (P == NULL) return false;
    adrRelasi R = P->firstRelasi, prev = NULL;
    while (R != NULL && R->info.idTransaksi != idTransaksi) {
        prev = R;
        R = R->next;
    }
    if (R == NULL) return false;
    if (prev == NULL) P->firstRelasi = R->next;
    else prev->next = R->next;
    delete R;
    return true;
}

// Spesifikasi m: tampilkan setiap penyewa beserta kostum yang disewanya
void showSemuaPenyewaDanKostum(ListPenyewa L) {
    if (L.first == NULL) {
        cout << "List penyewa masih kosong.\n";
        return;
    }
    adrPenyewa P = L.first;
    while (P != NULL) {
        cout << "[" << P->info.idPenyewa << "] " << P->info.nama << ":\n";
        adrRelasi R = P->firstRelasi;
        if (R == NULL) cout << "  (belum ada transaksi)\n";
        while (R != NULL) {
            adrKostum K = R->kostum;
            cout << "  - " << R->info.idTransaksi << " | [" << K->info.idKostum << "] "
                 << K->info.model << " " << K->info.ukuran << " " << K->info.warna << "\n";
            R = R->next;
        }
        P = P->next;
    }
}

// Spesifikasi n: tampilkan setiap kostum beserta penyewa yang menyewanya.
// List relasi ada di parent, jadi untuk tiap kostum seluruh list penyewa ditelusuri.
void showSemuaKostumDanPenyewa(ListPenyewa LP, ListKostum LK) {
    if (LK.first == NULL) {
        cout << "List kostum masih kosong.\n";
        return;
    }
    adrKostum K = LK.first;
    while (K != NULL) {
        cout << "[" << K->info.idKostum << "] " << K->info.model << " "
             << K->info.ukuran << " " << K->info.warna << " (stok " << K->info.stok << "):\n";
        int jumlah = 0;
        adrPenyewa P = LP.first;
        while (P != NULL) {
            adrRelasi R = P->firstRelasi;
            while (R != NULL) {
                if (R->kostum == K) {
                    cout << "  - [" << P->info.idPenyewa << "] " << P->info.nama
                         << " (" << R->info.idTransaksi << ")\n";
                    jumlah++;
                }
                R = R->next;
            }
            P = P->next;
        }
        if (jumlah == 0) cout << "  (belum pernah disewa)\n";
        K = K->next;
    }
}

// Helper: banyak transaksi (node relasi) milik satu penyewa
int hitungRelasiPenyewa(adrPenyewa P) {
    int jumlah = 0;
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        jumlah++;
        R = R->next;
    }
    return jumlah;
}

// Spesifikasi p: hitung jumlah relasi (transaksi) dari setiap penyewa
void showJumlahRelasiSetiapPenyewa(ListPenyewa L) {
    if (L.first == NULL) {
        cout << "List penyewa masih kosong.\n";
        return;
    }
    adrPenyewa P = L.first;
    while (P != NULL) {
        cout << "[" << P->info.idPenyewa << "] " << P->info.nama << " : "
             << hitungRelasiPenyewa(P) << " transaksi\n";
        P = P->next;
    }
}

// Helper: banyak relasi (dari semua penyewa) yang menunjuk ke kostum K
int hitungRelasiKostum(ListPenyewa LP, adrKostum K) {
    int jumlah = 0;
    adrPenyewa P = LP.first;
    while (P != NULL) {
        adrRelasi R = P->firstRelasi;
        while (R != NULL) {
            if (R->kostum == K) jumlah++;
            R = R->next;
        }
        P = P->next;
    }
    return jumlah;
}

// Spesifikasi q: hitung jumlah relasi yang dimiliki kostum tertentu
void showJumlahRelasiKostum(ListPenyewa LP, ListKostum LK, string idKostum) {
    adrKostum K = findKostum(LK, idKostum);
    if (K == NULL) {
        cout << "Kostum dengan ID " << idKostum << " tidak ditemukan.\n";
        return;
    }
    cout << "Kostum [" << K->info.idKostum << "] " << K->info.model << " "
         << K->info.ukuran << " " << K->info.warna << " : "
         << hitungRelasiKostum(LP, K) << " transaksi\n";
}

// Spesifikasi r: hitung kostum yang belum pernah disewa (tidak punya relasi)
int hitungKostumTanpaRelasi(ListPenyewa LP, ListKostum LK) {
    int jumlah = 0;
    adrKostum K = LK.first;
    while (K != NULL) {
        if (hitungRelasiKostum(LP, K) == 0) jumlah++;
        K = K->next;
    }
    return jumlah;
}

/* Spesifikasi s: edit relasi, yaitu mengganti kostum pada satu transaksi
   milik penyewa tertentu. Tanggal dan ID transaksi tidak berubah.
   Kode hasil:
   0 = berhasil
   1 = penyewa tidak ditemukan
   2 = transaksi tidak ditemukan
   3 = kostum pengganti tidak ditemukan
   4 = kostum pengganti sama dengan kostum lama
   5 = stok kostum pengganti tidak cukup pada periode transaksi itu */
int editRelasi(ListPenyewa &LP, ListKostum LK, string idPenyewa,
               string idTransaksi, string idKostumBaru) {
    adrPenyewa P = findPenyewa(LP, idPenyewa);
    if (P == NULL) return 1;
    adrRelasi R = findRelasi(LP, idPenyewa, idTransaksi);
    if (R == NULL) return 2;
    adrKostum Kbaru = findKostum(LK, idKostumBaru);
    if (Kbaru == NULL) return 3;
    if (R->kostum == Kbaru) return 4;
    // R masih menunjuk kostum lama, jadi tidak ikut terhitung di stok Kbaru
    if (!stokTersedia(LP, Kbaru, R->info)) return 5;
    R->kostum = Kbaru;
    return 0;
}
