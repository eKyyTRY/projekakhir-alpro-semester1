/* reservasi.c - Modul Reservasi (Anggota 3: Adzra Naylatul Izzah)
   Versi tanpa pointer: string memakai bentuk array (char kode[]),
   struct dikirim dan dikembalikan by value. */

#include "reservasi.h"
#include "util.h"
#include "kamar.h"
#include "promo.h"
#include "transaksi.h"

#include <stdio.h>
#include <string.h>

/* =========================================================
 *  BAGIAN TANGGAL (fungsi bantu internal)
 * ========================================================= */
static int kabisat(int tahun)
{
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

static int hariDalamBulan(int bulan, int tahun)
{
    int hari[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && kabisat(tahun))
        return 29;
    return hari[bulan - 1];
}

static int tanggalNyata(Tanggal t)
{
    if (t.tahun < 2000 || t.tahun > 2100) return 0;
    if (t.bulan < 1 || t.bulan > 12)      return 0;
    if (t.hari < 1 || t.hari > hariDalamBulan(t.bulan, t.tahun)) return 0;
    return 1;
}

/* Jumlah hari sejak tahun 1 sampai tanggal t (untuk selisih hari). */
static long hariAbsolut(Tanggal t)
{
    long total;
    int  b, y = t.tahun - 1;

    total = y * 365L + y / 4 - y / 100 + y / 400;
    for (b = 1; b < t.bulan; b++)
        total += hariDalamBulan(b, t.tahun);
    return total + t.hari;
}

/* Membaca tanggal format "D M Y" (juga boleh D-M-Y atau D/M/Y).
 * Mengembalikan Tanggal berisi 0 semua bila format salah. */
static Tanggal bacaTanggal(char prompt[])
{
    char    buf[40];
    int     i, tahap, nilai, ada;
    Tanggal t;

    t.hari = 0;
    t.bulan = 0;
    t.tahun = 0;

    bacaBaris(prompt, buf, 40);

    /* baca tiga angka yang dipisah spasi, '-' atau '/' */
    tahap = 0;
    nilai = 0;
    ada = 0;
    for (i = 0; buf[i] != '\0'; i++) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            nilai = nilai * 10 + (buf[i] - '0');
            ada = 1;
        } else if (ada) {                   /* pemisah: simpan angka */
            if (tahap == 0) t.hari = nilai;
            else if (tahap == 1) t.bulan = nilai;
            else if (tahap == 2) t.tahun = nilai;
            tahap++;
            nilai = 0;
            ada = 0;
        }
    }
    if (ada) {                              /* angka terakhir tanpa pemisah */
        if (tahap == 0) t.hari = nilai;
        else if (tahap == 1) t.bulan = nilai;
        else if (tahap == 2) t.tahun = nilai;
        tahap++;
    }

    if (tahap != 3) {
        printf("   [!] Format salah. Contoh: 20 12 2026\n");
        t.hari = 0;
    }
    return t;
}

int validasiTanggal(Tanggal in, Tanggal out)
{
    if (!tanggalNyata(in)) {
        printf("   [!] Tanggal check-in tidak valid.\n");
        return 0;
    }
    if (!tanggalNyata(out)) {
        printf("   [!] Tanggal check-out tidak valid.\n");
        return 0;
    }
    if (hariAbsolut(out) <= hariAbsolut(in)) {
        printf("   [!] Check-out harus setelah check-in.\n");
        return 0;
    }
    return 1;
}

int hitungMalam(Tanggal in, Tanggal out)
{
    return (int)(hariAbsolut(out) - hariAbsolut(in));
}

/* =========================================================
 *  KATALOG DAN KETERSEDIAAN
 * ========================================================= */
