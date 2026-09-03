// ============================================================
// Zadatak A07 - Vehicle / Car (range, refuel, consume)   (Apstraktne klase i interface, zadatak 7)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, override, friend operator<<, iznimke, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Vehicle propisuje metode range(), refuel(double) i
// consume(double). Klasa Car ih implementira pomocu kapaciteta spremnika,
// trenutne kolicine goriva i potrosnje (L/100 km). Neispravne kolicine i
// voznja dulja od dometa bacaju iznimku. operator<< ispisuje stanje auta.
// ============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <algorithm>

using namespace std;

// Apstraktna klasa (interface): samo cisto virtualne metode, bez podataka.
class Vehicle {
public:
    virtual ~Vehicle() {}                     // virtualni destruktor - koristenje preko Vehicle*/Vehicle&
    virtual double range() const = 0;         // domet (km) s trenutnom kolicinom goriva
    virtual void refuel(double liters) = 0;   // natoci zadanu kolicinu goriva (L)
    virtual void consume(double km) = 0;      // prijedji zadani put (km) i potrosi gorivo
};

class Car : public Vehicle {
    string name;
    double capacity;      // kapacitet spremnika (L)
    double fuel;          // trenutno stanje goriva (L)
    double consumption;   // potrosnja (L/100 km)
public:
    Car(const string& n, double cap, double cons, double initialFuel = 0.0)
        : name(n), capacity(cap), fuel(initialFuel), consumption(cons)
    {
        if (cap <= 0 || cons <= 0 || initialFuel < 0 || initialFuel > cap)
            throw invalid_argument("Neispravni podaci o vozilu " + n);
    }

    // Domet: s 'fuel' litara i potrosnjom 'consumption' L na 100 km.
    double range() const override { return fuel / consumption * 100.0; }

    void refuel(double liters) override {
        if (liters < 0)
            throw invalid_argument("Kolicina goriva ne moze biti negativna");
        // Sto ne stane u spremnik ne toci se (pumpa stane kad je spremnik pun).
        fuel = min(capacity, fuel + liters);
    }

    void consume(double km) override {
        if (km < 0)
            throw invalid_argument("Prijedjeni put ne moze biti negativan");
        double potrebno = km / 100.0 * consumption;   // litre potrebne za km
        if (potrebno > fuel)
            throw runtime_error("Nema dovoljno goriva za zadani put");
        fuel -= potrebno;   // stanje se mijenja tek kad znamo da je voznja moguca
    }

    // friend: operator<< nije clan klase (lijevi operand je ostream), a treba
    // pristup privatnim clanovima. Vraca os da se pozivi mogu ulancavati.
    friend ostream& operator<<(ostream& os, const Car& c) {
        os << c.name << ": gorivo " << c.fuel << "/" << c.capacity
           << " L, potrosnja " << c.consumption << " L/100 km, domet "
           << c.range() << " km";
        return os;
    }
};

int main() {
    cout << fixed << setprecision(1);

    Car golf("VW Golf", 50.0, 6.5);   // spremnik 50 L, potrosnja 6.5 L/100 km, prazan
    cout << "Pocetno stanje:        " << golf << endl;

    // Rad preko reference na apstraktnu klasu - koristi se samo sucelje Vehicle,
    // a pozivi se polimorfno razrjesavaju na metode klase Car.
    Vehicle& v = golf;

    v.refuel(30.0);
    cout << "Nakon tocenja 30 L:    " << golf << endl;

    v.consume(200.0);
    cout << "Nakon 200 km voznje:   " << golf << endl;

    v.refuel(40.0);   // stane samo do vrha spremnika
    cout << "Nakon tocenja 40 L:    " << golf << endl;

    // Voznja dulja od dometa - baca iznimku, stanje auta se ne mijenja.
    try {
        v.consume(1000.0);
    } catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }
    cout << "Stanje nepromijenjeno: " << golf << endl;

    // Negativna kolicina goriva.
    try {
        v.refuel(-5.0);
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // Neispravni podaci u konstruktoru (kapacitet 0).
    try {
        Car los("Pokvareni", 0.0, 5.0);
        cout << los << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
