// ============================================================
// Zadatak K04 - Rational   (Klase, zadatak 4)
// Tezina: **  (srednje)
// Pojmovi: klasa, konstruktor, operatori + - / (funkcije clanovi),
//          simplify(), toDouble() const, std::gcd (C++17),
//          iznimka (nazivnik 0, dijeljenje s nulom)
// ------------------------------------------------------------
// Klasa Rational predstavlja racionalni broj: konstruktor (brojnik,
// nazivnik), preopterecni operatori +, - i /, metoda simplify() koja
// skracuje razlomak i metoda toDouble() koja vraca decimalnu vrijednost.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <numeric>   // std::gcd (C++17)
using namespace std;

class Rational {
    int num;   // brojnik
    int den;   // nazivnik, uvijek > 0 (predznak drzimo u brojniku)

public:
    Rational(int n, int d) : num(n), den(d) {
        if (den == 0)
            throw invalid_argument("Nazivnik ne smije biti 0!");
        if (den < 0) {     // 2/-6  ->  -2/6
            num = -num;
            den = -den;
        }
    }

    // skracivanje razlomka (mijenja objekt, zato nije const)
    void simplify() {
        int g = gcd(num, den);   // den > 0 pa je g > 0
        num /= g;
        den /= g;
    }

    // decimalna vrijednost: OBAVEZAN cast, inace je num / den cjelobrojno dijeljenje
    double toDouble() const {
        return static_cast<double>(num) / den;
    }

    // a/b + c/d = (a*d + c*b) / (b*d); rezultat je novi, skraceni objekt
    Rational operator+(const Rational& o) const {
        Rational r(num * o.den + o.num * den, den * o.den);
        r.simplify();
        return r;
    }

    // a/b - c/d = (a*d - c*b) / (b*d)
    Rational operator-(const Rational& o) const {
        Rational r(num * o.den - o.num * den, den * o.den);
        r.simplify();
        return r;
    }

    // a/b : c/d = (a*d) / (b*c); ako je c == 0 dijelimo s nulom -> iznimka
    Rational operator/(const Rational& o) const {
        if (o.num == 0)
            throw invalid_argument("Dijeljenje s nulom!");
        Rational r(num * o.den, den * o.num);   // konstruktor sredi predznak
        r.simplify();
        return r;
    }

    // ispis nije trazen zadatkom, ali je potreban za demonstraciju u main-u
    friend ostream& operator<<(ostream& os, const Rational& r);
};

ostream& operator<<(ostream& os, const Rational& r) {
    os << r.num << "/" << r.den;
    return os;
}

int main() {
    Rational a(1, 2), b(3, 4);
    cout << a << " + " << b << " = " << a + b << endl;   // 5/4
    cout << a << " - " << b << " = " << a - b << endl;   // -1/4
    cout << a << " / " << b << " = " << a / b << endl;   // 2/3

    Rational c(12, 18);
    cout << "c = " << c;
    c.simplify();
    cout << "  ->  simplify()  ->  " << c << endl;       // 2/3
    cout << "c.toDouble() = " << c.toDouble() << endl;   // 0.666667

    Rational d(2, -6);   // -2/6
    cout << "d = " << d << ", d.toDouble() = " << d.toDouble() << endl;
    cout << b << " / " << d << " = " << b / d << endl;   // -9/4

    // ulancavanje operatora: (a + b) / d
    cout << "(a + b) / d = " << (a + b) / d << endl;     // -15/4

    // dijeljenje s razlomkom cija je vrijednost 0 baca iznimku
    try {
        Rational zero(0, 7);
        Rational q = a / zero;
        cout << q << endl;
    } catch (const invalid_argument& ex) {
        cout << "Greska: " << ex.what() << endl;
    }

    // nazivnik 0 nije dozvoljen - konstruktor baca iznimku
    try {
        Rational bad(3, 0);
        cout << bad << endl;
    } catch (const invalid_argument& ex) {
        cout << "Greska: " << ex.what() << endl;
    }
    return 0;
}
