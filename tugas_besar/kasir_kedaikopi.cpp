// kerangka_awal.cpp: kerangka tahap 1 tugas besar, netral tema. Ganti nama struct,
// ruang, menu, dan fungsi sesuai rancangan top-down milikmu; jangan menulis kode
// sebelum rancangan selesai. Semua fungsi stub; warning hilang saat fungsi dirinci.
// Pertemuan 15 Pemrograman Terstruktur.
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 100;                           // daya tampung larik
const string BERKAS = "data.txt";               // ganti sesuai tema, misal aset.txt

// TODO rancangan bagian 2: satu kotak per catatan. Ganti nama dan ruangnya sesuai tema.
struct Catatan {
    string nama;
    int jumlah;
    double nilai;
};

// Pembantu umum (dipakai dari banyak tempat)
int bacaBulat(string label, int bawah, int atas);

// TODO rancangan bagian 3 dan 4: satu prototipe per kotak pada bagan hierarki
void tambahCatatan(Catatan daftar[], int& jumlah);
void tampilkanSemua(const Catatan daftar[], int jumlah);
int cariCatatan(const Catatan daftar[], int jumlah, string dicari);
void cetakRekap(const Catatan daftar[], int jumlah);

// Berkas (Pertemuan 14): wajib ada di Pertemuan 16
int muatDaftar(Catatan daftar[], string nama_berkas);
bool simpanDaftar(const Catatan daftar[], int jumlah, string nama_berkas);

int main() {
    Catatan daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);
    cout << "=== Judul Program ===\n";           // TODO: judul sesuai tema
    if (jumlah > 0) {
        cout << "Dimuat " << jumlah << " catatan dari " << BERKAS << ".\n";
    } else {
        cout << BERKAS << " belum ada; mulai dari daftar kosong.\n";
    }

    int pilihan = 0;
    do {
        cout << "\n1. Tambah\n";                 // TODO: nama menu sesuai tema
        cout << "2. Tampilkan semua\n";
        cout << "3. Cari\n";
        cout << "4. Rekap\n";
        cout << "0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tambahCatatan(daftar, jumlah);
                break;
            case 2:
                tampilkanSemua(daftar, jumlah);
                break;
            case 3: {
                string dicari;
                cout << "Nama yang dicari: ";
                getline(cin, dicari);
                int p = cariCatatan(daftar, jumlah, dicari);
                if (p == -1) {
                    cout << "Tidak ditemukan.\n";
                } else {
                    cout << "Ditemukan di nomor " << p + 1 << ".\n";
                }
                break;
            }
            case 4:
                cetakRekap(daftar, jumlah);
                break;
            default:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Tersimpan " << jumlah << " catatan ke " << BERKAS
                         << ". Sampai jumpa.\n";
                } else {
                    cout << "Gagal menyimpan ke " << BERKAS << ".\n";
                }
        }
    } while (pilihan != 0);
    return 0;
}

// Pola Pertemuan 7 dan 11: bilangan bulat dalam rentang sampai sah, buang sisa baris.
int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << " sampai " << atas << "): ";
    cin >> nilai;
    while (cin.fail() || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas
             << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

// ---------- Stub: ganti satu per satu sesuai rencana tahap ----------

void tambahCatatan(Catatan daftar[], int& jumlah) {
    cout << "[belum dirinci] tambahCatatan\n";
}

void tampilkanSemua(const Catatan daftar[], int jumlah) {
    cout << "[belum dirinci] tampilkanSemua\n";
}

int cariCatatan(const Catatan daftar[], int jumlah, string dicari) {
    cout << "[belum dirinci] cariCatatan\n";
    return -1;
}

void cetakRekap(const Catatan daftar[], int jumlah) {
    cout << "[belum dirinci] cetakRekap\n";
}

int muatDaftar(Catatan daftar[], string nama_berkas) {
    return 0;                                   // Pertemuan 16: pola muatDaftar P14
}

bool simpanDaftar(const Catatan daftar[], int jumlah, string nama_berkas) {
    return false;                               // Pertemuan 16: pola simpanDaftar P14
}
