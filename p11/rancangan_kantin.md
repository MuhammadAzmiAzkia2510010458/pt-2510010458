# Rancangan Top-Down: Kasir Kantin Kampus

Contoh rancangan yang sudah terisi, mengikuti Format Rancangan Top-Down (03_Modul). Rancangan ini
ditulis SEBELUM kantin_tahap1.cpp dibuat; kode hanya mengikuti apa yang sudah diputuskan di sini.

## 1. Masalah dan pengguna

Penjaga kantin melayani pembeli satu per satu: pembeli menyebut menu dan banyaknya, penjaga
menghitung total dan memberi struk, stok berkurang. Di akhir hari penjaga ingin tahu total
pendapatan dan menu terlaris. Pengguna: satu penjaga kantin, di satu komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu menu)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama[MAKS_MENU]` | `string` | nama menu | tidak |
| `harga[MAKS_MENU]` | `int` | harga per porsi (rupiah) | tidak |
| `stok[MAKS_MENU]` | `int` | sisa porsi | ya, berkurang saat dibeli |
| `terjual[MAKS_MENU]` | `int` | porsi terjual sejak kasir dibuka | ya, bertambah saat dibeli |
| `jumlah_menu` | `int` | banyaknya menu terpakai (5 dari daya tampung 10) | tidak |

## 3. Bagan hierarki

```
main
 |- bacaBulat            (tingkat 2, dipakai juga oleh layaniPembeli)
 |- tampilkanMenu        (tingkat 1)
 |- layaniPembeli        (tingkat 1)
 |    |- tampilkanMenu
 |    |- bacaBulat
 |    |- cetakStruk      (tingkat 2)
 |- cetakRekap           (tingkat 1)
      |- indeksTerlaris  (tingkat 2)
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: lihat menu, layani, rekap, selesai | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `tampilkanMenu(nama, harga, stok, jumlah)` | Mencetak daftar menu bernomor dengan harga dan stok | empat larik/jumlah, hanya dibaca (`const`) | `void` | 2 |
| `layaniPembeli(nama, harga, stok, terjual, jumlah)` | Satu pembeli: pilih menu berulang, struk, kurangi stok, tambah terjual | `stok` dan `terjual` diubah (tanpa `const`) | `void` | 3 |
| `cetakStruk(nama, harga, beli, jumlah)` | Mencetak rincian pembelian dan totalnya | tiga larik `const` dan jumlah | `int` total | 3 |
| `cetakRekap(nama, harga, terjual, jumlah)` | Mencetak penjualan tiap menu, total, dan terlaris | tiga larik `const` dan jumlah | `void` | 2 |
| `indeksTerlaris(terjual, jumlah)` | Indeks menu dengan terjual terbanyak | larik `const` dan jumlah | `int` indeks | 2 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): `main` lengkap, semua fungsi stub. Dibangun, dijalankan, menu bisa dipilih.
2. Tahap 2: `bacaBulat`, `tampilkanMenu`, `cetakRekap`, `indeksTerlaris`. Menu 1 dan 3 sudah benar.
3. Tahap 3: `layaniPembeli` dan `cetakStruk`. Semua menu bekerja; uji dengan `contoh_masukan.txt`.

## 6. Uji yang direncanakan

- Beli 2 Nasi Goreng dan 5 Es Teh: struk 55000, stok Nasi Goreng menjadi 8.
- Minta 20 Nasi Goreng saat sisa 8: ditolak; beli 8 lalu minta lagi: "habis".
- Ketik `abc` pada nomor menu: ditolak, tidak ada perulangan tanpa akhir.
- Rekap: Nasi Goreng 10, Es Teh 5, total 175000, terlaris Nasi Goreng.
