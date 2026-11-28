/* ==========================================================================
   PROJEK AKHIR PRAKTIKUM ALGORITMA DAN PEMROGRAMAN
   Hotel Booking and Management System - Aplikasi Terminal (CLI) Bahasa C
   --------------------------------------------------------------------------
   Kelompok 5
   Modul   : Manajemen Kamar (Modul 2)
   Anggota : 2426600021 - Muhamad Rezky Ananda Putra
   File    : kamar.c
   --------------------------------------------------------------------------
   Isi file ini HANYA bagian Manajemen Kamar sesuai dokumen perencanaan
   (bagian 9.2 Modul Kamar dan pembagian tugas bagian 13):

     1. cariKamar()      : mencari indeks kamar berdasarkan ID
     2. cariKamarTipe()  : mencari indeks kamar berdasarkan nama tipe
     3. tampilKamar()    : menampilkan seluruh data kamar
     4. tambahKamar()    : menambah tipe kamar baru
     5. updateKamar()    : mengubah tipe, harga, fasilitas, atau stok
     6. hapusKamar()     : menghapus kamar lalu menggeser elemen array
     7. kurangiStok()    : mengurangi stok kamar (dipanggil modul reservasi)
     8. menuKamar()      : submenu "Kelola Data Kamar" pada menu resepsionis

   Materi praktikum P1-P10 yang dipakai:
     - Percabangan if/else dan switch-case      : P4
     - Perulangan for, while, do-while          : P5 dan P6
     - Fungsi (void, int, parameter, prototipe) : P7 dan P8
     - Array (array of struct dan geser elemen) : P9
     - Pointer (parameter Kamar *k)             : P8
     - String (strcmp, strcpy, strlen, sprintf) : P10

   Catatan integrasi:
     - Struct Kamar, MAX_KAMAR, array kamar[], dan jumlahKamar sudah
       dideklarasikan di data.h dan didefinisikan di data.c (tugas
       Anggota 1), sehingga tidak ditulis ulang di sini.
     - Fungsi bantu bersama (bersihkanBuffer, formatRupiah) diambil dari
       util.h agar tidak bentrok dengan modul lain.
   ========================================================================== */

#include "kamar.h"
#include "util.h"

#include <stdio.h>
#include <string.h>

#define PANJANG_TIPE      20
#define PANJANG_FASILITAS 100

/* --------------------------------------------------------------------------
   PROTOTIPE FUNGSI INTERNAL MODUL
   -------------------------------------------------------------------------- */
long inputAngka(const char *prompt);
void inputTeks(const char *prompt, char *tujuan, int ukuran);

/* ==========================================================================
   FUNGSI BANTU
   ========================================================================== */

/* Membaca bilangan bulat; diulang sampai pengguna memasukkan angka (aturan 14) */
long inputAngka(const char *prompt)
{
    long nilai;

    while (1) {
        printf("%s", prompt);
        if (scanf("%ld", &nilai) == 1) {
            bersihkanBuffer();
            return nilai;
        }
        bersihkanBuffer();
        printf("  [!] Input harus berupa angka. Silakan ulangi.\n");
    }
}

/* Membaca satu baris teks (boleh mengandung spasi) dan menolak input kosong */
void inputTeks(const char *prompt, char *tujuan, int ukuran)
{
    int panjang;

    while (1) {
        printf("%s", prompt);
        if (fgets(tujuan, ukuran, stdin) == NULL) {
            tujuan[0] = '\0';
        }

        panjang = (int) strlen(tujuan);
        if (panjang > 0 && tujuan[panjang - 1] == '\n') {
            tujuan[panjang - 1] = '\0';        /* buang newline */
        } else {
            bersihkanBuffer();                 /* input lebih panjang dari buffer */
        }

        if (strlen(tujuan) == 0) {
            printf("  [!] Data tidak boleh kosong. Silakan ulangi.\n");
            continue;
        }
        return;
    }
}

/* ==========================================================================
   1. PENCARIAN KAMAR
   ========================================================================== */

/* Mengembalikan indeks array dari ID kamar, atau -1 bila tidak ada (aturan 17) */
int cariKamar(int id)
{
    int i;

    for (i = 0; i < jumlahKamar; i++) {
        if (kamar[i].id_kamar == id) {
            return i;
        }
    }
    return -1;
}

/* Mengembalikan indeks array dari nama tipe kamar, atau -1 bila tidak ada */
int cariKamarTipe(const char *tipe)
{
    int i;

    for (i = 0; i < jumlahKamar; i++) {
        if (strcmp(kamar[i].tipe, tipe) == 0) {
            return i;
        }
    }
    return -1;
}

/* ==========================================================================
   2. TAMPIL DATA KAMAR
   ========================================================================== */
