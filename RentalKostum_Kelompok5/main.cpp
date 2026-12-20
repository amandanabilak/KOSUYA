#include "mll.h"

// Baca satu bilangan bulat. Kalau yang diketik bukan angka, minta ulang
// (program tidak berhenti). Sisa baris dibuang supaya input berikutnya bersih.
// Kalau input sudah habis (EOF), kembalikan 0.
int bacaInt() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus angka, ulangi: ";
    }
    cin.ignore(1000, '\n');
    return x;
}

void tambahPenyewa(ListPenyewa &LP, string id, string nama, string telp, int umur) {
    infoPenyewa x;
    x.idPenyewa = id;
    x.nama = nama;
    x.noTelp = telp;
    x.umur = umur;
    insertPenyewa(LP, x);
}

void tambahKostum(ListKostum &LK, string id, string model, string ukuran, string warna, int stok, int harga) {
    infoKostum x;
    x.idKostum = id;
    x.model = model;
    x.ukuran = ukuran;
    x.warna = warna;
    x.stok = stok;
    x.hargaSewa = harga;
    insertKostum(LK, x);
}

void tambahTransaksi(ListPenyewa &LP, ListKostum LK, string idT, string idP, string idK,
                     int kirim, int mulai, int balik, int terima) {
    infoTransaksi x;
    x.idTransaksi = idT;
    x.tglKirim = kirim;
    x.tglMulaiPakai = mulai;
    x.tglKirimBalik = balik;
    x.tglTerimaKembali = terima;
    insertRelasi(LP, idP, LK, idK, x);
}

void isiDataContoh(ListPenyewa &LP, ListKostum &LK) {
    tambahPenyewa(LP, "P01", "Rina", "081234567801", 20);
    tambahPenyewa(LP, "P02", "Bima", "081234567802", 22);
    tambahPenyewa(LP, "P03", "Sari", "081234567803", 19);

    tambahKostum(LK, "K01", "Nezuko", "M", "Hitam", 1, 150000);
    tambahKostum(LK, "K02", "Nezuko", "L", "Hitam", 2, 150000);
    tambahKostum(LK, "K03", "Anya", "M", "Merah Muda", 3, 120000);

    tambahTransaksi(LP, LK, "T01", "P01", "K01", 20261203, 20261204, 20261205, 20261205);
    tambahTransaksi(LP, LK, "T02", "P01", "K03", 20261210, 20261211, 20261213, 20261214);
    tambahTransaksi(LP, LK, "T03", "P02", "K02", 20261203, 20261204, 20261206, 20261207);
}

void pesanRelasi(int kode) {
    switch (kode) {
        case 0: cout << "Transaksi berhasil ditambahkan.\n"; break;
        case 1: cout << "Gagal: penyewa tidak ditemukan.\n"; break;
        case 2: cout << "Gagal: kostum tidak ditemukan.\n"; break;
        case 3: cout << "Gagal: ID transaksi sudah dipakai.\n"; break;
        case 4: cout << "Gagal: format tanggal salah (pakai YYYYMMDD).\n"; break;
        case 5: cout << "Gagal: urutan tanggal tidak logis.\n"; break;
        case 6: cout << "Gagal: stok kostum tidak cukup di periode itu.\n"; break;
    }
}

void pesanEdit(int kode) {
    switch (kode) {
        case 0: cout << "Transaksi berhasil diubah ke kostum baru.\n"; break;
        case 1: cout << "Gagal: penyewa tidak ditemukan.\n"; break;
        case 2: cout << "Gagal: transaksi tidak ditemukan.\n"; break;
        case 3: cout << "Gagal: kostum pengganti tidak ditemukan.\n"; break;
        case 4: cout << "Gagal: kostum pengganti sama dengan kostum lama.\n"; break;
        case 5: cout << "Gagal: stok kostum pengganti tidak cukup di periode itu.\n"; break;
    }
}

