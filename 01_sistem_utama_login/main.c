#include "login.h"

/* ===== Anggota 1: fungsi main dan menuUtama ===== */

/* Menu utama: pilih peran resepsionis atau pengunjung */
int menuUtama(void)
{
    int pilihan;

    do {
        printf("\n============================================\n");
        printf("  HOTEL RESERVATION & ROOM MANAGEMENT\n");
        printf("============================================\n");
        printf(" 1. Login Resepsionis\n");
        printf(" 2. Menu Pengunjung\n");
        printf(" 0. Keluar\n");
        printf("--------------------------------------------\n");
        printf(" Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            pilihan = -1;
        } else {
            bersihkanBuffer();
        }

        switch (pilihan) {
            case 1:
                loginResepsionis();
                break;
            case 2:
                menuPengunjung();
                break;
            case 0:
                printf("\n Terima kasih. Program selesai.\n");
                break;
            default:
                printf(" [!] Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);

    return 0;
}

int main(void)
{
    menuUtama();
    return 0;
}
