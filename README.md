# Hotel Booking and Management System

Projek Akhir Praktikum Algoritma dan Pemrograman — **Kelompok 5**
Aplikasi terminal (CLI) berbasis bahasa **C** untuk memesan dan mengelola kamar hotel.

Program ini punya dua peran:

- **Resepsionis** — harus login dulu. Bisa mengelola kamar, promo, melihat reservasi, dan membuat laporan.
- **Pengunjung** — tidak perlu login. Bisa melihat katalog kamar, memesan kamar, membayar, dan mencetak nota.

> Repository ini hanya berisi kode program. Laporan akhir tidak disertakan.

---

## Daftar Isi

1. [Anggota Kelompok](#anggota-kelompok)
2. [Fitur Program](#fitur-program)
3. [Struktur Folder](#struktur-folder)
4. [Cara Compile dan Menjalankan](#cara-compile-dan-menjalankan)
5. [Akun Login](#akun-login)
6. [Konsep C yang Dipakai (Penjelasan Sederhana)](#konsep-c-yang-dipakai-penjelasan-sederhana)
7. [Penjelasan Kode per Anggota](#penjelasan-kode-per-anggota)
   - [Anggota 1 — Sistem Utama dan Login](#anggota-1--sistem-utama-dan-login)
   - [Anggota 2 — Manajemen Kamar](#anggota-2--manajemen-kamar)
   - [Anggota 3 — Reservasi dan Transaksi](#anggota-3--reservasi-dan-transaksi)
   - [Anggota 4 — Promo dan Laporan](#anggota-4--promo-dan-laporan)
8. [Alur Program dari Awal sampai Selesai](#alur-program-dari-awal-sampai-selesai)
9. [Contoh Perhitungan Biaya](#contoh-perhitungan-biaya)
10. [Catatan dan Keterbatasan](#catatan-dan-keterbatasan)

---

## Anggota Kelompok

| No | NIM | Nama | Modul |
|----|-----|------|-------|
| 1 | 2426600008 | Rebyo Bintara Valensa | Sistem Utama dan Login |
| 2 | 2426600021 | Muhamad Rezky Ananda Putra | Manajemen Kamar |
| 3 | 2426600024 | Adzra Naylatul Izzah | Reservasi dan Transaksi |
| 4 | 2426600082 | Muhammad Fikri Sabilillah | Promo dan Laporan |

---

## Fitur Program

**Untuk pengunjung (tanpa login):**

- Melihat katalog kamar (tipe, harga, fasilitas, jumlah tersedia)
- Membuat reservasi (pilih kamar, tanggal, jumlah kamar)
- Memakai kode promo (boleh dikosongkan)
- Membayar dengan Tunai, Transfer, atau QRIS
- Mencetak nota reservasi
- Mengecek status reservasi dengan kode (contoh `RSV-0001`)

**Untuk resepsionis (harus login):**

- Login dengan batas **3 kali percobaan** (kalau gagal 3 kali, akun diblokir)
- Melihat, menambah, mengubah, dan menghapus data kamar
- Melihat, menambah, dan mengaktifkan/menonaktifkan promo
- Melihat seluruh data reservasi
- Melihat laporan transaksi: semua transaksi, per tanggal, dan total pendapatan

---

## Struktur Folder

```
hotel_kelompok5/
├── Makefile                     # perintah untuk compile
├── 00_bersama/                  # dipakai semua modul
│   ├── data.h                   # struct, batas array, deklarasi array global
│   ├── data.c                   # isi awal data (kamar, promo, akun)
│   ├── util.h                   # deklarasi fungsi bantu
│   └── util.c                   # fungsi bantu input & format
├── 01_sistem_utama_login/       # Anggota 1
│   ├── main.c
│   ├── login.h
│   └── login.c
├── 02_manajemen_kamar/          # Anggota 2
│   ├── kamar.h
│   └── kamar.c
├── 03_reservasi_transaksi/      # Anggota 3
│   ├── reservasi.h
│   ├── reservasi.c
│   ├── transaksi.h
│   └── transaksi.c
└── 04_promo_laporan/            # Anggota 4
    ├── promo.h
    ├── promo.c
    ├── laporan.h
    └── laporan.c
```

**Kenapa dipisah per folder?**
Supaya setiap anggota bekerja di file sendiri dan tidak saling menimpa. File `.h` isinya *daftar janji* (nama fungsi), sedangkan file `.c` isinya *isi* fungsi tersebut.

---

## Cara Compile dan Menjalankan

Butuh **gcc** (compiler C) dan **make**.

```bash
# 1. compile
make

# 2. jalankan
make run
# atau
./hotel

# 3. hapus hasil compile
make clean
```

Kalau tidak ada `make`, compile manual dengan satu perintah:

```bash
gcc -Wall -Wextra -std=c99 \
  -I00_bersama -I01_sistem_utama_login -I02_manajemen_kamar \
  -I03_reservasi_transaksi -I04_promo_laporan \
  00_bersama/data.c 00_bersama/util.c \
  01_sistem_utama_login/main.c 01_sistem_utama_login/login.c \
  02_manajemen_kamar/kamar.c \
  03_reservasi_transaksi/reservasi.c 03_reservasi_transaksi/transaksi.c \
  04_promo_laporan/promo.c 04_promo_laporan/laporan.c \
  -o hotel
```

---

## Akun Login

Data akun sudah ditanam di `00_bersama/data.c`:

| Username | Password |
|----------|----------|
| `admin` | `admin123` |
| `resepsionis` | `hotel123` |

Data awal lainnya:

- **3 tipe kamar:** Standard (Rp250.000), Deluxe (Rp450.000), Suite (Rp900.000)
- **1 promo:** `HEMAT10` diskon 10%, berlaku sampai 31-12-2026

---

## Konsep C yang Dipakai (Penjelasan Sederhana)

Bagian ini menjelaskan istilah yang sering muncul di kode. Baca dulu supaya bagian per anggota lebih mudah dipahami.

| Istilah | Arti sederhana | Contoh di program |
|---------|----------------|-------------------|
| **Variabel** | Kotak untuk menyimpan satu nilai | `int pilihan;` |
| **Array** | Banyak kotak berderet dengan tipe sama | `kamar[20]` = 20 data kamar |
| **Struct** | Formulir yang menyatukan beberapa data jadi satu | `Kamar` berisi id, tipe, harga, fasilitas, stok |
| **Fungsi** | Potongan program yang bisa dipanggil berulang | `tampilKamar()` |
| **Percabangan** | Memilih jalan sesuai kondisi | `if`, `else`, `switch` |
| **Perulangan** | Mengulang pekerjaan | `for`, `while`, `do-while` |
| **Pointer** | Alamat data asli, dipakai agar fungsi bisa mengubah data aslinya | `Kamar *k`, `long *total` |
| **String** | Teks, disimpan sebagai array `char` | `char nama[50]` |
| **Global** | Variabel yang bisa dipakai semua file | `kamar[]`, `jumlahKamar` |

**Analogi pointer:** kalau kamu memberi fotokopi formulir, temanmu tidak bisa mengubah formulir aslimu. Kalau kamu memberi **alamat** formulir asli (pointer), temanmu bisa langsung mengubah isinya. Itu sebabnya fungsi seperti `kurangiStok(Kamar *k, int jumlah)` memakai pointer — supaya stok di data asli benar-benar berkurang.

---

## Penjelasan Kode per Anggota

Setiap fungsi dijelaskan dengan bahasa sehari-hari: **apa yang dikerjakan**, **apa masukannya**, dan **apa hasilnya**.

---

### Anggota 1 — Sistem Utama dan Login

**File:** `01_sistem_utama_login/main.c`, `login.h`, `login.c`, dan `00_bersama/data.c`

Tugasnya: menjadi pintu masuk program, menampilkan menu utama, dan mengurus login resepsionis.

#### `main.c`

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `main()` | Titik mulai program. Isinya cuma memanggil `menuUtama()`. Semua program C mulai dari sini. |
| `menuUtama()` | Menampilkan menu utama (Login Resepsionis / Menu Pengunjung / Keluar). Membaca pilihan lalu memanggil menu yang sesuai. Memakai `do-while` supaya menu terus muncul sampai pengguna memilih **0 (Keluar)**. Kalau input bukan angka, program tidak crash — hanya menampilkan "Pilihan tidak valid". |

#### `login.c`

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `validasiLogin(user, pass)` | Mencocokkan username dan password dengan data di array `resepsionis[]` memakai `strcmp`. Hasilnya **nomor urut akun** kalau cocok, atau **-1** kalau tidak ada yang cocok. |
| `loginResepsionis()` | Proses login dengan batas **3 percobaan**. Tiap kali salah, penghitung (`percobaan`) bertambah dan program menampilkan sisa percobaan. Kalau benar → masuk `menuResepsionis()`. Kalau salah 3 kali → akun diblokir dan kembali ke menu utama. |
| `logout()` | Hanya menampilkan pesan "Logout berhasil". |
| `menuResepsionis()` | Menu utama resepsionis (dashboard). Sebelum menampilkan menu, program menghitung **total pendapatan** dari semua transaksi berstatus `LUNAS`. Pilihan 1–4 memanggil modul anggota lain, pilihan 0 logout. |

**Yang perlu dipahami:** `menuResepsionis()` memanggil fungsi milik anggota lain (`menuKamar`, `menuPromo`, `tampilDataReservasi`, `laporanTransaksi`). Nama fungsi itu **harus sama persis** dengan yang dibuat anggota lain, karena itulah "jembatan" antar-modul.

#### `00_bersama/data.c`

File ini mengisi data awal: 3 tipe kamar, 1 promo contoh, dan 2 akun resepsionis. Data ini disimpan di array global supaya bisa dibaca semua modul.

---

### Anggota 2 — Manajemen Kamar

**File:** `02_manajemen_kamar/kamar.h`, `kamar.c`

Tugasnya: mengurus data kamar (tampil, tambah, ubah, hapus) dan mengurangi stok setelah ada reservasi.

#### Fungsi bantu di dalam file ini

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `inputAngka(prompt)` | Membaca angka. Kalau pengguna mengetik huruf, program minta ulang sampai benar. |
| `inputTeks(prompt, tujuan, ukuran)` | Membaca satu baris teks (boleh ada spasi) dan menolak input kosong. |

#### Fungsi utama

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `cariKamar(id)` | Mencari **posisi** kamar di array berdasarkan ID. Hasilnya nomor posisi, atau **-1** kalau ID tidak ada. |
| `cariKamarTipe(tipe)` | Sama seperti di atas, tapi mencari berdasarkan **nama tipe** (misalnya "Deluxe"). Dipakai untuk mencegah dua kamar dengan tipe sama. |
| `tampilKamar()` | Menampilkan tabel semua kamar: ID, tipe, harga per malam, fasilitas, dan jumlah tersedia. Harga diformat jadi `Rp 250.000` lewat `formatRupiah()`. |
| `tambahKamar()` | Menambah tipe kamar baru. Meminta ID, tipe, harga, fasilitas, dan stok. Ada pengecekan: ID tidak boleh 0, ID tidak boleh dobel, tipe tidak boleh dobel, harga harus lebih dari 0, stok tidak boleh negatif. Data baru disimpan di urutan terakhir array, lalu `jumlahKamar` ditambah 1. |
| `updateKamar(id)` | Mengubah data kamar yang sudah ada. Menampilkan submenu: ubah tipe / harga / fasilitas / stok. Setiap perubahan langsung disimpan ke array. Hasilnya **1** kalau ID ketemu, **0** kalau tidak. |
| `hapusKamar(id)` | Menghapus kamar setelah pengguna konfirmasi Y/T. Setelah dihapus, **data di belakangnya digeser ke kiri** supaya tidak ada lubang kosong di tengah array, lalu `jumlahKamar` dikurangi 1. |
| `kurangiStok(Kamar *k, int jumlah)` | Mengurangi stok kamar. Memakai **pointer** (`k->tersedia`) supaya yang berubah adalah data asli di array, bukan salinan. Dipanggil oleh modul reservasi setelah pembayaran berhasil. |
| `menuKamar()` | Submenu "Kelola Data Kamar" berisi pilihan 1–4 (tampil/tambah/ubah/hapus) dan 0 untuk kembali. |

**Analogi geser array saat hapus:** bayangkan 5 kursi berisi A B C D E, lalu C dihapus. Supaya tidak ada kursi kosong di tengah, D pindah ke kursi C, E pindah ke kursi D. Hasilnya A B D E.

---

### Anggota 3 — Reservasi dan Transaksi

**File:** `03_reservasi_transaksi/reservasi.h`, `reservasi.c`, `transaksi.h`, `transaksi.c`

Tugasnya: alur pemesanan kamar oleh pengunjung, mulai dari melihat katalog sampai mencetak nota.

#### Bagian tanggal (fungsi internal di `reservasi.c`)

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `kabisat(tahun)` | Menentukan apakah tahun kabisat (Februari 29 hari). |
| `hariDalamBulan(bulan, tahun)` | Mengembalikan jumlah hari dalam satu bulan (28/29/30/31). |
| `tanggalNyata(t)` | Memeriksa apakah tanggal benar-benar ada (misalnya 31 Februari = salah). |
| `hariAbsolut(t)` | Mengubah tanggal menjadi "jumlah hari sejak tahun 1". Tujuannya agar selisih dua tanggal mudah dihitung. |
| `bacaTanggal(prompt, t)` | Membaca tanggal format `D M Y`. Boleh pakai spasi, `-`, atau `/` (contoh `20 12 2026`, `20-12-2026`). |

#### Fungsi reservasi

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `ambilTanggalHariIni()` | Mengambil tanggal hari ini dari jam komputer (dipakai sebagai tanggal transaksi). |
| `validasiTanggal(in, out)` | Memastikan kedua tanggal nyata **dan** check-out setelah check-in. Hasil **1** = valid, **0** = tidak valid. |
| `hitungMalam(in, out)` | Menghitung jumlah malam = selisih hari check-out dan check-in. |
| `tampilKatalog()` | Menampilkan daftar kamar untuk pengunjung (ID, tipe, harga, fasilitas, stok). |
| `cekKetersediaan(idKamar, jumlah)` | Mengecek apakah stok kamar cukup untuk jumlah yang dipesan. Hasil **1** = cukup, **0** = tidak. |
| `inputDataPengunjung(Pengunjung *p)` | Meminta nama dan nomor telepon. Nama tidak boleh kosong; telepon harus **10–13 digit angka**. Data disimpan lewat pointer. |
| `buatIdReservasi(char *hasil)` | Membuat kode otomatis `RSV-0001`, `RSV-0002`, dst. Memakai variabel `static` supaya nomor urut **terus bertambah** dan tidak reset tiap dipanggil. |
| `cariReservasi(kode)` | Mencari posisi reservasi berdasarkan kode (huruf besar/kecil dianggap sama). Hasil posisi atau **-1**. |
| `cekStatusReservasi(kode)` | Menampilkan status satu reservasi: nama, tipe kamar, tanggal, total bayar, metode, dan status. |
| `prosesReservasi()` | **Fungsi inti alur pemesanan.** Urutannya: cek kapasitas → tampil katalog → pilih kamar → isi tanggal → isi jumlah kamar → isi identitas → kode promo → hitung biaya → konfirmasi → bayar → simpan → kurangi stok → cetak nota. Kalau salah satu tahap gagal, proses berhenti atau minta input ulang. |
| `menuPengunjung()` | Menu pengunjung: lihat katalog / buat reservasi / cek status / kembali. |
| `tampilDataReservasi()` | Menampilkan tabel seluruh reservasi untuk resepsionis. |

#### Fungsi transaksi (`transaksi.c`)

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `hitungTotalHarga(harga, malam, kamar, diskon, *sub, *pot, *total)` | Menghitung **subtotal**, **potongan**, dan **total**. Karena memakai pointer, satu fungsi bisa mengembalikan tiga nilai sekaligus. |
| `prosesPembayaran(total, Transaksi *t)` | Simulasi pembayaran. Pilih metode: **Tunai** (uang harus cukup, dihitung kembalian), **Transfer**, atau **QRIS** (cukup konfirmasi Y/T). Kalau berhasil, status transaksi jadi `LUNAS`. Hasil **1** = lunas, **0** = batal. |
| `simpanTransaksi(t)` | Menyimpan transaksi ke array `transaksi[]` lalu menambah `jumlahTransaksi`. Hasil **0** kalau array penuh. |
| `buatIdTransaksi(char *hasil)` | Membuat kode `TRX-0001`, `TRX-0002`, dst. Sama seperti kode reservasi, memakai `static` counter. |
| `cariTransaksi(idReservasi)` | Mencari posisi transaksi berdasarkan kode reservasinya. |
| `cetakNota(const Reservasi *r, const Transaksi *t)` | Mencetak nota lengkap. Menerima pointer `const`, artinya data hanya **dibaca**, tidak diubah. |

**Rumus yang dipakai:**

```
subtotal  = harga_per_malam × jumlah_malam × jumlah_kamar
potongan  = subtotal × persen_diskon ÷ 100
total     = subtotal − potongan
kembalian = uang_dibayar − total        (khusus tunai)
```

---

### Anggota 4 — Promo dan Laporan

**File:** `04_promo_laporan/promo.h`, `promo.c`, `laporan.h`, `laporan.c`

Tugasnya: mengelola kode promo dan membuat laporan transaksi.

#### Fungsi promo (`promo.c`)

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `tanggalValid(t)` | Memeriksa apakah tanggal promo benar-benar ada. |
| `bandingTanggal(a, b)` | Membandingkan dua tanggal. Hasil **-1** (a lebih awal), **0** (sama), **1** (a lebih akhir). |
| `tanggalHariIni()` | Mengambil tanggal hari ini dari jam komputer. |
| `inputTanggal(pesan, t)` | Meminta input tanggal dan mengulang kalau format/tanggalnya salah. |
| `cariPromo(kode)` | Mencari posisi promo berdasarkan kode. Hasil posisi atau **-1**. |
| `tambahPromo()` | Menambah promo baru. Kode otomatis diubah ke huruf besar, minimal 3 karakter, dan tidak boleh dobel. Persen diskon 1–100. ID baru = ID terbesar + 1. |
| `tampilPromo()` | Menampilkan tabel promo: ID, kode, diskon, berlaku sampai, status AKTIF/NONAKTIF. |
| `ubahStatusPromo(id)` | Membalik status promo: aktif jadi nonaktif, dan sebaliknya. |
| `hitungDiskon(kode, hariIni)` | **Fungsi penting.** Mengecek kode promo: ada/tidak, masih aktif/tidak, sudah kedaluwarsa/tidak. Kalau valid, mengembalikan persen diskon. Kalau tidak, mengembalikan **0** dan memberi pesan. Fungsi ini dipanggil modul reservasi saat pengunjung memasukkan kode promo. |
| `menuPromo()` | Submenu kelola promo: lihat / tambah / aktif-nonaktifkan / kembali. |

#### Fungsi laporan (`laporan.c`)

| Fungsi | Penjelasan sederhana |
|--------|----------------------|
| `hitungTotalPendapatan()` | Menjumlahkan `total_bayar` dari semua transaksi berstatus `LUNAS`. |
| `tampilDataTransaksi()` | Menampilkan tabel seluruh transaksi. |
| `riwayatTransaksi(filter)` | Menampilkan riwayat transaksi. Kalau `filter` diisi tanggal, hanya transaksi pada tanggal itu yang tampil. Kalau `filter` bernilai `NULL`, semua transaksi tampil. Di bawah tabel dihitung jumlah transaksi dan total pendapatan. |
| `laporanPendapatan()` | Membuat laporan pendapatan **per metode pembayaran** (Tunai/Transfer/QRIS): berapa transaksi dan berapa total uangnya. |
| `laporanTransaksi()` | Menu laporan untuk resepsionis: 1) semua transaksi, 2) per tanggal, 3) pendapatan per metode, 0) kembali. |

**Fungsi internal** (`bersihBufferLap`, `bacaAngkaLap`, `formatRupiah`, `cariReservasi`, `cetakBaris`, `cetakKepala`, `rekapMetode`) adalah alat bantu di dalam file ini. Awalan `static` artinya fungsi itu **hanya bisa dipakai di file ini**, supaya tidak bentrok dengan fungsi bernama sama di modul lain.

---

## Alur Program dari Awal sampai Selesai

1. Program mulai dari `main()` → `menuUtama()`.
2. Pengguna memilih:
   - **1** → `loginResepsionis()` (maksimal 3 kali coba).
   - **2** → `menuPengunjung()`.
   - **0** → keluar.
3. **Pengunjung** memilih "Buat Reservasi" → `prosesReservasi()`:
   - pilih kamar → cek stok (`cekKetersediaan`)
   - isi tanggal → validasi (`validasiTanggal`) → hitung malam (`hitungMalam`)
   - isi nama & telepon (`inputDataPengunjung`)
   - masukkan promo (`hitungDiskon`)
   - lihat rincian biaya (`hitungTotalHarga`)
   - konfirmasi Y/T
   - bayar (`prosesPembayaran`)
   - simpan transaksi (`simpanTransaksi`) → simpan reservasi → kurangi stok (`kurangiStok`)
   - cetak nota (`cetakNota`)
4. **Resepsionis** setelah login bisa membuka:
   - Kelola Kamar → `menuKamar()`
   - Kelola Promo → `menuPromo()`
   - Lihat Reservasi → `tampilDataReservasi()`
   - Laporan → `laporanTransaksi()`
5. Karena data disimpan di **array global**, reservasi yang dibuat pengunjung langsung terlihat oleh resepsionis tanpa input ulang.

---

## Contoh Perhitungan Biaya

Budi memesan **2 kamar Deluxe** (Rp450.000/malam), check-in 20-12-2026, check-out 23-12-2026, memakai promo **HEMAT10** (10%), dan membayar tunai Rp2.500.000.

| Langkah | Perhitungan | Hasil |
|---------|-------------|-------|
| Jumlah malam | 23 − 20 | 3 malam |
| Subtotal | 450.000 × 3 × 2 | Rp2.700.000 |
| Potongan (10%) | 2.700.000 × 10 ÷ 100 | Rp270.000 |
| Total bayar | 2.700.000 − 270.000 | Rp2.430.000 |
| Kembalian | 2.500.000 − 2.430.000 | Rp70.000 |

---

## Catatan dan Keterbatasan

- Data **belum disimpan ke file**, jadi akan hilang saat program ditutup. Data hanya bertahan selama program berjalan.
- Kapasitas array dibatasi: 20 kamar, 100 reservasi, 100 transaksi, 20 promo, dan 3 akun resepsionis.
- Tanggal transaksi diambil dari **jam komputer**, bukan diisi manual oleh pengguna.
- Kamar yang masih dipakai reservasi aktif sebaiknya tidak dihapus; program hanya memberi catatan pengingat.
- Satu reservasi hanya memakai **satu** kode promo.

---

Dibuat untuk memenuhi Projek Akhir Praktikum Algoritma dan Pemrograman, Semester 1 2026.