void tampilKamar(void)
{
    int  i;
    char harga[40];

    printf("\n================================ DATA KAMAR ================================\n");

    if (jumlahKamar == 0) {
        printf("  Belum ada data kamar.\n");
        printf("============================================================================\n");
        return;
    }

    printf("%-4s %-12s %-14s %-40s %-8s\n",
           "ID", "Tipe", "Harga/Malam", "Fasilitas", "Tersedia");
    printf("----------------------------------------------------------------------------\n");

    for (i = 0; i < jumlahKamar; i++) {
        formatRupiah(kamar[i].harga, harga);
        printf("%-4d %-12s Rp %-11s %-40s %-8d\n",
               kamar[i].id_kamar,
               kamar[i].tipe,
               harga,
               kamar[i].fasilitas,
               kamar[i].tersedia);
    }

    printf("----------------------------------------------------------------------------\n");
    printf("  Jumlah tipe kamar : %d\n", jumlahKamar);
    printf("============================================================================\n");
}

/* ==========================================================================
   3. TAMBAH DATA KAMAR
   ========================================================================== */
void tambahKamar(void)
{
    Kamar baru;
    char  tipe[PANJANG_TIPE];
    char  fasilitas[PANJANG_FASILITAS];
    long  id, harga, stok;

    printf("\n---------------- TAMBAH DATA KAMAR ----------------\n");

    /* Aturan 15: array tidak boleh penuh */
    if (jumlahKamar >= MAX_KAMAR) {
        printf("  [!] Data kamar penuh (maksimal %d tipe kamar).\n", MAX_KAMAR);
        return;
    }

    /* ID harus angka, lebih dari 0, dan belum dipakai */
    while (1) {
        id = inputAngka("  ID kamar        : ");
        if (id <= 0) {
            printf("  [!] ID kamar harus lebih dari 0.\n");
            continue;
        }
        if (cariKamar((int) id) != -1) {
            printf("  [!] ID %ld sudah dipakai. Gunakan ID lain.\n", id);
            continue;
        }
        break;
    }
    baru.id_kamar = (int) id;

    /* Tipe tidak boleh kosong dan tidak boleh sama dengan tipe yang sudah ada */
    while (1) {
        inputTeks("  Tipe kamar      : ", tipe, PANJANG_TIPE);
        if (cariKamarTipe(tipe) != -1) {
            printf("  [!] Tipe '%s' sudah ada. Gunakan nama lain.\n", tipe);
            continue;
        }
        break;
    }
    strcpy(baru.tipe, tipe);

    /* Aturan 16: harga tidak boleh negatif (dan tidak boleh nol) */
    while (1) {
        harga = inputAngka("  Harga per malam : ");
        if (harga <= 0) {
            printf("  [!] Harga harus lebih dari 0.\n");
            continue;
        }
        break;
    }
    baru.harga = harga;

    inputTeks("  Fasilitas       : ", fasilitas, PANJANG_FASILITAS);
    strcpy(baru.fasilitas, fasilitas);

    /* Aturan 16: jumlah kamar tersedia tidak boleh negatif */
    while (1) {
        stok = inputAngka("  Jumlah tersedia : ");
        if (stok < 0) {
            printf("  [!] Jumlah kamar tidak boleh negatif.\n");
            continue;
        }
        break;
    }
    baru.tersedia = (int) stok;

    kamar[jumlahKamar] = baru;
    jumlahKamar++;

    printf("  [OK] Kamar '%s' berhasil ditambahkan.\n", baru.tipe);
}

/* ==========================================================================
   4. UBAH DATA KAMAR
   Mengembalikan 1 bila ID ditemukan, 0 bila ID tidak ditemukan.
   ========================================================================== */
int updateKamar(int id)
{
    int  idx, pilihan;
    long nilai;
    char teks[PANJANG_FASILITAS];
    char harga[40];

    idx = cariKamar(id);
    if (idx == -1) {
        return 0;
    }

    formatRupiah(kamar[idx].harga, harga);
    printf("\n---------------- UBAH DATA KAMAR ----------------\n");
    printf("  Data sekarang : ID %d | %s | Rp %s | %s | %d kamar\n",
           kamar[idx].id_kamar, kamar[idx].tipe, harga,
           kamar[idx].fasilitas, kamar[idx].tersedia);

    do {
        printf("\n  1. Ubah tipe kamar\n");
        printf("  2. Ubah harga per malam\n");
        printf("  3. Ubah fasilitas\n");
        printf("  4. Ubah jumlah tersedia\n");
        printf("  0. Selesai\n");

        pilihan = (int) inputAngka("  Pilih yang diubah: ");

        switch (pilihan) {
        case 1:
            while (1) {
                inputTeks("  Tipe baru       : ", teks, PANJANG_TIPE);
                if (cariKamarTipe(teks) != -1 && strcmp(kamar[idx].tipe, teks) != 0) {
                    printf("  [!] Tipe '%s' sudah dipakai kamar lain.\n", teks);
                    continue;
                }
                break;
            }
            strcpy(kamar[idx].tipe, teks);
            printf("  [OK] Tipe kamar diperbarui.\n");
            break;

        case 2:
            while (1) {
                nilai = inputAngka("  Harga baru      : ");
                if (nilai <= 0) {
                    printf("  [!] Harga harus lebih dari 0.\n");
                    continue;
                }
                break;
            }
            kamar[idx].harga = nilai;
            printf("  [OK] Harga kamar diperbarui.\n");
            break;

        case 3:
            inputTeks("  Fasilitas baru  : ", teks, PANJANG_FASILITAS);
            strcpy(kamar[idx].fasilitas, teks);
            printf("  [OK] Fasilitas kamar diperbarui.\n");
            break;

        case 4:
            while (1) {
                nilai = inputAngka("  Jumlah tersedia : ");
                if (nilai < 0) {
                    printf("  [!] Jumlah kamar tidak boleh negatif.\n");
                    continue;
                }
                break;
            }
            kamar[idx].tersedia = (int) nilai;
            printf("  [OK] Jumlah kamar tersedia diperbarui.\n");
            break;

        case 0:
            printf("  [OK] Selesai mengubah data kamar.\n");
            break;

        default:
            printf("  [!] Pilihan tidak tersedia. Silakan pilih 0-4.\n");
            break;
        }
    } while (pilihan != 0);

    return 1;
}

