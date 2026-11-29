/* laporan.c - Anggota 4: riwayat transaksi, laporan, total pendapatan
   Versi tanpa pointer: string memakai bentuk array, struct dikirim
   dan dikembalikan by value, hasil hitung lewat return. */

#include "laporan.h"
#include "promo.h"
#include "util.h"

#include <stdio.h>
#include <string.h>

#define JUMLAH_METODE 3

/* nama metode dari kode: 1 Tunai, 2 Transfer, 3 QRIS */
static void namaMetodeLap(int kode, char hasil[])
{
    if (kode == 1)
        strcpy(hasil, "Tunai");
    else if (kode == 2)
        strcpy(hasil, "Transfer");
    else
        strcpy(hasil, "QRIS");
}

/* ------------------------------------------------------------------ */
/* Fungsi pembantu internal                                            */
/* ------------------------------------------------------------------ */
static void bersihBufferLap(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Membaca angka dalam rentang [min, max]; -1 bila input habis. */
static int bacaAngkaLap(char pesan[], int min, int max)
{
    int nilai, status;

    for (;;) {
        printf("%s", pesan);
        status = scanf("%d", &nilai);
        if (status == EOF)
            return -1;
        if (status != 1) {
            bersihBufferLap();
            printf("   [!] Input harus berupa angka.\n");
            continue;
        }
        if (nilai < min || nilai > max) {
            printf("   [!] Nilai harus antara %d dan %d.\n", min, max);
            continue;
        }
        return nilai;
    }
}

/* mencari indeks reservasi dari kode; -1 bila tidak ada */
static int cariReservasi(char kode[])
{
    int i;
    for (i = 0; i < jumlahReservasi; i++)
        if (strcmp(reservasi[i].id_reservasi, kode) == 0)
            return i;
    return -1;
}

/* mencetak satu baris tabel; data transaksi dikirim by value */
static void cetakBaris(int no, Transaksi t)
{
    int  idx = cariReservasi(t.id_reservasi);
    char rp[32], nama[50], tipe[20];

    if (idx >= 0) {
        strcpy(nama, reservasi[idx].pemesan.nama);
        strcpy(tipe, reservasi[idx].tipe);
    } else {
        strcpy(nama, "-");
        strcpy(tipe, "-");
    }

    formatRupiah(t.total_bayar, rp);
    printf(" %-3d %-9s %-14.14s %-9s %02d-%02d-%04d %11s %-9s %s\n",
           no, t.id_reservasi, nama, tipe,
           t.tgl_transaksi.hari, t.tgl_transaksi.bulan, t.tgl_transaksi.tahun,
           rp, t.metode, t.status);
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
    int  i, m;
    char nama[10];

    for (m = 0; m < JUMLAH_METODE; m++) {
        total[m] = 0;
        jumlah[m] = 0;
    }
    for (i = 0; i < jumlahTransaksi; i++) {
        if (strcmp(transaksi[i].status, "LUNAS") != 0)
            continue;                        /* hanya transaksi lunas */
        for (m = 0; m < JUMLAH_METODE; m++) {
            namaMetodeLap(m + 1, nama);
            if (strcmp(transaksi[i].metode, nama) == 0) {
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
        cetakBaris(i + 1, transaksi[i]);
    printf(" ----------------------------------------------------------------------------\n");
}

/* filter.hari == 0 berarti tampilkan semua tanggal */
void riwayatTransaksi(Tanggal filter)
{
    int i, tampil = 0, pakaiFilter;
    long pendapatan = 0;
    char rp[32];

    pakaiFilter = (filter.hari != 0);
    if (!pakaiFilter)
        printf("\n===================== RIWAYAT TRANSAKSI (SEMUA) ====================\n");
    else
        printf("\n=============== RIWAYAT TRANSAKSI TANGGAL %02d-%02d-%04d ===============\n",
               filter.hari, filter.bulan, filter.tahun);

    cetakKepala();
    for (i = 0; i < jumlahTransaksi; i++) {
        if (pakaiFilter && bandingTanggal(transaksi[i].tgl_transaksi, filter) != 0)
            continue;                         /* lewati tanggal lain */
        tampil++;
        cetakBaris(tampil, transaksi[i]);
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
    char rp[32], nama[10];

    rekapMetode(totalMetode, jumlahMetode);       /* array sebagai parameter */
    for (m = 0; m < JUMLAH_METODE; m++)
        lunas += jumlahMetode[m];

    printf("\n========== LAPORAN PENDAPATAN HOTEL ==========\n");
    printf("   %-10s %-10s %s\n", "Metode", "Transaksi", "Pendapatan");
    printf("   ----------------------------------------\n");
    for (m = 0; m < JUMLAH_METODE; m++) {
        namaMetodeLap(m + 1, nama);
        formatRupiah(totalMetode[m], rp);
        printf("   %-10s %-10d Rp %s\n", nama, jumlahMetode[m], rp);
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
    Tanggal tgl, semua;

    semua.hari = 0;
    semua.bulan = 0;
    semua.tahun = 0;

    do {
        printf("\n========== LAPORAN TRANSAKSI ==========\n");
        printf("   1. Seluruh Transaksi + Total\n");
        printf("   2. Laporan per Tanggal\n");
        printf("   3. Laporan Pendapatan Hotel\n");
        printf("   0. Kembali\n");
        pilihan = bacaAngkaLap("   Pilih menu: ", 0, 3);
        if (pilihan == -1)
            return;

        switch (pilihan) {
        case 1:
            printf("   (cetakan laporan ke-%d)\n", ++cetakanKe);
            riwayatTransaksi(semua);
            break;
        case 2:
            tgl = inputTanggal("   Tanggal laporan (D M Y): ");
            if (tgl.hari == 0)
                return;
            printf("   (cetakan laporan ke-%d)\n", ++cetakanKe);
            riwayatTransaksi(tgl);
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
