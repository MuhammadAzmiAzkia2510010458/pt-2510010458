// baca_berkas.cpp: membaca berkas teks dengan ifstream, baris per baris (getline) dan
// angka per angka (>>), sampai akhir berkas. Pertemuan 14 Pemrograman Terstruktur.
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
    // 1. Baris per baris: getline mengembalikan "gagal" begitu berkas habis.
    ifstream berkas("catatan.txt");
    if (!berkas.is_open()) {
        cout << "catatan.txt tidak ditemukan. Jalankan tulis_berkas dulu.\n";
        return 1;
    }
    string baris;
    int nomor = 0;
    while (getline(berkas, baris)) {            // berhenti sendiri di akhir berkas
        nomor++;
        cout << nomor << ": " << baris << "\n";
    }
    berkas.close();
    cout << nomor << " baris dibaca.\n\n";

    // 2. Angka per angka: >> seperti pada cin, dipisah spasi atau baris baru.
    ifstream angka("angka.txt");
    if (!angka.is_open()) {
        cout << "angka.txt tidak ditemukan.\n";
        return 1;
    }
    double x = 0;
    double total = 0;
    int banyak = 0;
    while (angka >> x) {                        // gagal = habis atau bukan angka
        total += x;
        banyak++;
    }
    if (!angka.eof()) {                         // berhenti bukan karena habis
        cout << "Berhenti sebelum akhir berkas: ada isi yang bukan angka.\n";
    }
    angka.close();
    cout << banyak << " angka dibaca, total " << total << "\n";
    if (banyak > 0) {
        cout << "Rata-rata " << total / banyak << "\n";
    }
    return 0;
}
