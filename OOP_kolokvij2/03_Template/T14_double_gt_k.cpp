// ============================================================
// Zadatak T14 - double_gt_k (specijalizacija za char)   (Template, zadatak 14)
// Tezina: **  (srednje)
// Pojmovi: template funkcija, eksplicitna specijalizacija templata,
//          std::find, std::for_each + lambda, iznimke (runtime_error),
//          try/catch
// ------------------------------------------------------------
// Template funkcija double_gt_k(vec, k) udvostrucuje svaki element vektora
// koji je veci od k. Ako k uopce nije u vektoru, baca std::runtime_error.
// Specijalizacija za char samo baca iznimku o krivom tipu podataka.
// main testira int, double, slucaj kad k ne postoji i char - sve uz try/catch.
// ============================================================
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

// Opci (primarni) template: radi za svaki T koji podrzava == , > i *= 2.
// Vektor se predaje po referenci jer ga funkcija MIJENJA.
template <typename T>
void double_gt_k(vector<T>& vec, T k) {
    // 1) std::find vraca end() ako element nije pronadjen -> iznimka.
    if (find(vec.begin(), vec.end(), k) == vec.end())
        throw runtime_error("Vrijednost k nije pronadjena u vektoru");

    // 2) std::for_each obilazi sve elemente; lambda prima element po
    //    referenci (T&) da bi ga mogla promijeniti "na mjestu".
    for_each(vec.begin(), vec.end(), [&k](T& x) {
        if (x > k)
            x *= 2;
    });
}

// Eksplicitna specijalizacija za char: template<> + isti potpis kao primarni
// template uz T = char. Za char "udvostrucavanje" nema smisla, pa samo bacamo
// iznimku. Parametri su bez imena da prevoditelj ne javlja upozorenje o
// nekoristenim parametrima.
template <>
void double_gt_k<char>(vector<char>&, char) {
    throw invalid_argument("Krivi tip podataka: double_gt_k nije definirana za char");
}

// Pomocni ispis vektora (const referenca - samo cita).
template <typename T>
void ispisi(const string& naziv, const vector<T>& vec) {
    cout << naziv << ": ";
    for (const T& x : vec)
        cout << x << ' ';
    cout << '\n';
}

int main() {
    // 1) int: k = 3 postoji, elementi veci od 3 (5, 8, 5) se udvostrucuju
    vector<int> vi = {1, 5, 3, 8, 2, 5};
    try {
        ispisi("int prije", vi);
        double_gt_k(vi, 3);
        ispisi("int poslije", vi);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // 2) double: k = 2.5 postoji, samo 4.0 je veci -> 8.0
    vector<double> vd = {1.5, 2.5, 4.0, 0.5};
    try {
        ispisi("double prije", vd);
        double_gt_k(vd, 2.5);
        ispisi("double poslije", vd);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // 3) k ne postoji u vektoru -> runtime_error, vektor ostaje nepromijenjen
    try {
        double_gt_k(vi, 100);
        ispisi("int poslije (k = 100)", vi);
    } catch (const runtime_error& e) {
        cout << "Greska (runtime_error): " << e.what() << '\n';
    }

    // 4) char -> poziva se specijalizacija koja odmah baca iznimku
    vector<char> vc = {'a', 'b', 'c'};
    try {
        double_gt_k(vc, 'b');
        ispisi("char poslije", vc);
    } catch (const exception& e) {
        cout << "Greska (char): " << e.what() << '\n';
    }

    return 0;
}
