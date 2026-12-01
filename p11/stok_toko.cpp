
// Sistem Stok Toko, tahap 1 (kerangka):
// main sudah lengkap sesuai rancangan, semua fungsi masih berupa stub.
// Program dapat dibangun dan dijalankan, tetapi fungsi-fungsinya
// belum melakukan pekerjaan sebenarnya.

#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BARANG = 50;
const int BATAS_HAMPIR_HABIS = 5;

// Tingkat 1: tiga sub-masalah yang dipanggil main
void tampilkanDaftarBarang(const string nama[], const int stok[], const int harga[], int jumlah);
void kelolaStok(string nama[], int stok[], int harga[], int& jumlah, int kapasitas);
void tampilkanLaporan(const string nama[], const int stok[], const int harga[], int jumlah);

// Tingkat 2: pembantu yang dipakai oleh tingkat 1 (bacaBulat juga dipakai main)
int bacaBulat(string label, int bawah, int atas);
void tambahBarang(string nama[], int stok[], int harga[], int& jumlah, int kapasitas);
void catatBarangMasuk(const string nama[], int stok[], int jumlah);
void catatBarangKeluar(const string nama[], int stok[], int jumlah);
int cariIndeksBarang(const string nama[], int jumlah, string target);
void tampilkanBarangHampirHabis(const string nama[], const int stok[], int jumlah);
int hitungNilaiPersediaan(const int stok[], const int harga[], int jumlah);

int main() {
    string nama[MAKS_BARANG] = {
        "Mouse", "Keyboard", "Headset", "Flashdisk", "Mousepad"
    };

    int stok[MAKS_BARANG] = {10, 5, 8, 3, 15};
    int harga[MAKS_BARANG] = {75000, 120000, 150000, 50000, 35000};

    int jumlah_barang = 5;

    int pilihan = 0;
    do {
        cout << "\n=== Sistem Manajemen Stok Toko ===\n";
        cout << "1. Lihat daftar barang\n";
        cout << "2. Kelola stok\n";
        cout << "3. Laporan persediaan\n";
        cout << "0. Selesai\n";

        pilihan = bacaBulat("Pilihan", 0, 3);

        switch (pilihan) {
            case 1:
                tampilkanDaftarBarang(nama, stok, harga, jumlah_barang);
                break;
            case 2:
                kelolaStok(nama, stok, harga, jumlah_barang, MAKS_BARANG);
                break;
            case 3:
                tampilkanLaporan(nama, stok, harga, jumlah_barang);
                break;
            default:
                cout << "Program ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);

    return 0;
}

// Tampilan daftar barang dipanggil.
void tampilkanDaftarBarang(const string nama[], const int stok[], const int harga[], int jumlah) {
    cout << "\n--- Daftar Barang Toko ---\n";
    cout << "No  Nama Barang       Stok       Harga\n";
    for (int i = 0; i < jumlah; i++) {
        cout << setw(2) << i + 1 << "  "
             << left << setw(16) << nama[i]
             << right << setw(4) << stok[i]
             << setw(12) << harga[i] << "\n";
    }
}

// Menu kelola dipanggil.
void kelolaStok(string nama[], int stok[], int harga[], int& jumlah, int kapasitas) {
     int pilihan = 0;
     do {
        cout << "\n--- Kelola Stok ---\n";
        cout << "1. Tambah barang baru\n";
        cout << "2. Catat barang masuk\n";
        cout << "3. Catat barang keluar\n";
        cout << "0. Kembali ke menu utama\n";
        pilihan = bacaBulat("Pilihan", 0, 3);
        switch (pilihan) {
            case 1:
                tambahBarang(nama, stok, harga, jumlah, kapasitas);
                break;
            case 2:
                catatBarangMasuk(nama, stok, jumlah);
                break;
            case 3:
                catatBarangKeluar(nama, stok, jumlah);
                break;
            default:
                cout << "Kembali ke menu utama.\n";
        }
    } while (pilihan != 0);
}

// Laporan persediaan dipanggil.
void tampilkanLaporan(const string nama[], const int stok[], const int harga[], int jumlah) {
    cout << "\n=== Laporan Persediaan Toko ===\n";
    tampilkanBarangHampirHabis(nama, stok, jumlah);
    int total = hitungNilaiPersediaan(stok, harga, jumlah);
    cout << "\nTotal nilai persediaan: Rp"
         << total << "\n";
}
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai "
             << atas << ". " << label << ": ";
        cin >> n;
    }
    return n;
}

