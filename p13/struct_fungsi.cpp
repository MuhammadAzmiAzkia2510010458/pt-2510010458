// struct_fungsi.cpp: struct masuk ke fungsi (salinan atau referensi) dan keluar
// dari fungsi. Pertemuan 13 Pemrograman Terstruktur.
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Menerima SALINAN: seperti parameter int biasa, perubahan di sini tidak sampai
// ke pemanggil.
void cetakMahasiswa(Mahasiswa m) {
    cout << "  " << left << setw(20) << m.nama << m.npm
         << right << setw(8) << m.nilai_akhir << "  " << m.huruf << "\n";
}

// Menerima REFERENSI: mengisi kotak milik pemanggil, seperti bacaData di v0.7.
void bacaMahasiswa(Mahasiswa& m) {
    cout << "Nama : ";
    getline(cin, m.nama);
    cout << "NPM  : ";
    getline(cin, m.npm);
    cout << "Nilai: ";
    cin >> m.nilai_akhir;
    while (cin.fail() || m.nilai_akhir < 0 || m.nilai_akhir > 100) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka 0 sampai 100. Nilai: ";
        cin >> m.nilai_akhir;
    }
    cin.ignore(1000, '\n');
    if (m.nilai_akhir >= 60) {
        m.huruf = "Lulus";
    } else {
        m.huruf = "Belum";
    }
}

// MENGEMBALIKAN struct: satu nilai kembalian yang berisi empat ruang.
Mahasiswa buatMahasiswa(string nama, string npm, double nilai_akhir) {
    Mahasiswa m = {};
    m.nama = nama;
    m.npm = npm;
    m.nilai_akhir = nilai_akhir;
    if (nilai_akhir >= 60) {
        m.huruf = "Lulus";
    } else {
        m.huruf = "Belum";
    }
    return m;
}

// Salinan yang diubah: pemanggil tidak melihat perubahannya.
void naikkanSalinan(Mahasiswa m, double tambahan) {
    m.nilai_akhir += tambahan;
    cout << "  di dalam fungsi: " << m.nilai_akhir << "\n";
}

int main() {
    cout << fixed << setprecision(2);

    Mahasiswa dewi = buatMahasiswa("Dewi Lestari", "2024010104", 90);
    cetakMahasiswa(dewi);

    Mahasiswa baru = {};
    bacaMahasiswa(baru);                        // baru diisi oleh fungsi
    cetakMahasiswa(baru);

    naikkanSalinan(dewi, 5);
    cout << "  setelah kembali: " << dewi.nilai_akhir << "\n";
    return 0;
}
