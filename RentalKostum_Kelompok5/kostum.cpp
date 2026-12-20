// List Child (Kostum) - penanggung jawab: Dhya Maulinda
#include "relasi.h"

void createListKostum(ListKostum &L) {
    L.first = NULL;
}

adrKostum alokasiKostum(infoKostum x) {
    adrKostum K = new elmKostum;
    K->info = x;
    K->next = NULL;
    return K;
}

// Spesifikasi b: insert last, ID kostum unik, stok minimal 1, harga tidak negatif
bool insertKostum(ListKostum &L, infoKostum x) {
    if (findKostum(L, x.idKostum) != NULL || x.stok < 1 || x.hargaSewa < 0) {
        return false;
    }
    adrKostum K = alokasiKostum(x);
    if (L.first == NULL) {
        L.first = K;
    } else {
        adrKostum Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = K;
    }
    return true;
}

// Spesifikasi h: cari kostum berdasarkan ID
adrKostum findKostum(ListKostum L, string id) {
    adrKostum K = L.first;
    while (K != NULL) {
        if (K->info.idKostum == id) {
            return K;
        }
        K = K->next;
    }
    return NULL;
}

// Spesifikasi k: tampilkan semua kostum (variasi)
void showAllKostum(ListKostum L) {
    if (L.first == NULL) {
        cout << "List kostum masih kosong.\n";
        return;
    }
    adrKostum K = L.first;
    int no = 1;
    while (K != NULL) {
        cout << no << ". [" << K->info.idKostum << "] " << K->info.model
             << " | Ukuran " << K->info.ukuran << " | " << K->info.warna
             << " | Stok " << K->info.stok << " | Rp" << K->info.hargaSewa << "\n";
        K = K->next;
        no++;
    }
}

// Spesifikasi e: hapus kostum. Semua relasi dari penyewa mana pun
// yang menunjuk ke kostum ini ikut dihapus agar tidak ada pointer menggantung.
bool deleteKostum(ListKostum &LK, ListPenyewa &LP, string id) {
    adrKostum K = LK.first, prev = NULL;
    while (K != NULL && K->info.idKostum != id) {
        prev = K;
        K = K->next;
    }
    if (K == NULL) return false;

    adrPenyewa P = LP.first;
    while (P != NULL) {
        adrRelasi R = P->firstRelasi, prevR = NULL;
        while (R != NULL) {
            if (R->kostum == K) {
                adrRelasi hapus = R;
                if (prevR == NULL) P->firstRelasi = R->next;
                else prevR->next = R->next;
                R = R->next;
                delete hapus;
            } else {
                prevR = R;
                R = R->next;
            }
        }
        P = P->next;
    }

    if (prev == NULL) LK.first = K->next;
    else prev->next = K->next;
    delete K;
    return true;
}

// Spesifikasi o: tampilkan penyewa yang menyewa kostum tertentu
void showPenyewaDariKostum(ListPenyewa LP, ListKostum LK, string idKostum) {
    adrKostum K = findKostum(LK, idKostum);
    if (K == NULL) {
        cout << "Kostum dengan ID " << idKostum << " tidak ditemukan.\n";
        return;
    }
    cout << "Penyewa kostum [" << K->info.idKostum << "] " << K->info.model << " "
         << K->info.ukuran << " " << K->info.warna << ":\n";
    int jumlah = 0;
    adrPenyewa P = LP.first;
    while (P != NULL) {
        adrRelasi R = P->firstRelasi;
        while (R != NULL) {
            if (R->kostum == K) {
                cout << "  - [" << P->info.idPenyewa << "] " << P->info.nama
                     << " | " << R->info.idTransaksi << " | "
                     << formatTanggal(R->info.tglKirim) << " s.d. "
                     << formatTanggal(R->info.tglTerimaKembali) << "\n";
                jumlah++;
            }
            R = R->next;
        }
        P = P->next;
    }
    if (jumlah == 0) cout << "  (belum pernah disewa)\n";
}