// Untuk menambah barang.
void tambahBarang(string nama[], int stok[], int harga[], int& jumlah, int kapasitas) {
    if (jumlah >= kapasitas) {
        cout << "Kapasitas barang sudah penuh.\n";
        return;
    }
    string namaBaru;
    cin.ignore(1000, '\n');
    cout << "Nama barang baru: ";
    getline(cin, namaBaru);
    while (namaBaru.empty()) {
        cout << "Nama barang tidak boleh kosong.\n";
        cout << "Nama barang baru: ";
        getline(cin, namaBaru);
    }
    if (cariIndeksBarang(nama, jumlah, namaBaru) != -1) {
        cout << "Barang sudah terdaftar.\n";
        return;
    }
    int stokBaru = bacaBulat("Stok awal", 0, 1000000);
    int hargaBaru = bacaBulat("Harga satuan", 1, 1000000000);
    nama[jumlah] = namaBaru;
    stok[jumlah] = stokBaru;
    harga[jumlah] = hargaBaru;
    jumlah++;
    cout << "Barang berhasil ditambahkan.\n";
}

// Menginput barang yang masuk.
void catatBarangMasuk(const string nama[], int stok[], int jumlah) {
    string target;
    cin.ignore(1000, '\n');
    cout << "Nama barang yang masuk: ";
    getline(cin, target);
    int indeks = cariIndeksBarang(nama, jumlah, target);
    if (indeks == -1) {
        cout << "Barang tidak ditemukan.\n";
        return;
    }
    cout << "Stok saat ini: " << stok[indeks] << "\n";
    int banyak = bacaBulat("Jumlah barang masuk", 1, 1000000);
    stok[indeks] += banyak;
    cout << "Barang masuk berhasil dicatat.\n";
    cout << "Stok sekarang: " << stok[indeks] << "\n";
}

// Menginput barang yang keluar.
void catatBarangKeluar(const string nama[], int stok[], int jumlah) {
    string target;
    cin.ignore(1000, '\n');
    cout << "Nama barang yang keluar: ";
    getline(cin, target);
    int indeks = cariIndeksBarang(nama, jumlah, target);
    if (indeks == -1) {
        cout << "Barang tidak ditemukan.\n";
        return;
    }
    cout << "Stok saat ini: " << stok[indeks] << "\n";
    if (stok[indeks] == 0) {
        cout << "Stok barang habis.\n";
        return;
    }
    int banyak = bacaBulat("Jumlah barang keluar", 1, stok[indeks]);
    stok[indeks] -= banyak;
    cout << "Barang keluar berhasil dicatat.\n";
    cout << "Stok sekarang: " << stok[indeks] << "\n";
}

int cariIndeksBarang(const string nama[], int jumlah, string target) {
    for (int i = 0; i < jumlah; i++) {
        if (nama[i] == target) {
            return i;
        }
    }
    return -1;
}

// Menampilkan barang yang hampir habis.
void tampilkanBarangHampirHabis(const string nama[], const int stok[], int jumlah) {
    bool ada = false;

    cout << "\n--- Barang Hampir Habis ---\n";

    for (int i = 0; i < jumlah; i++) {
        if (stok[i] <= BATAS_HAMPIR_HABIS) {
            cout << nama[i] << " - Stok: " << stok[i] << "\n";
            ada = true;
        }
    }
    if (!ada) {
        cout << "Tidak ada barang yang hampir habis.\n";
    }
}

// Persediaan stok.
int hitungNilaiPersediaan(const int stok[], const int harga[], int jumlah) {
    int total = 0;
    for (int i = 0; i < jumlah; i++) {
        total += stok[i] * harga[i];
    }
    return total;
}
