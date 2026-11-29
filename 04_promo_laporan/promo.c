/* promo.c - Anggota 4: pengelolaan dan validasi kode promo */

#include "promo.h"

#include <stdio.h>
#include <string.h>

/* array berinisialisasi (Praktikum 9): jumlah hari tiap bulan */
static int hariPerBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

/* ------------------------------------------------------------------ */
/* Fungsi pembantu internal (static: hanya dikenal file ini)           */
/* ------------------------------------------------------------------ */
static void bersihBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* membaca bilangan bulat dalam rentang [min, max]; -1 bila input habis */
static int bacaAngka(char pesan[], int min, int max)
{
    int nilai, status;

    for (;;) {
        printf("%s", pesan);
        status = scanf("%d", &nilai);
        if (status == EOF)
            return -1;
        if (status != 1) {                 /* bukan angka */
            bersihBuffer();
            printf("   [!] Input harus berupa angka.\n");
            continue;                      /* ulangi (Praktikum 6) */
        }
        if (nilai < min || nilai > max) {
            printf("   [!] Nilai harus antara %d dan %d.\n", min, max);
            continue;
        }
        return nilai;                      /* hasil lewat return, bukan pointer */
    }
}

static void hurufBesar(char s[])           /* string -> HURUF BESAR */
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] = (char)(s[i] - 'a' + 'A');
}

/* ------------------------------------------------------------------ */
/* Fungsi tanggal pendukung                                            */
/* ------------------------------------------------------------------ */
int tanggalValid(Tanggal t)
{
    int maks;
    int kabisat = (t.tahun % 4 == 0 && t.tahun % 100 != 0) || (t.tahun % 400 == 0);

    if (t.tahun < 1 || t.bulan < 1 || t.bulan > 12 || t.hari < 1)
        return 0;
    maks = hariPerBulan[t.bulan - 1];
    if (t.bulan == 2 && kabisat)
        maks++;
    return t.hari <= maks;
}

int bandingTanggal(Tanggal a, Tanggal b)
{
    if (a.tahun != b.tahun) {
        if (a.tahun < b.tahun) return -1;
        return 1;
    }
    if (a.bulan != b.bulan) {
        if (a.bulan < b.bulan) return -1;
        return 1;
    }
    if (a.hari != b.hari) {
        if (a.hari < b.hari) return -1;
        return 1;
    }
    return 0;
}

/* Membaca tanggal D M Y. Tanggal bernilai 0 (hari = 0) berarti input habis. */
Tanggal inputTanggal(char pesan[])
{
    Tanggal t;
    int status;

    t.hari = 0;
    t.bulan = 0;
    t.tahun = 0;

    do {
        printf("%s", pesan);
        status = scanf("%d %d %d", &t.hari, &t.bulan, &t.tahun);
        if (status == EOF) {
            t.hari = 0;
            return t;
        }
        if (status != 3) {
            bersihBuffer();
            printf("   [!] Format tanggal: D M Y (contoh: 31 12 2026).\n");
            t.hari = 0;
            continue;
        }
        if (!tanggalValid(t))
            printf("   [!] Tanggal tidak nyata.\n");
    } while (status != 3 || !tanggalValid(t));

    return t;
}

/* ------------------------------------------------------------------ */
/* Pencarian promo                                                     */
/* ------------------------------------------------------------------ */
int cariPromo(char kode[])
{
    int i;
    for (i = 0; i < jumlahPromo; i++)
        if (strcmp(kode, promo[i].kode) == 0)
            return i;
    return -1;
}

/* ------------------------------------------------------------------ */
/* Fungsi utama modul promo                                            */
/* ------------------------------------------------------------------ */
void tambahPromo(void)
{
    static int tambahanSesiIni = 0;   /* variabel statis (Praktikum 8) */
    Promo baru;
    int i, maksId = 0;

    printf("\n--------- TAMBAH PROMO ---------\n");
    if (jumlahPromo >= MAX_PROMO) {
        printf("   [!] Data promo penuh (maks %d). Penambahan dibatalkan.\n", MAX_PROMO);
        return;
    }

    /* kode promo: huruf besar, tidak boleh ganda */
    for (;;) {
        printf("   Kode promo (tanpa spasi) : ");
        if (scanf("%14s", baru.kode) != 1)
            return;
        hurufBesar(baru.kode);
        if (strlen(baru.kode) < 3) {
            printf("   [!] Kode minimal 3 karakter.\n");
            continue;
        }
        if (cariPromo(baru.kode) != -1) {
            printf("   [!] Kode %s sudah ada. Gunakan kode lain.\n", baru.kode);
            continue;
        }
        break;                         /* kode sah */
    }

    baru.persen = bacaAngka("   Persentase diskon (1-100): ", 1, 100);
    if (baru.persen == -1)
        return;
    baru.berlaku_sampai = inputTanggal("   Berlaku sampai (D M Y)   : ");
    if (baru.berlaku_sampai.hari == 0)
        return;

    for (i = 0; i < jumlahPromo; i++)  /* id baru = id terbesar + 1 */
        if (promo[i].id_promo > maksId)
            maksId = promo[i].id_promo;
    baru.id_promo = maksId + 1;
    baru.aktif = 1;

    promo[jumlahPromo] = baru;
    jumlahPromo++;
    tambahanSesiIni++;

    printf("   [OK] Promo %s (%d%%) berhasil ditambahkan.\n", baru.kode, baru.persen);
    printf("   Promo ditambahkan pada sesi ini: %d\n", tambahanSesiIni);
}

