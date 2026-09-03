// ============================================================
// Zadatak A10 - Vehicle / Car / Bicycle / Truck (getMaxSpeed)   (Apstraktne klase i interface, zadatak 10)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, polimorfizam, unique_ptr, vector, override
// ------------------------------------------------------------
// Apstraktna bazna klasa Vehicle deklarira getMaxSpeed() i printInfo().
// Izvedene klase Car, Bicycle i Truck ih implementiraju svaka na svoj nacin.
// U main-u se polimorfno stvori lista razlicitih vozila i za svako se
// ispisu informacije i maksimalna brzina.
// ============================================================

#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>

using namespace std;

// Apstraktna bazna klasa - cuva ono sto je zajednicko svim vozilima (marku),
// a ono sto se razlikuje (brzina, ispis) ostavlja izvedenim klasama.
class Vehicle {
    string brand;
public:
    explicit Vehicle(const string& b) : brand(b) {}
    virtual ~Vehicle() {}   // virtualni destruktor: brisanje preko Vehicle*

    virtual double getMaxSpeed() const = 0;   // km/h
    virtual void printInfo() const = 0;

    const string& getBrand() const { return brand; }
};

// Automobil: maksimalna brzina ovisi o snazi motora.
class Car : public Vehicle {
    int powerKW;
public:
    Car(const string& b, int kw) : Vehicle(b), powerKW(kw) {}

    double getMaxSpeed() const override {
        return 120.0 + 0.6 * powerKW;   // npr. 100 kW -> 180 km/h
    }
    void printInfo() const override {
        cout << "Automobil " << getBrand() << " (" << powerKW << " kW)"
             << " - max. brzina: " << getMaxSpeed() << " km/h" << endl;
    }
};

// Bicikl: brzina ovisi o broju brzina (prijenosa).
class Bicycle : public Vehicle {
    int gears;
public:
    Bicycle(const string& b, int g) : Vehicle(b), gears(g) {}

    double getMaxSpeed() const override {
        return 20.0 + 1.5 * gears;   // npr. 21 brzina -> 51.5 km/h
    }
    void printInfo() const override {
        cout << "Bicikl " << getBrand() << " (" << gears << " brzina)"
             << " - max. brzina: " << getMaxSpeed() << " km/h" << endl;
    }
};

// Kamion: sto je vise tereta, to je manja maksimalna brzina.
class Truck : public Vehicle {
    double loadTons;
public:
    Truck(const string& b, double load) : Vehicle(b), loadTons(load) {}

    double getMaxSpeed() const override {
        double v = 110.0 - 2.0 * loadTons;
        return v < 60.0 ? 60.0 : v;   // ni pun kamion ne ide sporije od 60 km/h
    }
    void printInfo() const override {
        cout << "Kamion " << getBrand() << " (" << loadTons << " t tereta)"
             << " - max. brzina: " << getMaxSpeed() << " km/h" << endl;
    }
};

int main() {
    cout << fixed << setprecision(1);

    // Lista vozila: pametni pokazivaci na baznu klasu - unique_ptr sam
    // poziva delete, pa nema curenja memorije ni rucnog brisanja.
    vector<unique_ptr<Vehicle>> vozila;
    vozila.push_back(make_unique<Car>("Audi", 150));
    vozila.push_back(make_unique<Bicycle>("Trek", 21));
    vozila.push_back(make_unique<Truck>("Scania", 18.0));
    vozila.push_back(make_unique<Car>("Fiat", 55));
    vozila.push_back(make_unique<Truck>("MAN", 30.0));

    // Polimorfizam: isti poziv, razlicito ponasanje ovisno o stvarnom tipu.
    cout << "Popis vozila:" << endl;
    for (const auto& v : vozila)
        v->printInfo();

    // Dodatno: najbrze vozilo u listi (isto preko virtualne getMaxSpeed).
    const Vehicle* najbrze = vozila.front().get();
    for (const auto& v : vozila)
        if (v->getMaxSpeed() > najbrze->getMaxSpeed())
            najbrze = v.get();
    cout << "Najbrze vozilo: " << najbrze->getBrand()
         << " (" << najbrze->getMaxSpeed() << " km/h)" << endl;

    return 0;   // unique_ptr-ovi automatski brisu vozila
}
