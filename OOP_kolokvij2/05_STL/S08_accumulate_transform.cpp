// ============================================================
// Zadatak S08 - Zbroj neparnih, zbroj razlicitih, mnozenje   (STL, zadatak 8)
// Tezina: *  (lako)
// Pojmovi: std::accumulate s vlastitom binarnom operacijom (uvjetno zbrajanje),
//          std::transform na mjestu, lambda koja hvata vanjsku varijablu,
//          ostream_iterator, const referenca
// ------------------------------------------------------------
// Za vektor cijelih brojeva, koristeci algoritme standardne biblioteke:
// (a) zbrojiti sve neparne vrijednosti,
// (b) zbrojiti sve vrijednosti razlicite od zadane vrijednosti,
// (c) pomnoziti sve elemente vektora zadanim brojem.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // transform, copy
#include <numeric>     // accumulate
#include <iterator>    // ostream_iterator
using namespace std;

// (a) accumulate s vlastitom binarnom operacijom: prvi argument lambde je
//     dosadasnji zbroj (akumulator), drugi je trenutni element. Neparan
//     element dodajemo, paran preskacemo tako da vratimo akumulator kakav jest.
//     Uvjet x % 2 != 0 radi i za negativne brojeve (-3 % 2 == -1), dok bi
//     x % 2 == 1 negativne neparne brojeve krivo preskocio.
int zbrojNeparnih(const vector<int>& v) {
    return accumulate(v.begin(), v.end(), 0,
                      [](int zbroj, int x) { return x % 2 != 0 ? zbroj + x : zbroj; });
}

// (b) isto nacelo; lambda mora uhvatiti vrijednost ([vrijednost]) jer je to
//     parametar funkcije, a lambda bez hvatanja ne vidi lokalne varijable.
int zbrojRazlicitihOd(const vector<int>& v, int vrijednost) {
    return accumulate(v.begin(), v.end(), 0,
                      [vrijednost](int zbroj, int x) { return x != vrijednost ? zbroj + x : zbroj; });
}

// (c) transform: izlazni iterator je opet v.begin(), pa se rezultat upisuje
//     preko starih vrijednosti - vektor se mijenja "na mjestu", zato ga
//     primamo po ne-const referenci.
void pomnozi(vector<int>& v, int k) {
    transform(v.begin(), v.end(), v.begin(), [k](int x) { return x * k; });
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    vector<int> v = { 5, -3, 12, 7, -8, 0, 15, 7, 4 };
    ispisi("Vektor: ", v);

    // (a) neparni su 5, -3, 7, 15, 7 -> 31
    cout << "(a) Zbroj neparnih: " << zbrojNeparnih(v) << endl;

    // (b) ukupni zbroj je 39, dvije sedmice se preskacu -> 25
    const int vrijednost = 7;
    cout << "(b) Zbroj razlicitih od " << vrijednost << ": "
         << zbrojRazlicitihOd(v, vrijednost) << endl;

    // (c) svaki element pomnozen s k
    const int k = 3;
    pomnozi(v, k);
    ispisi("(c) Pomnozeno s " + to_string(k) + ": ", v);

    return 0;
}
