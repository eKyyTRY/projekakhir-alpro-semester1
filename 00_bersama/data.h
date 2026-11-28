#ifndef DATA_H
#define DATA_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* =====================================================================
   HOTEL BOOKING AND MANAGEMENT SYSTEM - KELOMPOK 5
   data.h  : struct, konstanta, dan deklarasi array global (bersama)
   ===================================================================== */

#define MAX_KAMAR 20
#define MAX_RESERVASI 100
#define MAX_TRANSAKSI 100
#define MAX_PROMO 20
#define MAX_RESEPSIONIS 3

typedef struct {
    int hari, bulan, tahun;
} Tanggal;

typedef struct {
    int id_kamar;
    char tipe[20];
    long harga;
    char fasilitas[100];
    int tersedia;
} Kamar;

typedef struct {
    char nama[50];
    char telepon[16];
} Pengunjung;

typedef struct {
    char id_reservasi[12];
    Pengunjung pemesan;
    int id_kamar;
    char tipe[20];
    Tanggal checkin, checkout;
    int malam;
    int jumlah_kamar;
    long total_harga;
    char status[15];
} Reservasi;

typedef struct {
    char id_transaksi[12];
    char id_reservasi[12];
    int diskon;
    long total_bayar;
    char metode[15];
    char status[15];
    Tanggal tgl_transaksi;
} Transaksi;

typedef struct {
    int id_promo;
    char kode[15];
    int persen;
    Tanggal berlaku_sampai;
    int aktif;
} Promo;

typedef struct {
    int id_resepsionis;
    char username[20];
    char password[20];
} Resepsionis;

/* Array global dan counter (didefinisikan sekali di data.c) */
extern Kamar kamar[MAX_KAMAR];
extern int jumlahKamar;
extern Reservasi reservasi[MAX_RESERVASI];
extern int jumlahReservasi;
extern Transaksi transaksi[MAX_TRANSAKSI];
extern int jumlahTransaksi;
extern Promo promo[MAX_PROMO];
extern int jumlahPromo;
extern Resepsionis resepsionis[MAX_RESEPSIONIS];
extern int jumlahResepsionis;

#endif
