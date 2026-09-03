// ============================================================
// Zadatak S20 - transform_to_abs   (STL, zadatak 20)
// Tezina: *  (lako)
// Pojmovi: std::transform na mjestu, lambda umjesto preopterecene funkcije abs,
//          parametar po referenci, ostream_iterator, zadani main
// ------------------------------------------------------------
// Funkcija transform_to_abs prima vektor cijelih brojeva i sve negativne
// brojeve zamijeni njihovim apsolutnim vrijednostima pomocu std::transform.
// Zadani main nakon poziva ispisuje sam vektor: 5 10 3 4 8
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>   // transform, copy
#include <iterator>    // ostream_iterator
#include <cstdlib>     // abs(int)
using namespace std;

// Zadani main poziva transform_to_abs(vec) i zatim ispisuje sam vec, dakle
// funkcija mora mijenjati vektor NA MJESTU - parametar po (ne-const) referenci.
// Da bi ujedno "vracala vektor" kako zadatak trazi, vraca referencu na taj
// isti vektor (pa se rezultat moze odmah iskoristiti, npr. za ispis).
vector<int>& transform_to_abs(vector<int>& v) {
    // transform: ulaz [begin, end), izlaz opet od begin -> upisuje preko
    // starih vrijednosti. Koristimo lambdu umjesto samog imena abs, jer je
    // abs preopterecen (int, long, double, ...) pa ga prevoditelj ne bi
    // mogao jednoznacno proslijediti kao argument algoritma.
    transform(v.begin(), v.end(), v.begin(), [](int x) { return abs(x); });
    return v;
}

int main() {
    vector<int> vec = {-5, 10, -3, 4, -8};
    transform_to_abs(vec);
    copy(vec.begin(), vec.end(), ostream_iterator<int>(cout, " "));
}
