// Kasir Kantin Kampus, tahap 1 (kerangka): main sudah lengkap sesuai rancangan, semua fungsi
// masih pengganti sementara (stub) yang hanya mencetak namanya. Program ini dibangun dan dijalankan:
// menunya sudah bisa dipakai walau belum mengerjakan apa-apa. Warning unused parameter pada stub
// adalah ukuran kemajuan: hilang satu per satu ketika fungsi dirinci.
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

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
void tampilkanMenu(const string nama[], const int harga[], const int stok[], int jumlah) {
    cout << "[belum dirinci] tampilkanMenu\n";
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
void layaniPembeli(const string nama[], const int harga[], int stok[], int terjual[], int jumlah) {
    cout << "[belum dirinci] layaniPembeli\n";
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
void cetakRekap(const string nama[], const int harga[], const int terjual[], int jumlah) {
    cout << "[belum dirinci] cetakRekap\n";
}

// Pengganti sementara: membaca tanpa validasi dulu; validasinya dirinci pada tahap berikutnya.
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    return n;
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
int cetakStruk(const string nama[], const int harga[], const int beli[], int jumlah) {
    cout << "[belum dirinci] cetakStruk\n";
    return 0;
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
int indeksTerlaris(const int terjual[], int jumlah) {
    cout << "[belum dirinci] indeksTerlaris\n";
    return 0;
}
