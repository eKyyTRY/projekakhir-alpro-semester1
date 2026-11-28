#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "data.h"

/* ===== Modul Transaksi (Anggota 3: Adzra Naylatul Izzah) ===== */
void hitungTotalHarga(long harga, int malam, int kamar, int diskon,
                      long *sub, long *pot, long *total);
int  prosesPembayaran(long total, Transaksi *t);
int  simpanTransaksi(Transaksi t);
void buatIdTransaksi(char *hasil);
int  cariTransaksi(const char *idReservasi);
void cetakNota(const Reservasi *r, const Transaksi *t);

#endif
