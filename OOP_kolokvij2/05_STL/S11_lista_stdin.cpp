// ============================================================
// Zadatak S11 - Lista sa standardnog ulaza (replace_if, transform)   (STL, zadatak 11)
// Tezina: *  (lako)
// Pojmovi: std::list, citanje sa stdin do neispravnog unosa (while (cin >> x)),
//          std::replace_if s lambdom, std::transform na mjestu,
//          ispis pomocu std::copy + ostream_iterator
// ------------------------------------------------------------
// Program sa standardnog ulaza cita nenegativne cijele brojeve i stavlja
// ih u listu sve dok se ne unese nesto sto nije broj (npr. slovo).
// Zatim standardnim algoritmima: sve brojeve vece od 31 zamijeni s 31
// (replace_if), pa svaki element x zamijeni s 2x (transform) i ispise listu.
// ============================================================
#include <iostream>
#include <list>
#include <string>
#include <algorithm>   // replace_if, transform, copy
#include <iterator>    // ostream_iterator
using namespace std;

// Ispis liste: copy kopira elemente na izlazni iterator koji ih pise na cout
// razdvojene razmakom. Lista se ne mijenja pa je primamo po const referenci.
void ispisi(const string& naslov, const list<int>& l) {
    cout << naslov;
    copy(l.begin(), l.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    list<int> brojevi;
    int x;

    cout << "Unesite nenegativne cijele brojeve (bilo koji znak za kraj): ";
    // cin >> x ne uspije cim naidje na nesto sto nije cijeli broj (npr. 'q'):
    // postavlja se failbit i uvjet petlje postaje false - to je zeljeni kraj unosa.
    while (cin >> x) {
        if (x < 0) {                       // zadatak trazi nenegativne brojeve
            cout << "  (preskacem negativan broj " << x << ")" << endl;
            continue;
        }
        brojevi.push_back(x);
    }

    if (brojevi.empty()) {
        cout << "Nije unesen niti jedan broj." << endl;
        return 0;
    }
    ispisi("Ucitana lista:       ", brojevi);

    // 1) replace_if: svaki element za koji je predikat istinit (x > 31)
    //    zamijeni vrijednoscu 31. Radi i nad listom jer trazi samo
    //    forward iteratore (za razliku od npr. std::sort).
    replace_if(brojevi.begin(), brojevi.end(), [](int v) { return v > 31; }, 31);
    ispisi("Nakon zamjene >31:   ", brojevi);

    // 2) transform: svaki element preslika lambdom i rezultat upise na isto
    //    mjesto (odredisni iterator je opet begin() iste liste) -> x postaje 2x.
    transform(brojevi.begin(), brojevi.end(), brojevi.begin(), [](int v) { return 2 * v; });
    ispisi("Nakon udvostrucenja: ", brojevi);

    return 0;
}
