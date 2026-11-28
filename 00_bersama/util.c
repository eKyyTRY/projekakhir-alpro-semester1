#include "util.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

/* =====================================================================
   util.c - implementasi fungsi bantu input/format (bersama)
   ===================================================================== */

/* Membuang sisa karakter di buffer input agar scanf/fgets berikutnya bersih */
void bersihkanBuffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
        /* karakter dibuang satu per satu */
    }
}

/* Baca baris mentah. Sisa baris yang melebihi buffer dibuang.
 * Return -1 bila input habis (EOF), selain itu panjang string. */
static int bacaMentah(char *buf, int ukuran)
{
    int i, awal, akhir, c;

    if (fgets(buf, ukuran, stdin) == NULL)
        return -1;

    if (strchr(buf, '\n') == NULL) {            /* baris terlalu panjang */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    buf[strcspn(buf, "\n")] = '\0';

    /* buang spasi di awal dan akhir */
    awal = 0;
    while (buf[awal] != '\0' && isspace((unsigned char)buf[awal]))
        awal++;
    akhir = (int)strlen(buf);
    while (akhir > awal && isspace((unsigned char)buf[akhir - 1]))
        akhir--;
    for (i = 0; i < akhir - awal; i++)
        buf[i] = buf[awal + i];
    buf[akhir - awal] = '\0';
    return (int)strlen(buf);
}

int bacaBaris(const char *prompt, char *buf, int ukuran)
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

int bacaAngka(const char *prompt, int min, int max)
{
    char buf[64], *akhir;
    long nilai;

    while (1) {
        /* baris kosong dilewati (mis. sisa Enter dari scanf modul lain) */
        if (bacaBaris(prompt, buf, sizeof(buf)) == 0)
            continue;
        errno = 0;
        nilai = strtol(buf, &akhir, 10);
        if (akhir == buf || *akhir != '\0' || errno == ERANGE ||
            nilai < min || nilai > max) {
            printf("   [!] Masukkan angka %d - %d.\n", min, max);
            continue;
        }
        return (int)nilai;
    }
}

long bacaLong(const char *prompt, long min)
{
    char buf[64], *akhir;
    long nilai;

    while (1) {
        if (bacaBaris(prompt, buf, sizeof(buf)) == 0)
            continue;
        errno = 0;
        nilai = strtol(buf, &akhir, 10);
        if (akhir == buf || *akhir != '\0' || errno == ERANGE || nilai < min) {
            printf("   [!] Masukkan angka bulat minimal %ld.\n", min);
            continue;
        }
        return nilai;
    }
}

char bacaYT(const char *prompt)
{
    char buf[16];

    while (1) {
        bacaBaris(prompt, buf, sizeof(buf));
        if (strlen(buf) == 1) {
            char c = (char)toupper((unsigned char)buf[0]);
            if (c == 'Y' || c == 'T')
                return c;
        }
        printf("   [!] Jawab dengan Y atau T.\n");
    }
}

void ubahKeBesar(char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        s[i] = (char)toupper((unsigned char)s[i]);
}

void formatRupiah(long angka, char *out)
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
