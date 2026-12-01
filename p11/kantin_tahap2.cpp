// Kasir Kantin Kampus, tahap 2: bacaBulat, tampilkanMenu, cetakRekap, dan indeksTerlaris sudah
// dirinci; layaniPembeli dan cetakStruk masih stub. main tidak berubah sedikit pun dari tahap 1.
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

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
void layaniPembeli(const string nama[], const int harga[], int stok[], int terjual[], int jumlah) {
    cout << "[belum dirinci] layaniPembeli\n";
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

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
int cetakStruk(const string nama[], const int harga[], const int beli[], int jumlah) {
    cout << "[belum dirinci] cetakStruk\n";
    return 0;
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
