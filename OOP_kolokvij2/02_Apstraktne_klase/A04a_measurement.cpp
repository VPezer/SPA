// ============================================================
// Zadatak A04a - Measurement / Temperature / Distance   (Apstraktne klase i interface, zadatak 4a)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, operator<< preko virtualnog print(), konverzija jedinica, unique_ptr, iznimke
// ------------------------------------------------------------
// Apstraktna klasa Measurement cuva vrijednost mjerenja i propisuje
// convertToBaseUnit() i print(). Izvedene klase Temperature (C/F) i
// Distance (m/km) znaju pretvarati izmedju svojih jedinica, a ispis ide
// preko operator<< koji polimorfno zove print().
// ============================================================

#include <iostream>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Apstraktna bazna klasa: zajednicko svim mjerenjima je brojcana vrijednost,
// a sto je "osnovna jedinica" i kako se ispisuje odlucuje izvedena klasa.
class Measurement {
protected:
    double value;   // protected: izvedene klase ga citaju u svojim pretvorbama
public:
    explicit Measurement(double v) : value(v) {}
    virtual ~Measurement() {}   // virtualni destruktor: brisanje preko Measurement*

    virtual double convertToBaseUnit() const = 0;   // vrijednost u osnovnoj jedinici
    virtual void print(ostream& os) const = 0;      // ispis u proizvoljni stream

    double getValue() const { return value; }

    // operator<< ne moze biti virtualan (nije clanska funkcija), pa je friend
    // koji samo delegira na virtualni print() - tako radi za sve izvedene klase.
    friend ostream& operator<<(ostream& os, const Measurement& m) {
        m.print(os);
        return os;
    }
};

// Temperatura u Celzijima ('C') ili Fahrenheitima ('F'); osnovna jedinica je C.
class Temperature : public Measurement {
    char unit;
public:
    Temperature(double v, char u) : Measurement(v), unit(u) {
        if (unit != 'C' && unit != 'F')
            throw invalid_argument("nepoznata jedinica temperature (dozvoljeno: C, F)");
    }

    double convertToBaseUnit() const override {
        // C = (F - 32) * 5 / 9
        return unit == 'C' ? value : (value - 32.0) * 5.0 / 9.0;
    }

    // Konverzije vracaju NOVI objekt u trazenoj jedinici (original se ne mijenja),
    // pa se rezultat moze odmah ispisati s operator<<.
    Temperature toCelsius() const { return Temperature(convertToBaseUnit(), 'C'); }
    Temperature toFahrenheit() const { return Temperature(convertToBaseUnit() * 9.0 / 5.0 + 32.0, 'F'); }

    void print(ostream& os) const override {
        os << "Temperatura: " << value << " " << unit;
    }
};

// Udaljenost u metrima ("m") ili kilometrima ("km"); osnovna jedinica je m.
class Distance : public Measurement {
    string unit;
public:
    Distance(double v, const string& u) : Measurement(v), unit(u) {
        if (unit != "m" && unit != "km")
            throw invalid_argument("nepoznata jedinica udaljenosti (dozvoljeno: m, km)");
    }

    double convertToBaseUnit() const override {
        return unit == "m" ? value : value * 1000.0;
    }

    Distance toMeters() const { return Distance(convertToBaseUnit(), "m"); }
    Distance toKilometers() const { return Distance(convertToBaseUnit() / 1000.0, "km"); }

    void print(ostream& os) const override {
        os << "Udaljenost: " << value << " " << unit;
    }
};

int main() {
    cout << fixed << setprecision(2);

    // 1) Konverzija izmedju jedinica - svaka klasa zna svoje pretvorbe.
    Temperature t1(25.0, 'C');
    Temperature t2(98.6, 'F');
    cout << t1 << "  ->  " << t1.toFahrenheit() << endl;
    cout << t2 << "  ->  " << t2.toCelsius() << endl;

    Distance d1(2.5, "km");
    Distance d2(750.0, "m");
    cout << d1 << "  ->  " << d1.toMeters() << endl;
    cout << d2 << "  ->  " << d2.toKilometers() << endl;

    // 2) Polimorfizam: preko pokazivaca na baznu klasu ispis i osnovna jedinica.
    //    unique_ptr je vlasnik objekta - nema rucnog delete.
    vector<unique_ptr<Measurement>> mjerenja;
    mjerenja.push_back(make_unique<Temperature>(-40.0, 'F'));
    mjerenja.push_back(make_unique<Distance>(0.42, "km"));
    mjerenja.push_back(make_unique<Temperature>(36.6, 'C'));
    mjerenja.push_back(make_unique<Distance>(1500.0, "m"));

    cout << "\nSva mjerenja u osnovnoj jedinici:" << endl;
    for (const auto& m : mjerenja)   // const auto&: unique_ptr se ne kopira
        cout << "  " << *m << "  =>  osnovna jedinica: " << m->convertToBaseUnit() << endl;

    // 3) Neispravna jedinica - konstruktor baca iznimku.
    try {
        Temperature t3(300.0, 'K');
        cout << t3 << endl;
    } catch (const invalid_argument& e) {
        cout << "\nGreska: " << e.what() << endl;
    }
    try {
        Distance d3(5.0, "mi");
        cout << d3 << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;   // unique_ptr-ovi automatski oslobadjaju memoriju
}
