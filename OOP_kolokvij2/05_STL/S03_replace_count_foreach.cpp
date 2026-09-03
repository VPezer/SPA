// ============================================================
// Zadatak S03 - replace_if, count_if, for_each   (STL, zadatak 3)
// Tezina: *  (lako)
// Pojmovi: std::replace_if, std::count_if, std::for_each, lambda izrazi,
//          hvatanje varijable u lambdi ([granica]), difference_type
// ------------------------------------------------------------
// Tri funkcije nad vector<int>: zamjena svih negativnih brojeva nulom
// (replace_if), brojanje elemenata vecih od zadane vrijednosti (count_if)
// i ispis svih elemenata (for_each).
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>   // replace_if, count_if, for_each
using namespace std;

// 1) Svaki negativni broj zamijeni nulom.
// replace_if(pocetak, kraj, predikat, nova_vrijednost): za svaki element
// za koji predikat vrati true upisuje nova_vrijednost. Radi na mjestu,
// velicina vektora se ne mijenja.
void zamijeniNegativneNulom(vector<int>& v) {
    replace_if(v.begin(), v.end(), [](int x) { return x < 0; }, 0);
}

// 2) Broj elemenata vecih od zadane granice.
// Granica nije poznata u trenutku pisanja lambde, pa se "hvata" po
// vrijednosti u [granica]. count_if vraca difference_type (ptrdiff_t),
// pa ga eksplicitno pretvaramo u int da ne bude upozorenja.
int prebrojiVeceOd(const vector<int>& v, int granica) {
    return static_cast<int>(
        count_if(v.begin(), v.end(), [granica](int x) { return x > granica; }));
}

// 3) Ispis svih elemenata.
// for_each poziva lambdu jednom za svaki element raspona, redom.
void ispisi(const vector<int>& v) {
    for_each(v.begin(), v.end(), [](int x) { cout << x << ' '; });
    cout << '\n';
}

int main() {
    // isti brojevi kao u datoteci brojevi.txt
    vector<int> v = {5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3};

    cout << "Pocetni vektor:  ";
    ispisi(v);

    cout << "Brojeva vecih od 5:  " << prebrojiVeceOd(v, 5) << '\n';
    cout << "Brojeva vecih od 0:  " << prebrojiVeceOd(v, 0) << '\n';
    cout << "Brojeva vecih od 20: " << prebrojiVeceOd(v, 20) << '\n';

    zamijeniNegativneNulom(v);
    cout << "Nakon replace_if: ";
    ispisi(v);

    // nakon zamjene vise nema negativnih, pa je broj vecih od -1 = velicina
    cout << "Brojeva vecih od -1 nakon zamjene: " << prebrojiVeceOd(v, -1)
         << " (velicina vektora " << v.size() << ")\n";
    return 0;
}