void tampilPromo(void)
{
    int  i;
    char status[10];

    printf("\n=========================== DAFTAR PROMO ==========================\n");
    if (jumlahPromo == 0) {
        printf("   Belum ada promo.\n");
        return;
    }
    printf(" %-3s %-12s %-8s %-14s %-10s\n", "ID", "Kode", "Diskon", "Berlaku s/d", "Status");
    printf(" ------------------------------------------------------------------\n");
    for (i = 0; i < jumlahPromo; i++) {
        if (promo[i].aktif)
            strcpy(status, "AKTIF");
        else
            strcpy(status, "NONAKTIF");
        printf(" %-3d %-12s %3d%%     %02d-%02d-%04d     %-10s\n",
               promo[i].id_promo, promo[i].kode, promo[i].persen,
               promo[i].berlaku_sampai.hari, promo[i].berlaku_sampai.bulan,
               promo[i].berlaku_sampai.tahun, status);
    }
    printf(" ------------------------------------------------------------------\n");
    printf("   Jumlah promo : %d\n", jumlahPromo);
}

int ubahStatusPromo(int id)
{
    int i;

    for (i = 0; i < jumlahPromo; i++) {
        if (promo[i].id_promo == id) {
            promo[i].aktif = !promo[i].aktif;     /* 1 <-> 0 */
            return 1;
        }
    }
    return 0;                                      /* ID tidak ditemukan */
}

int hitungDiskon(char kode[], Tanggal hariIni)
{
    char salinan[15];
    int idx, i;

    if (strlen(kode) == 0)                        /* kode kosong: tanpa diskon */
        return 0;

    /* salin maksimal 14 karakter, lalu seragamkan huruf besar */
    i = 0;
    while (kode[i] != '\0' && i < 14) {
        salinan[i] = kode[i];
        i++;
    }
    salinan[i] = '\0';
    hurufBesar(salinan);

    idx = cariPromo(salinan);
    if (idx == -1) {
        printf("   [!] Kode promo %s tidak ditemukan. Lanjut tanpa diskon.\n", salinan);
        return 0;
    }
    if (!promo[idx].aktif) {
        printf("   [!] Promo %s sedang nonaktif. Lanjut tanpa diskon.\n", salinan);
        return 0;
    }
    if (bandingTanggal(hariIni, promo[idx].berlaku_sampai) > 0) {
        printf("   [!] Promo %s sudah kedaluwarsa. Lanjut tanpa diskon.\n", salinan);
        return 0;
    }
    printf("   [OK] Promo %s diterapkan (%d%%)\n", salinan, promo[idx].persen);
    return promo[idx].persen;
}

void menuPromo(void)
{
    int pilihan, id;

    do {
        printf("\n========== KELOLA PROMO ==========\n");
        printf("   1. Lihat Daftar Promo\n");
        printf("   2. Tambah Promo\n");
        printf("   3. Aktif/Nonaktifkan Promo\n");
        printf("   0. Kembali\n");
        pilihan = bacaAngka("   Pilih menu: ", 0, 3);
        if (pilihan == -1)
            return;

        switch (pilihan) {
        case 1:
            tampilPromo();
            break;
        case 2:
            tambahPromo();
            break;
        case 3:
            tampilPromo();
            if (jumlahPromo == 0)
                break;
            id = bacaAngka("   Masukkan ID promo: ", 1, 9999);
            if (id == -1)
                return;
            if (ubahStatusPromo(id))
                printf("   [OK] Status promo ID %d diubah.\n", id);
            else
                printf("   [!] ID promo tidak ditemukan.\n");
            break;
        case 0:
            printf("   Kembali ke menu resepsionis.\n");
            break;
        }
    } while (pilihan != 0);
}