int main() {
    ListPenyewa LP;
    ListKostum LK;
    createListPenyewa(LP);
    createListKostum(LK);

    cout << "============================================\n";
    cout << " TUBES STRUKTUR DATA - KELOMPOK 5\n";
    cout << " Sistem Penyewaan Kostum Cosplay (MLL Tipe A)\n";
    cout << " Amanda Nabila Kirania (103062530008)\n";
    cout << " Dhya Maulinda         (103062500217)\n";
    cout << "============================================\n";

    int pilih = -1;
    string id;
    bool sudahIsiContoh = false;
    while (pilih != 0) {
        cout << "\n===== RENTAL KOSTUM COSPLAY (Final) =====\n";
        cout << "1.  Tambah penyewa\n";
        cout << "2.  Tambah kostum\n";
        cout << "3.  Tambah transaksi penyewaan\n";
        cout << "4.  Cari penyewa\n";
        cout << "5.  Cari kostum\n";
        cout << "6.  Tampilkan semua penyewa\n";
        cout << "7.  Tampilkan semua kostum\n";
        cout << "8.  Tampilkan kostum dari penyewa tertentu\n";
        cout << "9.  Isi data contoh\n";
        cout << "10. Hapus penyewa\n";
        cout << "11. Hapus kostum\n";
        cout << "12. Hapus transaksi\n";
        cout << "13. Cari transaksi\n";
        cout << "14. Tampilkan semua penyewa beserta kostumnya\n";
        cout << "15. Tampilkan semua kostum beserta penyewanya\n";
        cout << "16. Tampilkan penyewa dari kostum tertentu\n";
        cout << "17. Hitung jumlah transaksi tiap penyewa\n";
        cout << "18. Hitung jumlah transaksi kostum tertentu\n";
        cout << "19. Hitung kostum yang belum pernah disewa\n";
        cout << "20. Edit transaksi (ganti kostum)\n";
        cout << "0.  Keluar\n";
        cout << "Pilih: ";
        pilih = bacaInt();

        switch (pilih) {
        case 1: {
            infoPenyewa x;
            cout << "ID penyewa: "; cin >> x.idPenyewa;
            cin.ignore();
            cout << "Nama: "; getline(cin, x.nama);
            cout << "No. telepon: "; cin >> x.noTelp;
            cout << "Umur: "; x.umur = bacaInt();
            if (insertPenyewa(LP, x)) cout << "Penyewa ditambahkan.\n";
            else cout << "Gagal: ID penyewa sudah ada atau umur di luar 1-100.\n";
            break;
        }
        case 2: {
            infoKostum x;
            cout << "ID kostum: "; cin >> x.idKostum;
            cin.ignore();
            cout << "Model: "; getline(cin, x.model);
            cout << "Ukuran: "; cin >> x.ukuran;
            cin.ignore();
            cout << "Warna: "; getline(cin, x.warna);
            cout << "Stok: "; x.stok = bacaInt();
            cout << "Harga sewa: "; x.hargaSewa = bacaInt();
            if (insertKostum(LK, x)) cout << "Kostum ditambahkan.\n";
            else cout << "Gagal: ID kembar, stok < 1, atau harga negatif.\n";
            break;
        }
        case 3: {
            string idP, idK;
            infoTransaksi x;
            cout << "ID transaksi: "; cin >> x.idTransaksi;
            cout << "ID penyewa: "; cin >> idP;
            cout << "ID kostum: "; cin >> idK;
            cout << "Tanggal format YYYYMMDD\n";
            cout << "Tgl kirim ke penyewa: "; x.tglKirim = bacaInt();
            cout << "Tgl mulai pakai: "; x.tglMulaiPakai = bacaInt();
            cout << "Tgl kirim kembali: "; x.tglKirimBalik = bacaInt();
            cout << "Tgl diterima rental: "; x.tglTerimaKembali = bacaInt();
            pesanRelasi(insertRelasi(LP, idP, LK, idK, x));
            break;
        }
        case 4: {
            cout << "ID penyewa: "; cin >> id;
            adrPenyewa P = findPenyewa(LP, id);
            if (P != NULL) cout << "Ditemukan: " << P->info.nama << " (" << P->info.noTelp
                                   << "), umur " << P->info.umur << "\n";
            else cout << "Penyewa tidak ditemukan.\n";
            break;
        }
        case 5: {
            cout << "ID kostum: "; cin >> id;
            adrKostum K = findKostum(LK, id);
            if (K != NULL) cout << "Ditemukan: " << K->info.model << " " << K->info.ukuran << " "
                                   << K->info.warna << ", stok " << K->info.stok << "\n";
            else cout << "Kostum tidak ditemukan.\n";
            break;
        }
        case 6: {
            showAllPenyewa(LP);
            break;
        }
        case 7: {
            showAllKostum(LK);
            break;
        }
        case 8: {
            cout << "ID penyewa: "; cin >> id;
            showKostumDariPenyewa(LP, id);
            break;
        }
        case 9: {
            if (sudahIsiContoh) {
                cout << "Data contoh sudah pernah dimasukkan.\n";
            } else {
                isiDataContoh(LP, LK);
                sudahIsiContoh = true;
                cout << "Data contoh dimasukkan.\n";
            }
            break;
        }
        case 10: {
            cout << "ID penyewa: "; cin >> id;
            if (deletePenyewa(LP, id)) cout << "Penyewa dan seluruh transaksinya dihapus.\n";
            else cout << "Gagal: penyewa tidak ditemukan.\n";
            break;
        }
        case 11: {
            cout << "ID kostum: "; cin >> id;
            if (deleteKostum(LK, LP, id)) cout << "Kostum dan transaksi yang menunjuk ke kostum itu dihapus.\n";
            else cout << "Gagal: kostum tidak ditemukan.\n";
            break;
        }
        case 12: {
            string idT;
            cout << "ID penyewa: "; cin >> id;
            cout << "ID transaksi: "; cin >> idT;
            if (deleteRelasi(LP, id, idT)) cout << "Transaksi dihapus.\n";
            else cout << "Gagal: penyewa atau transaksi tidak ditemukan.\n";
            break;
        }
        case 13: {
            string idT;
            cout << "ID penyewa: "; cin >> id;
            cout << "ID transaksi: "; cin >> idT;
            adrRelasi R = findRelasi(LP, id, idT);
            if (R != NULL) {
                cout << "Ditemukan: " << R->info.idTransaksi << " | [" << R->kostum->info.idKostum << "] "
                     << R->kostum->info.model << " " << R->kostum->info.ukuran << "\n"
                     << "Kirim " << formatTanggal(R->info.tglKirim)
                     << ", mulai pakai " << formatTanggal(R->info.tglMulaiPakai)
                     << ", kirim balik " << formatTanggal(R->info.tglKirimBalik)
                     << ", diterima rental " << formatTanggal(R->info.tglTerimaKembali) << "\n";
            } else cout << "Transaksi tidak ditemukan.\n";
            break;
        }
        case 14: {
            showSemuaPenyewaDanKostum(LP);
            break;
        }
        case 15: {
            showSemuaKostumDanPenyewa(LP, LK);
            break;
        }
        case 16: {
            cout << "ID kostum: "; cin >> id;
            showPenyewaDariKostum(LP, LK, id);
            break;
        }
        case 17: {
            showJumlahRelasiSetiapPenyewa(LP);
            break;
        }
        case 18: {
            cout << "ID kostum: "; cin >> id;
            showJumlahRelasiKostum(LP, LK, id);
            break;
        }
        case 19: {
            cout << "Kostum yang belum pernah disewa: "
                 << hitungKostumTanpaRelasi(LP, LK) << "\n";
            break;
        }
        case 20: {
            string idT, idKbaru;
            cout << "ID penyewa: "; cin >> id;
            cout << "ID transaksi: "; cin >> idT;
            cout << "ID kostum pengganti: "; cin >> idKbaru;
            pesanEdit(editRelasi(LP, LK, id, idT, idKbaru));
            break;
        }
        case 0:
            break;
        default:
            cout << "Menu tidak tersedia.\n";
        }
    }
    // Dealokasi semua data sebelum program berakhir
    while (LP.first != NULL) deletePenyewa(LP, LP.first->info.idPenyewa);
    while (LK.first != NULL) deleteKostum(LK, LP, LK.first->info.idKostum);
    cout << "Program selesai.\n";
    return 0;
}
