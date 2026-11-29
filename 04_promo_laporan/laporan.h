#ifndef LAPORAN_H
#define LAPORAN_H

#include "data.h"

/* ===== Modul Laporan (Anggota 4: Muhammad Fikri Sabilillah) =====
   Catatan: modul ini tidak memakai pointer. Filter tanggal
   dikirim by value; hari = 0 berarti semua tanggal. */
void tampilDataTransaksi(void);
void riwayatTransaksi(Tanggal filter);         /* hari = 0 -> semua tanggal */
long laporanPendapatan(void);                  /* tampil + kembalikan total */
long hitungTotalPendapatan(void);              /* diam; untuk dashboard   */
void laporanTransaksi(void);                   /* menu laporan resepsionis */

#endif
