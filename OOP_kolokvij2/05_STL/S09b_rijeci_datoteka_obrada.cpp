// ============================================================
// Zadatak S09b - Rijeci iz datoteke (interpunkcija, duplikati, sortiranje po duljini)   (STL, zadatak 9b)
// Tezina: ***  (tesko)
// Pojmovi: istream_iterator, ostream_iterator, std::transform, erase-remove
//          idiom (std::remove_if), std::sort + std::unique, sortiranje po
//          vise kriterija (lambda), ispunct/tolower, std::runtime_error
// ------------------------------------------------------------
// Rijeci iz tekstualne datoteke ucitaju se u vector<string>, ukloni im se
// interpunkcija i pretvore se u mala slova, odbace se rijeci krace od 3
// znaka i duplikati, sortiraju se po duljini silazno i zapisu u novu
// datoteku (jedna po retku). Ispisuje se broj rijeci nakon filtriranja,
// broj razlicitih rijeci i 5 najduzih. Nepostojeca datoteka -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // transform, remove_if, sort, unique, copy, min
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
#include <cctype>      // ispunct, tolower
using namespace std;

// istream_iterator<string> cita "rijec po rijec" (razdvojene bjelinama),
// bas kao ulaz >> rijec; prazan istream_iterator<string>() oznacava kraj.
vector<string> ucitajRijeci(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<string> rijeci;
    copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci));
    return rijeci;
}

// Normalizacija JEDNE rijeci: erase-remove nad stringom izbaci interpunkciju,
// a transform nad znakovima sve pretvori u mala slova. Prima se kopija jer
// je koristimo kao rezultat (transform nad vektorom je zove za svaku rijec).
// Znak pretvaramo u unsigned char jer ispunct/tolower nisu definirani za
// negativne vrijednosti (char moze biti negativan za znakove izvan ASCII-ja).
string normaliziraj(string s) {
    s.erase(remove_if(s.begin(), s.end(),
                      [](unsigned char c) { return ispunct(c) != 0; }),
            s.end());
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

// Cijela obrada: ucitaj -> ocisti -> filtriraj -> ukloni duplikate ->
// sortiraj -> zapisi -> statistika. Redoslijed koraka je bitan:
// "C++" tek NAKON ciscenja postaje "c" i tada ispada kao prekratka rijec.
void obradiDatoteku(const string& ulazna, const string& izlazna) {
    vector<string> rijeci = ucitajRijeci(ulazna);
    cout << "Ucitano rijeci iz " << ulazna << ": " << rijeci.size() << '\n';

    // 1) interpunkcija + mala slova - transform nad cijelim vektorom
    transform(rijeci.begin(), rijeci.end(), rijeci.begin(), normaliziraj);

    // 2) odbaci rijeci krace od 3 znaka (npr. "je", "i", "su", "c")
    rijeci.erase(remove_if(rijeci.begin(), rijeci.end(),
                           [](const string& s) { return s.size() < 3; }),
                 rijeci.end());
    const size_t ukupno = rijeci.size();   // ukupan broj rijeci NAKON filtriranja

    // 3) duplikati: unique izbacuje samo SUSJEDNE duplikate pa prvo sortiramo
    sort(rijeci.begin(), rijeci.end());
    rijeci.erase(unique(rijeci.begin(), rijeci.end()), rijeci.end());

    // 4) od najduze prema najkracoj; jednako duge abecedno, da ispis bude
    //    deterministican (std::sort nije stabilan)
    sort(rijeci.begin(), rijeci.end(),
         [](const string& a, const string& b) {
             if (a.size() != b.size()) return a.size() > b.size();
             return a < b;
         });

    // 5) zapis razlicitih rijeci u novu datoteku, jedna po retku
    ofstream izlaz(izlazna);
    if (!izlaz)
        throw runtime_error("Ne mogu stvoriti datoteku: " + izlazna);
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(izlaz, "\n"));

    // 6) statistika
    cout << "Rijeci nakon filtriranja (>= 3 znaka): " << ukupno << '\n';
    cout << "Razlicitih rijeci: " << rijeci.size() << '\n';
    cout << "5 najduzih rijeci:\n";
    const size_t n = min<size_t>(5, rijeci.size());   // ako ih ima manje od 5
    for (size_t i = 0; i < n; ++i)
        cout << "  " << rijeci[i] << " (" << rijeci[i].size() << ")\n";
    cout << "Razlicite rijeci zapisane u: " << izlazna << '\n';
}

int main() {
    const string izlazna = "S09b_rijeci_out.txt";

    try {
        obradiDatoteku("dat.txt", izlazna);

        // provjera: procitamo izlaznu datoteku i ispisemo je u jednom retku
        ifstream provjera(izlazna);
        cout << "Sadrzaj izlazne datoteke: ";
        copy(istream_iterator<string>(provjera), istream_iterator<string>(),
             ostream_iterator<string>(cout, " "));
        cout << '\n';
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        obradiDatoteku("nepostojeca.txt", izlazna);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
