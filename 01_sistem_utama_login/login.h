#ifndef LOGIN_H
#define LOGIN_H

#include "data.h"
#include "util.h"

/* ===== Modul Login (Anggota 1: Rebyo Bintara Valensa) ===== */
int loginResepsionis(void);
int validasiLogin(const char *user, const char *pass);
int menuResepsionis(void);
int logout(void);
int menuUtama(void);

/* ===== Fungsi modul lain yang dipanggil dari menu =====
   Nama ini harus sama persis dengan yang dibuat anggota lain. */
void menuKamar(void);            /* Anggota 2 */
void menuPengunjung(void);       /* Anggota 3 */
void tampilDataReservasi(void);  /* Anggota 3 */
void menuPromo(void);            /* Anggota 4 */
void laporanTransaksi(void);     /* Anggota 4 */

#endif