void tampilKatalog(void)
{
    int  i;
    char rp[32];

    printf("\n ============================ KATALOG KAMAR ============================\n");
    printf(" %-3s %-10s %-14s %-32s %s\n",
           "ID", "Tipe", "Harga/Malam", "Fasilitas", "Tersedia");
    printf(" ----------------------------------------------------------------------\n");
    if (jumlahKamar == 0)
        printf("   (Belum ada data kamar)\n");
    for (i = 0; i < jumlahKamar; i++) {
        formatRupiah(kamar[i].harga, rp);
        printf(" %-3d %-10s Rp %-11s %-32s %5d\n",
               kamar[i].id_kamar, kamar[i].tipe, rp,
               kamar[i].fasilitas, kamar[i].tersedia);
    }
    printf(" ----------------------------------------------------------------------\n");
}

int cekKetersediaan(int idKamar, int jumlah)
{
    int idx = cariKamar(idKamar);

    if (idx < 0 || jumlah < 1)
        return 0;
    if (jumlah <= kamar[idx].tersedia)
        return 1;
    return 0;
}

/* =========================================================
 *  DATA PENGUNJUNG
 * ========================================================= */
Pengunjung inputDataPengunjung(void)
{
    Pengunjung p;
    char buf[64];
    int  i, ok;

    /* nama tidak boleh kosong */
    while (1) {
        bacaBaris("   Nama lengkap             : ", buf, 64);
        if (strlen(buf) == 0)
            printf("   [!] Nama tidak boleh kosong.\n");
        else if (strlen(buf) >= 50)
            printf("   [!] Nama terlalu panjang (maks 49 huruf).\n");
        else
            break;
    }
    strcpy(p.nama, buf);

    /* telepon: hanya angka, 10-13 digit */
    while (1) {
        bacaBaris("   Nomor telepon            : ", buf, 64);
        ok = (strlen(buf) >= 10 && strlen(buf) <= 13);
        for (i = 0; ok && buf[i] != '\0'; i++)
            if (buf[i] < '0' || buf[i] > '9')
                ok = 0;
        if (ok)
            break;
        printf("   [!] Nomor telepon harus 10-13 digit angka.\n");
    }
    strcpy(p.telepon, buf);
    return p;
}

/* =========================================================
 *  KODE, PENCARIAN, DAN STATUS RESERVASI
 * ========================================================= */
void buatIdReservasi(char hasil[])
{
    static int urut = 0;            /* variabel statis: nilai tetap diingat */
    urut++;
    sprintf(hasil, "RSV-%04d", urut);
}

int cariReservasi(char kode[])
{
    char cari[32];
    int  i, j;

    /* salin maksimal 31 karakter lalu seragamkan huruf besar */
    j = 0;
    while (kode[j] != '\0' && j < 31) {
        cari[j] = kode[j];
        j++;
    }
    cari[j] = '\0';
    ubahKeBesar(cari);

    for (i = 0; i < jumlahReservasi; i++) {
        if (strcmp(reservasi[i].id_reservasi, cari) == 0)
            return i;
    }
    return -1;
}

void cekStatusReservasi(char kode[])
{
    int  idx, tr;
    char rp[32];

    idx = cariReservasi(kode);
    if (idx < 0) {
        printf("   [!] Kode reservasi tidak ditemukan.\n");
        return;
    }
    tr = cariTransaksi(reservasi[idx].id_reservasi);

    printf("\n ========== STATUS RESERVASI ==========\n");
    printf("   Kode Reservasi : %s\n", reservasi[idx].id_reservasi);
    printf("   Nama           : %s\n", reservasi[idx].pemesan.nama);
    printf("   Tipe Kamar     : %s x %d kamar\n",
           reservasi[idx].tipe, reservasi[idx].jumlah_kamar);
    printf("   Check-in       : %02d-%02d-%04d\n",
           reservasi[idx].checkin.hari,
           reservasi[idx].checkin.bulan,
           reservasi[idx].checkin.tahun);
    printf("   Check-out      : %02d-%02d-%04d (%d malam)\n",
           reservasi[idx].checkout.hari,
           reservasi[idx].checkout.bulan,
           reservasi[idx].checkout.tahun,
           reservasi[idx].malam);
    if (tr >= 0) {
        formatRupiah(transaksi[tr].total_bayar, rp);
        printf("   Total bayar    : Rp %s (%s)\n", rp, transaksi[tr].metode);
    }
    printf("   Status         : %s\n", reservasi[idx].status);
    printf(" ======================================\n");
}

