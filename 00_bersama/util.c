#include "util.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =====================================================================
   util.c - implementasi fungsi bantu input/format (bersama)
   Catatan: tidak memakai pointer buatan sendiri. Input dibaca
   karakter per karakter memakai getchar().
   ===================================================================== */

/* Membuang sisa karakter di buffer input agar scanf/getchar berikutnya bersih */
void bersihkanBuffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
        /* karakter dibuang satu per satu */
    }
}

/* Baca satu baris mentah karakter per karakter.
 * Return -1 bila input habis (EOF), selain itu panjang string. */
static int bacaMentah(char buf[], int ukuran)
{
    int c, i = 0, awal, akhir;

    c = getchar();
    if (c == EOF)
        return -1;

    while (c != '\n' && c != EOF) {
        if (i < ukuran - 1) {           /* sisa karakter dibuang */
            buf[i] = (char)c;
            i++;
        }
        c = getchar();
    }
    buf[i] = '\0';

    /* buang spasi dan tab di awal */
    awal = 0;
    while (buf[awal] == ' ' || buf[awal] == '\t')
        awal++;

    /* buang spasi dan tab di akhir */
    akhir = (int)strlen(buf);
    while (akhir > awal &&
           (buf[akhir - 1] == ' ' || buf[akhir - 1] == '\t'))
        akhir--;

    for (i = 0; i < akhir - awal; i++)
        buf[i] = buf[awal + i];
    buf[akhir - awal] = '\0';

    return (int)strlen(buf);
}

int bacaBaris(char prompt[], char buf[], int ukuran)
{
    int n;
    printf("%s", prompt);
    n = bacaMentah(buf, ukuran);
    if (n < 0) {                                /* EOF: akhiri program rapi */
        printf("\n[!] Input berakhir. Program dihentikan.\n");
        exit(0);
    }
    return n;
}

/* Membaca bilangan bulat dalam rentang [min, max].
 * Angka dihitung manual dari digit (tanpa strtol/pointer). */
int bacaAngka(char prompt[], int min, int max)
{
    char buf[64];
    int i, angka, nilai;

    while (1) {
        /* baris kosong dilewati (mis. sisa Enter dari scanf modul lain) */
        if (bacaBaris(prompt, buf, 64) == 0)
            continue;

        angka = (buf[0] != '\0');
        nilai = 0;
        for (i = 0; buf[i] != '\0'; i++) {
            if (buf[i] < '0' || buf[i] > '9') {   /* bukan angka */
                angka = 0;
                break;
            }
            if (nilai > 100000000) {              /* cegah nilai kebesaran */
                angka = 0;
                break;
            }
            nilai = nilai * 10 + (buf[i] - '0');
        }

        if (!angka || nilai < min || nilai > max) {
            printf("   [!] Masukkan angka %d - %d.\n", min, max);
            continue;
        }
        return nilai;
    }
}

/* Membaca bilangan bulat minimal min, tanpa pointer. */
long bacaLong(char prompt[], long min)
{
    char buf[64];
    int  i, angka;
    long nilai;

    while (1) {
        if (bacaBaris(prompt, buf, 64) == 0)
            continue;

        angka = (buf[0] != '\0');
        nilai = 0;
        for (i = 0; buf[i] != '\0'; i++) {
            if (buf[i] < '0' || buf[i] > '9' || i >= 10) {
                angka = 0;
                break;
            }
            nilai = nilai * 10 + (buf[i] - '0');
        }

        if (!angka || nilai < min) {
            printf("   [!] Masukkan angka bulat minimal %ld.\n", min);
            continue;
        }
        return nilai;
    }
}

char bacaYT(char prompt[])
{
    char buf[16];
    char c;

    while (1) {
        bacaBaris(prompt, buf, 16);
        if (strlen(buf) == 1) {
            c = buf[0];
            if (c >= 'a' && c <= 'z')             /* jadikan huruf besar */
                c = (char)(c - 'a' + 'A');
            if (c == 'Y' || c == 'T')
                return c;
        }
        printf("   [!] Jawab dengan Y atau T.\n");
    }
}

void ubahKeBesar(char s[])
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] = (char)(s[i] - 'a' + 'A');
}

void formatRupiah(long angka, char out[])
{
    char digit[24], hasil[32];
    int n, i, j = 0;
    int negatif = (angka < 0);

    if (negatif)
        angka = -angka;
    sprintf(digit, "%ld", angka);
    n = (int)strlen(digit);

    if (negatif)
        hasil[j++] = '-';
    for (i = 0; i < n; i++) {
        hasil[j++] = digit[i];
        if ((n - i - 1) % 3 == 0 && i != n - 1)
            hasil[j++] = '.';
    }
    hasil[j] = '\0';
    strcpy(out, hasil);
}
