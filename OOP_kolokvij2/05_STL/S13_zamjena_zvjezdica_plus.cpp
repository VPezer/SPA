// ============================================================
// Zadatak S13 - Zamjena * i +   (STL, zadatak 13)
// Tezina: *  (lako)
// Pojmovi: std::transform s lambdom (na mjestu), std::replace,
//          istovremena zamjena dvaju znakova (privremeni znak),
//          rad s iteratorima stringa
// ------------------------------------------------------------
// U stringu su svi samoglasnici zamijenjeni znakom '*' ili '+'. Funkcija
// pomocu standardne biblioteke zamijeni svaku zvjezdicu znakom '+', a
// svaki '+' zvjezdicom - ISTOVREMENO (dva uzastopna replace-a bi sve
// pretvorila u isti znak). Primjer: "pr*gr+m*r+nj*" -> "pr+gr*m+r*nj+"
// ============================================================
#include <iostream>
#include <string>
#include <algorithm>   // std::transform, std::replace
using namespace std;

// Varijanta 1 (preporucena): std::transform obidje sve znakove i svaki
// pretvori lambdom; izlaz upisujemo na isto mjesto (s.begin()).
// Svaki znak se pogleda samo jednom, pa je zamjena "istovremena".
void zamijeni(string& s) {
    transform(s.begin(), s.end(), s.begin(), [](char c) {
        if (c == '*') return '+';
        if (c == '+') return '*';
        return c;   // sve ostalo (suglasnici, razmaci...) ostaje
    });
}

// Varijanta 2: std::replace u tri koraka preko privremenog znaka koji se
// sigurno ne pojavljuje u stringu (kao zamjena dviju varijabli preko trece).
void zamijeniReplace(string& s) {
    const char privremeni = '\x01';   // kontrolni znak - ne moze biti dio teksta
    replace(s.begin(), s.end(), '*', privremeni);   // * -> privremeni
    replace(s.begin(), s.end(), '+', '*');          // + -> *
    replace(s.begin(), s.end(), privremeni, '+');   // privremeni -> +
}

// Varijanta 3: ne mijenja original nego vraca novi string (const&-ispravno)
string zamijenjeno(const string& s) {
    string rezultat = s;
    zamijeni(rezultat);
    return rezultat;
}

int main() {
    string s = "pr*gr+m*r+nj*";
    cout << "Original:            " << s << endl;

    string kopija = s;
    zamijeni(kopija);
    cout << "transform:           " << kopija << endl;

    kopija = s;
    zamijeniReplace(kopija);
    cout << "replace (3 koraka):  " << kopija << endl;

    cout << "novi string:         " << zamijenjeno(s) << endl;

    // Cesta greska: dva uzastopna replace-a NISU istovremena -
    // nakon prvog su svi '*' postali '+', pa drugi sve pretvori u '*'.
    kopija = s;
    replace(kopija.begin(), kopija.end(), '*', '+');
    replace(kopija.begin(), kopija.end(), '+', '*');
    cout << "POGRESNO (2 replace): " << kopija << endl;

    // Jos jedan primjer, s razmacima i znakovima koji se ne diraju
    string recenica = "*bj+ktn* *r+j*nt+r*n* pr+gr*m+r*nj+!";
    cout << "\nOriginal: " << recenica << endl;
    cout << "Zamjena:  " << zamijenjeno(recenica) << endl;
    return 0;
}