/* =========================================================
 *  PROSES RESERVASI (mengatur seluruh alur, flowchart 7.6a & 7.6b)
 * ========================================================= */
void prosesReservasi(void)
{
    Reservasi  r;
    Transaksi  t;
    Pengunjung p;
    Tanggal    in, out;
    int  idx, idKamar, jumlah, malam, diskon, valid, kodeBayar;
    long sub, pot, total;
    char kode[64], rpSub[32], rpPot[32], rpTot[32];

    /* cek kapasitas array lebih dulu (aturan 15) */
    if (jumlahReservasi >= MAX_RESERVASI || jumlahTransaksi >= MAX_TRANSAKSI) {
        printf("   [!] Data reservasi penuh. Reservasi dibatalkan.\n");
        return;
    }
    if (jumlahKamar == 0) {
        printf("   [!] Belum ada data kamar.\n");
        return;
    }

    tampilKatalog();
    printf("\n ============= FORMULIR RESERVASI =============\n");

    /* 1. pilih tipe kamar */
    do {
        idKamar = bacaAngka("   Pilih ID kamar (0=batal) : ", 0, 9999);
        if (idKamar == 0) {
            printf("   Reservasi dibatalkan.\n");
            return;
        }
        idx = cariKamar(idKamar);
        if (idx < 0)
            printf("   [!] ID kamar tidak ditemukan.\n");
        else if (kamar[idx].tersedia <= 0) {
            printf("   [!] Kamar %s sedang penuh.\n", kamar[idx].tipe);
            idx = -1;
        }
    } while (idx < 0);

    /* 2. tanggal check-in dan check-out */
    do {
        in = bacaTanggal("   Tanggal check-in (D M Y) : ");
        if (in.hari == 0) {
            valid = 0;
            continue;
        }
        out = bacaTanggal("   Tanggal check-out(D M Y) : ");
        if (out.hari == 0) {
            valid = 0;
            continue;
        }
        valid = validasiTanggal(in, out);
    } while (!valid);
    malam = hitungMalam(in, out);

    /* 3. jumlah kamar */
    while (1) {
        jumlah = bacaAngka("   Jumlah kamar (0=batal)   : ", 0, 9999);
        if (jumlah == 0) {
            printf("   Reservasi dibatalkan.\n");
            return;
        }
        if (cekKetersediaan(idKamar, jumlah)) {
            printf("   [OK] Kamar tersedia.\n");
            break;
        }
        printf("   [!] Stok tidak cukup. Tersisa %d kamar.\n", kamar[idx].tersedia);
    }

    /* 4. identitas pemesan */
    p = inputDataPengunjung();

    /* 5. kode promo (opsional); acuan masa berlaku = tanggal check-in */
    diskon = 0;
    bacaBaris("   Kode promo (kosong=skip) : ", kode, 64);
    ubahKeBesar(kode);
    if (strlen(kode) > 0) {
        /* hitungDiskon() (modul promo) sudah menampilkan pesan valid/tidaknya */
        diskon = hitungDiskon(kode, in);
    }

    /* 6. rincian biaya */
    sub   = hitungSubtotal(kamar[idx].harga, malam, jumlah);
    pot   = hitungPotongan(sub, diskon);
    total = hitungTotalHarga(kamar[idx].harga, malam, jumlah, diskon);
    formatRupiah(sub, rpSub);
    formatRupiah(pot, rpPot);
    formatRupiah(total, rpTot);
    printf(" ----------------------------------------------\n");
    printf("   Malam    : %d\n", malam);
    printf("   Subtotal : Rp %12s\n", rpSub);
    printf("   Potongan : Rp %12s\n", rpPot);
    printf("   TOTAL    : Rp %12s\n", rpTot);

    /* 7. konfirmasi */
    if (bacaYT("   Konfirmasi reservasi (Y/T): ") == 'T') {
        printf("   Reservasi dibatalkan.\n");
        return;
    }

    /* 8. pembayaran simulasi */
    kodeBayar = prosesPembayaran(total);
    if (kodeBayar == 0) {
        printf("   Pembayaran dibatalkan. Reservasi tidak disimpan.\n");
        return;
    }
    t.diskon        = diskon;
    t.total_bayar   = total;
    t.tgl_transaksi = in;
    namaMetode(kodeBayar, t.metode);
    strcpy(t.status, "LUNAS");

    /* 9. bentuk data reservasi dan transaksi */
    buatIdReservasi(r.id_reservasi);
    r.pemesan      = p;
    r.id_kamar     = idKamar;
    strcpy(r.tipe, kamar[idx].tipe);
    r.checkin      = in;
    r.checkout     = out;
    r.malam        = malam;
    r.jumlah_kamar = jumlah;
    r.total_harga  = sub;
    strcpy(r.status, "LUNAS");

    buatIdTransaksi(t.id_transaksi);
    strcpy(t.id_reservasi, r.id_reservasi);

    /* 10. simpan transaksi dulu; nota hanya dicetak bila simpan berhasil */
    if (!simpanTransaksi(t)) {
        printf("   [!] Gagal menyimpan transaksi. Nota tidak dicetak.\n");
        return;
    }
    reservasi[jumlahReservasi] = r;
    jumlahReservasi++;
    kurangiStok(idx, jumlah);                      /* stok berkurang */

    /* 11. nota */
    cetakNota(r, t);
}

