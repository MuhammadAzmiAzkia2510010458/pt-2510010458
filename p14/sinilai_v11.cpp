// SiNilai v1.1 (starter): daftar mahasiswa disimpan ke berkas teks dan dimuat kembali.
// main, struct, prototipe, dan semua fungsi v1.0 sudah jadi. Lengkapi TODO 1 sampai 3.
// Pertemuan 14 Pemrograman Terstruktur.
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;                            // daya tampung larik
const string BERKAS = "sinilai.txt";            // tempat daftar disimpan antar sesi
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Satu kotak per mahasiswa: menggantikan empat larik sejajar v0.8.
struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Fungsi v0.7 sampai v1.0 yang tidak berubah (bacaJumlah hanya diberi batas atas dan boleh 0)
int bacaJumlah(int sisa);
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

Mahasiswa bacaMahasiswa();
void cetakBaris(Mahasiswa m);
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e);

// Fungsi baru v1.1: berkas
int muatDaftar(Mahasiswa daftar[], string nama_berkas);
bool simpanDaftar(const Mahasiswa daftar[], int jumlah, string nama_berkas);

int main() {
    cout << "=== SiNilai v1.1 ===\n";

    Mahasiswa daftar[MAKS];
    int jumlah_mahasiswa = muatDaftar(daftar, BERKAS);   // 0 kalau berkas belum ada
    if (jumlah_mahasiswa > 0) {
        cout << "Dimuat " << jumlah_mahasiswa << " mahasiswa dari " << BERKAS << ".\n";
    } else {
        cout << BERKAS << " belum ada; mulai dari daftar kosong.\n";
    }

    int tambahan = bacaJumlah(MAKS - jumlah_mahasiswa);
    cout << fixed << setprecision(2);
    for (int i = 0; i < tambahan; i++) {
        cout << "\n--- Mahasiswa ke-" << i + 1 << " dari " << tambahan << " ---\n";
        daftar[jumlah_mahasiswa] = bacaMahasiswa();
        cetakBaris(daftar[jumlah_mahasiswa]);
        jumlah_mahasiswa++;
    }
    if (jumlah_mahasiswa == 0) {
        cout << "Belum ada data mahasiswa.\n";
        return 0;
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;
    hitungSebaran(daftar, jumlah_mahasiswa, jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : " << rerataKelas(daftar, jumlah_mahasiswa) << "\n";
    cout << "Tertinggi        : " << daftar[0].nama << " (" << daftar[0].nilai_akhir
         << ")\n";                                // sudah terurut
    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    if (simpanDaftar(daftar, jumlah_mahasiswa, BERKAS)) {
        cout << "\nTersimpan " << jumlah_mahasiswa << " mahasiswa ke " << BERKAS << ".\n";
    } else {
        cout << "\nGagal menyimpan ke " << BERKAS << ".\n";
    }
    return 0;
}

// ---------- Fungsi v0.7 sampai v1.0 ----------

// Meminta banyaknya mahasiswa yang ditambahkan, 0 sampai sisa daya tampung.
// TODO 3: ini masih bacaJumlah v1.0 (1 sampai MAKS). Ubah prompt dan batasnya menjadi
// "Tambah mahasiswa (0 sampai sisa): " dan "Harus bilangan bulat 0 sampai sisa. Coba lagi: ".
int bacaJumlah(int sisa) {
    int jumlah = 0;
    cout << "Tambah mahasiswa (0 sampai " << sisa << "): ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 0 || jumlah > sisa) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat 0 sampai " << sisa << ". Coba lagi: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama() {
    string nama;
    bool sah = false;
    do {
        cout << "Nama      : ";
        getline(cin, nama);
        int panjang = nama.length();
        bool ada_huruf = false;
        bool ada_angka = false;
        for (int k = 0; k < panjang; k++) {
            if (nama[k] != ' ') {
                ada_huruf = true;
            }
            if (isdigit(nama[k])) {
                ada_angka = true;
            }
        }
        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            sah = true;
        }
    } while (!sah);

    int panjang = nama.length();
    bool awal_kata = true;
    for (int k = 0; k < panjang; k++) {
        if (nama[k] == ' ') {
            awal_kata = true;
        } else if (awal_kata) {
            nama[k] = toupper(nama[k]);
            awal_kata = false;
        } else {
            nama[k] = tolower(nama[k]);
        }
    }
    return nama;
}

double bacaKomponen(string label) {
    double nilai = 0;
    cout << label << ": ";
    cin >> nilai;
    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka 0 sampai 100. " << label << ": ";
        cin >> nilai;
    }
    return nilai;
}

void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas) {
    nama = bacaNama();
    cout << "NPM       : ";
    getline(cin, npm);
    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");
    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas) {
    return kehadiran * BOBOT_KEHADIRAN + mingguan * BOBOT_MINGGUAN + uts * BOBOT_UTS + uas * BOBOT_UAS;
}

