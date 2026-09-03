// ============================================================
// Zadatak S02 - Rijeci iz datoteke (copy, remove_if, transform)   (STL, zadatak 2)
// Tezina: **  (srednje)
// Pojmovi: istream_iterator + std::copy, erase-remove idiom (std::remove_if),
//          std::transform (ugnijezdeni), ostream_iterator, tolower, runtime_error
// ------------------------------------------------------------
// Cetiri funkcije nad vector<string>: ucitavanje rijeci iz tekstualne
// datoteke (copy), izbacivanje rijeci kracih od 3 znaka (remove_if),
// pretvaranje velikih slova u mala (transform) i ispis rijeci (copy).
// Nepostojeca datoteka -> runtime_error.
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

// 1) ucitavanje: istream_iterator<string> cita rijec po rijec (isto kao
//    ulaz >> rijec, razdvojeno bjelinama), a prazan istream_iterator<string>()
//    oznacava kraj toka. back_inserter poziva push_back pa vektor ne treba
//    unaprijed dimenzionirati. Interpunkcija ostaje dio rijeci ("alat.")
//    jer zadatak ne trazi njezino uklanjanje.
vector<string> ucitajRijeci(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<string> rijeci;
    copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci));
    return rijeci;
}

// 2) izbacivanje kratkih rijeci: remove_if NE brise nista - samo "zgura"
//    elemente koje zadrzavamo na pocetak i vrati iterator na novi logicki
//    kraj; stvarno skracivanje vektora obavlja erase (erase-remove idiom).
//    Vektor se mijenja pa ga primamo po (ne-const) referenci.
void izbaciKratke(vector<string>& rijeci) {
    rijeci.erase(remove_if(rijeci.begin(), rijeci.end(),
                           [](const string& s) { return s.size() < 3; }),
                 rijeci.end());
}

// pomocna: jedna rijec u mala slova - transform nad znakovima stringa.
// Prima kopiju jer je upravo ta kopija rezultat. unsigned char zato sto
// tolower nije definiran za negativan char (znakovi izvan ASCII-ja).
string uMala(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

// 3) transform nad vektorom: svaku rijec zamijeni njezinom "malom" verzijom.
//    Odredisni iterator je opet begin() jer rezultat pisemo na isto mjesto.
void uMalaSlova(vector<string>& rijeci) {
    transform(rijeci.begin(), rijeci.end(), rijeci.begin(), uMala);
}

// 4) ispis: copy u ostream_iterator, koji nakon svakog elementa ispise
//    zadani separator. const& jer ispis ne mijenja vektor.
void ispisi(const vector<string>& rijeci) {
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(cout, " "));
    cout << '\n';
}

int main() {
    try {
        vector<string> rijeci = ucitajRijeci("dat.txt");
        cout << "Ucitano rijeci: " << rijeci.size() << '\n';
        ispisi(rijeci);

        izbaciKratke(rijeci);
        cout << "\nNakon izbacivanja rijeci kracih od 3 znaka (" << rijeci.size() << "):\n";
        ispisi(rijeci);

        uMalaSlova(rijeci);
        cout << "\nNakon pretvaranja u mala slova:\n";
        ispisi(rijeci);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        ispisi(ucitajRijeci("nepostojeca.txt"));
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
