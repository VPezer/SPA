// ============================================================
// Zadatak S05 - fill, count_if, sort, replace_if   (STL, zadatak 5)
// Tezina: *  (lako)
// Pojmovi: std::fill, std::count_if, std::sort s komparatorom
//          (std::greater<int>), std::replace_if, lambda izrazi, ostream_iterator
// ------------------------------------------------------------
// Cetiri funkcije nad vector<int>: punjenje svih elemenata zadanom
// vrijednoscu (fill), brojanje elemenata vecih od zadane vrijednosti
// (count_if), sortiranje u silaznom redoslijedu (sort + greater<int>)
// i zamjena svih negativnih brojeva nulom (replace_if).
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // fill, count_if, sort, replace_if, copy
#include <functional>  // greater<int>
#include <iterator>    // ostream_iterator
using namespace std;

// Pomocna funkcija za ispis (copy u ostream_iterator).
void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << '\n';
}

// 1) Inicijalizacija: svi POSTOJECI elementi dobivaju zadanu vrijednost.
// fill ne mijenja velicinu vektora - na praznom vektoru ne radi nista,
// pa vektor mora imati velicinu prije poziva (npr. vector<int> v(8)).
void inicijaliziraj(vector<int>& v, int vrijednost) {
    fill(v.begin(), v.end(), vrijednost);
}

// 2) Broj elemenata vecih od granice. Granica se hvata u lambdu po
// vrijednosti; count_if vraca ptrdiff_t, pa se pretvara u int.
int prebrojiVeceOd(const vector<int>& v, int granica) {
    return static_cast<int>(
        count_if(v.begin(), v.end(), [granica](int x) { return x > granica; }));
}

// 3) Sortiranje silazno. sort bez treceg argumenta koristi operator<
// (uzlazno); za silazni redoslijed predajemo komparator greater<int>
// (isto bi dala lambda [](int a, int b) { return a > b; }).
void sortirajSilazno(vector<int>& v) {
    sort(v.begin(), v.end(), greater<int>());
}

// 4) Svaki negativni broj zamijeni nulom: replace_if(pocetak, kraj,
// predikat, nova_vrijednost) upisuje 0 gdje predikat vrati true.
void zamijeniNegativneNulom(vector<int>& v) {
    replace_if(v.begin(), v.end(), [](int x) { return x < 0; }, 0);
}

int main() {
    // --- fill: vektor od 8 elemenata, svi postavljeni na 7 ---
    vector<int> popunjen(8);            // 8 nula; fill im daje vrijednost
    inicijaliziraj(popunjen, 7);
    ispisi("Nakon fill(7):      ", popunjen);

    // --- count_if, sort, replace_if na brojevima iz brojevi.txt ---
    vector<int> v = {5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3};
    ispisi("Pocetni vektor:     ", v);

    cout << "Brojeva vecih od 5:  " << prebrojiVeceOd(v, 5) << '\n';
    cout << "Brojeva vecih od 10: " << prebrojiVeceOd(v, 10) << '\n';

    sortirajSilazno(v);
    ispisi("Sortirano silazno:  ", v);

    zamijeniNegativneNulom(v);
    ispisi("Negativni -> 0:     ", v);

    cout << "Brojeva vecih od -1 nakon zamjene: " << prebrojiVeceOd(v, -1)
         << " (velicina " << v.size() << ")\n";
    return 0;
}
