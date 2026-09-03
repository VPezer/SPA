// ============================================================
// Zadatak T20 - vektor (operator<<, operator*)   (Template, zadatak 20)
// Tezina: *  (lako)
// Pojmovi: template klasa, friend operator<< u template klasi,
//          operator* kao skalarni produkt, zadani main, const metode
// ------------------------------------------------------------
// Template klasa vektor<T> s dvije koordinate. operator<< ispisuje
// vektor kao (x, y), a operator* vraca skalarni produkt (broj tipa T).
// Zadani main mora raditi bez izmjena i za (2,3)*(3,4) ispisati 18.
// ============================================================
#include <iostream>

using namespace std;

template <typename T>
class vektor {
private:
    T x, y;

public:
    // T() je "nula" za brojevne tipove -> radi i vektor<int> v;
    vektor(T x = T(), T y = T()) : x(x), y(y) {}

    // Skalarni produkt: x1*x2 + y1*y2 -> BROJ tipa T, ne vektor!
    // const: ne mijenja ni jedan operand; desni operand po const referenci.
    T operator*(const vektor& other) const {
        return x * other.x + y * other.y;
    }

    // friend jer je lijevi operand ostream (ne moze biti clanska funkcija).
    // Definiran UNUTAR template klase: za svaki vektor<T> kompajler
    // generira obicnu (ne-template) funkciju koja vidi privatne clanove.
    // Time izbjegavamo kompliciranu sintaksu (forward deklaracija +
    // "operator<< <>") potrebnu kad se friend template definira izvan klase.
    friend ostream& operator<<(ostream& os, const vektor& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }
};

// zadani main (bez izmjena)
int main()
{
    vektor<int> v1(2,3), v2(3,4);
    // v1 * v2 ima veci prioritet od << pa zagrade nisu potrebne
    cout << "skalarni produkt vektora" << v1 << "i" << v2 << "je" << v1 * v2 << endl;
}
