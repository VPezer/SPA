// ============================================================
// Zadatak S14 - Rijeci (sortiranje po duljini, funkcijski objekti)   (STL, zadatak 14)
// Tezina: **  (srednje)
// Pojmovi: funkcijski objekt (operator()), funkcijski objekt sa stanjem,
//          std::stable_sort s komparatorom, erase-remove idiom (std::remove_if),
//          istream_iterator/ostream_iterator + std::copy, runtime_error
// ------------------------------------------------------------
// Rijeci iz datoteke ucitaju se u vector<string> (copy), sortiraju po
// duljini pomocu funkcijskog objekta-komparatora, iz vektora se izbace sve
// rijeci krace od n znakova pomocu funkcijskog objekta koji pamti n, a
// preostale rijeci se ispisu (copy). Nepostojeca datoteka -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // copy, stable_sort, remove_if
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
using namespace std;

// Funkcijski objekt = klasa s operator(); algoritam ga poziva kao funkciju.
// Komparator za sort: "a ide ispred b ako je a kraca". Mora biti const
// (ne mijenja stanje) i primati const& (bez kopiranja stringova).
struct KracaJe {
    bool operator()(const string& a, const string& b) const {
        return a.size() < b.size();
    }
};

// Funkcijski objekt SA STANJEM - prednost pred obicnom funkcijom: granicu n
// dobije kroz konstruktor pa remove_if moze zvati operator() s jednim argumentom.
class KracaOd {
    size_t n;
public:
    explicit KracaOd(size_t granica) : n(granica) {}
    bool operator()(const string& s) const { return s.size() < n; }
};

// 1) ucitavanje: istream_iterator<string> cita rijec po rijec (kao ulaz >> rijec),
//    prazan istream_iterator<string>() je kraj toka; back_inserter zove push_back.
//    Interpunkcija ostaje dio rijeci ("alat.") jer zadatak ne trazi ciscenje.
vector<string> ucitajRijeci(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<string> rijeci;
    copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci));
    return rijeci;
}

// 2) sortiranje po duljini: komparator je privremeni objekt KracaJe().
//    stable_sort umjesto sort zato sto sort NIJE stabilan - rijeci jednake
//    duljine mogle bi zavrsiti u razlicitom redoslijedu na razlicitim
//    prevoditeljima; stable_sort cuva njihov izvorni (ulazni) redoslijed.
void sortirajPoDuljini(vector<string>& rijeci) {
    stable_sort(rijeci.begin(), rijeci.end(), KracaJe());
}

// 3) izbacivanje rijeci kracih od n: remove_if samo premjesti zadrzane
//    elemente na pocetak i vrati novi logicki kraj, erase zatim skrati vektor
//    (erase-remove idiom). Predikat je objekt KracaOd(n) koji "nosi" n.
void izbaciKraceOd(vector<string>& rijeci, size_t n) {
    rijeci.erase(remove_if(rijeci.begin(), rijeci.end(), KracaOd(n)),
                 rijeci.end());
}

// 4) ispis: copy u ostream_iterator koji iza svake rijeci ispise separator.
void ispisi(const vector<string>& rijeci) {
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(cout, " "));
    cout << '\n';
}

int main() {
    const size_t n = 5;   // granica: izbacujemo rijeci krace od n znakova

    try {
        vector<string> rijeci = ucitajRijeci("dat.txt");
        cout << "Ucitano rijeci: " << rijeci.size() << '\n';
        ispisi(rijeci);

        sortirajPoDuljini(rijeci);
        cout << "\nSortirano po duljini:\n";
        ispisi(rijeci);

        izbaciKraceOd(rijeci, n);
        cout << "\nNakon izbacivanja rijeci kracih od " << n << " znakova ("
             << rijeci.size() << "):\n";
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
