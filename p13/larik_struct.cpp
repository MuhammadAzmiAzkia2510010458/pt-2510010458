// larik_struct.cpp: larik dari struct menggantikan larik sejajar; satu tukar untuk
// seluruh kotak. Pertemuan 13 Pemrograman Terstruktur.
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;

struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
};

// const: hanya membaca larik pemanggil, seperti di Pertemuan 10.
double rerata(const Mahasiswa daftar[], int jumlah) {
    double total = 0;
    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].nilai_akhir;         // indeks dulu, baru titik
    }
    return total / jumlah;
}

int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah) {
    int tertinggi = mulai;
    for (int i = mulai + 1; i < jumlah; i++) {
        if (daftar[i].nilai_akhir > daftar[tertinggi].nilai_akhir) {
            tertinggi = i;
        }
    }
    return tertinggi;
}

// Mengembalikan indeks, atau -1 kalau tidak ada.
int cariNpm(const Mahasiswa daftar[], int jumlah, string dicari) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].npm == dicari) {
            return i;
        }
    }
    return -1;
}

// Satu tukar untuk seluruh kotak: nama, npm, dan nilai berpindah bersama.
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

// Selection sort menurun. Bandingkan dengan v0.8: empat tukar menjadi satu.
void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int t = indeksTertinggi(daftar, i, jumlah);
        if (t != i) {
            tukarMahasiswa(daftar[i], daftar[t]);
        }
    }
}

void cetakSemua(const Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        cout << "  [" << i << "] " << daftar[i].npm << "  " << left << setw(14)
             << daftar[i].nama << right << setw(6) << daftar[i].nilai_akhir << "\n";
    }
}

int main() {
    cout << fixed << setprecision(2);

    Mahasiswa daftar[MAKS];                     // 50 kotak, tiap kotak tiga ruang
    int jumlah = 0;                             // yang terpakai

    daftar[jumlah] = {"Siti Aminah", "2024010101", 83.975};
    jumlah++;
    daftar[jumlah] = {"Budi Santoso", "2024010102", 67.75};
    jumlah++;
    daftar[jumlah] = {"Rina Wati", "2024010103", 49.5};
    jumlah++;
    daftar[jumlah] = {"Dewi Lestari", "2024010104", 90};
    jumlah++;
    daftar[jumlah] = {"Eko Prasetyo", "2024010105", 71};
    jumlah++;

    cout << "Sebelum diurutkan:\n";
    cetakSemua(daftar, jumlah);
    cout << "Rata-rata : " << rerata(daftar, jumlah) << "\n";

    int p = cariNpm(daftar, jumlah, "2024010104");
    if (p == -1) {
        cout << "NPM tidak ditemukan\n";
    } else {
        cout << "NPM 2024010104 : " << daftar[p].nama << " (indeks " << p << ")\n";
    }

    urutkanMenurun(daftar, jumlah);
    cout << "\nSetelah diurutkan:\n";
    cetakSemua(daftar, jumlah);
    cout << "Tertinggi : " << daftar[0].nama << " (" << daftar[0].nilai_akhir << ")\n";
    return 0;
}
