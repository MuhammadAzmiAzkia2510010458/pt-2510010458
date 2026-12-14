# P13 struct dan Larik dari struct

- **Nama:** Muhammad Azmi Azkia
- **NPM:** 2510010458
- **Program Studi:** Teknik Informatika
- **Mata Kuliah:** Pemrograman Terstruktur
- **Pertemuan:** 13

Folder kode Pertemuan 13 Pemrograman Terstruktur. `struct` membundel beberapa ruang bertipe berbeda
menjadi satu tipe baru; larik dari `struct` menggantikan larik sejajar Pertemuan 10. Tanpa fungsi
anggota, tanpa constructor: itu bagian `class` di Pemrograman Berbasis Objek.

## Isi

| Berkas | Kegunaan |
|---|---|
| `struct_dasar.cpp` | Definisi `struct Mahasiswa`, akses ruang dengan titik, inisialisasi `{...}` dan `{}`, salin dan penugasan seluruh kotak sekaligus |
| `struct_fungsi.cpp` | `struct` sebagai parameter salinan (`cetakMahasiswa`), referensi pengisi (`bacaMahasiswa`), nilai kembalian (`buatMahasiswa`); salinan yang diubah tidak sampai ke pemanggil |
| `larik_struct.cpp` | `Mahasiswa daftar[MAKS]` dengan jumlah terpakai; `rerata`, `indeksTertinggi`, `cariNpm` (`const`); satu `tukarMahasiswa` menggantikan empat tukar; selection sort menurun |
| `sinilai_v10_awal.cpp` | Starter SiNilai v1.0: `struct`, `main`, prototipe, semua fungsi lama, `cetakBaris(Mahasiswa)`, dan `tukarMahasiswa` sudah jadi; TODO 1 sampai 7 |
| `contoh_masukan.txt` | Sama dengan Pertemuan 7, 9, dan 10 (sengaja berantakan) |
| `.vscode/`, `.gitignore` | Sama dengan pertemuan sebelumnya |

## SiNilai v1.0

```cpp
struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};
Mahasiswa daftar[MAKS];
```

| Fungsi | Perubahan dari v0.8 | Status di starter |
|---|---|---|
| `bacaJumlah`, `bacaNama`, `bacaKomponen`, `bacaData`, `hitungNilaiAkhir`, `hurufMutu`, `perbaruiPenghitung`, `cetakSebaran` | tidak berubah | jadi |
| `Mahasiswa bacaMahasiswa()` | baru: memanggil `bacaData(m.nama, m.npm, ...)`, mengisi `m.nilai_akhir` dan `m.huruf`, mengembalikan satu kotak | TODO 1 |
| `void cetakBaris(Mahasiswa m)` | satu parameter menggantikan empat; `lulus` dihitung di dalam | jadi |
| `double rerataKelas(const Mahasiswa daftar[], int jumlah)` | `nilai_akhir[i]` menjadi `daftar[i].nilai_akhir` | TODO 2 |
| `int hitungLulus(const Mahasiswa daftar[], int jumlah)` | sama | TODO 3 |
| `int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah)` | sama; tetap `>` | TODO 4 |
| `void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b)` | menggantikan `tukarAngka` dan `tukarTeks` | jadi |
| `void urutkanMenurun(Mahasiswa daftar[], int jumlah)` | empat tukar menjadi satu | TODO 5 |
| `void cetakPeringkat(const Mahasiswa daftar[], int jumlah)` | satu larik menggantikan empat | TODO 6 |
| `void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, ..., int& e)` | `huruf[i][0]` menjadi `daftar[i].huruf[0]` | TODO 7 |

Keluaran v1.0 pada `contoh_masukan.txt` sama persis dengan v0.8 kecuali baris judul (`diff` hanya
menunjukkan baris 1). Starter memberi 17 warning `unused parameter` yang hilang satu per satu.

