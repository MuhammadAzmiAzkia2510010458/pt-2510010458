// Rekursi tanpa base case: fungsi memanggil dirinya terus sampai tumpukan pemanggilan (stack) habis,
// lalu program mati tanpa pesan yang jelas. Baseline kelas memberi warning -Winfinite-recursion untuk
// kasus sejelas ini, tetapi TIDAK bisa mendeteksi base case yang ada namun tidak pernah tercapai.
#include <iostream>

using namespace std;

int hitungMundur(int n);
int faktorial(int n);

int main() {
    // endl = "\n" ditambah perintah "tulis ke layar sekarang". Tanpa itu, keluaran
    // yang masih menunggu di penyangga ikut hilang ketika program mati mendadak.
    cout << "faktorial(5)  = " << faktorial(5) << endl;
    cout << "faktorial(-1) = " << endl;         // base case n == 0 tak tercapai dari -1
    cout << faktorial(-1) << endl;
    cout << "baris ini tidak pernah tercetak" << endl;
    cout << hitungMundur(3) << endl;
    return 0;
}

// Base case ada, tetapi hanya untuk n == 0. Untuk n negatif, n - 1 makin menjauh dari 0.
int faktorial(int n) {
    if (n == 0) {
        return 1;
    }
    return n * faktorial(n - 1);
}

// Tidak ada base case sama sekali: compiler melihatnya (warning), tetapi tetap
// membangun programnya.
int hitungMundur(int n) {
    cout << n << " ";
    return hitungMundur(n - 1);
}
