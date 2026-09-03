// ============================================================
// Zadatak K15 - Vozilo (usporedba po registraciji)   (Klase, zadatak 15)
// Tezina: **  (srednje)
// Pojmovi: operatori usporedbe (<, >, <=, >=, ==, !=) kao friend funkcije,
//          parsiranje stringa (find, substr, stoi), validacija u konstruktoru
//          + iznimka (i out_of_range iz stoi -> invalid_argument),
//          std::min_element / std::max_element, operator<<
// ------------------------------------------------------------
// Klasa Vozilo ima marku, model i registraciju oblika "ST-broj-znak".
// Vozilo je "starije" ako mu je znak leksikografski ispred znaka drugog
// vozila, a kod jednakih znakova starije je ono s manjim brojem.
// U main-u se stvori nekoliko vozila te ispisu najstarije i najnovije.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cctype>

using namespace std;

class Vozilo {
private:
    string marka;
    string model;
    string registracija;    // cijeli zapis, npr. "ST-1234-A"
    int broj;               // izdvojeni broj iz registracije (1234)
    string znak;            // izdvojeni znak iz registracije ("A")

    // Rastavlja "ST-broj-znak" na broj i znak; neispravan oblik -> iznimka.
    // Radimo to JEDNOM u konstruktoru, pa su usporedbe kasnije jeftine
    // i ne moraju svaki put parsirati string.
    static void rastavi(const string& reg, int& broj, string& znak) {
        size_t p1 = reg.find('-');                                   // prva crtica
        size_t p2 = (p1 == string::npos) ? string::npos : reg.find('-', p1 + 1);
        if (reg.compare(0, 3, "ST-") != 0 || p2 == string::npos
            || p2 == p1 + 1 || p2 + 1 >= reg.size())
            throw invalid_argument("Neispravna registracija: " + reg);

        string brojStr = reg.substr(p1 + 1, p2 - p1 - 1);
        for (char c : brojStr)
            if (!isdigit(static_cast<unsigned char>(c)))
                throw invalid_argument("Neispravna registracija: " + reg);

        // stoi baca out_of_range ako broj ne stane u int (npr. "99999999999");
        // pretvaramo ga u invalid_argument da konstruktor UVIJEK baca istu
        // vrstu iznimke i da je pozivatelj moze uhvatiti jednim catch-om.
        try {
            broj = stoi(brojStr);
        } catch (const out_of_range&) {
            throw invalid_argument("Neispravna registracija (prevelik broj): " + reg);
        }
        znak = reg.substr(p2 + 1);
    }

public:
    Vozilo(const string& marka, const string& model, const string& registracija)
        : marka(marka), model(model), registracija(registracija), broj(0) {
        rastavi(registracija, broj, znak);
    }

    const string& getMarka() const { return marka; }
    const string& getModel() const { return model; }
    const string& getRegistracija() const { return registracija; }

    // "a < b" znaci "a je STARIJE od b": prvo se usporedjuje znak
    // (leksikografski, string::operator<), a kod jednakih znakova broj.
    // friend: nije clan pa oba operanda tretira jednako, a smije citati privatne clanove.
    friend bool operator<(const Vozilo& a, const Vozilo& b) {
        if (a.znak != b.znak)
            return a.znak < b.znak;
        return a.broj < b.broj;
    }

    // jednako stara = isti znak i isti broj
    friend bool operator==(const Vozilo& a, const Vozilo& b) {
        return a.znak == b.znak && a.broj == b.broj;
    }

    // ostale usporedbe izvodimo iz < i == da se logika ne ponavlja (i ne razilazi)
    friend bool operator!=(const Vozilo& a, const Vozilo& b) { return !(a == b); }
    friend bool operator> (const Vozilo& a, const Vozilo& b) { return b < a; }
    friend bool operator<=(const Vozilo& a, const Vozilo& b) { return !(b < a); }
    friend bool operator>=(const Vozilo& a, const Vozilo& b) { return !(a < b); }

    friend ostream& operator<<(ostream& os, const Vozilo& v) {
        os << v.marka << " " << v.model << " (" << v.registracija << ")";
        return os;
    }
};

int main() {
    vector<Vozilo> vozila = {
        Vozilo("Opel",       "Astra",   "ST-1234-A"),
        Vozilo("Volkswagen", "Golf",    "ST-987-B"),
        Vozilo("Renault",    "Clio",    "ST-5555-A"),
        Vozilo("Skoda",      "Octavia", "ST-12-C"),
        Vozilo("Toyota",     "Yaris",   "ST-4321-B")
    };

    cout << "Vozila:" << endl;
    for (const Vozilo& v : vozila)
        cout << "  " << v << endl;

    // min_element/max_element koriste nas operator< : najmanje = najstarije
    auto najstarije = min_element(vozila.begin(), vozila.end());
    auto najnovije  = max_element(vozila.begin(), vozila.end());
    cout << "Najstarije vozilo: " << *najstarije << endl;
    cout << "Najnovije vozilo:  " << *najnovije << endl;

    // demonstracija ostalih operatora
    cout << boolalpha;
    cout << vozila[0].getRegistracija() << " < "  << vozila[2].getRegistracija()
         << " : " << (vozila[0] <  vozila[2]) << endl;       // isti znak, 1234 < 5555
    cout << vozila[1].getRegistracija() << " > "  << vozila[0].getRegistracija()
         << " : " << (vozila[1] >  vozila[0]) << endl;       // B je iza A
    cout << vozila[3].getRegistracija() << " >= " << vozila[4].getRegistracija()
         << " : " << (vozila[3] >= vozila[4]) << endl;       // C je iza B
    cout << vozila[0].getRegistracija() << " == " << vozila[0].getRegistracija()
         << " : " << (vozila[0] == vozila[0]) << endl;

    // neispravna registracija -> konstruktor baca iznimku
    try {
        Vozilo lose("Fiat", "Punto", "ZG-123-A");
        cout << "Stvoreno: " << lose << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // broj koji ne stane u int -> takodjer invalid_argument (a ne out_of_range)
    try {
        Vozilo prevelik("Fiat", "Tipo", "ST-99999999999-A");
        cout << "Stvoreno: " << prevelik << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
