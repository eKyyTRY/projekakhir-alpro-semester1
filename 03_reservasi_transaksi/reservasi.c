/* reservasi.c - Modul Reservasi (Anggota 3: Adzra Naylatul Izzah) */

#include "reservasi.h"
#include "util.h"
#include "kamar.h"
#include "promo.h"
#include "transaksi.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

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

Tanggal ambilTanggalHariIni(void)
{
    Tanggal t;
    time_t  now = time(NULL);
    struct tm *lt = localtime(&now);

    t.hari  = lt->tm_mday;
    t.bulan = lt->tm_mon + 1;
    t.tahun = lt->tm_year + 1900;
    return t;
}

/* Membaca tanggal format "D M Y" (juga boleh D-M-Y atau D/M/Y).
 * Return 1 bila terbaca 3 angka, 0 bila format salah. */
static int bacaTanggal(const char *prompt, Tanggal *t)
{
    char buf[40], sisa;
    int  i;

    bacaBaris(prompt, buf, sizeof(buf));
    for (i = 0; buf[i] != '\0'; i++)
        if (buf[i] == '-' || buf[i] == '/')
            buf[i] = ' ';
    if (sscanf(buf, "%d %d %d %c", &t->hari, &t->bulan, &t->tahun, &sisa) != 3) {
        printf("   [!] Format salah. Contoh: 20 12 2026\n");
        return 0;
    }
    return 1;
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
int inputDataPengunjung(Pengunjung *p)
{
    char buf[64];
    int  i, ok;

    /* nama tidak boleh kosong */
    while (1) {
        bacaBaris("   Nama lengkap             : ", buf, sizeof(buf));
        if (strlen(buf) == 0)
            printf("   [!] Nama tidak boleh kosong.\n");
        else if (strlen(buf) >= sizeof(p->nama))
            printf("   [!] Nama terlalu panjang (maks %d huruf).\n",
                   (int)sizeof(p->nama) - 1);
        else
            break;
    }
    strcpy(p->nama, buf);

    /* telepon: hanya angka, 10-13 digit */
    while (1) {
        bacaBaris("   Nomor telepon            : ", buf, sizeof(buf));
        ok = (strlen(buf) >= 10 && strlen(buf) <= 13);
        for (i = 0; ok && buf[i] != '\0'; i++)
            if (!isdigit((unsigned char)buf[i]))
                ok = 0;
        if (ok)
            break;
        printf("   [!] Nomor telepon harus 10-13 digit angka.\n");
    }
    strcpy(p->telepon, buf);
    return 1;
}

/* =========================================================
 *  KODE, PENCARIAN, DAN STATUS RESERVASI
 * ========================================================= */
void buatIdReservasi(char *hasil)
{
    static int urut = 0;            /* variabel statis: nilai tetap diingat */
    urut++;
    sprintf(hasil, "RSV-%04d", urut);
}

int cariReservasi(const char *kode)
{
    char cari[32];
    int  i;

    strncpy(cari, kode, sizeof(cari) - 1);
    cari[sizeof(cari) - 1] = '\0';
    ubahKeBesar(cari);

    for (i = 0; i < jumlahReservasi; i++) {
        if (strcmp(reservasi[i].id_reservasi, cari) == 0)
            return i;
    }
    return -1;
}

void cekStatusReservasi(const char *kode)
{
    int idx = cariReservasi(kode);
    int tr;
    const Reservasi *r;
    char rp[32];

    if (idx < 0) {
        printf("   [!] Kode reservasi tidak ditemukan.\n");
        return;
    }
    r  = &reservasi[idx];
    tr = cariTransaksi(r->id_reservasi);

    printf("\n ========== STATUS RESERVASI ==========\n");
    printf("   Kode Reservasi : %s\n", r->id_reservasi);
    printf("   Nama           : %s\n", r->pemesan.nama);
    printf("   Tipe Kamar     : %s x %d kamar\n", r->tipe, r->jumlah_kamar);
    printf("   Check-in       : %02d-%02d-%04d\n",
           r->checkin.hari, r->checkin.bulan, r->checkin.tahun);
    printf("   Check-out      : %02d-%02d-%04d (%d malam)\n",
           r->checkout.hari, r->checkout.bulan, r->checkout.tahun, r->malam);
    if (tr >= 0) {
        formatRupiah(transaksi[tr].total_bayar, rp);
        printf("   Total bayar    : Rp %s (%s)\n", rp, transaksi[tr].metode);
    }
    printf("   Status         : %s\n", r->status);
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
    Tanggal    in, out, hariIni;
    int  idx, idKamar, jumlah, malam, diskon, valid;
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
        valid = bacaTanggal("   Tanggal check-in (D M Y) : ", &in);
        if (valid)
            valid = bacaTanggal("   Tanggal check-out(D M Y) : ", &out);
        if (valid)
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
    inputDataPengunjung(&p);

    /* 5. kode promo (opsional) */
    hariIni = ambilTanggalHariIni();
    diskon  = 0;
    bacaBaris("   Kode promo (kosong=skip) : ", kode, sizeof(kode));
    ubahKeBesar(kode);
    if (strlen(kode) > 0) {
        /* hitungDiskon() (modul promo) sudah menampilkan pesan valid/tidaknya */
        diskon = hitungDiskon(kode, hariIni);
    }

    /* 6. rincian biaya */
    hitungTotalHarga(kamar[idx].harga, malam, jumlah, diskon, &sub, &pot, &total);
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
    memset(&t, 0, sizeof(t));
    t.diskon        = diskon;
    t.total_bayar   = total;
    t.tgl_transaksi = hariIni;
    if (!prosesPembayaran(total, &t)) {
        printf("   Pembayaran dibatalkan. Reservasi tidak disimpan.\n");
        return;
    }

    /* 9. bentuk data reservasi dan transaksi */
    memset(&r, 0, sizeof(r));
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
    kurangiStok(&kamar[idx], jumlah);              /* stok berkurang */

    /* 11. nota */
    cetakNota(&r, &t);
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
            bacaBaris("   Masukkan kode reservasi : ", kode, sizeof(kode));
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
