#ifndef RESERVASI_H
#define RESERVASI_H

#include "data.h"

/* ===== Modul Reservasi (Anggota 3: Adzra Naylatul Izzah) =====
   Catatan: semua fungsi di modul ini TIDAK memakai pointer.
   String memakai bentuk array (char kode[]), struct dikirim
   dan dikembalikan dengan cara biasa (by value). */

void      menuPengunjung(void);
void      tampilKatalog(void);
int       cekKetersediaan(int idKamar, int jumlah);
int       validasiTanggal(Tanggal in, Tanggal out);
int       hitungMalam(Tanggal in, Tanggal out);
Pengunjung inputDataPengunjung(void);
void      prosesReservasi(void);
void      cekStatusReservasi(char kode[]);
void      buatIdReservasi(char hasil[]);
int       cariReservasi(char kode[]);
void      tampilDataReservasi(void);   /* dipanggil menu resepsionis */

#endif
