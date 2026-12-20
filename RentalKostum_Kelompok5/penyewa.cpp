// List Parent (Penyewa) - penanggung jawab: Amanda Nabila Kirania
#include "relasi.h"

void createListPenyewa(ListPenyewa &L) {
    L.first = NULL;
}

adrPenyewa alokasiPenyewa(infoPenyewa x) {
    adrPenyewa P = new elmPenyewa;
    P->info = x;
    P->next = NULL;
    P->firstRelasi = NULL;
    return P;
}

// Spesifikasi a: insert last, ID penyewa tidak boleh kembar, umur 1 sampai 100
bool insertPenyewa(ListPenyewa &L, infoPenyewa x) {
    if (findPenyewa(L, x.idPenyewa) != NULL || x.umur < 1 || x.umur > 100) {
        return false;
    }
    adrPenyewa P = alokasiPenyewa(x);
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrPenyewa Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

// Spesifikasi g: cari penyewa berdasarkan ID
adrPenyewa findPenyewa(ListPenyewa L, string id) {
    adrPenyewa P = L.first;
    while (P != NULL) {
        if (P->info.idPenyewa == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// Spesifikasi j: tampilkan semua penyewa
void showAllPenyewa(ListPenyewa L) {
    if (L.first == NULL) {
        cout << "List penyewa masih kosong.\n";
        return;
    }
    adrPenyewa P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". [" << P->info.idPenyewa << "] " << P->info.nama
             << " | Telp: " << P->info.noTelp
             << " | Umur: " << P->info.umur << "\n";
        P = P->next;
        no++;
    }
}

// Helper: dealokasi seluruh node relasi milik penyewa P
void hapusSemuaRelasi(adrPenyewa P) {
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        adrRelasi hapus = R;
        R = R->next;
        delete hapus;
    }
    P->firstRelasi = NULL;
}

// Spesifikasi d: hapus penyewa beserta seluruh list relasinya
bool deletePenyewa(ListPenyewa &L, string id) {
    adrPenyewa P = L.first, prev = NULL;
    while (P != NULL && P->info.idPenyewa != id) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) return false;
    if (prev == NULL) L.first = P->next;      // delete first
    else prev->next = P->next;                // delete after / last
    hapusSemuaRelasi(P);
    delete P;
    return true;
}
