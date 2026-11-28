# =====================================================================
# Makefile - Hotel Booking and Management System (Kelompok 5)
# Struktur folder per modul:
#   00_bersama              : data.h, data.c, util.h, util.c (bersama)
#   01_sistem_utama_login   : main.c, login.h, login.c
#   02_manajemen_kamar      : kamar.h, kamar.c
#   03_reservasi_transaksi  : reservasi.h/.c, transaksi.h/.c
#   04_promo_laporan        : promo.h/.c, laporan.h/.c
# =====================================================================

CC       = gcc
CFLAGS   = -Wall -Wextra -std=c99
INCLUDES = -I00_bersama \
           -I01_sistem_utama_login \
           -I02_manajemen_kamar \
           -I03_reservasi_transaksi \
           -I04_promo_laporan

SRC = 00_bersama/data.c \
      00_bersama/util.c \
      01_sistem_utama_login/main.c \
      01_sistem_utama_login/login.c \
      02_manajemen_kamar/kamar.c \
      03_reservasi_transaksi/reservasi.c \
      03_reservasi_transaksi/transaksi.c \
      04_promo_laporan/promo.c \
      04_promo_laporan/laporan.c

TARGET = hotel

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(INCLUDES) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run clean
