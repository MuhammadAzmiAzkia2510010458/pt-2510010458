# P14 Berkas Teks: Menyimpan dan Memuat Data Program

- **Nama:** Muhammad Azmi Azkia
- **NPM:** 2510010458
- **Program Studi:** Teknik Informatika
- **Mata Kuliah:** Pemrograman Terstruktur
- **Pertemuan:** 14

Folder kode Pertemuan 14 Pemrograman Terstruktur. `ofstream` dan `ifstream` dipakai persis seperti
`cout` dan `cin`; satu-satunya yang benar-benar baru adalah membuka, memeriksa `is_open()`, membaca
sampai akhir berkas, dan menutup.

## Isi

| Berkas | Kegunaan |
|---|---|
| `tulis_berkas.cpp` | `ofstream`: menimpa (`catatan.txt`), menambah di akhir dengan `ios::app` (`log.txt`), dan berkas yang gagal dibuka (folder tidak ada) tanpa error |
| `baca_berkas.cpp` | `ifstream`: baris per baris dengan `while (getline(...))`, angka per angka dengan `while (berkas >> x)`, membedakan habis (`eof()`) dari isi yang salah |
| `angka.txt` | Data untuk `baca_berkas.cpp`; sengaja berisi `abc` supaya pembacaan berhenti sebelum habis |
| `daftar_berkas.cpp` | `simpanDaftar` dan `muatDaftar` untuk larik dari `struct`, satu mahasiswa per baris `npm nilai_akhir huruf nama`; pola SiNilai v1.1 |
| `sinilai_v11_awal.cpp` | Starter SiNilai v1.1: `main` dan semua fungsi v1.0 sudah jadi; TODO 1 `muatDaftar`, TODO 2 `simpanDaftar`, TODO 3 `bacaJumlah(sisa)` |
| `contoh_masukan.txt` | Sesi pertama (sama dengan Pertemuan 7 sampai 13): enam mahasiswa, sengaja berantakan |
| `contoh_masukan_2.txt` | Sesi kedua: menambah satu mahasiswa ke daftar yang dimuat dari `sinilai.txt` |
| `.vscode/`, `.gitignore` | Sama dengan pertemuan sebelumnya |

`tulis_berkas`, `baca_berkas`, dan `daftar_berkas` membuat `catatan.txt`, `log.txt`, dan `coba.txt`
di folder tempat program dijalankan; SiNilai v1.1 membuat `sinilai.txt`.

## SiNilai v1.1

Format `sinilai.txt`: satu baris per mahasiswa, nama paling akhir karena boleh berspasi.

```
2024010104 90 A Dewi Lestari
2024010101 83.975 A Siti Aminah
```

| Fungsi | Perubahan dari v1.0 | Status di starter |
|---|---|---|
| `int muatDaftar(Mahasiswa daftar[], string nama_berkas)` | baru; 0 kalau berkas belum ada; berhenti di akhir berkas atau `MAKS` | TODO 1 |
| `bool simpanDaftar(const Mahasiswa daftar[], int jumlah, string nama_berkas)` | baru; menimpa isi lama | TODO 2 |
| `int bacaJumlah(int sisa)` | prompt `Tambah mahasiswa (0 sampai sisa): `, boleh 0 | TODO 3 |
| `main` | memuat dulu, menambah `tambahan` mahasiswa, mengolah seperti v1.0, menyimpan di akhir; berhenti dengan `Belum ada data mahasiswa.` kalau daftar kosong | jadi |
| semua fungsi lain | tidak berubah | jadi |

Sesi pertama (`sinilai.txt` belum ada) dengan `contoh_masukan.txt` berbeda dari v1.0 hanya pada baris
judul, baris `sinilai.txt belum ada`, prompt jumlah, dan baris `Tersimpan 6 mahasiswa` di akhir.
Sesi kedua dengan `contoh_masukan_2.txt` memuat enam mahasiswa itu, menambah Gita Permata (90.00, A),
dan mencetak peringkat tujuh orang. Starter memberi 6 warning `unused parameter`.

