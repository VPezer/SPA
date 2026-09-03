// ============================================================
// Zadatak I01 - Unos pozitivnih brojeva uz iznimke   (Iznimke, zadatak 1)
// Tezina: *  (lako)
// Pojmovi: iznimke (throw / try / catch), std::invalid_argument,
//          validacija stringa (isdigit), std::stoi, vektor po referenci,
//          redoslijed catch blokova (izvedena prije bazne)
// ------------------------------------------------------------
// Funkcija trazi od korisnika unos brojeva kao stringova i sprema ih u
// vektor. Dozvoljeni su samo pozitivni cijeli brojevi; unos zavrsava s 0.
// Nevazeci unos (slovo, negativan broj, decimalni broj, broj s vodecom
// nulom...) baca iznimku koju main hvata, a zatim ispisuje vektor s dotad
// unesenim brojevima.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>     // isdigit
using namespace std;

// Pretvara uneseni string u nenegativan cijeli broj (0 je signal za kraj).
// Baca std::invalid_argument ako string nije ispravan unos.
int pretvoriUBroj(const string& s) {
    // 1) oblik: eventualni vodeci '-' pa barem jedna znamenka i NISTA drugo;
    //    tako otpadaju slova, decimalni brojevi, predznak '+', sam '-'...
    //    (cast u unsigned char: isdigit nije definiran za negativne vrijednosti
    //    char-a, npr. za znakove izvan ASCII-ja)
    size_t pocetak = (s[0] == '-') ? 1 : 0;
    if (pocetak == s.size())   // prazan string ili sam '-' - nema znamenki
        throw invalid_argument("'" + s + "' nije pozitivan cijeli broj");
    for (size_t i = pocetak; i < s.size(); ++i)
        if (!isdigit(static_cast<unsigned char>(s[i])))
            throw invalid_argument("'" + s + "' nije pozitivan cijeli broj");

    // 2) sada znamo da je s cijeli broj - provjeravamo dodatna pravila zadatka
    if (pocetak == 1)
        throw invalid_argument("negativni brojevi nisu dozvoljeni: " + s);
    if (s.size() > 1 && s[0] == '0')   // "007", "00": nula smije biti samo sama
        throw invalid_argument("broj ne smije pocinjati nulom: " + s);

    // 3) stoi sam baca std::out_of_range ako broj ne stane u int; tu iznimku
    //    "prevodimo" u nasu s razumljivom porukom (poruka od stoi je samo "stoi")
    try {
        return stoi(s);
    }
    catch (const out_of_range&) {
        throw invalid_argument("broj " + s + " je prevelik za int");
    }
}

// Vektor primamo po referenci: ako se dogodi iznimka, main i dalje
// ima sve brojeve koji su uneseni prije greske.
void unosBrojeva(vector<int>& brojevi) {
    string unos;
    while (true) {
        cout << "Unesite pozitivan cijeli broj (0 za kraj): ";
        if (!(cin >> unos))   // kraj ulaza bez 0 (npr. Ctrl+D) - ne vrtimo se u beskonacnost
            throw runtime_error("neocekivan kraj unosa, nije unesena 0");

        int broj = pretvoriUBroj(unos);   // moze baciti iznimku
        if (broj == 0)
            break;                        // 0 oznacava kraj unosa, ne sprema se
        brojevi.push_back(broj);
    }
}

void ispisi(const vector<int>& v) {
    cout << "Uneseni brojevi (" << v.size() << "): ";
    for (int x : v)
        cout << x << ' ';
    cout << endl;
}

int main() {
    vector<int> brojevi;

    try {
        unosBrojeva(brojevi);
        cout << "Unos uspjesno zavrsen." << endl;
    }
    catch (const invalid_argument& e) {   // nas nevazeci unos
        cout << "Greska u unosu: " << e.what() << endl;
    }
    catch (const exception& e) {          // ostalo, npr. runtime_error (kraj ulaza bez 0)
        // bazna klasa mora doci NAKON izvedene, inace bi "progutala" sve iznimke
        cout << "Greska: " << e.what() << endl;
    }

    // vektor ispisujemo u oba slucaja - i nakon iznimke sadrzi dotad unesene brojeve
    ispisi(brojevi);
    return 0;
}