/* =========================================================
 *  MENU PENGUNJUNG (tanpa login)
 * ========================================================= */
void menuPengunjung(void)
{
    int  pilih;
    char kode[64];

    do {
        printf("\n ============ MENU PENGUNJUNG ============\n");
        printf("   1. Lihat Katalog Kamar\n");
        printf("   2. Buat Reservasi\n");
        printf("   3. Cek Status Reservasi\n");
        printf("   0. Kembali\n");
        pilih = bacaAngka("   Pilih menu: ", 0, 3);

        switch (pilih) {
        case 1:
            tampilKatalog();
            break;
        case 2:
            prosesReservasi();
            break;
        case 3:
            bacaBaris("   Masukkan kode reservasi : ", kode, 64);
            cekStatusReservasi(kode);
            break;
        case 0:
            break;
        }
    } while (pilih != 0);
}

/* =========================================================
 *  LIHAT DATA RESERVASI (dipanggil dari menu resepsionis)
 * ========================================================= */
void tampilDataReservasi(void)
{
    int  i;
    char rp[32];

    printf("\n======================== DATA SELURUH RESERVASI ========================\n");
    if (jumlahReservasi == 0) {
        printf("   Belum ada reservasi.\n");
        return;
    }
    printf(" %-3s %-10s %-16s %-10s %-10s %-10s %5s %12s %s\n",
           "No", "Kode", "Pemesan", "Tipe", "Check-in", "Check-out",
           "Kamar", "Subtotal", "Status");
    printf(" ------------------------------------------------------------------------------------------\n");
    for (i = 0; i < jumlahReservasi; i++) {
        formatRupiah(reservasi[i].total_harga, rp);
        printf(" %-3d %-10s %-16.16s %-10s %02d-%02d-%04d %02d-%02d-%04d %5d %12s %s\n",
               i + 1,
               reservasi[i].id_reservasi,
               reservasi[i].pemesan.nama,
               reservasi[i].tipe,
               reservasi[i].checkin.hari,
               reservasi[i].checkin.bulan,
               reservasi[i].checkin.tahun,
               reservasi[i].checkout.hari,
               reservasi[i].checkout.bulan,
               reservasi[i].checkout.tahun,
               reservasi[i].jumlah_kamar,
               rp,
               reservasi[i].status);
    }
    printf(" ------------------------------------------------------------------------------------------\n");
    printf("   Jumlah reservasi : %d\n", jumlahReservasi);
}
