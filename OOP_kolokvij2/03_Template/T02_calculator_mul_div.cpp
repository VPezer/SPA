// ============================================================
// Zadatak T02 - Calculator (mnozenje, dijeljenje)   (Template, zadatak 2)
// Tezina: **  (srednje)
// Pojmovi: template klasa s dva tipa, std::common_type_t, iznimke, try/catch, const metode
// ------------------------------------------------------------
// Template klasa Calculator<T, U> cuva dva operanda (moguce razlicitih tipova)
// i nudi metode multiply() i divide(). divide() baca iznimku pri dijeljenju
// s nulom. main demonstrira rad s int i double te hvata iznimke.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <type_traits>

using namespace std;

// Dva template parametra: operandi smiju biti razlicitih tipova (npr. int i double).
template <typename T, typename U>
class Calculator {
public:
    // Tip rezultata je "zajednicki" tip operanada: int*int -> int, int*double -> double.
    // To je isti tip koji bi C++ sam odabrao u izrazu a * b.
    using Rezultat = common_type_t<T, U>;

private:
    T a;
    U b;

public:
    Calculator() : a(T{}), b(U{}) {}                          // oba operanda su nula
    Calculator(const T& prvi, const U& drugi) : a(prvi), b(drugi) {}  // operandi razlicitih tipova

    // Metode ne mijenjaju objekt -> const.
    Rezultat multiply() const { return a * b; }

    // Dijeljenje s nulom nije definirano: za int rusi program, za double daje inf/nan.
    // Zato provjeravamo djelitelj i bacamo iznimku koju main hvata.
    Rezultat divide() const {
        if (b == U{})   // U{} je nula odgovarajuceg tipa (0, 0.0, ...)
            throw invalid_argument("Dijeljenje s nulom nije dozvoljeno!");
        return a / b;
    }

    const T& getA() const { return a; }
    const U& getB() const { return b; }
};

int main() {
    // 1) Isti tipovi: int i int -> cjelobrojno dijeljenje (10 / 4 = 2)
    Calculator<int, int> c1(10, 4);
    cout << c1.getA() << " * " << c1.getB() << " = " << c1.multiply() << '\n';
    cout << c1.getA() << " / " << c1.getB() << " = " << c1.divide() << " (cjelobrojno)\n";

    // 2) Razliciti tipovi: int i double -> rezultat je double (10 / 4.0 = 2.5)
    Calculator<int, double> c2(10, 4.0);
    cout << c2.getA() << " * " << c2.getB() << " = " << c2.multiply() << '\n';
    cout << c2.getA() << " / " << c2.getB() << " = " << c2.divide() << '\n';

    // 3) Razliciti tipovi u drugom redoslijedu: double i int
    Calculator<double, int> c3(7.5, 2);
    cout << c3.getA() << " * " << c3.getB() << " = " << c3.multiply() << '\n';
    cout << c3.getA() << " / " << c3.getB() << " = " << c3.divide() << '\n';

    // 4) Dijeljenje s nulom (int) -> iznimka se hvata po const referenci
    try {
        Calculator<int, int> c4(5, 0);
        cout << c4.getA() << " * " << c4.getB() << " = " << c4.multiply() << '\n';
        // Rezultat prvo spremamo u varijablu: kad bi divide() bio usred lanca <<,
        // dio retka bi se ispisao prije nego iznimka prekine ispis.
        int kvocijent = c4.divide();   // baca iznimku
        cout << c4.getA() << " / " << c4.getB() << " = " << kvocijent << '\n';
        cout << "Ovo se nece ispisati.\n";
    } catch (const invalid_argument& e) {
        cout << "Greska (int): " << e.what() << '\n';
    }

    // 5) Dijeljenje s nulom (double) -> bez provjere dobili bismo inf, ovako iznimku
    try {
        Calculator<double, double> c5(3.14, 0.0);
        double kvocijent = c5.divide();   // baca iznimku
        cout << c5.getA() << " / " << c5.getB() << " = " << kvocijent << '\n';
    } catch (const invalid_argument& e) {
        cout << "Greska (double): " << e.what() << '\n';
    }

    return 0;
}
