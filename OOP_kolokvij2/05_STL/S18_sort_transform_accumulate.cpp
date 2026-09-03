// ============================================================
// Zadatak S18 - sort, transform, accumulate   (STL, zadatak 18)
// Tezina: *  (lako)
// Pojmovi: std::sort, std::transform na mjestu, std::accumulate,
//          lambda koja hvata k, ne-const referenca, ostream_iterator
// ------------------------------------------------------------
// Program cuva cijele brojeve u std::vector. Funkcija obradi(v, k) pomocu
// STL algoritama sortira brojeve (sort), pomnozi svaki element s k
// (transform) i vrati zbroj svih elemenata (accumulate).
// Vektor se sortira i mnozi na mjestu, a zbroj je povratna vrijednost.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // sort, transform, copy
#include <numeric>     // accumulate
#include <iterator>    // ostream_iterator
using namespace std;

// Vektor se mijenja (sortira i mnozi) pa ga primamo po ne-const referenci;
// rezultat zbrajanja vracamo kao povratnu vrijednost.
int obradi(vector<int>& v, int k) {
    // 1) sort: uzlazno, zadana usporedba je operator<
    sort(v.begin(), v.end());

    // 2) transform: ulaz [begin, end), izlaz opet od begin -> upisuje preko
    //    starih vrijednosti. Lambda hvata k ([k]) jer je k parametar funkcije.
    transform(v.begin(), v.end(), v.begin(), [k](int x) { return x * k; });

    // 3) accumulate: zbraja sve elemente pocevsi od pocetne vrijednosti 0.
    //    Tip pocetne vrijednosti odredjuje tip zbroja (0 -> int).
    return accumulate(v.begin(), v.end(), 0);
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    vector<int> brojevi = { 5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3 };
    const int k = 3;

    ispisi("Prije:   ", brojevi);
    int zbroj = obradi(brojevi, k);
    ispisi("Poslije (sortirano i pomnozeno s " + to_string(k) + "): ", brojevi);
    cout << "Zbroj svih elemenata: " << zbroj << endl;

    return 0;
}
