// ============================================================
// Zadatak D01 - dat.txt: ucitavanje, umetanje u sredinu, spremanje   (Datoteke, zadatak 1)
// Tezina: **  (srednje)
// Pojmovi: ifstream/ofstream, iznimke (runtime_error), vector::insert, iteratori
// ------------------------------------------------------------
// Datoteka dat.txt sadrzi stringove odvojene razmacima. Napisati funkciju
// koja ih ucitava u vektor (baca iznimku ako datoteka ne postoji), funkciju
// koja umece novi string u sredinu vektora i funkciju koja azurirani vektor
// sprema natrag u istu datoteku.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// Ucitava sve stringove iz datoteke u vektor.
// Ako se datoteka ne moze otvoriti (ne postoji), baca runtime_error.
vector<string> ucitaj(const string& naziv) {
    ifstream dat(naziv);
    if (!dat)                                   // provjera ODMAH nakon otvaranja
        throw runtime_error("Datoteka '" + naziv + "' ne postoji!");

    vector<string> v;
    string s;
    while (dat >> s)                            // operator>> preskace razmake i nove retke
        v.push_back(s);
    return v;
}

// Umece novi string u sredinu vektora (na indeks size()/2).
// insert prima iterator pozicije, pa se indeks pretvara u begin() + indeks.
void umetniUSredinu(vector<string>& v, const string& s) {
    v.insert(v.begin() + v.size() / 2, s);
}

// Sprema vektor u datoteku. ofstream bez dodatnih zastavica BRISE stari sadrzaj
// i pise ispocetka - upravo to zelimo (azurirani vektor zamjenjuje stari).
void spremi(const vector<string>& v, const string& naziv) {
    ofstream dat(naziv);
    if (!dat)
        throw runtime_error("Datoteku '" + naziv + "' nije moguce otvoriti za pisanje!");

    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) dat << ' ';                  // razmak samo IZMEDJU rijeci
        dat << v[i];
    }
    dat << '\n';
}

// Pomocni ispis vektora u konzolu.
void ispisi(const vector<string>& v) {
    for (const string& s : v)
        cout << s << ' ';
    cout << '\n';
}

int main() {
    const string naziv = "dat.txt";

    try {
        vector<string> v = ucitaj(naziv);
        cout << "Ucitano iz datoteke: ";
        ispisi(v);

        umetniUSredinu(v, "mandarina");
        cout << "Nakon umetanja:      ";
        ispisi(v);

        spremi(v, naziv);
        cout << "Vektor je spremljen u datoteku " << naziv << ".\n";

        // provjera: ponovno ucitavanje iz iste datoteke
        vector<string> provjera = ucitaj(naziv);
        cout << "Ponovno ucitano:     ";
        ispisi(provjera);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke - datoteka koja ne postoji
    try {
        vector<string> v = ucitaj("nepostojeca.txt");
        ispisi(v);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
