/* transaksi.c - Modul Transaksi (Anggota 3: Adzra Naylatul Izzah)
   Versi tanpa pointer: hasil hitung dikembalikan lewat return,
   struct dikirim dan dikembalikan by value. */

#include "transaksi.h"
#include "util.h"

#include <stdio.h>
#include <string.h>

/* ---------- Perhitungan ---------- */
long hitungSubtotal(long harga, int malam, int kamar)
{
    return harga * (long)malam * (long)kamar;
}

long hitungPotongan(long subtotal, int diskon)
{
    return subtotal * diskon / 100;
}

long hitungTotalHarga(long harga, int malam, int kamar, int diskon)
{
    long sub = hitungSubtotal(harga, malam, kamar);

    return sub - hitungPotongan(sub, diskon);
}

/* ---------- Pembayaran (simulasi) ----------
   Mengembalikan 0 bila dibatalkan, 1 Tunai, 2 Transfer, 3 QRIS. */
int prosesPembayaran(long total)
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
        formatRupiah(total, rp);
        printf("   Transfer ke rekening hotel 123-456-789 (a.n. Hotel)\n");
        printf("   Nominal : Rp %s\n", rp);
        if (bacaYT("   Sudah transfer sesuai nominal (Y/T)? ") == 'T')
            return 0;
        break;

    case 3:                                     /* QRIS: konfirmasi nominal */
        formatRupiah(total, rp);
        printf("   Scan QRIS hotel, nominal : Rp %s\n", rp);
        if (bacaYT("   Sudah membayar via QRIS (Y/T)? ") == 'T')
            return 0;
        break;
    }

    printf("   [OK] Pembayaran LUNAS.\n");
    return metode;
}

/* Mengubah kode metode menjadi nama teks */
void namaMetode(int kode, char hasil[])
{
    if (kode == 1)
        strcpy(hasil, "Tunai");
    else if (kode == 2)
        strcpy(hasil, "Transfer");
    else
        strcpy(hasil, "QRIS");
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
void buatIdTransaksi(char hasil[])
{
    static int urut = 0;            /* nilai bertahan antarpanggilan */
    urut++;
    sprintf(hasil, "TRX-%04d", urut);
}

/* ---------- Pencarian ---------- */
int cariTransaksi(char idReservasi[])
{
    int i;
    for (i = 0; i < jumlahTransaksi; i++) {
        if (strcmp(transaksi[i].id_reservasi, idReservasi) == 0)
            return i;
    }
    return -1;
}

/* ---------- Nota ---------- */
void cetakNota(Reservasi r, Transaksi t)
{
    long potongan = hitungPotongan(r.total_harga, t.diskon);
    char rpSub[32], rpPot[32], rpTot[32], labelDiskon[20];

    formatRupiah(r.total_harga, rpSub);
    formatRupiah(potongan, rpPot);
    formatRupiah(t.total_bayar, rpTot);

    printf("\n ==========================================\n");
    printf("           NOTA RESERVASI HOTEL\n");
    printf(" ==========================================\n");
    printf("   Kode Reservasi : %s\n", r.id_reservasi);
    printf("   Nama           : %s\n", r.pemesan.nama);
    printf("   Telepon        : %s\n", r.pemesan.telepon);
    printf("   Tipe Kamar     : %s x %d kamar\n", r.tipe, r.jumlah_kamar);
    printf("   Check-in       : %02d-%02d-%04d\n",
           r.checkin.hari, r.checkin.bulan, r.checkin.tahun);
    printf("   Check-out      : %02d-%02d-%04d (%d malam)\n",
           r.checkout.hari, r.checkout.bulan, r.checkout.tahun, r.malam);
    printf(" ------------------------------------------\n");
    printf("   Subtotal       : Rp %12s\n", rpSub);
    sprintf(labelDiskon, "Diskon (%d%%)", t.diskon);
    printf("   %-14s : Rp %12s\n", labelDiskon, rpPot);
    printf("   TOTAL          : Rp %12s\n", rpTot);
    printf("   Metode         : %s\n", t.metode);
    printf("   Status         : %s\n", t.status);
    printf(" ==========================================\n");
    printf("         Terima kasih atas kunjungan Anda\n\n");
}
