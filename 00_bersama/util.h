#ifndef UTIL_H
#define UTIL_H

#include "data.h"

/* =====================================================================
   util.h - fungsi bantu input/format yang dipakai bersama antar-modul
   ===================================================================== */

/* Membuang sisa karakter di buffer input sampai Enter */
void bersihkanBuffer(void);

/* Membaca satu baris teks (membuang spasi awal/akhir). Return panjang. */
int bacaBaris(char prompt[], char buf[], int ukuran);

/* Membaca bilangan bulat dalam rentang [min, max] */
int bacaAngka(char prompt[], int min, int max);

/* Membaca bilangan bulat minimal min */
long bacaLong(char prompt[], long min);

/* Membaca jawaban Y/T dan mengembalikan 'Y' atau 'T' */
char bacaYT(char prompt[]);

/* Mengubah string menjadi huruf besar semua */
void ubahKeBesar(char s[]);

/* Mengubah 250000 menjadi "250.000" */
void formatRupiah(long angka, char out[]);

#endif
