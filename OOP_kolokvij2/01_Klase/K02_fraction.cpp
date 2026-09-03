// ============================================================
// Zadatak K02 - Fraction   (Klase, zadatak 2)
// Tezina: **  (srednje)
// Pojmovi: klasa, konstruktor s parametrima, operator+ (funkcija clan),
//          operator<< (globalna friend funkcija), metoda reduce(),
//          std::gcd (C++17), iznimka
// ------------------------------------------------------------
// Klasa Fraction predstavlja razlomak: konstruktor s parametrima,
// operator+ kao funkcija clan, operator<< kao globalna funkcija za ispis
// u obliku brojnik/nazivnik i javna metoda reduce() za skracivanje.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <numeric>   // std::gcd (C++17)
using namespace std;

class Fraction {
    int numerator;
    int denominator;   // uvijek > 0, predznak drzimo u brojniku

public:
    Fraction(int num, int den) : numerator(num), denominator(den) {
        if (denominator == 0)
            throw invalid_argument("Nazivnik ne smije biti 0!");
        if (denominator < 0) {     // 3/-9  ->  -3/9
            numerator = -numerator;
            denominator = -denominator;
        }
    }

    // metoda za skracivanje: dijeli brojnik i nazivnik njihovim NZD-om.
    // Mijenja objekt, zato NIJE const.
    void reduce() {
        int g = gcd(numerator, denominator);   // gcd(0, d) = d, pa 0/d -> 0/1
        numerator /= g;
        denominator /= g;
    }

    // a/b + c/d = (a*d + c*b) / (b*d)
    // const: lijevi operand se ne mijenja; rezultat vracamo po vrijednosti
    // i odmah ga skratimo da zbroj ne bude npr. 8/12
    Fraction operator+(const Fraction& other) const {
        Fraction result(numerator * other.denominator + other.numerator * denominator,
                        denominator * other.denominator);
        result.reduce();
        return result;
    }

    // friend: globalna funkcija (lijevi operand je ostream) koja smije
    // citati privatne clanove
    friend ostream& operator<<(ostream& os, const Fraction& f);
};

ostream& operator<<(ostream& os, const Fraction& f) {
    os << f.numerator << "/" << f.denominator;
    return os;   // omogucuje ulancavanje: cout << a << " + " << b
}

int main() {
    Fraction a(1, 2), b(1, 6);
    cout << a << " + " << b << " = " << a + b << endl;   // 2/3

    Fraction c(6, 8);
    cout << "Prije skracivanja: " << c << endl;          // 6/8
    c.reduce();
    cout << "Nakon skracivanja: " << c << endl;          // 3/4

    Fraction d(3, -9);       // -3/9
    d.reduce();              // -1/3
    cout << "d = " << d << endl;
    cout << c << " + " << d << " = " << c + d << endl;   // 5/12

    Fraction e(0, 5);
    e.reduce();
    cout << "0/5 skraceno: " << e << endl;               // 0/1

    // nazivnik 0 nije dozvoljen - konstruktor baca iznimku
    try {
        Fraction bad(1, 0);
        cout << bad << endl;
    } catch (const invalid_argument& ex) {
        cout << "Greska: " << ex.what() << endl;
    }
    return 0;
}
