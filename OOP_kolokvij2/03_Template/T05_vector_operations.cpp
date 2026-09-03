// ============================================================
// Zadatak T05 - VectorOperations   (Template, zadatak 5)
// Tezina: **  (srednje)
// Pojmovi: template klasa, staticke metode, std::vector, iznimke
//          (std::invalid_argument), try/catch, const referenca
// ------------------------------------------------------------
// Template klasa VectorOperations<T> nudi operacije nad vektorima
// (std::vector<T>): dotProduct() racuna skalarni produkt, a
// multiplyByScalar() vraca novi vektor pomnozen skalarom. Ako
// vektori nemaju istu dimenziju, dotProduct() baca iznimku.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

template <typename T>
class VectorOperations {
public:
    // Skalarni produkt: a1*b1 + a2*b2 + ... + an*bn.
    // Metode su static jer klasa nema nikakvo stanje - sluzi samo kao
    // "kutija" za operacije; poziv: VectorOperations<int>::dotProduct(a, b).
    // Vektori se primaju po const referenci (bez kopiranja, bez izmjene).
    static T dotProduct(const vector<T>& a, const vector<T>& b) {
        // razlicite dimenzije -> skalarni produkt nije definiran
        if (a.size() != b.size())
            throw invalid_argument("vektori nisu iste dimenzije (" +
                                   to_string(a.size()) + " i " +
                                   to_string(b.size()) + ")");

        T rezultat = T();   // T() = 0 za brojevne tipove
        for (size_t i = 0; i < a.size(); ++i)
            rezultat += a[i] * b[i];
        return rezultat;
    }

    // Mnozenje skalarom: vraca NOVI vektor, ulazni ostaje nepromijenjen.
    static vector<T> multiplyByScalar(const vector<T>& v, T skalar) {
        vector<T> rezultat(v);        // kopija ulaznog vektora
        for (T& x : rezultat)
            x *= skalar;
        return rezultat;
    }
};

// pomocna funkcija za ispis vektora u obliku [1, 2, 3]
template <typename T>
void ispisi(const vector<T>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

int main() {
    vector<int> a = {1, 2, 3};
    vector<int> b = {4, 5, 6};
    vector<int> c = {1, 2};          // kriva dimenzija

    cout << "a = "; ispisi(a); cout << endl;
    cout << "b = "; ispisi(b); cout << endl;

    // 1*4 + 2*5 + 3*6 = 32
    cout << "a . b = " << VectorOperations<int>::dotProduct(a, b) << endl;

    // (1*3, 2*3, 3*3) = [3, 6, 9]
    cout << "a * 3 = ";
    ispisi(VectorOperations<int>::multiplyByScalar(a, 3));
    cout << endl;
    cout << "a nakon mnozenja (nepromijenjen) = "; ispisi(a); cout << endl;

    // isti predlozak radi i za realne brojeve
    vector<double> d = {0.5, 1.5, 2.5};
    cout << "d * 2.0 = ";
    ispisi(VectorOperations<double>::multiplyByScalar(d, 2.0));
    cout << endl;
    // 0.5*0.5 + 1.5*1.5 + 2.5*2.5 = 8.75
    cout << "d . d = " << VectorOperations<double>::dotProduct(d, d) << endl;

    // vektori razlicitih dimenzija -> iznimka
    try {
        cout << "c = "; ispisi(c); cout << endl;
        int p = VectorOperations<int>::dotProduct(a, c);   // baca iznimku
        cout << "a . c = " << p << endl;                    // ne izvrsava se
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
