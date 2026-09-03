// ============================================================
// Zadatak O02 - Cijene proizvoda (copy_if, max_element)   (Ostale teme, zadatak 2)
// Tezina: **  (srednje)
// Pojmovi: ifstream/ofstream, std::copy s istream_iterator i ostream_iterator,
//          std::copy_if + back_inserter, lambda, std::max_element,
//          std::runtime_error, fixed/setprecision
// ------------------------------------------------------------
// Iz datoteke cijene.txt (jedna cijena po retku) ucitati cijene u vector
// pomocu std::copy. Ako se datoteka ne moze otvoriti - baciti
// std::runtime_error. Od korisnika zatraziti prag t, cijene > t kopirati
// (std::copy_if) u novi vector i spremiti ga u skuplji.txt (std::copy).
// Ispisati ukupan broj cijena, broj filtriranih i najvisu cijenu
// (std::max_element).
// ============================================================
#include <algorithm>   // copy, copy_if, max_element
#include <fstream>
#include <iomanip>     // fixed, setprecision
#include <iostream>
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

// Ucitava sve cijene iz datoteke. Baca runtime_error ako se ne moze otvoriti.
vector<double> ucitajCijene(const string& imeDatoteke) {
    ifstream in(imeDatoteke);
    if (!in)
        throw runtime_error("Ne mogu otvoriti datoteku '" + imeDatoteke + "'!");

    vector<double> cijene;
    // std::copy iz toka: istream_iterator cita double po double (razmaci i
    // novi redovi su separatori), prazan istream_iterator oznacava kraj
    // datoteke, a back_inserter radi push_back u vector.
    copy(istream_iterator<double>(in), istream_iterator<double>(),
         back_inserter(cijene));
    return cijene;
}

int main() {
    cout << fixed << setprecision(2);   // cijene s dvije decimale (4.50, ne 4.5)

    // 1) Demonstracija iznimke: datoteka koja ne postoji
    try {
        ucitajCijene("nepostojeca.txt");
    } catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // 2) Pravi rad s cijene.txt
    try {
        vector<double> cijene = ucitajCijene("cijene.txt");
        if (cijene.empty())
            throw runtime_error("Datoteka ne sadrzi nijednu cijenu!");

        cout << "Unesite prag cijene t: ";
        double t;
        if (!(cin >> t))
            throw runtime_error("Neispravan unos praga!");
        cout << "Prag t = " << t << endl;

        // copy_if kopira samo elemente za koje je uvjet istinit; lambda
        // hvata t po vrijednosti. back_inserter jer je 'skuplji' prazan
        // (obicni skuplji.begin() bi pisao u nepostojece elemente!).
        vector<double> skuplji;
        copy_if(cijene.begin(), cijene.end(), back_inserter(skuplji),
                [t](double c) { return c > t; });

        // spremanje u datoteku: ostream_iterator iza svakog elementa
        // ispisuje "\n" pa je opet jedna cijena po retku
        ofstream out("skuplji.txt");
        if (!out)
            throw runtime_error("Ne mogu otvoriti datoteku 'skuplji.txt' za pisanje!");
        out << fixed << setprecision(2);
        copy(skuplji.begin(), skuplji.end(), ostream_iterator<double>(out, "\n"));

        // max_element vraca ITERATOR na najveci element - zato * ;
        // na praznom vectoru vratio bi end(), ali to smo gore iskljucili
        double najvisa = *max_element(cijene.begin(), cijene.end());

        cout << "Ukupan broj proizvoda: " << cijene.size() << endl;
        cout << "Broj proizvoda skupljih od " << t << ": " << skuplji.size()
             << " (spremljeno u skuplji.txt)" << endl;
        cout << "Najvisa cijena: " << najvisa << endl;
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << endl;
        return 1;
    }

    return 0;
}
