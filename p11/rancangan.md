# Rancangan Top-Down: Stok Toko

Rancangan ini dibuat sebelum program `stok_toko.cpp` dibuat. 
Kode program nantinya mengikuti keputusan yang sudah ditentukan dalam rancangan ini.

## 1. Masalah dan pengguna

Penjaga toko mengelola persediaan barang setiap hari. Penjaga toko perlu mengetahui daftar barang, jumlah stok, dan harga setiap barang. Ketika ada barang baru, penjaga dapat menambahkannya ke dalam daftar. Ketika ada barang masuk atau keluar, jumlah stok harus diperbarui. Penjaga juga ingin mengetahui barang yang hampir habis agar dapat segera melakukan pembelian kembali.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu menu)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama[MAKS_BARANG]` | `string` | nama barang | ya, saat menambahkan barang |
| `stok[MAKS_BARANG]` | `int` | jumlah stok barang | ya, saat barang masuk atau keluar |
| `harga[MAKS_BARANG]` | `int` | harga satuan barang (rupiah) | ya, saat menambahkan barang |
| `jumlah_menu` | `int` | banyaknya barang yang terdaftar | ya, saat menambahkan barang |

Kapasitas maksimal adalah 50 jenis barang (MAKS_BARANG = 50). Batas barang hampir habis adalah stok 5 atau kurang.

## 3. Bagan hierarki

```
main
 |- bacaBulat              (tingkat 2)
 |- tampilkanDaftarBarang  (tingkat 1)
 |- kelolaStok             (tingkat 1)
 |    |- tampilkanDaftarBarang
 |    |- bacaBulat
 |    |- tambahBarang      (tingkat 2)
 |    |- catatBarangMasuk  (tingkat 2)
 |    |- catatBarangKeluar (tingkat 2)
 |    |- cariIndeksBarang  (tingkat 2)
 |- tampilkanLaporan       (tingkat 1)
      |- tampilkanBarangHampirHabis  (tingkat 2)
      |- hitungNilaiPersediaan       (tingkat 2)
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: lihat daftar barang, kelola stok, laporan, dan selesai | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `tampilkanDaftarBarang(nama, stok, harga, jumlah)` | Mencetak daftar barang bernomor dengan nama, stok, dan harga | tiga larik dan jumlah, hanya dibaca (`const`) | `void` | 2 |
| `kelolaStok(nama, stok, harga, jumlah, kapasitas)` | Menampilkan submenu pengelolaan stok dan memanggil tindakan sesuai pilihan pengguna | nama dan harga dibaca (const), stok dan jumlah dapat diubah | `void` | 3 |
| `tambahBarang(nama, stok, harga, jumlah, kapasitas)` | Menambahkan satu barang baru ke dalam daftar selama kapasitas masih tersedia | nama, stok, dan harga diubah, jumlah melalui referensi | `void` | 3 |
| `catatBarangMasuk(nama, stok, jumlah)` | Menambahkan jumlah stok barang berdasarkan barang yang dipilih | nama dibaca (`const`), stok diubah | `void` | 3 |
| `catatBarangKeluar(nama, stok, jumlah)` | Mengurangi jumlah stok barang sesuai jumlah barang yang keluar | nama dibaca (`const`), stok diubah | `void` | 3 |
| `cariIndeksBarang(nama, jumlah, target)` | Mencari indeks barang berdasarkan nama yang dimasukkan | larik nama dibaca (`const`), jumlah, dan target | int indeks atau -1 jika tidak ditemukan | 2 |
| `tampilkanLaporan(nama, stok, harga, jumlah)` | Menampilkan laporan kondisi persediaan barang | tiga larik dan jumlah, hanya dibaca (`const`) | `void` | 2 |
| `tampilkanBarangHampirHabis(nama, stok, jumlah)` | Mencetak barang yang memiliki stok 5 atau kurang | larik nama dan stok dibaca (`const`), jumlah | `void` | 2 |
| `hitungNilaiPersediaan(stok, harga, jumlah)` | Menghitung total nilai seluruh persediaan barang berdasarkan stok dan harga | larik stok dan harga dibaca (const), jumlah | `int` total nilai | 2 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): `main` lengkap dengan menu berulang dan semua fungsi stub. Program dibangun dan dijalankan untuk memastikan menu dapat dipilih.
2. Tahap 2: `bacaBulat`, `tampilkanDaftarBarang`, `cariIndeksBarang`, `tampilkanLaporan`, `tampilkanBarangHampirHabis`, dan `hitungNilaiPersediaan`. Menu melihat daftar barang dan laporan sudah dapat digunakan.
3. Tahap 3: `kelolaStok`, `tambahBarang`, `catatBarangMasuk`, dan `catatBarangKeluar`. Semua fitur pengelolaan stok dapat digunakan dan diuji. dengan `contoh_masukan.txt`.

## 6. Uji yang direncanakan

- Melihat daftar barang: tampilkan lima barang awal beserta stok dan harganya.
- Barang hampir habis: Keyboard (stok 5) dan Flashdisk (stok 3) muncul dalam laporan, sedangkan Mouse (stok 10) tidak muncul.
- Barang masuk dan keluar: Mouse memiliki stok 10. Tambah 5 barang sehingga stok menjadi 15, kemudian keluarkan 3 barang sehingga stok menjadi 12.
- Input tidak valid: masukkan abc ketika diminta memasukkan angka. Program menolak masukan dan meminta pengguna mengulanginya.
- Pencarian barang: cari Keyboard dan program menemukan indeks 1. Jika nama barang tidak terdaftar, program menampilkan pesan tidak ditemukan.
- Kapasitas penuh: ketika jumlah barang sudah mencapai 50, penambahan barang baru ditolak.