## Kode dan Hasil uji sinilai v1.0 dibandingkan sinilai v0.8 sesuai masukan.txt
```cpp
// SiNilai v1.0 (starter): empat larik sejajar v0.8 menjadi satu larik dari struct Mahasiswa.
// main, struct, prototipe, semua fungsi lama, cetakBaris, dan tukarMahasiswa sudah jadi.
// Lengkapi TODO 1 sampai 7 dengan menyalin fungsi v0.8 milikmu dan mengganti larik sejajar
// menjadi daftar[i].ruang. Pertemuan 13 Pemrograman Terstruktur.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;                            // daya tampung larik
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

// Fungsi v0.7 dan v0.8 yang tidak berubah sama sekali
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi v1.0: menerima atau mengembalikan Mahasiswa
Mahasiswa bacaMahasiswa();
void cetakBaris(Mahasiswa m);
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e);

int main() {
    cout << "=== SiNilai v1.0 ===\n";
    int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);

    Mahasiswa daftar[MAKS];                     // satu larik; tiap kotak berisi empat ruang

    for (int i = 0; i < jumlah_mahasiswa; i++) {
        cout << "\n--- Mahasiswa ke-" << i + 1 << " dari " << jumlah_mahasiswa << " ---\n";
        daftar[i] = bacaMahasiswa();            // satu nilai kembalian berisi empat ruang
        cetakBaris(daftar[i]);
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
    return 0;
}

// ---------- Fungsi v0.7 dan v0.8 yang tidak berubah ----------

// Meminta jumlah mahasiswa 1 sampai MAKS sampai sah, lalu membuang sisa baris.
int bacaJumlah() {
    int jumlah = 0;
    cout << "Jumlah mahasiswa (1 sampai " << MAKS << "): ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat 1 sampai " << MAKS << ". Coba lagi: ";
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

// ---------- Fungsi v1.0 ----------

// Membaca satu mahasiswa lengkap dan mengembalikannya sebagai satu kotak.
Mahasiswa bacaMahasiswa() {
    Mahasiswa m = {};
    double kehadiran = 0;
    double mingguan = 0;
    double uts = 0;
    double uas = 0;
    bacaData(m.nama, m.npm, kehadiran, mingguan, uts, uas);
    m.nilai_akhir = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
    m.huruf = hurufMutu(m.nilai_akhir);
    // TODO 1: empat variabel lokal komponen, lalu bacaData(m.nama, m.npm, ...),
    // hitung m.nilai_akhir dan m.huruf, kembalikan m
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
    // TODO 2: salin rerataKelas v0.8; nilai_akhir[i] menjadi daftar[i].nilai_akhir
    double total = 0;
    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].nilai_akhir;
    }
    return total / jumlah;
}

int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    // TODO 3: salin hitungLulus v0.8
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
    // TODO 4: salin indeksTertinggi v0.8; tetap > supaya nilai sama memilih yang lebih dulu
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

// Selection sort menurun.
void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    // TODO 5: selection sort v0.8, tetapi empat tukar menjadi satu tukarMahasiswa
    for (int i = 0; i < jumlah - 1; i++) {      // kotak terakhir otomatis benar
        int t = indeksTertinggi(daftar, i, jumlah);
        if (t != i) {
            tukarMahasiswa(daftar[i], daftar[t]);
        }
        cout << "  putaran " << i + 1 << ": ";
        for (int k = 0; k < jumlah; k++) {
            cout << daftar[k].nama << " ";
        }
        cout << "\n";
    }
}

void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    // TODO 6: salin cetakPeringkat v0.8; npm[i] menjadi daftar[i].npm, dan seterusnya
    cout << "\n=== Peringkat Kelas ===\n";
    for (int i = 0; i < jumlah; i++) {
        cout << right << setw(2) << i + 1 << ". "
             << daftar[i].npm << " "
             << left << setw(20) << daftar[i].nama
             << right << setw(7) << daftar[i].nilai_akhir
             << " " << daftar[i].huruf << "\n";
    }
}

void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e) {
    // TODO 7: salin hitungSebaran v0.8; huruf[i][0] menjadi daftar[i].huruf[0]
    for (int i = 0; i < jumlah; i++) {
         perbaruiPenghitung(daftar[i].huruf[0], a, b, c, d, e);
    }
}
```

