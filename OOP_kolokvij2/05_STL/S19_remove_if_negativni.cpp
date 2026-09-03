// ============================================================
// Zadatak S19 - Uklanjanje negativnih (remove_if)   (STL, zadatak 19)
// Tezina: *  (lako)
// Pojmovi: std::remove_if + erase (erase-remove idiom), lambda predikat,
//          ne-const referenca, ostream_iterator
// ------------------------------------------------------------
// Program cuva brojeve u std::vector. Funkcija ukloniNegativne(v) pomocu
// std::remove_if (i vector::erase) izbaci sve negativne brojeve iz vektora,
// a main zatim ispise izmijenjeni vektor.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // remove_if, copy
#include <iterator>    // ostream_iterator
using namespace std;

// Vektor se mijenja pa ga primamo po ne-const referenci.
void ukloniNegativne(vector<int>& v) {
    // remove_if NE mijenja velicinu vektora (algoritam ne zna za spremnik):
    // samo elemente koje treba zadrzati "pregura" na pocetak i vrati iterator
    // na kraj tog korisnog dijela. Ostatak [noviKraj, end()) je smece
    // koje tek erase stvarno izbaci iz vektora - tzv. erase-remove idiom.
    auto noviKraj = remove_if(v.begin(), v.end(), [](int x) { return x < 0; });
    v.erase(noviKraj, v.end());
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << "(velicina " << v.size() << ")" << endl;
}

int main() {
    vector<int> brojevi = { 5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3 };

    ispisi("Prije:   ", brojevi);
    ukloniNegativne(brojevi);
    ispisi("Poslije: ", brojevi);

    // rubni slucaj: svi elementi negativni -> vektor ostaje prazan
    vector<int> samoNegativni = { -1, -2, -3 };
    ispisi("\nPrije:   ", samoNegativni);
    ukloniNegativne(samoNegativni);
    ispisi("Poslije: ", samoNegativni);

    return 0;
}