/* ==========================================================================
   5. HAPUS DATA KAMAR
   Mengembalikan 1 bila ID ditemukan (dihapus atau dibatalkan pengguna),
   0 bila ID tidak ditemukan. Elemen array setelah data yang dihapus digeser.
   ========================================================================== */
int hapusKamar(int id)
{
    int  idx, i;
    char jawab;
    char harga[40];
    char tipe[PANJANG_TIPE];

    idx = cariKamar(id);
    if (idx == -1) {
        return 0;
    }

    formatRupiah(kamar[idx].harga, harga);
    printf("\n---------------- HAPUS DATA KAMAR ----------------\n");
    printf("  Data yang akan dihapus:\n");
    printf("  ID %d | %s | Rp %s | %d kamar tersedia\n",
           kamar[idx].id_kamar, kamar[idx].tipe, harga, kamar[idx].tersedia);
    printf("  Hapus kamar ini? (Y/T): ");

    scanf(" %c", &jawab);
    bersihkanBuffer();

    if (jawab != 'Y' && jawab != 'y') {
        printf("  [X] Penghapusan dibatalkan.\n");
        return 1;
    }

    strcpy(tipe, kamar[idx].tipe);

    /* Menggeser elemen array ke kiri agar tidak ada ruang kosong di tengah */
    for (i = idx; i < jumlahKamar - 1; i++) {
        kamar[i] = kamar[i + 1];
    }
    jumlahKamar--;

    printf("  [OK] Kamar '%s' berhasil dihapus.\n", tipe);
    printf("  Catatan: pastikan kamar ini tidak sedang dipakai reservasi aktif.\n");

    return 1;
}

/* ==========================================================================
   6. KURANGI STOK KAMAR
   Memakai pointer (call by pointer) agar data asli di array ikut berubah.
   Dipanggil modul reservasi setelah pembayaran berhasil.
   ========================================================================== */
void kurangiStok(Kamar *k, int jumlah)
{
    k->tersedia = k->tersedia - jumlah;
}

/* ==========================================================================
   7. SUBMENU KELOLA DATA KAMAR (dipanggil dari menu resepsionis)
   ========================================================================== */
void menuKamar(void)
{
    int pilihan, id;

    do {
        printf("\n========== KELOLA DATA KAMAR ==========\n");
        printf("  Jumlah tipe kamar : %d\n", jumlahKamar);
        printf("---------------------------------------\n");
        printf("  1. Tampil Data Kamar\n");
        printf("  2. Tambah Kamar\n");
        printf("  3. Ubah Kamar\n");
        printf("  4. Hapus Kamar\n");
        printf("  0. Kembali\n");
        printf("---------------------------------------\n");

        pilihan = (int) inputAngka("  Pilih menu: ");

        switch (pilihan) {
        case 1:
            tampilKamar();
            break;

        case 2:
            tambahKamar();
            break;

        case 3:
            id = (int) inputAngka("  ID kamar yang diubah: ");
            if (updateKamar(id) == 0) {
                printf("  [!] ID kamar %d tidak ditemukan.\n", id);
            }
            break;

        case 4:
            id = (int) inputAngka("  ID kamar yang dihapus: ");
            if (hapusKamar(id) == 0) {
                printf("  [!] ID kamar %d tidak ditemukan.\n", id);
            }
            break;

        case 0:
            printf("  Kembali ke menu resepsionis...\n");
            break;

        default:
            printf("  [!] Pilihan tidak tersedia. Silakan pilih 0-4.\n");
            break;
        }
    } while (pilihan != 0);
}
