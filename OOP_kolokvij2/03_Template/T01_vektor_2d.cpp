// ============================================================
// Zadatak T01 - Vektor (2D, skalarni produkt)   (Template, zadatak 1)
// Tezina: *  (lako)
// Pojmovi: template klasa, preopterecenje operatora, visestruko
//          preopterecenje istog operatora (*), friend funkcija,
//          const metode
// ------------------------------------------------------------
// Template klasa Vektor<T> predstavlja 2D vektor (x, y). Operator *
// je preopterecen dva puta: Vektor * Vektor daje skalarni produkt
// (broj tipa T), a Vektor * skalar daje novi Vektor. U main-u se
// kreiraju dva vektora i jedan skalar te se ispisuju rezultati.
// ============================================================
#include <iostream>

using namespace std;

template <typename T>
class Vektor {
private:
    T x, y;

public:
    // T() je "nula" za brojevne tipove -> radi i Vektor<int> v;
    Vektor(T x = T(), T y = T()) : x(x), y(y) {}

    T getX() const { return x; }
    T getY() const { return y; }

    // Skalarni produkt: Vektor * Vektor -> BROJ (tip T), ne vektor!
    // Isti operator * smije biti preopterecen vise puta jer se
    // verzije razlikuju po tipu desnog operanda (Vektor odnosno T).
    // const: ne mijenja ni jedan operand.
    T operator*(const Vektor& other) const {
        return x * other.x + y * other.y;
    }

    // Mnozenje skalarom: Vektor * skalar -> NOVI Vektor (po vrijednosti).
    Vektor operator*(T skalar) const {
        return Vektor(x * skalar, y * skalar);
    }

    // skalar * Vektor: lijevi operand nije Vektor pa operator ne moze
    // biti clanska funkcija -> friend definiran unutar klase
    // (za svaki Vektor<T> kompajler generira odgovarajucu verziju).
    friend Vektor operator*(T skalar, const Vektor& v) {
        return v * skalar;   // iskoristimo vec napisani clanski operator
    }

    // Ispis u obliku (x, y). friend jer je lijevi operand ostream,
    // a vraca referencu na tok da se moze ulancavati (cout << a << b).
    friend ostream& operator<<(ostream& os, const Vektor& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }
};

int main() {
    Vektor<int> a(2, 3), b(4, -1);
    int skalar = 5;

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "skalar = " << skalar << endl;

    // 2*4 + 3*(-1) = 5
    cout << "a * b (skalarni produkt) = " << a * b << endl;
    // (2*5, 3*5) = (10, 15)
    cout << "a * skalar = " << a * skalar << endl;
    // skalar s lijeve strane -> friend verzija
    cout << "skalar * b = " << skalar * b << endl;

    // isti predlozak radi i za realne brojeve
    Vektor<double> c(1.5, 2.0), d(0.5, 4.0);
    cout << "c = " << c << ", d = " << d << endl;
    cout << "c * d = " << c * d << endl;
    cout << "c * 2.0 = " << c * 2.0 << endl;

    return 0;
}
