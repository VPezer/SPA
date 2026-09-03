// ============================================================
// Zadatak T03 - Calculator (+, -, *, /)   (Template, zadatak 3)
// Tezina: **  (srednje)
// Pojmovi: template klasa, generic metode, iznimke, try/catch, lijena instancijacija templata
// ------------------------------------------------------------
// Template klasa Calculator<T> s metodama add, subtract, multiply i divide
// koje primaju dva operanda tipa T. divide() baca iznimku pri dijeljenju
// s nulom. main demonstrira rad s int, double i string te hvata iznimke.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

// Kalkulator ne cuva stanje: operandi se predaju metodama, pa jedan objekt
// moze racunati s proizvoljno mnogo parova brojeva istog tipa T.
template <typename T>
class Calculator {
public:
    // Operandi po const referenci: za int/double nema razlike, ali za "teze"
    // tipove (npr. string) izbjegavamo nepotrebno kopiranje.
    T add(const T& a, const T& b) const      { return a + b; }
    T subtract(const T& a, const T& b) const { return a - b; }
    T multiply(const T& a, const T& b) const { return a * b; }

    // Dijeljenje s nulom: za int rusi program, za double daje inf/nan.
    // Zato provjeravamo djelitelj i bacamo iznimku koju pozivatelj hvata.
    T divide(const T& a, const T& b) const {
        if (b == T{})   // T{} je nula odgovarajuceg tipa (0, 0.0, ...)
            throw invalid_argument("Dijeljenje s nulom nije dozvoljeno!");
        return a / b;
    }
};

int main() {
    // 1) Cijeli brojevi -> dijeljenje je cjelobrojno (12 / 5 = 2)
    Calculator<int> ci;
    cout << "int:    12 + 5 = " << ci.add(12, 5) << '\n';
    cout << "int:    12 - 5 = " << ci.subtract(12, 5) << '\n';
    cout << "int:    12 * 5 = " << ci.multiply(12, 5) << '\n';
    cout << "int:    12 / 5 = " << ci.divide(12, 5) << " (cjelobrojno)\n";

    // 2) Realni brojevi
    Calculator<double> cd;
    cout << "double: 7.5 + 2 = " << cd.add(7.5, 2.0) << '\n';
    cout << "double: 7.5 - 2 = " << cd.subtract(7.5, 2.0) << '\n';
    cout << "double: 7.5 * 2 = " << cd.multiply(7.5, 2.0) << '\n';
    cout << "double: 7.5 / 2 = " << cd.divide(7.5, 2.0) << '\n';

    // 3) Template radi i sa string-om: add() koristi operator+ (spajanje).
    //    subtract/multiply/divide se za string NE instanciraju dok ih ne pozovemo,
    //    pa program uredno prevodi (lijena instancijacija clanova templata).
    Calculator<string> cs;
    cout << "string: " << cs.add("Objektno ", "programiranje") << '\n';

    // 4) Dijeljenje s nulom (int) -> iznimka se hvata po const referenci
    try {
        // Rezultat prvo spremamo u varijablu: kad bi divide() bio usred lanca <<,
        // dio retka bi se ispisao prije nego iznimka prekine ispis.
        int kvocijent = ci.divide(5, 0);   // baca iznimku
        cout << "int:    5 / 0 = " << kvocijent << '\n';
        cout << "Ovo se nece ispisati.\n";
    } catch (const invalid_argument& e) {
        cout << "Greska (int): " << e.what() << '\n';
    }

    // 5) Dijeljenje s nulom (double) -> bez provjere dobili bismo inf, ovako iznimku
    try {
        double kvocijent = cd.divide(1.5, 0.0);   // baca iznimku
        cout << "double: 1.5 / 0 = " << kvocijent << '\n';
    } catch (const invalid_argument& e) {
        cout << "Greska (double): " << e.what() << '\n';
    }

    return 0;
}
