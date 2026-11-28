#include "data.h"

/* =====================================================================
   data.c - definisi array global dan data awal (bersama / Anggota 1)
   ===================================================================== */

/* Data awal: tipe kamar */
Kamar kamar[MAX_KAMAR] = {
    {1, "Standard", 250000, "AC, TV, WiFi", 8},
    {2, "Deluxe", 450000, "AC, TV, WiFi, Sarapan", 5},
    {3, "Suite", 900000, "AC, TV, WiFi, Sarapan, Bathtub", 2}
};
int jumlahKamar = 3;

Reservasi reservasi[MAX_RESERVASI];
int jumlahReservasi = 0;

Transaksi transaksi[MAX_TRANSAKSI];
int jumlahTransaksi = 0;

/* Data awal: satu promo contoh */
Promo promo[MAX_PROMO] = {
    {1, "HEMAT10", 10, {31, 12, 2026}, 1}
};
int jumlahPromo = 1;

/* Data awal: akun resepsionis */
Resepsionis resepsionis[MAX_RESEPSIONIS] = {
    {1, "admin", "admin123"},
    {2, "resepsionis", "hotel123"}
};
int jumlahResepsionis = 2;
