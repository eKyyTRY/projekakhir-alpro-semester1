#ifndef LAPORAN_H
#define LAPORAN_H

#include "data.h"

/* ===== Modul Laporan (Anggota 4: Muhammad Fikri Sabilillah) ===== */
void tampilDataTransaksi(void);
void riwayatTransaksi(const Tanggal *filter);  /* NULL = semua tanggal */
long laporanPendapatan(void);                  /* tampil + kembalikan total */
long hitungTotalPendapatan(void);              /* diam; untuk dashboard   */
void laporanTransaksi(void);                   /* menu laporan resepsionis */

#endif
