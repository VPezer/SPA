// ============================================================
// Zadatak S17 - Prvi negativni (find_if, replace_if, iznimke)   (STL, zadatak 17)
// Tezina: **  (srednje)
// Pojmovi: citanje datoteke uz iznimke, std::find_if, std::replace_if,
//          vlastita klasa iznimke (nasljedjuje runtime_error), lambda predikat,
//          ostream_iterator
// ------------------------------------------------------------
// Program ucitava cijele brojeve iz datoteke brojevi.txt u vektor.
// find_if trazi prvi negativan broj - ako postoji, baca se iznimka koju
// main hvata i ispisuje poruku. Zatim replace_if sve negativne zamijeni
// nulom i ispise se izmijenjeni vektor. Greske pri radu s datotekom
// (nepostojeca datoteka, neispravan sadrzaj) takodjer se javljaju iznimkama.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <stdexcept>
using namespace std;

// Vlastita iznimka: nasljedjuje runtime_error pa je "obicni" catch(exception&)
// takodjer hvata, a dodatno pamti pronadjenu vrijednost.
class NegativanBroj : public runtime_error {
    int vrijednost;
public:
    NegativanBroj(int v, size_t pozicija)
        : runtime_error("pronadjen negativan broj " + to_string(v) +
                        " na poziciji " + to_string(pozicija)),
          vrijednost(v) {}
    int getVrijednost() const { return vrijednost; }
};

// Ucitava brojeve iz datoteke; sve greske javlja iznimkom.
// (Korisnik brojeve upisuje u datoteku prije pokretanja programa.)
vector<int> ucitajBrojeve(const string& ime) {
    ifstream dat(ime);
    if (!dat.is_open())
        throw runtime_error("ne mogu otvoriti datoteku '" + ime + "'");

    vector<int> v;
    int x;
    while (dat >> x)
        v.push_back(x);

    // petlja staje ili na kraju datoteke (u redu) ili na podatku koji nije
    // cijeli broj (failbit bez eof) - to je greska pri citanju
    if (!dat.eof())
        throw runtime_error("neispravan sadrzaj datoteke '" + ime + "'");
    return v;
}

// find_if vraca iterator na prvi element za koji je predikat istinit
// (ili end() ako takvog nema). Ako negativan postoji - bacamo iznimku.
void provjeriNegativne(const vector<int>& v) {
    auto it = find_if(v.begin(), v.end(), [](int x) { return x < 0; });
    if (it != v.end())
        throw NegativanBroj(*it, it - v.begin());   // it - begin() = indeks
}

// replace_if: svaki element za koji predikat vrijedi zamijeni zadanom vrijednoscu
void zamijeniNegativneNulom(vector<int>& v) {
    replace_if(v.begin(), v.end(), [](int x) { return x < 0; }, 0);
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    try {
        vector<int> brojevi = ucitajBrojeve("brojevi.txt");
        ispisi("Ucitano: ", brojevi);

        // Trazenje prvog negativnog: iznimku hvatamo odmah da bi program
        // mogao nastaviti sa zamjenom negativnih brojeva nulom.
        try {
            provjeriNegativne(brojevi);
            cout << "Nema negativnih brojeva." << endl;
        } catch (const NegativanBroj& e) {
            cout << "Greska: " << e.what()
                 << " (vrijednost " << e.getVrijednost() << ")" << endl;
        }

        zamijeniNegativneNulom(brojevi);
        ispisi("Nakon zamjene negativnih nulom: ", brojevi);
    } catch (const exception& e) {   // greske s datotekom
        cout << "Greska s datotekom: " << e.what() << endl;
        return 1;
    }

    // Demonstracija iznimke pri otvaranju nepostojece datoteke
    try {
        vector<int> v = ucitajBrojeve("ne_postoji.txt");
        ispisi("Ucitano: ", v);
    } catch (const exception& e) {
        cout << "Greska s datotekom: " << e.what() << endl;
    }
    return 0;
}
