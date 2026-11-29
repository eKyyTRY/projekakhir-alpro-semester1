#ifndef PROMO_H
#define PROMO_H

#include "data.h"

/* ===== Modul Promo (Anggota 4: Muhammad Fikri Sabilillah) =====
   Catatan: modul ini tidak memakai pointer. String memakai
   bentuk array (char kode[]) dan struct dikirim by value. */
void tambahPromo(void);
void tampilPromo(void);
int  ubahStatusPromo(int id);
int  hitungDiskon(char kode[], Tanggal hariIni);
void menuPromo(void);

/* fungsi pendukung (dipakai juga oleh laporan.c) */
int     cariPromo(char kode[]);        /* indeks atau -1            */
int     tanggalValid(Tanggal t);       /* 1 bila tanggal nyata      */
int     bandingTanggal(Tanggal a, Tanggal b); /* -1, 0, atau 1      */
Tanggal inputTanggal(char pesan[]);    /* hari = 0 bila input habis */

#endif