string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 80) {
        return "A";
    } else if (nilai_akhir >= 75) {
        return "B+";
    } else if (nilai_akhir >= 70) {
        return "B";
    } else if (nilai_akhir >= 65) {
        return "C+";
    } else if (nilai_akhir >= 60) {
        return "C";
    } else if (nilai_akhir >= 40) {
        return "D";
    }
    return "E";
}

void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    switch (awal) {
        case 'A':
            a++;
            break;
        case 'B':
            b++;
            break;
        case 'C':
            c++;
            break;
        case 'D':
            d++;
            break;
        default:
            e++;
    }
}

void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";
    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;
        if (huruf == 'A') {
            banyak = a;
        } else if (huruf == 'B') {
            banyak = b;
        } else if (huruf == 'C') {
            banyak = c;
        } else if (huruf == 'D') {
            banyak = d;
        } else {
            banyak = e;
        }
        cout << huruf << " | ";
        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }
        cout << " " << banyak << "\n";
    }
}

// Membaca satu mahasiswa lengkap dan mengembalikannya sebagai satu kotak.
// Komponen nilai hanya perlu sampai nilai akhir dihitung, jadi tetap variabel lokal.
Mahasiswa bacaMahasiswa() {
    Mahasiswa m = {};
    double kehadiran = 0;
    double mingguan = 0;
    double uts = 0;
    double uas = 0;
    bacaData(m.nama, m.npm, kehadiran, mingguan, uts, uas);   // ruang struct sebagai referensi
    m.nilai_akhir = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
    m.huruf = hurufMutu(m.nilai_akhir);
    return m;
}

// Menerima salinan satu kotak: cukup satu parameter, bukan empat.
void cetakBaris(Mahasiswa m) {
    cout << "  " << left << setw(20) << m.nama << right << setw(7) << m.nilai_akhir
         << "  " << left << setw(3) << m.huruf;
    if (m.nilai_akhir >= 60) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double total = 0;
    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].nilai_akhir;
    }
    return total / jumlah;
}

int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int lulus = 0;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >= 60) {
            lulus++;
        }
    }
    return lulus;
}

// Indeks nilai tertinggi mulai dari kotak mulai; nilai sama memilih yang lebih dulu.
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah) {
    int tertinggi = mulai;
    for (int i = mulai + 1; i < jumlah; i++) {
        if (daftar[i].nilai_akhir > daftar[tertinggi].nilai_akhir) {
            tertinggi = i;
        }
    }
    return tertinggi;
}

// Menggantikan tukarAngka dan tukarTeks: seluruh kotak berpindah sekaligus.
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

// Selection sort menurun. Satu tukar per putaran; pasangan data tidak mungkin tercerai.
void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int t = indeksTertinggi(daftar, i, jumlah);
        if (t != i) {
            tukarMahasiswa(daftar[i], daftar[t]);
        }
    }
}

void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";
    for (int i = 0; i < jumlah; i++) {
        cout << right << setw(2) << i + 1 << ". " << daftar[i].npm << "  " << left << setw(20) << daftar[i].nama
             << right << setw(7) << daftar[i].nilai_akhir << "  " << daftar[i].huruf << "\n";
    }
}

void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e) {
    for (int i = 0; i < jumlah; i++) {
        perbaruiPenghitung(daftar[i].huruf[0], a, b, c, d, e);
    }
}

// ---------- Fungsi baru v1.1 ----------

// Memuat daftar dari berkas: satu mahasiswa per baris "npm nilai_akhir huruf nama".
// Mengembalikan banyaknya kotak terisi; 0 kalau berkas belum ada.
int muatDaftar(Mahasiswa daftar[], string nama_berkas) {
    // TODO 1: buka ifstream; kalau gagal kembalikan 0; baca sampai habis (jaga MAKS):
    // npm, nilai_akhir, huruf dengan >>, buang satu spasi, sisa baris = nama; kembalikan jumlah
    ifstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return 0;
    }
    int jumlah = 0;
    while (jumlah < MAKS &&
           berkas >> daftar[jumlah].npm
                  >> daftar[jumlah].nilai_akhir
                  >> daftar[jumlah].huruf) {
        berkas.get();
        getline(berkas, daftar[jumlah].nama);
        jumlah++;
    }
    berkas.close();
    return jumlah;
}

// Menyimpan seluruh daftar, menimpa isi lama. Nama paling akhir karena boleh berspasi.
bool simpanDaftar(const Mahasiswa daftar[], int jumlah, string nama_berkas) {
    // TODO 2: buka ofstream; kalau gagal kembalikan false; tulis satu baris per mahasiswa
    // dengan urutan npm nilai_akhir huruf nama; tutup; kembalikan true
     ofstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return false;
    }
    for (int i = 0; i < jumlah; i++) {
        berkas << daftar[i].npm << " "
               << daftar[i].nilai_akhir << " "
               << daftar[i].huruf << " "
               << daftar[i].nama << "\n";
    }
    berkas.close();
    return true;
}
