// ============================================================
// Zadatak K01 - Razlomak (operator+, operator<<)   (Klase, zadatak 1)
// Tezina: **  (srednje)
// Pojmovi: klasa, konstruktor s parametrima, operator+ (funkcija clan),
//          operator<< (globalna friend funkcija), skracivanje razlomka
//          (Euklidov algoritam), iznimka
// ------------------------------------------------------------
// Klasa Razlomak s konstruktorom (brojnik, nazivnik). operator+ je
// funkcija clan, operator<< je globalna funkcija koja ispisuje razlomak
// u obliku brojnik/nazivnik. Razlomak se uvijek skracuje.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <cstdlib>   // abs
using namespace std;

class Razlomak {
    int brojnik;
    int nazivnik;   // uvijek > 0, predznak drzimo u brojniku

    // Euklidov algoritam: najveci zajednicki djelitelj (uvijek >= 0).
    // static jer ne ovisi o objektu. (U C++17 postoji i std::gcd u <numeric>.)
    static int nzd(int a, int b) {
        a = abs(a);
        b = abs(b);
        while (b != 0) {
            int r = a % b;
            a = b;
            b = r;
        }
        return a;
    }

    // skracivanje: brojnik i nazivnik podijelimo njihovim NZD-om
    void skrati() {
        int d = nzd(brojnik, nazivnik);   // nazivnik != 0 pa je d > 0
        brojnik /= d;
        nazivnik /= d;
    }

public:
    Razlomak(int b, int n) : brojnik(b), nazivnik(n) {
        if (nazivnik == 0)
            throw invalid_argument("Nazivnik ne smije biti 0!");
        if (nazivnik < 0) {        // 3/-9  ->  -3/9
            brojnik = -brojnik;
            nazivnik = -nazivnik;
        }
        skrati();   // invarijanta: svaki objekt je uvijek skracen
    }

    // a/b + c/d = (a*d + c*b) / (b*d)
    // const: ne mijenja lijevi operand; rezultat je NOVI objekt (po vrijednosti)
    // koji konstruktor automatski skrati
    Razlomak operator+(const Razlomak& d) const {
        return Razlomak(brojnik * d.nazivnik + d.brojnik * nazivnik,
                        nazivnik * d.nazivnik);
    }

    // friend: globalna (ne-clan) funkcija koja smije citati privatne clanove.
    // Mora biti globalna jer je lijevi operand ostream, a ne Razlomak.
    friend ostream& operator<<(ostream& os, const Razlomak& r);
};

ostream& operator<<(ostream& os, const Razlomak& r) {
    os << r.brojnik << "/" << r.nazivnik;
    return os;   // vracamo tok da bi se ispis mogao ulancavati
}

int main() {
    Razlomak a(1, 2), b(1, 3);
    cout << a << " + " << b << " = " << a + b << endl;     // 5/6

    Razlomak c(6, 8);      // skracuje se na 3/4
    Razlomak d(3, -9);     // predznak ide u brojnik: -1/3
    cout << c << " + " << d << " = " << c + d << endl;     // 5/12

    Razlomak e(1, 2);
    cout << a << " + " << e << " = " << a + e << endl;     // 1/1

    Razlomak z = a + b + c;   // ulancavanje zbrajanja
    cout << a << " + " << b << " + " << c << " = " << z << endl;   // 19/12

    // nazivnik 0 nije dozvoljen - konstruktor baca iznimku
    try {
        Razlomak lose(5, 0);
        cout << lose << endl;
    } catch (const invalid_argument& ex) {
        cout << "Greska: " << ex.what() << endl;
    }
    return 0;
}
