// ============================================================
// Zadatak D07 - Brojanje rijeci u tekstu (posebna rijec)   (Datoteke, zadatak 7)
// Tezina: **  (srednje)
// Pojmovi: ifstream, citanje rijeci s >>, normalizacija rijeci (tolower,
//          isalnum), vlastita klasa iznimke, runtime_error, try/catch
// ------------------------------------------------------------
// Program cita tekst iz datoteke i broji koliko se puta pojavljuje rijec
// koju unese korisnik. Korisnik unosi i "posebnu" rijec: ako se ona nadje
// u tekstu, baca se iznimka i ispisuje poruka. Iznimka se baca i ako
// datoteka ne postoji. Usporedba rijeci ne ovisi o velicini slova ni o
// interpunkciji ("Tekst," == "tekst").
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cctype>

using namespace std;

// Vlastita iznimka za pronadjenu posebnu rijec. Nasljedjuje runtime_error
// pa je main moze uhvatiti i posebno (po tipu) i opcenito kao std::exception.
class PosebnaRijecException : public runtime_error {
public:
    explicit PosebnaRijecException(const string& rijec)
        : runtime_error("Datoteka sadrzi posebnu (zabranjenu) rijec '" + rijec + "'!") {}
};

// Normalizira rijec: zadrzava samo slova i znamenke, pretvorene u mala slova.
// Tako "Tekst," "tekst!" i "tekst" postaju ista rijec "tekst".
// Cast na unsigned char je obavezan jer isalnum/tolower ne smiju dobiti
// negativan char (npr. znak izvan ASCII raspona).
string ocisti(const string& rijec) {
    string rezultat;
    for (char c : rijec) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (isalnum(uc))
            rezultat += static_cast<char>(tolower(uc));
    }
    return rezultat;
}

// Broji pojavljivanja trazene rijeci u datoteci.
// - datoteka se ne moze otvoriti -> runtime_error
// - u tekstu se nadje posebna rijec -> PosebnaRijecException
// Rijeci citamo s >> (razdvaja ih bilo koji razmak/novi red), a svaku
// ociscenu rijec usporedjujemo s ociscenim unosom korisnika.
int prebrojiRijec(const string& imeDatoteke, const string& trazena, const string& posebna) {
    ifstream dat(imeDatoteke);
    if (!dat)
        throw runtime_error("Datoteka '" + imeDatoteke + "' ne postoji ili se ne moze otvoriti!");

    const string trazenaN = ocisti(trazena);
    const string posebnaN = ocisti(posebna);

    int brojac = 0;
    string rijec;
    while (dat >> rijec) {
        string r = ocisti(rijec);
        if (r.empty())                   // token je bio samo interpunkcija, npr. "-"
            continue;
        if (r == posebnaN)               // posebna rijec -> odmah prekid iznimkom
            throw PosebnaRijecException(posebna);
        if (r == trazenaN)
            ++brojac;
    }
    return brojac;                       // vraca se samo ako posebna rijec NIJE nadjena
}

int main() {
    const string imeDatoteke = "tekst.txt";
    string trazena, posebna;

    cout << "Unesite rijec koju trazite: ";
    cin >> trazena;
    cout << "Unesite posebnu rijec koju zelite izbjeci: ";
    cin >> posebna;
    cout << endl;

    // 1) glavni dio: ovisno o unosu ispisuje broj pojavljivanja ili poruku iznimke
    try {
        int n = prebrojiRijec(imeDatoteke, trazena, posebna);
        cout << "Rijec '" << trazena << "' pojavljuje se " << n
             << " puta u datoteci '" << imeDatoteke << "'." << endl;
    }
    catch (const PosebnaRijecException& e) {   // specificnija iznimka ide prva
        cout << "Greska: " << e.what() << endl;
    }
    catch (const runtime_error& e) {           // npr. datoteka ne postoji
        cout << "Greska: " << e.what() << endl;
    }

    // 2) demonstracija iznimke za nepostojecu datoteku
    try {
        prebrojiRijec("ne_postoji.txt", trazena, posebna);
    }
    catch (const exception& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
