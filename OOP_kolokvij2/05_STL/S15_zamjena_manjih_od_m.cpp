// ============================================================
// Zadatak S15 - Zamjena brojeva manjih od m (iznimka)   (STL, zadatak 15)
// Tezina: *  (lako)
// Pojmovi: std::find, std::replace_if s lambdom koja hvata m,
//          vlastita klasa iznimke (nasljedjuje runtime_error),
//          try/catch u main-u, ostream_iterator
// ------------------------------------------------------------
// Funkcija u vektoru cijelih brojeva svaki broj manji od m zamijeni brojem n.
// Ako broj m uopce ne postoji u vektoru, funkcija baca iznimku (vektor ostaje
// nepromijenjen). Koriste se standardni algoritmi (find, replace_if).
// U main-u se funkcija testira u oba slucaja i iznimka se hvata i ispisuje.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // find, replace_if, copy
#include <iterator>    // ostream_iterator
#include <stdexcept>   // runtime_error
using namespace std;

// Vlastita iznimka: nasljedjuje runtime_error pa je hvata i opceniti
// catch (const exception&), a poruka se dohvaca s what().
class NemaBroja : public runtime_error {
public:
    explicit NemaBroja(int m)
        : runtime_error("broj " + to_string(m) + " ne postoji u vektoru") {}
};

// Vektor se mijenja pa ga primamo po (ne-const) referenci.
void zamijeniManjeOd(vector<int>& v, int m, int n) {
    // 1) provjera PRIJE izmjene: find vraca end() ako m nije pronadjen.
    //    Tako vektor ostaje netaknut kad se baci iznimka.
    if (find(v.begin(), v.end(), m) == v.end())
        throw NemaBroja(m);

    // 2) replace_if: svaki element za koji predikat vrijedi zamijeni s n.
    //    Lambda mora uhvatiti m ([m]) jer je to lokalna varijabla funkcije.
    replace_if(v.begin(), v.end(), [m](int x) { return x < m; }, n);
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

// Pomocna funkcija za testiranje: poziv funkcije zamotan u try/catch,
// pa main moze pokazati vise razlicitih slucajeva bez ponavljanja koda.
void testiraj(vector<int> v, int m, int n) {
    cout << "\nm = " << m << ", n = " << n << endl;
    ispisi("  prije:   ", v);
    try {
        zamijeniManjeOd(v, m, n);
        ispisi("  poslije: ", v);
    } catch (const NemaBroja& e) {
        cout << "  Iznimka: " << e.what() << endl;
    }
}

int main() {
    const vector<int> v = { 5, -3, 12, 7, -8, 0, 15, 7, 4 };

    testiraj(v, 7, 0);      // 7 postoji -> svi manji od 7 postaju 0
    testiraj(v, -8, 100);   // -8 postoji, ali nema manjih -> vektor nepromijenjen
    testiraj(v, 100, 0);    // 100 ne postoji -> iznimka

    return 0;
}
