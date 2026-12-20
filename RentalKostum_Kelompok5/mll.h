/*
 * ============================================================
 *  TUGAS BESAR STRUKTUR DATA - FINAL (PROGRESS 3 - 100%)
 *  SISTEM PENYEWAAN KOSTUM COSPLAY (MLL TIPE A)
 * ------------------------------------------------------------
 *  Kelompok 5 - S1 Teknologi Informasi
 *  Telkom University Jakarta
 *  1. Amanda Nabila Kirania  (103062530008)
 *  2. Dhya Maulinda          (103062500217)
 * ============================================================
 */
#ifndef MLL_H
#define MLL_H

/*
   SISTEM PENYEWAAN KOSTUM COSPLAY - MLL TIPE A
   Parent : Penyewa  (List Penyewa)       -> penyewa.h
   Child  : Kostum   (List Kostum)        -> kostum.h
   Relasi : Transaksi Penyewaan, list-nya -> relasi.h
            menempel di setiap node Penyewa dan tiap node relasi
            menunjuk ke satu node Kostum.
*/

#include "penyewa.h"
#include "kostum.h"
#include "relasi.h"

#endif
