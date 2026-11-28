#ifndef PROMO_H
#define PROMO_H

#include "data.h"

/* ===== Modul Promo (Anggota 4: Muhammad Fikri Sabilillah) ===== */
void tambahPromo(void);
void tampilPromo(void);
int  ubahStatusPromo(int id);
int  hitungDiskon(const char *kode, Tanggal hariIni);
void menuPromo(void);

/* fungsi pendukung (dipakai juga oleh laporan.c) */
int     cariPromo(const char *kode);   /* indeks atau -1            */
int     tanggalValid(Tanggal t);       /* 1 bila tanggal nyata      */
int     bandingTanggal(Tanggal a, Tanggal b); /* -1, 0, atau 1      */
Tanggal tanggalHariIni(void);          /* tanggal dari jam sistem   */
int     inputTanggal(const char *pesan, Tanggal *t); /* 0 bila EOF  */

#endif
