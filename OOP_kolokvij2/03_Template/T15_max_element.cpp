// ============================================================
// Zadatak T15 - maxElement (iteratori)   (Template, zadatak 15)
// Tezina: *  (lako)
// Pojmovi: template funkcija nad iteratorima, std::max_element,
//          std::iterator_traits, genericnost prema spremniku
//          (vector, list, polje), iznimka za prazan raspon
// ------------------------------------------------------------
// Predlozak funkcije maxElement(first, last) prima dva iteratora i vraca
// najveci element raspona [first, last) koristeci std::max_element.
// Radi s bilo kojim spremnikom (vector, list, obicno polje, ...).
// Prazan raspon nema najveci element -> baca se iznimka.
// ============================================================
#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Template parametar je TIP ITERATORA, ne tip spremnika - zato ista funkcija
// radi za vector<int>::iterator, list<double>::iterator, int* (polje) ...
// Tip elementa dobivamo iz iteratora preko std::iterator_traits
// (isto bi dao i "auto" povratni tip u C++14).
template <typename It>
typename iterator_traits<It>::value_type maxElement(It first, It last) {
    // std::max_element za prazan raspon vraca last, a *last se NE smije
    // dereferencirati -> prazan raspon prijavljujemo iznimkom.
    if (first == last)
        throw invalid_argument("Prazan raspon - nema najveceg elementa");

    // max_element vraca ITERATOR na najveci element, pa ga dereferenciramo
    // i vracamo kopiju vrijednosti.
    return *max_element(first, last);
}

int main() {
    // 1) std::vector<int> - iteratori s izravnim pristupom
    vector<int> vi = {3, 9, -2, 7, 9, 1};
    cout << "vector<int>     max = " << maxElement(vi.begin(), vi.end()) << '\n';

    // 2) std::list<double> - dvosmjerni iteratori (nema operator[], ali
    //    max_element treba samo ++ i *, pa radi jednako)
    list<double> ld = {2.5, -1.0, 8.25, 3.75};
    cout << "list<double>    max = " << maxElement(ld.begin(), ld.end()) << '\n';

    // 3) std::vector<string> - usporedba preko operator< za string (leksikografski)
    vector<string> vs = {"jabuka", "kruska", "banana", "sljiva"};
    cout << "vector<string>  max = " << maxElement(vs.begin(), vs.end()) << '\n';

    // 4) obicno polje - pokazivaci su takodjer iteratori (std::begin/std::end)
    int polje[] = {4, 12, 6, 12, 1};
    cout << "int polje       max = " << maxElement(begin(polje), end(polje)) << '\n';

    // 5) podraspon: samo prva tri elementa vektora vi (3, 9, -2)
    cout << "vi prva 3       max = " << maxElement(vi.begin(), vi.begin() + 3) << '\n';

    // 6) prazan raspon -> iznimka (rezultat prvo spremamo u varijablu da se
    //    u slucaju iznimke ne ispise "pola retka")
    vector<int> prazan;
    try {
        int m = maxElement(prazan.begin(), prazan.end());
        cout << "prazan vektor   max = " << m << '\n';
    } catch (const invalid_argument& e) {
        cout << "Greska (prazan vektor): " << e.what() << '\n';
    }

    return 0;
}
