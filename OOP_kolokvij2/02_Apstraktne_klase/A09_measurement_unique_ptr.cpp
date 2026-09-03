// ============================================================
// Zadatak A09 - Measurement (unique_ptr, sort)   (Apstraktne klase i interface, zadatak 9)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa (sucelje), friend operator<< preko virtualnog print(), unique_ptr, std::sort s lambdom, polimorfizam
// ------------------------------------------------------------
// Measurement je apstraktna baza s convertToBaseUnit() i print(ostream&).
// Temperature (double value, char unit 'C'/'F') vraca vrijednost u C,
// Distance (double value, string unit "m"/"km") vraca duljinu u metrima.
// U main-u se vector<unique_ptr<Measurement>> sortira silazno po
// convertToBaseUnit() i ispise pomocu operator<<.
// ============================================================

#include <algorithm>
#include <iostream>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// Apstraktna baza bez podataka (cisto sucelje): svaka izvedena klasa ima
// svoj value i svoj tip jedinice (char odnosno string), pa ih ne dizemo u bazu.
class Measurement {
public:
    virtual ~Measurement() {}   // virtualni destruktor: unique_ptr<Measurement> brise izvedeni objekt

    virtual double convertToBaseUnit() const = 0;   // vrijednost u osnovnoj jedinici
    virtual void print(ostream& os) const = 0;      // ispis u stream

    // friend jer je lijevi operand ostream, a ne Measurement; poziva virtualni
    // print() pa se za svaki objekt ispisuje njegov stvarni (izvedeni) tip.
    friend ostream& operator<<(ostream& os, const Measurement& m) {
        m.print(os);
        return os;
    }
};

// Temperatura: osnovna jedinica je Celzijev stupanj.
class Temperature : public Measurement {
    double value;
    char unit;   // 'C' ili 'F'
public:
    Temperature(double v, char u) : value(v), unit(u) {
        if (unit != 'C' && unit != 'F')
            throw invalid_argument("jedinica temperature mora biti 'C' ili 'F'");
    }

    double convertToBaseUnit() const override {
        // Napomena iz zadatka: C = (F - 32) * 5 / 9
        return unit == 'C' ? value : (value - 32.0) * 5.0 / 9.0;
    }

    void print(ostream& os) const override {
        os << "Temperatura: " << value << " " << unit
           << " (= " << convertToBaseUnit() << " C)";
    }
};

// Udaljenost: osnovna jedinica je metar.
class Distance : public Measurement {
    double value;
    string unit;   // "m" ili "km"
public:
    // string se prima po vrijednosti (kako pise u zadatku) i premjesta u clan
    Distance(double v, string u) : value(v), unit(std::move(u)) {
        if (unit != "m" && unit != "km")
            throw invalid_argument("jedinica udaljenosti mora biti \"m\" ili \"km\"");
    }

    double convertToBaseUnit() const override {
        return unit == "km" ? value * 1000.0 : value;
    }

    void print(ostream& os) const override {
        os << "Udaljenost: " << value << " " << unit
           << " (= " << convertToBaseUnit() << " m)";
    }
};

int main() {
    cout << fixed << setprecision(2);

    // unique_ptr: vektor je vlasnik objekata, nema rucnog delete.
    vector<unique_ptr<Measurement>> mjerenja;
    mjerenja.push_back(make_unique<Temperature>(25.0, 'C'));
    mjerenja.push_back(make_unique<Distance>(2.5, "km"));
    mjerenja.push_back(make_unique<Temperature>(98.6, 'F'));
    mjerenja.push_back(make_unique<Distance>(120.0, "m"));
    mjerenja.push_back(make_unique<Temperature>(-40.0, 'F'));
    mjerenja.push_back(make_unique<Distance>(0.03, "km"));
    mjerenja.push_back(make_unique<Temperature>(212.0, 'F'));

    cout << "Mjerenja u izvornom redoslijedu:" << endl;
    for (const auto& m : mjerenja)   // const auto&: unique_ptr se ne smije kopirati
        cout << "  " << *m << endl;

    // Silazno po vrijednosti u osnovnoj jedinici. Lambda prima REFERENCE na
    // unique_ptr (kopiranje nije dozvoljeno); std::sort premjesta elemente
    // move-om, sto unique_ptr podrzava.
    sort(mjerenja.begin(), mjerenja.end(),
         [](const unique_ptr<Measurement>& a, const unique_ptr<Measurement>& b) {
             return a->convertToBaseUnit() > b->convertToBaseUnit();   // '>' za silazno
         });

    cout << "\nSortirano silazno po convertToBaseUnit():" << endl;
    for (const auto& m : mjerenja)
        cout << "  " << *m << endl;

    // Neispravna jedinica - konstruktor baca iznimku, objekt se ne stvara.
    try {
        mjerenja.push_back(make_unique<Temperature>(300.0, 'K'));
    } catch (const invalid_argument& e) {
        cout << "\nGreska: " << e.what() << endl;
    }

    return 0;   // unique_ptr-ovi automatski oslobadjaju memoriju
}