## Perbandingan diff keluaran_v10.txt keluaran_v11.txt
```text
kzkia@Azukia MINGW64 /d/Kuliah/Semester 3/Pemograman Terstruktur/pt-2510010458/p14 (main)
$  diff keluaran_v10.txt keluaran_v11.txt
1,2c1,3
< === SiNilai v1.0 ===
< Jumlah mahasiswa (1 sampai 50): 
---
> === SiNilai v1.1 ===
> sinilai.txt belum ada; mulai dari daftar kosong.
> Tambah mahasiswa (0 sampai 50): 
22,26d22
<   putaran 1: Dewi Lestari Budi Santoso Rina Wati Siti Aminah Eko Prasetyo Fajar Nugroho 
<   putaran 2: Dewi Lestari Siti Aminah Rina Wati Budi Santoso Eko Prasetyo Fajar Nugroho 
<   putaran 3: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 
<   putaran 4: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 
<   putaran 5: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 
29,34c25,30
<  1. 2024010104 Dewi Lestari          90.00 A
<  2. 2024010101 Siti Aminah           83.97 A
<  3. 2024010105 Eko Prasetyo          71.00 B
<  4. 2024010102 Budi Santoso          67.75 C+
<  5. 2024010103 Rina Wati             49.50 D
<  6. 2024010106 Fajar Nugroho         25.75 E
---
>  1. 2024010104  Dewi Lestari          90.00  A
>  2. 2024010101  Siti Aminah           83.97  A
>  3. 2024010105  Eko Prasetyo          71.00  B
>  4. 2024010102  Budi Santoso          67.75  C+
>  5. 2024010103  Rina Wati             49.50  D
>  6. 2024010106  Fajar Nugroho         25.75  E
48a45,46
> 
> Tersimpan 6 mahasiswa ke sinilai.txt.
```

## Hasil contoh_masukan_2.txt
```text
kzkia@Azukia MINGW64 /d/Kuliah/Semester 3/Pemograman Terstruktur/pt-2510010458/p14 (main)
$ ./sinilai_v11 < contoh_masukan_2.txt
=== SiNilai v1.1 ===
Dimuat 6 mahasiswa dari sinilai.txt.
Tambah mahasiswa (0 sampai 44): 
--- Mahasiswa ke-1 dari 1 ---
Nama      : NPM       : Kehadiran : Mingguan  : UTS       : UAS       :   Gita Permata          90.00  A  Lulus

=== Peringkat Kelas ===
 1. 2024010104  Dewi Lestari          90.00  A
 2. 2024010107  Gita Permata          90.00  A
 3. 2024010101  Siti Aminah           83.97  A
 4. 2024010105  Eko Prasetyo          71.00  B
 5. 2024010102  Budi Santoso          67.75  C+
 6. 2024010103  Rina Wati             49.50  D
 7. 2024010106  Fajar Nugroho         25.75  E

=== Laporan Kelas ===
Jumlah mahasiswa : 7
Lulus            : 5
Belum lulus      : 2
Rata-rata kelas  : 68.28
Tertinggi        : Dewi Lestari (90.00)

Sebaran huruf mutu:
A | ### 3
B | # 1
C | # 1
D | # 1
E | # 1

Tersimpan 7 mahasiswa ke sinilai.txt.
```
## Membaca isi sinilai.txt setelah menambah 1 Mahasiswa baru
```text
kzkia@Azukia MINGW64 /d/Kuliah/Semester 3/Pemograman Terstruktur/pt-2510010458/p14 (main)
$ cat sinilai.txt
2024010104 90 A Dewi Lestari
2024010107 90 A Gita Permata
2024010101 83.975 A Siti Aminah
2024010105 71 B Eko Prasetyo
2024010102 67.75 C+ Budi Santoso
2024010103 49.5 D Rina Wati
2024010106 25.75 E Fajar Nugroho
```

## Yang dikumpulkan mahasiswa

Folder `p14` di repository `pt-NPM` berisi `sinilai_v11.cpp` dan `sinilai.txt` hasil dua sesi.
Lihat Modul Pertemuan 14 bagian E.

## Deklarasi AI

CHATGPT, jelaskan lebih rinci materi ini agar lebih bisa dipahami. 
Umpan balik, AI cukup menjelaskan materi sehingga saya mudah memahami modul materi