/* laporan.c - Anggota 4: riwayat transaksi, laporan, total pendapatan */

#include "laporan.h"
#include "promo.h"

#include <stdio.h>
#include <string.h>

#define JUMLAH_METODE 3

static const char *namaMetode[JUMLAH_METODE] = {"Tunai", "Transfer", "QRIS"};

/* ------------------------------------------------------------------ */
/* Fungsi pembantu internal                                            */
/* ------------------------------------------------------------------ */
static void bersihBufferLap(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

static int bacaAngkaLap(const char *pesan, int min, int max, int *hasil)
{
    int nilai, status;

    for (;;) {
        printf("%s", pesan);
        status = scanf("%d", &nilai);
        if (status == EOF)
            return 0;
        if (status != 1) {
            bersihBufferLap();
            printf("   [!] Input harus berupa angka.\n");
            continue;
        }
        if (nilai < min || nilai > max) {
            printf("   [!] Nilai harus antara %d dan %d.\n", min, max);
            continue;
        }
        *hasil = nilai;
        return 1;
    }
}

/* 2430000 -> "2.430.000" (hasil ditulis ke buf) */
static void formatRupiah(long angka, char *buf)
{
    char mentah[24], hasil[32];
    int n, i, j = 0;

    sprintf(mentah, "%ld", angka);
    n = (int)strlen(mentah);
    for (i = 0; i < n; i++) {
        hasil[j++] = mentah[i];
        if ((n - i - 1) % 3 == 0 && i != n - 1)
            hasil[j++] = '.';
    }
    hasil[j] = '\0';
    strcpy(buf, hasil);
}

/* mencari reservasi dari kode; mengembalikan pointer atau NULL */
static const Reservasi *cariReservasi(const char *kode)
{
    int i;
    for (i = 0; i < jumlahReservasi; i++)
        if (strcmp(reservasi[i].id_reservasi, kode) == 0)
            return &reservasi[i];
    return NULL;
}

/* mencetak satu baris tabel; data dibaca lewat pointer */
static void cetakBaris(int no, const Transaksi *t)
{
    const Reservasi *r = cariReservasi(t->id_reservasi);
    char rp[32];

    formatRupiah(t->total_bayar, rp);
    printf(" %-3d %-9s %-14.14s %-9s %02d-%02d-%04d %11s %-9s %s\n",
           no, t->id_reservasi,
           r ? r->pemesan.nama : "-",
           r ? r->tipe : "-",
           t->tgl_transaksi.hari, t->tgl_transaksi.bulan, t->tgl_transaksi.tahun,
           rp, t->metode, t->status);
}

static void cetakKepala(void)
{
    printf(" %-3s %-9s %-14s %-9s %-10s %11s %-9s %s\n",
           "No", "Kode", "Pemesan", "Tipe", "Tanggal", "Total", "Metode", "Status");
    printf(" ----------------------------------------------------------------------------\n");
}

/* mengisi total[] dan jumlah[] per metode: array sebagai parameter */
static void rekapMetode(long total[], int jumlah[])
{
    int i, m;

    for (m = 0; m < JUMLAH_METODE; m++) {
        total[m] = 0;
        jumlah[m] = 0;
    }
    for (i = 0; i < jumlahTransaksi; i++) {
        if (strcmp(transaksi[i].status, "LUNAS") != 0)
            continue;                        /* hanya transaksi lunas */
        for (m = 0; m < JUMLAH_METODE; m++) {
            if (strcmp(transaksi[i].metode, namaMetode[m]) == 0) {
                total[m] += transaksi[i].total_bayar;
                jumlah[m]++;
                break;                       /* metode ketemu, keluar loop dalam */
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* Fungsi utama modul laporan                                          */
/* ------------------------------------------------------------------ */
long hitungTotalPendapatan(void)
{
    long total = 0;
    int i;

    for (i = 0; i < jumlahTransaksi; i++)
        if (strcmp(transaksi[i].status, "LUNAS") == 0)
            total += transaksi[i].total_bayar;
    return total;
}

void tampilDataTransaksi(void)
{
    int i;

    printf("\n======================== DATA SELURUH TRANSAKSI ========================\n");
    if (jumlahTransaksi == 0) {
        printf("   Belum ada transaksi.\n");
        return;
    }
    cetakKepala();
    for (i = 0; i < jumlahTransaksi; i++)
        cetakBaris(i + 1, &transaksi[i]);
    printf(" ----------------------------------------------------------------------------\n");
}

void riwayatTransaksi(const Tanggal *filter)
{
    int i, tampil = 0;
    long pendapatan = 0;
    char rp[32];

    if (filter == NULL)
        printf("\n===================== RIWAYAT TRANSAKSI (SEMUA) ====================\n");
    else
        printf("\n=============== RIWAYAT TRANSAKSI TANGGAL %02d-%02d-%04d ===============\n",
               filter->hari, filter->bulan, filter->tahun);

    cetakKepala();
    for (i = 0; i < jumlahTransaksi; i++) {
        if (filter != NULL && bandingTanggal(transaksi[i].tgl_transaksi, *filter) != 0)
            continue;                         /* lewati tanggal lain */
        tampil++;
        cetakBaris(tampil, &transaksi[i]);
        if (strcmp(transaksi[i].status, "LUNAS") == 0)
            pendapatan += transaksi[i].total_bayar;
    }
    if (tampil == 0) {
        printf("   Tidak ada transaksi.\n");
        return;
    }
    formatRupiah(pendapatan, rp);
    printf(" ----------------------------------------------------------------------------\n");
    printf("   Jumlah transaksi : %d\n", tampil);
    printf("   Total pendapatan : Rp %s\n", rp);
}

long laporanPendapatan(void)
{
    long totalMetode[JUMLAH_METODE];
    int  jumlahMetode[JUMLAH_METODE];
    long total = hitungTotalPendapatan();
    int  m, lunas = 0;
    char rp[32];

    rekapMetode(totalMetode, jumlahMetode);       /* array sebagai parameter */
    for (m = 0; m < JUMLAH_METODE; m++)
        lunas += jumlahMetode[m];

    printf("\n========== LAPORAN PENDAPATAN HOTEL ==========\n");
    printf("   %-10s %-10s %s\n", "Metode", "Transaksi", "Pendapatan");
    printf("   ----------------------------------------\n");
    for (m = 0; m < JUMLAH_METODE; m++) {
        formatRupiah(totalMetode[m], rp);
        printf("   %-10s %-10d Rp %s\n", namaMetode[m], jumlahMetode[m], rp);
    }
    printf("   ----------------------------------------\n");
    formatRupiah(total, rp);
    printf("   Jumlah transaksi lunas : %d\n", lunas);
    printf("   Total pendapatan       : Rp %s\n", rp);
    return total;
}

void laporanTransaksi(void)
{
    static int cetakanKe = 0;         /* nilai bertahan antarpanggilan */
    int pilihan;
    Tanggal tgl;

    do {
        printf("\n========== LAPORAN TRANSAKSI ==========\n");
        printf("   1. Seluruh Transaksi + Total\n");
        printf("   2. Laporan per Tanggal\n");
        printf("   3. Laporan Pendapatan Hotel\n");
        printf("   0. Kembali\n");
        if (!bacaAngkaLap("   Pilih menu: ", 0, 3, &pilihan))
            return;

        switch (pilihan) {
        case 1:
            printf("   (cetakan laporan ke-%d)\n", ++cetakanKe);
            riwayatTransaksi(NULL);
            break;
        case 2:
            if (!inputTanggal("   Tanggal laporan (D M Y): ", &tgl))
                return;
            printf("   (cetakan laporan ke-%d)\n", ++cetakanKe);
            riwayatTransaksi(&tgl);
            break;
        case 3:
            printf("   (cetakan laporan ke-%d)\n", ++cetakanKe);
            laporanPendapatan();
            break;
        case 0:
            printf("   Kembali ke menu resepsionis.\n");
            break;
        }
    } while (pilihan != 0);
}
