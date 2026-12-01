// Rekursi di luar bilangan: mencetak biner (urutan cetak SESUDAH pemanggilan diri), menjumlah larik,
// dan membalik teks dengan dua indeks. Pola yang sama: base case dulu, lalu masalah yang lebih kecil.
#include <iostream>
#include <string>

using namespace std;

void cetakBiner(int n);
void cetakMundur(int n);
int jumlahLarik(const int a[], int jumlah);
int terbesarLarik(const int a[], int jumlah);
string balik(string s, int kiri, int kanan);

int main() {
    cout << "13 dalam biner : ";
    cetakBiner(13);
    cout << "\n";

    cout << "Hitung mundur  : ";
    cetakMundur(5);
    cout << "\n";

    int nilai[5] = {70, 85, 60, 95, 80};
    cout << "Jumlah larik   : " << jumlahLarik(nilai, 5) << "\n";
    cout << "Terbesar larik : " << terbesarLarik(nilai, 5) << "\n";

    string kata = "terstruktur";
    cout << "Balik teks     : " << balik(kata, 0, kata.length() - 1) << "\n";
    return 0;
}

// Cetak digit-digit yang lebih tinggi DULU (lewat pemanggilan diri), baru digit terakhir.
void cetakBiner(int n) {
    if (n < 2) {                                // base case: satu digit
        cout << n;
        return;
    }
    cetakBiner(n / 2);                          // digit di depan
    cout << n % 2;                              // digit terakhir, dicetak setelah kembali
}

// Cetak SEBELUM pemanggilan diri: urutan n, n-1, ..., 1.
void cetakMundur(int n) {
    if (n == 0) {
        return;
    }
    cout << n << " ";
    cetakMundur(n - 1);
}

// Larik kosong berjumlah 0; selain itu kotak terakhir + jumlah sisanya
// (larik yang lebih pendek satu kotak).
int jumlahLarik(const int a[], int jumlah) {
    if (jumlah == 0) {
        return 0;
    }
    return a[jumlah - 1] + jumlahLarik(a, jumlah - 1);
}

int terbesarLarik(const int a[], int jumlah) {
    if (jumlah == 1) {
        return a[0];
    }
    int sisa = terbesarLarik(a, jumlah - 1);
    if (a[jumlah - 1] > sisa) {
        return a[jumlah - 1];
    }
    return sisa;
}

// Dua indeks yang saling mendekat; berhenti saat bertemu (satu huruf)
// atau bersilangan (kosong).
string balik(string s, int kiri, int kanan) {
    string hasil = "";
    if (kiri > kanan) {
        return hasil;
    }
    hasil += s[kanan];                          // huruf terakhir jadi yang pertama
    if (kiri < kanan) {
        hasil += balik(s, kiri + 1, kanan - 1); // bagian tengah: pemanggilan diri
        hasil += s[kiri];
    }
    return hasil;
}
