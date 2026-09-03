// ============================================================
// Zadatak D06 - Brojevi iz datoteke (validacija, find_if)   (Datoteke, zadatak 6)
// Tezina: ** (srednje)
// Pojmovi: ifstream, validacija ulaza (string token), stoi, iznimke
//          (runtime_error, invalid_argument, out_of_range), std::find_if,
//          lambda, vector
// ------------------------------------------------------------
// Program cita cijele brojeve iz datoteke u vector<int>. Ako datoteka ne
// postoji ili sadrzi nesto sto nije broj, baca se iznimka. Zatim se pomocu
// std::find_if trazi prvi element djeljiv s brojem k koji unosi korisnik;
// ako takav ne postoji, ispisuje se odgovarajuca poruka.
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cctype>

using namespace std;

// Provjerava je li token ispravan cijeli broj: opcionalni predznak (+/-)
// iza kojeg slijedi barem jedna znamenka. Sve ostalo ("abc", "3.5", "12x")
// nije broj. Cast na unsigned char je nuzan jer isdigit ne smije primiti
// negativan char.
bool jeCijeliBroj(const string& s) {
    size_t i = 0;
    if (!s.empty() && (s[0] == '+' || s[0] == '-'))
        i = 1;
    if (i == s.size())               // prazan string ili samo predznak
        return false;
    for (; i < s.size(); ++i)
        if (!isdigit(static_cast<unsigned char>(s[i])))
            return false;
    return true;
}

// Cita brojeve iz datoteke i vraca ih u vektoru.
// - datoteka se ne moze otvoriti -> runtime_error
// - token koji nije broj         -> invalid_argument
// - broj koji ne stane u int     -> invalid_argument
// Tokene citamo kao string (a ne odmah kao int) da mozemo tocno reci
// koji je podatak neispravan; s "dat >> broj" samo bismo znali da je
// stream presao u stanje greske.
vector<int> ucitajBrojeve(const string& imeDatoteke) {
    ifstream dat(imeDatoteke);
    if (!dat)
        throw runtime_error("Datoteka '" + imeDatoteke + "' ne postoji ili se ne moze otvoriti!");

    vector<int> brojevi;
    string token;
    while (dat >> token) {           // >> preskace razmake i prijelaze u novi red
        if (!jeCijeliBroj(token))
            throw invalid_argument("Datoteka '" + imeDatoteke +
                                   "' sadrzi znak koji nije broj: '" + token + "'");
        try {
            brojevi.push_back(stoi(token));   // token je vec provjeren, ali moze biti prevelik
        }
        catch (const out_of_range&) {
            // stoi za prevelik broj baca out_of_range s porukom samo "stoi", koja
            // korisniku nista ne govori - zato je zamjenjujemo iznimkom koja
            // imenuje datoteku i neispravan podatak, kao i za ostale greske.
            throw invalid_argument("Datoteka '" + imeDatoteke +
                                   "' sadrzi broj koji ne stane u int: '" + token + "'");
        }
    }
    return brojevi;                  // ifstream se zatvara u destruktoru
}

// Pomocu std::find_if trazi PRVI element djeljiv s k i ispisuje rezultat.
// Lambda hvata k po vrijednosti ([k]) jer joj treba za provjeru ostatka.
void pronadjiDjeljiv(const vector<int>& brojevi, int k) {
    if (k == 0)
        throw invalid_argument("k ne smije biti 0 (dijeljenje s nulom)!");

    auto it = find_if(brojevi.begin(), brojevi.end(),
                      [k](int x) { return x % k == 0; });

    if (it == brojevi.end())         // find_if vraca end() ako nema pogotka
        cout << "Nije pronadjen nijedan element djeljiv s " << k << "." << endl;
    else
        cout << "Prvi element djeljiv s " << k << " je " << *it
             << " (indeks " << distance(brojevi.begin(), it) << ")." << endl;
}

// Cijela obrada jedne datoteke: ucitavanje, ispis i pretraga.
// Iznimke se ne hvataju ovdje nego u main-u, da se vidi tko odlucuje o greskama.
void obradiDatoteku(const string& imeDatoteke, int k) {
    cout << "Datoteka: " << imeDatoteke << endl;
    vector<int> brojevi = ucitajBrojeve(imeDatoteke);

    cout << "Ucitani brojevi (" << brojevi.size() << "): ";
    for (int x : brojevi)
        cout << x << ' ';
    cout << endl;

    pronadjiDjeljiv(brojevi, k);
}

int main() {
    int k;
    cout << "Unesite k: ";
    if (!(cin >> k)) {
        cout << "Neispravan unos broja k!" << endl;
        return 1;
    }
    cout << endl;

    // Sve situacije prolaze kroz isti try/catch: catch (const exception&)
    // hvata i runtime_error i invalid_argument jer obje nasljedjuju std::exception.
    const string datoteke[] = { "brojevi.txt",              // ispravna datoteka
                                "ne_postoji.txt",           // datoteka ne postoji
                                "D06_brojevi_los.txt",      // sadrzi tekst umjesto broja
                                "D06_brojevi_prevelik.txt" };// sadrzi broj izvan raspona int
    for (const string& ime : datoteke) {
        try {
            obradiDatoteku(ime, k);
        }
        catch (const exception& e) {
            cout << "Greska: " << e.what() << endl;
        }
        cout << endl;
    }

    return 0;
}
