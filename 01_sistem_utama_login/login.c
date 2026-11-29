#include "login.h"

/* ===== Modul Login (Anggota 1: Rebyo Bintara Valensa) ===== */

/* Mencocokkan username dan password.
   Mengembalikan indeks akun, atau -1 bila tidak cocok.
   String diterima sebagai array (tanpa pointer). */
int validasiLogin(char user[], char pass[])
{
    int i;
    for (i = 0; i < jumlahResepsionis; i++) {
        if (strcmp(user, resepsionis[i].username) == 0 &&
            strcmp(pass, resepsionis[i].password) == 0) {
            return i;
        }
    }
    return -1;
}

/* Login dengan batas 3 kali percobaan.
   Mengembalikan 1 bila berhasil, 0 bila diblokir. */
int loginResepsionis(void)
{
    char user[20], pass[20];
    int percobaan = 0;
    int indeks;

    printf("\n============ LOGIN RESEPSIONIS =============\n");

    while (percobaan < 3) {
        printf(" Username : ");
        scanf("%19s", user);
        bersihkanBuffer();
        printf(" Password : ");
        scanf("%19s", pass);
        bersihkanBuffer();

        indeks = validasiLogin(user, pass);

        if (indeks != -1) {
            printf(" [OK] Login berhasil. Selamat datang, %s!\n",
                   resepsionis[indeks].username);
            menuResepsionis();
            return 1;
        } else {
            percobaan++;
            printf(" [!] Username atau password salah.\n");
            if (percobaan < 3) {
                printf(" Sisa percobaan: %d\n\n", 3 - percobaan);
            }
        }
    }

    printf(" [X] Akun diblokir (3 kali gagal).\n");
    printf(" Kembali ke menu utama.\n");
    return 0;
}

int logout(void)
{
    printf("\n Logout berhasil. Kembali ke menu utama.\n");
    return 0;
}

/* Menu resepsionis (dashboard + navigasi ke modul lain) */
int menuResepsionis(void)
{
    int pilihan;
    int i;
    long pendapatan;
    char rp[32];

    do {
        /* Hitung total pendapatan dari transaksi LUNAS */
        pendapatan = 0;
        for (i = 0; i < jumlahTransaksi; i++) {
            if (strcmp(transaksi[i].status, "LUNAS") == 0) {
                pendapatan += transaksi[i].total_bayar;
            }
        }

        formatRupiah(pendapatan, rp);
        printf("\n========== MENU RESEPSIONIS ==========\n");
        printf(" Jumlah tipe kamar : %d\n", jumlahKamar);
        printf(" Jumlah reservasi  : %d\n", jumlahReservasi);
        printf(" Total pendapatan  : Rp %s\n", rp);
        printf("--------------------------------------\n");
        printf(" 1. Kelola Data Kamar\n");
        printf(" 2. Kelola Promo\n");
        printf(" 3. Lihat Data Reservasi\n");
        printf(" 4. Laporan Transaksi\n");
        printf(" 0. Logout\n");
        printf(" Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            pilihan = -1;
        } else {
            bersihkanBuffer();
        }

        switch (pilihan) {
            case 1:
                menuKamar();
                break;
            case 2:
                menuPromo();
                break;
            case 3:
                tampilDataReservasi();
                break;
            case 4:
                laporanTransaksi();
                break;
            case 0:
                logout();
                break;
            default:
                printf(" [!] Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);

    return 0;
}
