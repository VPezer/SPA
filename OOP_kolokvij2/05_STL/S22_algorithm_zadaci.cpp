// ============================================================
// Zadatak S22 - Zadaci s <algorithm> (a-e)   (STL, zadatak 22)
// Tezina: **  (srednje)
// Pojmovi: std::transform, std::copy_if + back_inserter, std::find_if,
//          erase-remove idiom (remove_if), std::for_each, lambda s hvatanjem
// ------------------------------------------------------------
// Na vektoru prirodnih brojeva vec: a) svakom elementu dodaj n (transform),
// b) elemente manje od k kopiraj u vec2 (copy_if), c) prvi element djeljiv
// s m (find_if, -1 ako ga nema), d) ukloni proste i skrati vektor
// (remove_if + erase, ispis s copy), e) kvadrati elemenata vec2 (for_each).
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>    // back_inserter, ostream_iterator
using namespace std;

// Ispis vektora pomocu std::copy u ostream_iterator
void ispisi(const vector<int>& v) {
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

// a) transform: rezultat upisujemo na isto mjesto (izlaz = vec.begin()).
//    Lambda hvata n po vrijednosti [n] da ga moze koristiti unutar tijela.
void dodajN(vector<int>& vec, int n) {
    transform(vec.begin(), vec.end(), vec.begin(), [n](int x) { return x + n; });
}

// b) NAPOMENA: u zadatku pise std::copy, ali copy kopira SVE elemente;
//    kopiranje uz uvjet ("samo manji od k") radi std::copy_if.
//    back_inserter siri vec2 push_back-om, pa vec2 ne treba unaprijed dimenzionirati.
vector<int> kopirajManjeOd(const vector<int>& vec, int k) {
    vector<int> vec2;
    copy_if(vec.begin(), vec.end(), back_inserter(vec2), [k](int x) { return x < k; });
    return vec2;
}

// c) find_if vraca iterator na prvi element koji zadovoljava predikat,
//    ili end() ako takvog nema - obavezno provjeriti prije dereferenciranja!
int prviDjeljivS(const vector<int>& vec, int m) {
    auto it = find_if(vec.begin(), vec.end(), [m](int x) { return x % m == 0; });
    return (it != vec.end()) ? *it : -1;
}

bool jeProst(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}

// d) NAPOMENA: u zadatku pise std::remove, ali remove uklanja elemente
//    JEDNAKE zadanoj vrijednosti; za uvjet "prost" treba std::remove_if.
//    remove_if ne mijenja velicinu vektora - vraca novi logicki kraj,
//    a "skracivanje" radi erase (erase-remove idiom).
void ukloniProste(vector<int>& vec) {
    vec.erase(remove_if(vec.begin(), vec.end(), jeProst), vec.end());
}

// e) for_each poziva lambdu za svaki element
void ispisiKvadrate(const vector<int>& vec2) {
    for_each(vec2.begin(), vec2.end(), [](int x) { cout << x * x << " "; });
    cout << endl;
}

int main() {
    vector<int> vec = {3, 8, 5, 12, 7, 10, 2, 9};
    int n = 2, k = 10, m = 7;

    cout << "Pocetni vec: ";
    ispisi(vec);

    // a)
    dodajN(vec, n);
    cout << "a) vec + " << n << ": ";
    ispisi(vec);

    // b)
    vector<int> vec2 = kopirajManjeOd(vec, k);
    cout << "b) vec2 (elementi < " << k << "): ";
    ispisi(vec2);

    // c)
    cout << "c) prvi djeljiv s " << m << ": " << prviDjeljivS(vec, m) << endl;
    cout << "c) prvi djeljiv s 13: " << prviDjeljivS(vec, 13) << endl;   // nema -> -1

    // d)
    ukloniProste(vec);
    cout << "d) vec bez prostih (velicina " << vec.size() << "): ";
    ispisi(vec);

    // e)
    cout << "e) kvadrati vec2: ";
    ispisiKvadrate(vec2);
    return 0;
}
