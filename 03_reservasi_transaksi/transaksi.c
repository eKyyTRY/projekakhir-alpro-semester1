/* transaksi.c - Modul Transaksi (Anggota 3: Adzra Naylatul Izzah) */

#include "transaksi.h"
#include "util.h"

#include <stdio.h>
#include <string.h>

/* ---------- Perhitungan ---------- */
void hitungTotalHarga(long harga, int malam, int kamar, int diskon,
                      long *sub, long *pot, long *total)
{
    *sub   = harga * (long)malam * (long)kamar;
    *pot   = *sub * diskon / 100;
    *total = *sub - *pot;
}

/* ---------- Pembayaran (simulasi) ---------- */
int prosesPembayaran(long total, Transaksi *t)
{
    int  metode;
    long uang, kembalian;
    char rp[32];

    formatRupiah(total, rp);
    printf("\n ============ PEMBAYARAN ============\n");
    printf("   Total tagihan : Rp %s\n", rp);
    printf("   Metode:\n");
    printf("     1. Tunai\n");
    printf("     2. Transfer\n");
    printf("     3. QRIS\n");
    printf("     0. Batalkan pembayaran\n");
    metode = bacaAngka("   Pilih metode : ", 0, 3);

    switch (metode) {
    case 0:
        return 0;

    case 1:                                     /* tunai: uang harus cukup */
        strcpy(t->metode, "Tunai");
        while (1) {
            uang = bacaLong("   Uang dibayar (0=batal) : ", 0);
            if (uang == 0)
                return 0;
            if (uang >= total)
                break;
            formatRupiah(total - uang, rp);
            printf("   [!] Uang kurang Rp %s. Ulangi.\n", rp);
        }
        kembalian = uang - total;
        formatRupiah(kembalian, rp);
        printf("   Kembalian    : Rp %s\n", rp);
        break;

    case 2:                                     /* transfer: konfirmasi nominal */
        strcpy(t->metode, "Transfer");
        formatRupiah(total, rp);
        printf("   Transfer ke rekening hotel 123-456-789 (a.n. Hotel)\n");
        printf("   Nominal : Rp %s\n", rp);
        if (bacaYT("   Sudah transfer sesuai nominal (Y/T)? ") == 'T')
            return 0;
        break;

    case 3:                                     /* QRIS: konfirmasi nominal */
        strcpy(t->metode, "QRIS");
        formatRupiah(total, rp);
        printf("   Scan QRIS hotel, nominal : Rp %s\n", rp);
        if (bacaYT("   Sudah membayar via QRIS (Y/T)? ") == 'T')
            return 0;
        break;
    }

    t->total_bayar = total;
    strcpy(t->status, "LUNAS");
    printf("   [OK] Pembayaran LUNAS.\n");
    return 1;
}

/* ---------- Penyimpanan ---------- */
int simpanTransaksi(Transaksi t)
{
    if (jumlahTransaksi >= MAX_TRANSAKSI) {
        printf("   [!] Data transaksi penuh.\n");
        return 0;
    }
    transaksi[jumlahTransaksi] = t;
    jumlahTransaksi++;
    return 1;
}

/* ---------- Kode transaksi ---------- */
void buatIdTransaksi(char *hasil)
{
    static int urut = 0;            /* nilai bertahan antarpanggilan */
    urut++;
    sprintf(hasil, "TRX-%04d", urut);
}

/* ---------- Pencarian ---------- */
int cariTransaksi(const char *idReservasi)
{
    int i;
    for (i = 0; i < jumlahTransaksi; i++) {
        if (strcmp(transaksi[i].id_reservasi, idReservasi) == 0)
            return i;
    }
    return -1;
}

/* ---------- Nota (data dibaca lewat pointer) ---------- */
void cetakNota(const Reservasi *r, const Transaksi *t)
{
    long potongan = r->total_harga * t->diskon / 100;
    char rpSub[32], rpPot[32], rpTot[32], labelDiskon[20];

    formatRupiah(r->total_harga, rpSub);
    formatRupiah(potongan, rpPot);
    formatRupiah(t->total_bayar, rpTot);

    printf("\n ==========================================\n");
    printf("           NOTA RESERVASI HOTEL\n");
    printf(" ==========================================\n");
    printf("   Kode Reservasi : %s\n", r->id_reservasi);
    printf("   Nama           : %s\n", r->pemesan.nama);
    printf("   Telepon        : %s\n", r->pemesan.telepon);
    printf("   Tipe Kamar     : %s x %d kamar\n", r->tipe, r->jumlah_kamar);
    printf("   Check-in       : %02d-%02d-%04d\n",
           r->checkin.hari, r->checkin.bulan, r->checkin.tahun);
    printf("   Check-out      : %02d-%02d-%04d (%d malam)\n",
           r->checkout.hari, r->checkout.bulan, r->checkout.tahun, r->malam);
    printf(" ------------------------------------------\n");
    printf("   Subtotal       : Rp %12s\n", rpSub);
    sprintf(labelDiskon, "Diskon (%d%%)", t->diskon);
    printf("   %-14s : Rp %12s\n", labelDiskon, rpPot);
    printf("   TOTAL          : Rp %12s\n", rpTot);
    printf("   Metode         : %s\n", t->metode);
    printf("   Status         : %s\n", t->status);
    printf(" ==========================================\n");
    printf("         Terima kasih atas kunjungan Anda\n\n");
}
