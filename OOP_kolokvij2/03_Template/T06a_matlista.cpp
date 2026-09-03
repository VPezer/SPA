// ============================================================
// Zadatak T06a - MatLista   (Template, zadatak 6a)
// Tezina: *  (lako)
// Pojmovi: template klasa, std::vector kao spremnik, prosjek kao
//          double, std::count_if + lambda, const metode, rubni
//          slucaj prazne liste
// ------------------------------------------------------------
// Template klasa MatLista<T> pohranjuje niz elemenata proizvoljnog
// (brojevnog) tipa. Metoda dodaj() dodaje element na kraj liste, a
// brojVecihOdProsjeka() vraca koliko je elemenata strogo vece od
// prosjecne vrijednosti svih elemenata (prosjek se racuna kao double).
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

template <typename T>
class MatLista {
private:
    vector<T> elementi;   // vector sam brine o memoriji -> nema new/delete

public:
    // Dodavanje elementa na kraj liste. Prima const referencu da se
    // element ne kopira dva puta (za velike tipove to je vazno).
    void dodaj(const T& x) { elementi.push_back(x); }

    size_t velicina() const { return elementi.size(); }

    // Prosjek se racuna kao double, inace bi za MatLista<int> dijeljenje
    // 13 / 4 dalo 3 umjesto 3.25 (cjelobrojno dijeljenje!).
    // Prazna lista nema prosjek -> vracamo 0.0 (dogovor, dokumentiran).
    double prosjek() const {
        if (elementi.empty()) return 0.0;
        double suma = 0.0;
        for (const T& x : elementi)
            suma += x;
        return suma / elementi.size();
    }

    // Broj elemenata STROGO vecih od prosjeka.
    // count_if prolazi kroz sve elemente i broji one za koje lambda
    // vrati true; lambda "hvata" prosjek po vrijednosti ([p]).
    // Za praznu listu vraca 0 (nema elemenata pa nema ni vecih).
    size_t brojVecihOdProsjeka() const {
        if (elementi.empty()) return 0;
        double p = prosjek();
        return count_if(elementi.begin(), elementi.end(),
                        [p](const T& x) { return x > p; });
    }

    // Ispis u obliku [1, 2, 3] - friend jer je lijevi operand ostream.
    friend ostream& operator<<(ostream& os, const MatLista& l) {
        os << "[";
        for (size_t i = 0; i < l.elementi.size(); ++i) {
            if (i > 0) os << ", ";
            os << l.elementi[i];
        }
        return os << "]";
    }
};

int main() {
    // cijeli brojevi: prosjek = (3+7+1+9+5)/5 = 5.0 -> veci su 7 i 9
    MatLista<int> li;
    li.dodaj(3);
    li.dodaj(7);
    li.dodaj(1);
    li.dodaj(9);
    li.dodaj(5);
    cout << "Lista int:    " << li << endl;
    cout << "Prosjek:      " << li.prosjek() << endl;
    cout << "Vecih od prosjeka: " << li.brojVecihOdProsjeka() << endl;

    // prosjek nije cijeli broj: (2+3+4+10)/4 = 4.75 -> veci je samo 10
    // (da se prosjek racunao kao int, dobili bismo 4 i krivi rezultat 2)
    MatLista<int> li2;
    li2.dodaj(2);
    li2.dodaj(3);
    li2.dodaj(4);
    li2.dodaj(10);
    cout << "\nLista int:    " << li2 << endl;
    cout << "Prosjek:      " << li2.prosjek() << endl;
    cout << "Vecih od prosjeka: " << li2.brojVecihOdProsjeka() << endl;

    // realni brojevi: prosjek = (1.5+2.5+4.0+8.0)/4 = 4.0 -> veci je 8.0
    MatLista<double> ld;
    ld.dodaj(1.5);
    ld.dodaj(2.5);
    ld.dodaj(4.0);
    ld.dodaj(8.0);
    cout << "\nLista double: " << ld << endl;
    cout << "Prosjek:      " << ld.prosjek() << endl;
    cout << "Vecih od prosjeka: " << ld.brojVecihOdProsjeka() << endl;

    // rubni slucaj: prazna lista -> 0 elemenata vecih od prosjeka
    MatLista<double> prazna;
    cout << "\nPrazna lista: " << prazna << endl;
    cout << "Vecih od prosjeka: " << prazna.brojVecihOdProsjeka() << endl;

    return 0;
}
