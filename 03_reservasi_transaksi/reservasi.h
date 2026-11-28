#ifndef RESERVASI_H
#define RESERVASI_H

#include "data.h"

/* ===== Modul Reservasi (Anggota 3: Adzra Naylatul Izzah) ===== */
void    menuPengunjung(void);
void    tampilKatalog(void);
int     cekKetersediaan(int idKamar, int jumlah);
int     validasiTanggal(Tanggal in, Tanggal out);
int     hitungMalam(Tanggal in, Tanggal out);
int     inputDataPengunjung(Pengunjung *p);
void    prosesReservasi(void);
void    cekStatusReservasi(const char *kode);
void    buatIdReservasi(char *hasil);
int     cariReservasi(const char *kode);
Tanggal ambilTanggalHariIni(void);
void    tampilDataReservasi(void);   /* dipanggil menu resepsionis */

#endif
