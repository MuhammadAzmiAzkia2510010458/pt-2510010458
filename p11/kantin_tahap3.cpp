// Kasir Kantin Kampus, tahap 3 (lengkap): semua fungsi pada bagan hierarki sudah dirinci.
// Bandingkan dengan kantin_tahap1.cpp (kerangka) dan kantin_tahap2.cpp: main tidak pernah berubah
// sejak tahap 1; yang berubah hanya isi fungsi-fungsi yang satu per satu diisi.
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_MENU = 10;

// Tingkat 1: tiga sub-masalah yang dipanggil main
void tampilkanMenu(const string nama[], const int harga[], const int stok[], int jumlah);
void layaniPembeli(const string nama[], const int harga[], int stok[], int terjual[], int jumlah);
void cetakRekap(const string nama[], const int harga[], const int terjual[], int jumlah);
// Tingkat 2: pembantu yang dipakai oleh tingkat 1 (bacaBulat juga dipakai main)
int bacaBulat(string label, int bawah, int atas);
int cetakStruk(const string nama[], const int harga[], const int beli[], int jumlah);
int indeksTerlaris(const int terjual[], int jumlah);

int main() {
    string nama[MAKS_MENU] = {"Nasi Goreng", "Mie Ayam", "Es Teh", "Kopi", "Roti Bakar"};
    int harga[MAKS_MENU] = {15000, 12000, 5000, 6000, 8000};
    int stok[MAKS_MENU] = {10, 8, 20, 15, 12};
    int terjual[MAKS_MENU] = {};
    int jumlah_menu = 5;

    int pilihan = 0;
    do {
        cout << "\n=== Kasir Kantin Kampus ===\n";
        cout << "1. Lihat menu\n";
        cout << "2. Layani pembeli\n";
        cout << "3. Rekap penjualan\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 3);

        switch (pilihan) {
            case 1:
                tampilkanMenu(nama, harga, stok, jumlah_menu);
                break;
            case 2:
                layaniPembeli(nama, harga, stok, terjual, jumlah_menu);
                break;
            case 3:
                cetakRekap(nama, harga, terjual, jumlah_menu);
                break;
            default:
                cout << "Kasir ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);
    return 0;
}

// Mencetak daftar menu bernomor 1 sampai jumlah beserta harga dan sisa stok.
void tampilkanMenu(const string nama[], const int harga[], const int stok[], int jumlah) {
    cout << "\nNo  Menu            Harga  Stok\n";
    for (int i = 0; i < jumlah; i++) {
        cout << setw(2) << i + 1 << "  " << left << setw(14) << nama[i]
             << right << setw(7) << harga[i] << setw(6) << stok[i] << "\n";
    }
}

// Satu pembeli: pilih menu berulang sampai 0, catat di larik beli, cetak struk, lalu
// kurangi stok dan tambah terjual (dua larik milik main yang memang boleh diubah).
void layaniPembeli(const string nama[], const int harga[], int stok[], int terjual[], int jumlah) {
    int beli[MAKS_MENU] = {};
    tampilkanMenu(nama, harga, stok, jumlah);

    int nomor = bacaBulat("Nomor menu (0 selesai)", 0, jumlah);
    while (nomor != 0) {
        int i = nomor - 1;                          // nomor menu 1..jumlah, indeks 0..jumlah-1
        int sisa = stok[i] - beli[i];
        if (sisa == 0) {
            cout << "Stok " << nama[i] << " habis.\n";
        } else {
            cout << "Sisa " << nama[i] << ": " << sisa << "\n";
            int banyak = bacaBulat("Banyak", 1, sisa);
            beli[i] += banyak;
        }
        nomor = bacaBulat("Nomor menu (0 selesai)", 0, jumlah);
    }

    int total = cetakStruk(nama, harga, beli, jumlah);
    if (total > 0) {
        for (int i = 0; i < jumlah; i++) {
            stok[i] -= beli[i];
            terjual[i] += beli[i];
        }
    }
}

// Rekap seluruh penjualan sejak kasir dibuka, termasuk menu terlaris.
void cetakRekap(const string nama[], const int harga[], const int terjual[], int jumlah) {
    int total = 0;
    int porsi = 0;
    cout << "\n--- Rekap Penjualan ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (terjual[i] > 0) {
            cout << left << setw(14) << nama[i] << right << setw(4) << terjual[i]
                 << " x " << setw(6) << harga[i] << " = " << setw(7) << terjual[i] * harga[i] << "\n";
            total += terjual[i] * harga[i];
            porsi += terjual[i];
        }
    }
    cout << "Total pendapatan : " << total << "\n";
    if (porsi > 0) {
        int t = indeksTerlaris(terjual, jumlah);
        cout << "Terlaris         : " << nama[t] << " (" << terjual[t] << " porsi)\n";
    } else {
        cout << "Belum ada penjualan.\n";
    }
}

// Pembacaan aman bilangan bulat dalam rentang bawah..atas (pola Pertemuan 7 dan 9).
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
        cin >> n;
    }
    return n;
}

// Mencetak struk dari larik beli dan mengembalikan totalnya (0 kalau tidak ada yang dibeli).
int cetakStruk(const string nama[], const int harga[], const int beli[], int jumlah) {
    int total = 0;
    cout << "\n--- Struk ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (beli[i] > 0) {
            cout << left << setw(14) << nama[i] << right << setw(3) << beli[i]
                 << " x " << setw(6) << harga[i] << " = " << setw(7) << beli[i] * harga[i] << "\n";
            total += beli[i] * harga[i];
        }
    }
    if (total == 0) {
        cout << "Tidak ada pembelian.\n";
    } else {
        cout << "Total            : " << total << "\n";
    }
    return total;
}

// Indeks menu dengan terjual terbanyak (pola indeksTerbesar Pertemuan 10).
int indeksTerlaris(const int terjual[], int jumlah) {
    int terlaris = 0;
    for (int i = 1; i < jumlah; i++) {
        if (terjual[i] > terjual[terlaris]) {
            terlaris = i;
        }
    }
    return terlaris;
}
