// ============================================================
// Zadatak D05 - dat.txt: umetanje rijeci koju unosi korisnik   (Datoteke, zadatak 5)
// Tezina: **  (srednje)
// Pojmovi: ifstream/ofstream, iznimke (runtime_error), vector::insert, unos s cin, std::copy + ostream_iterator
// ------------------------------------------------------------
// Datoteka dat.txt sadrzi rijeci. Jedna funkcija ucitava rijeci u vektor
// (iznimka ako datoteka ne postoji). Druga funkcija na sredinu vektora umece
// rijec koju unosi korisnik i cijeli promijenjeni vektor zapisuje natrag u
// datoteku. Na kraju program ispisuje transformirani vektor.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <iterator>
#include <algorithm>

using namespace std;

// Cita datoteku i rijeci sprema u vektor; baca iznimku ako datoteka ne postoji.
vector<string> ucitajRijeci(const string& naziv) {
    ifstream dat(naziv);
    if (!dat)
        throw runtime_error("Datoteka '" + naziv + "' ne postoji!");

    vector<string> rijeci;
    string r;
    while (dat >> r)                            // rijec po rijec, razmaci i novi redovi se preskacu
        rijeci.push_back(r);
    return rijeci;
}

// Trazi od korisnika rijec, umece je na sredinu vektora i cijeli vektor
// zapisuje natrag u ISTU datoteku (ofstream prepisuje stari sadrzaj).
void umetniISpremi(vector<string>& rijeci, const string& naziv) {
    cout << "Unesite rijec za umetanje: ";
    string nova;
    if (!(cin >> nova))                         // npr. kraj unosa (Ctrl+Z / Ctrl+D)
        throw runtime_error("Neuspjesan unos rijeci!");

    rijeci.insert(rijeci.begin() + rijeci.size() / 2, nova);   // sredina = indeks size()/2

    ofstream dat(naziv);
    if (!dat)
        throw runtime_error("Datoteku '" + naziv + "' nije moguce otvoriti za pisanje!");
    // ostream_iterator iza svake rijeci pise separator " " (zavrsni razmak ne smeta citanju)
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(dat, " "));
    dat << '\n';
}

// Pomocni ispis vektora u konzolu.
void ispisi(const vector<string>& rijeci) {
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(cout, " "));
    cout << '\n';
}

int main() {
    const string naziv = "dat.txt";

    try {
        vector<string> rijeci = ucitajRijeci(naziv);
        cout << "Ucitano iz datoteke: ";
        ispisi(rijeci);

        umetniISpremi(rijeci, naziv);
        cout << "Transformirani vektor: ";
        ispisi(rijeci);

        // provjera da je datoteka stvarno azurirana - ponovno ucitavanje
        cout << "Sadrzaj datoteke nakon spremanja: ";
        ispisi(ucitajRijeci(naziv));
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke - datoteka koja ne postoji
    try {
        ucitajRijeci("nepostojeca.txt");
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
