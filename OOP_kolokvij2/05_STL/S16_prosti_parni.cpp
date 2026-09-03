// ============================================================
// Zadatak S16 - Izbacivanje prostih, kopiranje parnih   (STL, zadatak 16)
// Tezina: ** (srednje)
// Pojmovi: std::copy + istream_iterator/ostream_iterator, back_inserter,
//          erase-remove idiom (remove_if), copy_if, predikat (lambda),
//          citanje datoteke uz iznimku
// ------------------------------------------------------------
// Iz datoteke brojevi.txt ucitamo cijele brojeve u vektor (std::copy),
// izbacimo sve proste brojeve (remove_if + erase), parne brojeve
// prebacimo u drugi vektor (copy_if, jer std::transform_if ne postoji)
// i ispisemo vektore pomocu std::copy u ostream_iterator.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>
using namespace std;

// 1) Otvara datoteku i sadrzaj sprema u vektor pomocu std::copy.
//    istream_iterator<int> cita brojeve iz toka dok ne dodje do kraja;
//    back_inserter poziva push_back pa vektor ne treba unaprijed dimenzionirati.
vector<int> ucitajIzDatoteke(const string& ime) {
    ifstream dat(ime);
    if (!dat)
        throw runtime_error("Ne mogu otvoriti datoteku: " + ime);

    vector<int> v;
    copy(istream_iterator<int>(dat), istream_iterator<int>(), back_inserter(v));
    return v;
}

// Pomocni predikat: je li n prost? (0, 1 i negativni brojevi nisu prosti)
//    Uvjet d <= n / d umjesto d * d <= n: za proste blizu INT_MAX (npr. 2147483647)
//    bi d * d = 46341 * 46341 premasio int (nedefinirano ponasanje).
bool jeProst(int n) {
    if (n < 2) return false;
    for (int d = 2; d <= n / d; ++d)
        if (n % d == 0) return false;
    return true;
}

// 2) Izbacuje sve proste brojeve iz vektora.
//    remove_if samo "gura" elemente koje zadrzavamo na pocetak i vraca
//    iterator na novi logicki kraj - velicina se NE mijenja, pa je obavezan erase.
void izbaciProste(vector<int>& v) {
    v.erase(remove_if(v.begin(), v.end(), jeProst), v.end());
}

// 3) Parne brojeve prebaci u drugi vektor.
//    NAPOMENA: u zadatku pise std::transform_if, ali ta funkcija NE postoji u
//    standardnoj biblioteci. Kopiranje uz uvjet radi std::copy_if
//    (alternativa: remove_copy_if s obrnutim predikatom).
vector<int> kopirajParne(const vector<int>& v) {
    vector<int> parni;
    copy_if(v.begin(), v.end(), back_inserter(parni),
            [](int x) { return x % 2 == 0; });   // radi i za negativne i za 0
    return parni;
}

// 4) Ispis vektora pomocu std::copy u ostream_iterator (separator " ").
void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    try {
        vector<int> brojevi = ucitajIzDatoteke("brojevi.txt");
        ispisi("Ucitano iz datoteke: ", brojevi);

        izbaciProste(brojevi);
        ispisi("Bez prostih brojeva:  ", brojevi);

        vector<int> parni = kopirajParne(brojevi);
        ispisi("Parni (drugi vektor): ", parni);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << endl;
        return 1;
    }
    return 0;
}
