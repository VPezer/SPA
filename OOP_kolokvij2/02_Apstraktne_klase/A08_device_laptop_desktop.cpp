// ============================================================
// Zadatak A08 - Device / Laptop / Desktop   (Apstraktne klase i interface, zadatak 8)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, operator<< preko virtualne print(ostream&), polimorfizam, iznimke, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Device ima metode power() (potrosnja u W) i print().
// Laptop ima mod rada ("eco"/"normal"/"performance") koji odredjuje potrosnju
// (25/45/65 W), Desktop ima osnovnu potrosnju base i dodatnih 75 W ako ima
// GPU. operator<< ispisuje uredjaj pozivom virtualne print(). U main-u se
// zbroji ukupna potrosnja svih uredjaja iz vektora pokazivaca na Device.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class Device {
protected:
    string naziv;
public:
    Device(const string& naziv) : naziv(naziv) {}
    virtual ~Device() {}                       // brisanje preko Device*

    virtual double power() const = 0;          // potrosnja u vatima

    // print prima ostream& da bi operator<< mogao ispisivati na bilo koji
    // tok (cout, datoteka, stringstream), a ne samo na cout
    virtual void print(ostream& os) const = 0;
};

// operator<< je jedan, NEvirtualan, ali poziva virtualnu print() - tako se za
// svaki uredjaj ispisuje verzija njegove stvarne klase. Ne treba biti friend
// jer koristi samo javnu metodu.
ostream& operator<<(ostream& os, const Device& d) {
    d.print(os);
    return os;
}

class Laptop : public Device {
    string mode;   // "eco", "normal" ili "performance"
public:
    Laptop(const string& naziv, const string& mode) : Device(naziv), mode(mode) {
        // neispravan mod je greska u podacima, a ne u logici - bacamo iznimku
        if (mode != "eco" && mode != "normal" && mode != "performance")
            throw invalid_argument("Nepoznat mod rada: " + mode);
    }

    double power() const override {
        if (mode == "eco") return 25.0;
        if (mode == "normal") return 45.0;
        return 65.0;                            // performance
    }

    void print(ostream& os) const override {
        os << "Laptop " << naziv << " (mod: " << mode << "), " << power() << " W";
    }
};

class Desktop : public Device {
    double base;   // osnovna potrosnja bez graficke kartice
    bool gpu;      // ima li zasebnu graficku karticu
public:
    Desktop(const string& naziv, double base, bool gpu) : Device(naziv), base(base), gpu(gpu) {}

    // graficka kartica dodaje 75 W
    double power() const override { return gpu ? base + 75.0 : base; }

    void print(ostream& os) const override {
        os << "Desktop " << naziv << " (base " << base << " W, "
           << (gpu ? "s GPU" : "bez GPU") << "), " << power() << " W";
    }
};

int main() {
    vector<Device*> uredjaji;
    uredjaji.push_back(new Laptop("ThinkPad", "eco"));
    uredjaji.push_back(new Laptop("MacBook", "normal"));
    uredjaji.push_back(new Laptop("Legion", "performance"));
    uredjaji.push_back(new Desktop("Ured", 120.0, false));
    uredjaji.push_back(new Desktop("Gaming", 150.5, true));

    // pokusaj stvaranja laptopa s neispravnim modom - iznimka se hvata
    try {
        uredjaji.push_back(new Laptop("Krivi", "turbo"));
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // operator<< prima Device&, pa dereferenciramo pokazivac: *d
    double ukupno = 0.0;
    for (const Device* d : uredjaji) {
        cout << *d << endl;
        ukupno += d->power();
    }
    cout << "Ukupna potrosnja: " << ukupno << " W" << endl;

    // oslobadjanje memorije - virtualni destruktor brise cijeli objekt
    for (Device* d : uredjaji) delete d;
    uredjaji.clear();

    return 0;
}
