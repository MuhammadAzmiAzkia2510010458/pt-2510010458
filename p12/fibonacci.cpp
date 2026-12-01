// Fibonacci: dua pemanggilan diri dalam satu recursive case membentuk pohon pemanggilan.
// Penghitung panggilan (referensi) memperlihatkan harganya: fib(30) rekursif memanggil dirinya
// lebih dari satu juta kali, sedangkan perulangan cukup 29 putaran. Rekursi bukan selalu pilihan terbaik.
#include <iostream>

using namespace std;

int fib(int n, int& panggilan);
int fibPerulangan(int n);

int main() {
    for (int n = 0; n <= 10; n++) {
        int panggilan = 0;
        cout << "fib(" << n << ") = " << fib(n, panggilan) << "  (" << panggilan << " panggilan)\n";
    }

    int panggilan = 0;
    cout << "\nfib(30) = " << fib(30, panggilan) << "  (" << panggilan << " panggilan)\n";
    cout << "fibPerulangan(30) = " << fibPerulangan(30) << "  (29 putaran)\n";
    return 0;
}

// fib(0) = 0 dan fib(1) = 1 (dua base case); fib(n) = fib(n-1) + fib(n-2).
int fib(int n, int& panggilan) {
    panggilan++;
    if (n <= 1) {
        return n;
    }
    return fib(n - 1, panggilan) + fib(n - 2, panggilan);
}

int fibPerulangan(int n) {
    int sebelum = 0;
    int sekarang = 1;
    for (int i = 2; i <= n; i++) {
        int berikut = sebelum + sekarang;
        sebelum = sekarang;
        sekarang = berikut;
    }
    if (n == 0) {
        return 0;
    }
    return sekarang;
}
