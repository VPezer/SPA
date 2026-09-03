// ============================================================
// Zadatak S12 - BiasedSort (sort, funkcijski objekt)   (STL, zadatak 12)
// Tezina: *  (lako)
// Pojmovi: std::sort s vlastitim komparatorom, funkcijski objekt sa
//          stanjem, strogo slabo uredjenje (strict weak ordering),
//          ostream_iterator
// ------------------------------------------------------------
// Funkcija BiasedSort prima vektor stringova i jedan string 'first' te
// sortira vektor tako da svi elementi jednaki 'first' dodju na pocetak,
// a ostali se sortiraju uzlazno (leksikografski). Usporedbu radi
// funkcijski objekt koji u sebi cuva 'first'.
// Primjer: {apple, banana, cherry, apple, cherry}, first = "cherry"
//          -> cherry cherry apple apple banana
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // std::sort
#include <iterator>    // std::ostream_iterator
using namespace std;

// Komparator: "a ide prije b?" Funkcijski objekt jer mora pamtiti 'first'
// (obicna funkcija bool(const string&, const string&) nema gdje spremiti taj podatak).
class BiasedLess {
    string first;   // string koji ima prednost
public:
    explicit BiasedLess(const string& f) : first(f) {}

    // const: usporedba ne mijenja stanje; parametri const& da se stringovi ne kopiraju
    bool operator()(const string& a, const string& b) const {
        if (a == first) return b != first;  // 'first' ide prije svega, ali NE prije samog sebe
        if (b == first) return false;       // nista ne ide prije 'first'
        return a < b;                       // ostali uzlazno
    }
    // Ovo je strogo slabo uredjenje: comp(x, x) je uvijek false (i za x == first),
    // sto std::sort zahtijeva - inace je ponasanje nedefinirano (moguce i rusenje).
};

void BiasedSort(vector<string>& vec, const string& first) {
    sort(vec.begin(), vec.end(), BiasedLess(first));
}

int main() {
    // --- zadani main, doslovno ---
    vector<string> vec = {"apple", "banana", "cherry", "apple", "cherry"};
    string first = "cherry";
    BiasedSort(vec, first);
    copy(vec.begin(), vec.end(), ostream_iterator<string>(cout, " "));
    cout << endl;

    // --- dodatni primjer: string kojeg nema u vektoru -> obicno uzlazno sortiranje ---
    vector<string> vec2 = {"kruh", "mlijeko", "jaja", "sir", "jaja"};
    BiasedSort(vec2, "banana");
    copy(vec2.begin(), vec2.end(), ostream_iterator<string>(cout, " "));
    cout << endl;

    // --- i kad je 'first' u sredini abecede ---
    BiasedSort(vec2, "mlijeko");
    copy(vec2.begin(), vec2.end(), ostream_iterator<string>(cout, " "));
    cout << endl;
    return 0;
}
