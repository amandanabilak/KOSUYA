# KOSUYA
Sistem Penyewaan Kostum Cosplay berbasis C++ menggunakan Multi Linked List (MLL) Tipe A. Mengelola data penyewa, kostum, dan transaksi dengan validasi tanggal serta stok harian. Tubes Struktur Data Kelompok 5, S1 Teknologi Informasi, Telkom University Jakarta.

# KOSUYA — Sistem Penyewaan Kostum Cosplay (C++)

Program terminal untuk mengelola penyewaan kostum cosplay menggunakan struktur data **Multi Linked List (MLL) Tipe A** dengan bahasa C++. Dibuat sebagai Tugas Besar Mata Kuliah Struktur Data (CBK2BAB4), Kelompok 5, S1 Teknologi Informasi, Telkom University Jakarta.

## Anggota Kelompok 5
- **Amanda Nabila Kirania** (103062530008) — List Parent (Penyewa), tampilan gabungan, edit relasi
- **Dhya Maulinda** (103062500217) — List Child (Kostum), tampilan kostum/penyewa, fungsi count
- *List Relasi (Transaksi), validasi tanggal & stok, serta integrasi program dikerjakan bersama.*

## Struktur Data (MLL Tipe A)
- **Parent (Single Linked List):** `ListPenyewa` (ID unik, nama, no. telepon, umur 1–100)
- **Child (Single Linked List):** `ListKostum` (ID unik, model, ukuran, warna, stok ≥ 1, harga ≥ 0)
- **Relasi (di tiap node Parent):** `infoTransaksi` (ID transaksi unik, 4 tanggal format `YYYYMMDD`, pointer ke node `ListKostum`)

## Fitur Utama (Menu 0–20)
1. **CRUD Data:** Tambah, cari, tampilkan, dan hapus Penyewa, Kostum, dan Transaksi.
2. **Validasi Otomatis:**
   - Cek ID kembar (case-sensitive) dan batas nilai (umur, stok, harga).
   - Validasi format tanggal `YYYYMMDD` (termasuk tahun kabisat) dan urutan `kirim <= pakai <= kirim balik <= diterima`.
   - Validasi ketersediaan stok harian pada seluruh periode sewa (inklusif).
3. **Tampilan Gabungan & Statistik:** Relasi penyewa↔kostum, hitung transaksi per penyewa/kostum, dan hitung kostum yang belum pernah disewa.
4. **Edit Transaksi:** Mengganti kostum pada transaksi tertentu dengan validasi stok ulang.
5. **Data Contoh:** Menu `9` untuk mengisi data awal (P01–P03, K01–K03, T01–T03) sekali per sesi.

## Struktur File
- `main.cpp` — Program utama, menu, input aman (`bacaInt()`), dan data contoh
- `mll.h` — Header gabungan (`penyewa.h`, `kostum.h`, `relasi.h`)
- `penyewa.h` / `penyewa.cpp` — Operasi List Parent
- `kostum.h` / `kostum.cpp` — Operasi List Child
- `relasi.h` / `relasi.cpp` — Operasi List Relasi, validasi tanggal/stok, hitung, dan edit

## Cara Compile & Menjalankan
Pastikan `g++` sudah terpasang, lalu jalankan perintah berikut di dalam folder `RentalKostum_Kelompok5`:

```bash
# Linux / macOS
g++ -Wall -Wextra -std=c++11 main.cpp penyewa.cpp kostum.cpp relasi.cpp -o rental
./rental

# Windows (Command Prompt / PowerShell)
g++ -Wall -Wextra -std=c++11 main.cpp penyewa.cpp kostum.cpp relasi.cpp -o rental.exe
.\rental.exe
