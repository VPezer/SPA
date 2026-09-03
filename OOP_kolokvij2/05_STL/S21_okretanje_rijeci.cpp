// ============================================================
// Zadatak S21 - Okretanje znakova svake rijeci   (STL, zadatak 21)
// Tezina: *  (lako)
// Pojmovi: std::reverse, istringstream (rastavljanje na rijeci),
//          std::find / std::find_if na iteratorima stringa, getline
// ------------------------------------------------------------
// Funkcija prima string s vise rijeci razdvojenih razmacima i okrene
// redoslijed znakova svake rijeci, a redoslijed rijeci ostaje isti.
// Primjer: "programiranje u C++ je zabavno" -> "ejnarimargorp u ++C ej onvabaz"
// NAPOMENA: u zadatku ispis pise "eniramargorp u ++C ej onavbaz" - to su
// tipfeleri; doslovno okretanje "programiranje" daje "ejnarimargorp",
// a "zabavno" daje "onvabaz".
// ============================================================
#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>
using namespace std;

// Varijanta 1: rastavimo string na rijeci (operator>> preskace razmake),
// svaku okrenemo sa std::reverse i sastavimo natrag s jednim razmakom.
// (Visestruki razmaci se pritom svode na jedan.)
string okreniRijeci(const string& s) {
    istringstream ulaz(s);
    string rijec, rezultat;
    while (ulaz >> rijec) {
        reverse(rijec.begin(), rijec.end());
        if (!rezultat.empty()) rezultat += ' ';
        rezultat += rijec;
    }
    return rezultat;
}

// Varijanta 2: okretanje "na mjestu" - reverse radi izravno na dijelu
// stringa [pocetak, kraj), pa se razmaci cuvaju tocno kakvi jesu.
void okreniRijeciNaMjestu(string& s) {
    auto pocetak = s.begin();
    while (pocetak != s.end()) {
        pocetak = find_if(pocetak, s.end(), [](char c) { return c != ' '; }); // preskoci razmake
        auto kraj = find(pocetak, s.end(), ' ');   // kraj rijeci (ili kraj stringa)
        reverse(pocetak, kraj);
        pocetak = kraj;
    }
}

int main() {
    string primjer = "programiranje u C++ je zabavno";
    cout << "Unos:  \"" << primjer << "\"" << endl;
    cout << "Ispis: \"" << okreniRijeci(primjer) << "\"" << endl;

    string kopija = primjer;
    okreniRijeciNaMjestu(kopija);
    cout << "Na mjestu: \"" << kopija << "\"" << endl;

    // Korisnikov unos: getline jer recenica sadrzi razmake
    cout << "Unesite recenicu: ";
    string linija;
    if (getline(cin, linija)) {
        cout << "Ispis: \"" << okreniRijeci(linija) << "\"" << endl;
        okreniRijeciNaMjestu(linija);
        cout << "Na mjestu: \"" << linija << "\"" << endl;
    }
    return 0;
}
