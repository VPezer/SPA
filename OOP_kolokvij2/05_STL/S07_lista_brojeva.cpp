// ============================================================
// Zadatak S07 - Lista brojeva (remove_if, sort, count)   (STL, zadatak 7)
// Tezina: *  (lako)
// Pojmovi: erase-remove idiom (std::remove_if + erase), std::sort, std::count,
//          lambda predikat, ostream_iterator, std::list (clanske remove_if i sort)
// ------------------------------------------------------------
// Nad nizom cijelih brojeva: remove_if ukloni sve negativne, sort sortira
// uzlazno, count prebroji koliko se puta pojavljuje broj 5. Osnovna verzija
// radi nad vector<int> (sva tri su STL algoritmi), a na kraju je ista obrada
// nad std::list, gdje std::sort NE radi pa se koriste clanske funkcije.
// ============================================================
#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>   // remove_if, sort, count, copy
#include <iterator>    // ostream_iterator
using namespace std;

// Ispis bilo kojeg kontejnera int-ova (vector, list, ...): template jer oba
// imaju begin()/end(), a ostream_iterator radi s bilo kojim ulaznim iteratorom.
template <typename Kontejner>
void ispisi(const string& naslov, const Kontejner& k) {
    cout << naslov;
    copy(k.begin(), k.end(), ostream_iterator<int>(cout, " "));
    cout << '\n';
}

int main() {
    const vector<int> pocetni = { 5, -3, 12, 5, 7, -8, 0, 5, 15, -5, 9, 4, -1, 5, 2 };

    // ---------- vector<int> + STL algoritmi ----------
    vector<int> brojevi = pocetni;
    ispisi("Pocetni brojevi: ", brojevi);

    // 1) remove_if samo "zbije" elemente koje zadrzavamo na pocetak i vrati
    // iterator na novi logicki kraj - velicina vektora se NE mijenja!
    // Stvarno brisanje repa radi erase (erase-remove idiom).
    brojevi.erase(remove_if(brojevi.begin(), brojevi.end(),
                            [](int x) { return x < 0; }),
                  brojevi.end());
    ispisi("Bez negativnih:  ", brojevi);

    // 2) sort: uzlazno (operator<); zahtijeva random-access iteratore
    // (vector, deque, obicni niz)
    sort(brojevi.begin(), brojevi.end());
    ispisi("Sortirano:       ", brojevi);

    // 3) count vraca broj elemenata jednakih zadanoj vrijednosti; tip
    // rezultata je difference_type (ptrdiff_t), zato auto, a ne int
    auto brojPetica = count(brojevi.begin(), brojevi.end(), 5);
    cout << "Broj 5 pojavljuje se " << brojPetica << " puta.\n";

    // ---------- ista obrada nad std::list ----------
    // list nema random-access iteratore pa std::sort(l.begin(), l.end())
    // NE prolazi kompilaciju - koristi se clanska l.sort(). Clanska
    // l.remove_if odmah brise elemente (ne treba erase), a std::count radi
    // i na listi jer mu je dovoljan obicni ulazni iterator.
    cout << "\n--- std::list ---\n";
    list<int> lista(pocetni.begin(), pocetni.end());   // konstruktor iz raspona
    ispisi("Pocetna lista:   ", lista);

    lista.remove_if([](int x) { return x < 0; });
    ispisi("Bez negativnih:  ", lista);

    lista.sort();
    ispisi("Sortirana:       ", lista);

    cout << "Broj 5 pojavljuje se " << count(lista.begin(), lista.end(), 5) << " puta.\n";
    return 0;
}