```text
=== SiNilai v1.0 ===
Jumlah mahasiswa (1 sampai 50): 6

--- Mahasiswa ke-1 dari 6 ---
Nama      : siti AMINAH
NPM       : 2024010101
Kehadiran : 100
Mingguan  : 85.5
UTS       : 78
UAS       : 80
  Siti Aminah           83.97  A  Lulus

--- Mahasiswa ke-2 dari 6 ---
Nama      : BUDI SANTOSO
NPM       : 2024010102
Kehadiran : 80
Mingguan  : 70
UTS       : 65
UAS       : 60
  Budi Santoso          67.75  C+ Lulus

--- Mahasiswa ke-3 dari 6 ---
Nama      : r2d2
Nama tidak boleh mengandung angka.
Nama      : rina wati
NPM       : 2024010103
Kehadiran : 60
Mingguan  : 50
UTS       : 40
UAS       : 55
  Rina Wati             49.50  D  Belum lulus

--- Mahasiswa ke-4 dari 6 ---
Nama      : dewi lestari
NPM       : 2024010104
Kehadiran : 90
Mingguan  : abc
Harus angka 0 sampai 100. Mingguan  : 90
UTS       : 90
UAS       : 90
  Dewi Lestari          90.00  A  Lulus

--- Mahasiswa ke-5 dari 6 ---
Nama      : eko PRASETYO
NPM       : 2024010105
Kehadiran : 75
Mingguan  : 72
UTS       : 120
Harus angka 0 sampai 100. UTS       : 70
UAS       : 68
  Eko Prasetyo          71.00  B  Lulus

--- Mahasiswa ke-6 dari 6 ---
Nama      : fajar nugroho
NPM       : 2024010106
Kehadiran : 30
Mingguan  : 20
UTS       : 35
UAS       : 25
  Fajar Nugroho         25.75  E  Belum lulus
  putaran 1: Dewi Lestari Budi Santoso Rina Wati Siti Aminah Eko Prasetyo Fajar Nugroho 
  putaran 2: Dewi Lestari Siti Aminah Rina Wati Budi Santoso Eko Prasetyo Fajar Nugroho 
  putaran 3: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 
  putaran 4: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 
  putaran 5: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 

=== Peringkat Kelas ===
 1. 2024010104 Dewi Lestari          90.00 A
 2. 2024010101 Siti Aminah           83.97 A
 3. 2024010105 Eko Prasetyo          71.00 B
 4. 2024010102 Budi Santoso          67.75 C+
 5. 2024010103 Rina Wati             49.50 D
 6. 2024010106 Fajar Nugroho         25.75 E

=== Laporan Kelas ===
Jumlah mahasiswa : 6
Lulus            : 4
Belum lulus      : 2
Rata-rata kelas  : 64.66
Tertinggi        : Dewi Lestari (90.00)

Sebaran huruf mutu:
A | ## 2
B | # 1
C | # 1
D | # 1
E | # 1
```
## Versi keluaran sinilai v0.8
```text
=== SiNilai v0.8 ===
Jumlah mahasiswa (1 sampai 50): 6

--- Mahasiswa ke-1 dari 6 ---
Nama      : siti AMINAH
NPM       : 2024010101
Kehadiran : 100
Mingguan  : 85.5
UTS       : 78
UAS       : 80
  Siti Aminah           83.97  A  Lulus

--- Mahasiswa ke-2 dari 6 ---
Nama      : BUDI SANTOSO
NPM       : 2024010102
Kehadiran : 80
Mingguan  : 70
UTS       : 65
UAS       : 60
  Budi Santoso          67.75  C+ Lulus

--- Mahasiswa ke-3 dari 6 ---
Nama      : r2d2
Nama tidak boleh mengandung angka.
Nama      : rina wati
NPM       : 2024010103
Kehadiran : 60
Mingguan  : 50
UTS       : 40
UAS       : 55
  Rina Wati             49.50  D  Belum lulus

--- Mahasiswa ke-4 dari 6 ---
Nama      : dewi lestari
NPM       : 2024010104
Kehadiran : 90
Mingguan  : abc
Harus angka 0 sampai 100. Mingguan  : 90
UTS       : 90
UAS       : 90
  Dewi Lestari          90.00  A  Lulus

--- Mahasiswa ke-5 dari 6 ---
Nama      : eko PRASETYO
NPM       : 2024010105
Kehadiran : 75
Mingguan  : 72
UTS       : 120
Harus angka 0 sampai 100. UTS       : 70
UAS       : 68
  Eko Prasetyo          71.00  B  Lulus

--- Mahasiswa ke-6 dari 6 ---
Nama      : fajar nugroho
NPM       : 2024010106
Kehadiran : 30
Mingguan  : 20
UTS       : 35
UAS       : 25
  Fajar Nugroho         25.75  E  Belum lulus
  putaran 1: Dewi Lestari Budi Santoso Rina Wati Siti Aminah Eko Prasetyo Fajar Nugroho 
  putaran 2: Dewi Lestari Siti Aminah Rina Wati Budi Santoso Eko Prasetyo Fajar Nugroho 
  putaran 3: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 
  putaran 4: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 
  putaran 5: Dewi Lestari Siti Aminah Eko Prasetyo Budi Santoso Rina Wati Fajar Nugroho 

=== Peringkat Kelas ===
 1. 2024010104 Dewi Lestari          90.00 A
 2. 2024010101 Siti Aminah           83.97 A
 3. 2024010105 Eko Prasetyo          71.00 B
 4. 2024010102 Budi Santoso          67.75 C+
 5. 2024010103 Rina Wati             49.50 D
 6. 2024010106 Fajar Nugroho         25.75 E

=== Laporan Kelas ===
Jumlah mahasiswa : 6
Lulus            : 4
Belum lulus      : 2
Rata-rata kelas  : 64.66
Tertinggi        : Dewi Lestari (90.00)

Sebaran huruf mutu:
A | ## 2
B | # 1
C | # 1
D | # 1
E | # 1
```

## Yang dikumpulkan mahasiswa

Folder `p13` di repository `pt-NPM` berisi `sinilai_v10.cpp`. Lihat Modul Pertemuan 13 bagian E.

## Deklarasi AI

Tidak menggunakan AI, semua mengikuti modul p13 dan mengambil code dari sinilai v0.8 lalu diubah dan sesuaikan dengan todo yang tertera