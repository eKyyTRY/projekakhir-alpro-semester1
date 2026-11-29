#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "data.h"

/* ===== Modul Transaksi (Anggota 3: Adzra Naylatul Izzah) =====
   Catatan: semua fungsi di modul ini TIDAK memakai pointer.
   Hasil perhitungan dikembalikan lewat return, dan struct
   dikirim/dikembalikan dengan cara biasa (by value). */

long hitungSubtotal(long harga, int malam, int kamar);
long hitungPotongan(long subtotal, int diskon);
long hitungTotalHarga(long harga, int malam, int kamar, int diskon);
int  prosesPembayaran(long total);
void namaMetode(int kode, char hasil[]);
int  simpanTransaksi(Transaksi t);
void buatIdTransaksi(char hasil[]);
int  cariTransaksi(char idReservasi[]);
void cetakNota(Reservasi r, Transaksi t);

#endif
