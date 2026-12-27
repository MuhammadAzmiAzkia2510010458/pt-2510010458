# Rancangan Top-Down: Kasir Kedai Kopi

Nama / NPM: Muhammad Azmi Azkia 2510010458
Tema: Kasir Kedai Kopi

Isi bagian 1 sampai 6 di kertas dengan Format Rancangan Top-Down (03_Modul) sebelum membuka
VS Code, lalu salin ke berkas ini. Rancangan dinilai bersama kodenya: tidak ada fungsi liar yang
tidak digambar, tidak ada kotak yang tidak ditulis.

## 1. Masalah dan pengguna

Program Kasir Kedai Kopi dibuat untuk membantu proses operasional kedai kopi, seperti menghitung total pembayaran, mengecek stok produk, membuat struk pembelian, dan mengelola transaksi. Program ini digunakan oleh pengelola atau admin maupun pegawai kedai kopi untuk mempermudah kegiatan operasional sehari-hari. Program dianggap selesai apabila seluruh fungsi utamanya dapat berjalan dengan benar sesuai kebutuhan pengguna.

## 2. Data yang disimpan

Satu kotak struct per catatan, disimpan dalam larik `daftar[MAKS]` dengan `jumlah` terpakai.

| Ruang struct | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama` | `string` | ... | tidak |
| ... | ... | ... | ... |

Format satu baris di berkas teks (ruang yang boleh berspasi paling akhir): `... ... ... nama`

## 3. Bagan hierarki

```
main
 |- bacaBulat            (tingkat 2, dipakai juga oleh ...)
 |- ...                  (tingkat 1)
 |    |- ...             (tingkat 2)
 |- muatDaftar           (tingkat 1, Pertemuan 16)
 |- simpanDaftar         (tingkat 1, Pertemuan 16)
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter (const?) | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: ... | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | ... | `int` | 1 |
| ... | ... | ... | ... | ... |

## 5. Rencana tahap

1. Tahap 1 (Pertemuan 15, kerangka): `main` lengkap, semua fungsi stub; menu bisa dipilih.
2. Tahap 2 (Pertemuan 15, fitur inti): ...
3. Tahap 3 (Pertemuan 16): `muatDaftar`, `simpanDaftar`, dan fitur tambahan ...

## 6. Uji yang direncanakan

- Jalan normal: ...
- Masukan salah tipe (huruf pada angka): ...
- Batas (daftar kosong, daftar penuh, nol): ...
- Berkas: tutup program lalu buka lagi, data masih ada: ...
