// ============================================================
// Zadatak S04 - Rijeci iz datoteke u novu datoteku   (STL, zadatak 4)
// Tezina: **  (srednje)
// Pojmovi: istream_iterator + std::copy, erase-remove idiom (std::remove_if),
//          std::transform (ugnijezdeni), ostream_iterator nad ofstream,
//          tolower, runtime_error
// ------------------------------------------------------------
// Rijeci iz tekstualne datoteke ucitaju se u vector<string> (copy), izbace
// se rijeci krace od 3 znaka (remove_if), sva slova pretvore u mala
// (transform) i preostale rijeci zapisu u NOVU datoteku (copy u
// ostream_iterator). Nepostojeca ulazna / neotvoriva izlazna datoteka
// -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // copy, remove_if, transform
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
#include <cctype>      // tolower
using namespace std;

// 1) ucitavanje: istream_iterator<string> cita rijec po rijec (kao ulaz >> rijec),
//    prazan istream_iterator<string>() je kraj toka; back_inserter poziva
//    push_back. Interpunkcija ostaje dio rijeci jer zadatak ne trazi ciscenje.
vector<string> ucitajRijeci(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<string> rijeci;
    copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci));
    return rijeci;
}

// 2) remove_if samo premjesti zadrzane elemente na pocetak i vrati novi
//    logicki kraj; erase zatim stvarno skrati vektor (erase-remove idiom).
void izbaciKratke(vector<string>& rijeci) {
    rijeci.erase(remove_if(rijeci.begin(), rijeci.end(),
                           [](const string& s) { return s.size() < 3; }),
                 rijeci.end());
}

// pomocna: jedna rijec u mala slova (transform nad znakovima).
// unsigned char jer tolower nije definiran za negativan char.
string uMala(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

// 3) transform nad vektorom - rezultat pisemo preko izvornih rijeci (begin()).
void uMalaSlova(vector<string>& rijeci) {
    transform(rijeci.begin(), rijeci.end(), rijeci.begin(), uMala);
}

// 4) spremanje: ostream_iterator radi nad BILO KOJIM ostream-om, pa umjesto
//    cout-a predamo ofstream - svaka rijec u svoj redak. Vektor je const&
//    jer ga samo citamo.
void spremiRijeci(const vector<string>& rijeci, const string& imeDatoteke) {
    ofstream izlaz(imeDatoteke);
    if (!izlaz)
        throw runtime_error("Ne mogu stvoriti datoteku: " + imeDatoteke);

    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(izlaz, "\n"));
}

int main() {
    const string ulazna = "dat.txt";
    const string izlazna = "S04_rijeci_out.txt";

    try {
        vector<string> rijeci = ucitajRijeci(ulazna);
        cout << "Ucitano rijeci iz " << ulazna << ": " << rijeci.size() << '\n';

        izbaciKratke(rijeci);
        cout << "Nakon izbacivanja rijeci kracih od 3 znaka: " << rijeci.size() << '\n';

        uMalaSlova(rijeci);
        spremiRijeci(rijeci, izlazna);
        cout << "Rijeci zapisane u: " << izlazna << '\n';

        // provjera: ponovno ucitamo izlaznu datoteku i ispisemo je u jednom retku
        vector<string> provjera = ucitajRijeci(izlazna);
        cout << "Sadrzaj izlazne datoteke (" << provjera.size() << " rijeci):\n";
        copy(provjera.begin(), provjera.end(), ostream_iterator<string>(cout, " "));
        cout << '\n';
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimki: ulazna datoteka ne postoji / izlazna se ne moze stvoriti
    cout << "\n--- nepostojeca ulazna datoteka ---\n";
    try {
        vector<string> rijeci = ucitajRijeci("nepostojeca.txt");
        spremiRijeci(rijeci, izlazna);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    cout << "\n--- izlazna datoteka u nepostojecem direktoriju ---\n";
    try {
        spremiRijeci(vector<string>{"proba"}, "nepostojeci_dir/izlaz.txt");
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
