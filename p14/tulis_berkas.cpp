// tulis_berkas.cpp: menulis ke berkas teks dengan ofstream; menimpa, menambah
// (ios::app), dan menangani berkas yang gagal dibuka. Pertemuan 14 Pemrograman Terstruktur.
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
    // 1. Membuka untuk ditulis: dibuat kalau belum ada, isi lama DIHAPUS kalau ada.
    ofstream berkas("catatan.txt");
    if (!berkas.is_open()) {                    // selalu periksa sebelum menulis
        cout << "Gagal membuka catatan.txt untuk ditulis.\n";
        return 1;
    }
    berkas << "Pemrograman Terstruktur\n";      // << bekerja persis seperti pada cout
    berkas << "Pertemuan 14: berkas teks\n";
    berkas << 3 << " baris, " << 2.5 << " jam\n";
    berkas.close();                             // isi pasti tersimpan setelah ditutup
    cout << "catatan.txt ditulis (3 baris).\n";

    // 2. Menambah di akhir tanpa menghapus isi lama: ios::app (append).
    ofstream log("log.txt", ios::app);
    if (!log.is_open()) {
        cout << "Gagal membuka log.txt.\n";
        return 1;
    }
    string pesan;
    cout << "Pesan untuk log: ";
    getline(cin, pesan);
    log << pesan << "\n";
    log.close();
    cout << "Satu baris ditambahkan ke log.txt.\n";

    // 3. Membuka yang mustahil: folder tidak ada. Tanpa error, hanya is_open() palsu.
    ofstream gagal("folder_tidak_ada/coba.txt");
    if (!gagal.is_open()) {
        cout << "folder_tidak_ada/coba.txt tidak bisa dibuka; program tetap jalan.\n";
    }
    return 0;
}
