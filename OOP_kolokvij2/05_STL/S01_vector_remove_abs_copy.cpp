// ============================================================
// Zadatak S01 - remove_if, transform, copy   (STL, zadatak 1)
// Tezina: *  (lako)
// Pojmovi: erase-remove idiom (std::remove_if + erase), std::transform,
//          std::copy_if / std::copy, std::back_inserter, ostream_iterator,
//          lambda izrazi
// ------------------------------------------------------------
// Tri funkcije nad vector<int>: uklanjanje svih negativnih brojeva
// (erase + remove_if), zamjena svakog elementa njegovom apsolutnom
// vrijednoscu (transform) i kopiranje svih parnih brojeva iz jednog
// vektora u drugi (copy_if + back_inserter).
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // remove_if, transform, copy, copy_if
#include <iterator>    // back_inserter, ostream_iterator
#include <cstdlib>     // abs
using namespace std;

// Pomocna funkcija za ispis: std::copy iz vektora u ostream_iterator,
// koji svaki element salje na cout i iza njega ispise razmak.
void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << '\n';
}

// 1) Uklanjanje negativnih brojeva - "erase-remove" idiom.
// remove_if NE mijenja velicinu vektora: elemente koje zadrzavamo
// premjesti na pocetak i vrati iterator na "novi kraj"; iza njega ostaju
// nedefinirane vrijednosti. Tek erase(novi_kraj, end) stvarno izbaci
// suvisne elemente i smanji velicinu vektora.
void ukloniNegativne(vector<int>& v) {
    v.erase(remove_if(v.begin(), v.end(), [](int x) { return x < 0; }),
            v.end());
}

// 2) Svaki element zamijeni njegovom apsolutnom vrijednoscu.
// transform "na mjestu": izvor i odrediste su isti raspon, pa se rezultat
// lambde upisuje preko ulaznog elementa.
void apsolutneVrijednosti(vector<int>& v) {
    transform(v.begin(), v.end(), v.begin(), [](int x) { return abs(x); });
}

// 3) Kopiranje parnih brojeva iz izvora u odrediste.
// std::copy kopira SVE elemente (nema predikat), pa se za kopiranje
// samo onih koji zadovoljavaju uvjet koristi njegova inacica copy_if.
// back_inserter za svaki kopirani element poziva odrediste.push_back(),
// pa odrediste ne mora unaprijed imati dovoljnu velicinu.
// Izvor se ne mijenja - zato const referenca.
void kopirajParne(const vector<int>& izvor, vector<int>& odrediste) {
    copy_if(izvor.begin(), izvor.end(), back_inserter(odrediste),
            [](int x) { return x % 2 == 0; });   // vrijedi i za negativne parne
}

int main() {
    // isti brojevi kao u datoteci brojevi.txt
    vector<int> v = {5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3};
    ispisi("Pocetni vektor:        ", v);

    // svaka funkcija radi na kopiji da bi sve dobile isti pocetni ulaz
    vector<int> bezNegativnih = v;
    ukloniNegativne(bezNegativnih);
    ispisi("Bez negativnih:        ", bezNegativnih);
    cout << "  (velicina " << v.size() << " -> " << bezNegativnih.size() << ")\n";

    vector<int> apsolutne = v;
    apsolutneVrijednosti(apsolutne);
    ispisi("Apsolutne vrijednosti: ", apsolutne);

    vector<int> parni;                 // prazan - back_inserter ga puni
    kopirajParne(v, parni);
    ispisi("Parni brojevi:         ", parni);
    cout << "  (kopirano " << parni.size() << " parnih)\n";
    return 0;
}
