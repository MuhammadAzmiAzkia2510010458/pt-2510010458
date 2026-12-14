// struct_dasar.cpp: satu kotak berisi beberapa ruang bertipe berbeda.
// Pertemuan 13 Pemrograman Terstruktur.
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// Tipe baru buatan sendiri: satu Mahasiswa berisi empat ruang (anggota).
// Titik koma setelah kurung kurawal penutup wajib.
struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

int main() {
    cout << fixed << setprecision(2);

    Mahasiswa siti = {};                    // bertipe Mahasiswa; {} supaya angka 0
    siti.nama = "Siti Aminah";              // tiap ruang dipilih dengan titik
    siti.npm = "2024010101";
    siti.nilai_akhir = 83.975;
    siti.huruf = "A";

    // Isi berurutan sesuai definisi: nama, npm, nilai_akhir, huruf
    Mahasiswa budi = {"Budi Santoso", "2024010102", 67.75, "C+"};
    Mahasiswa kosong = {};                  // tanpa {} ruang angka berisi sampah

    cout << siti.nama << " (" << siti.npm << ") " << siti.nilai_akhir << " "
         << siti.huruf << "\n";
    cout << budi.nama << " (" << budi.npm << ") " << budi.nilai_akhir << " "
         << budi.huruf << "\n";
    cout << "kosong: [" << kosong.nama << "] " << kosong.nilai_akhir << "\n";

    Mahasiswa salinan = siti;               // seluruh kotak disalin sekaligus
    salinan.nama = "Siti Salinan";          // salinan berdiri sendiri
    cout << siti.nama << " / " << salinan.nama << "\n";

    budi = siti;                            // penugasan sekaligus (larik tidak bisa)
    cout << "budi sekarang: " << budi.nama << " " << budi.huruf << "\n";

    // Ruang bertipe string tetap string biasa: fungsinya ikut terbawa.
    cout << "Panjang nama: " << siti.nama.length()
         << ", huruf pertama: " << siti.nama[0] << "\n";
    return 0;
}
