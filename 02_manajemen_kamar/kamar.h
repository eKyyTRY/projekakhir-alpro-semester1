#ifndef KAMAR_H
#define KAMAR_H

#include "data.h"

/* ===== Modul Manajemen Kamar (Anggota 2: Muhamad Rezky Ananda Putra) ===== */
int  cariKamar(int id);
int  cariKamarTipe(char tipe[]);
void tampilKamar(void);
void tambahKamar(void);
int  updateKamar(int id);
int  hapusKamar(int id);
void kurangiStok(int idx, int jumlah);
void menuKamar(void);

#endif
