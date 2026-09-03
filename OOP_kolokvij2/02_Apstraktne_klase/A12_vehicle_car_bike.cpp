// ============================================================
// Zadatak A12 - Vehicle / Car / Bike (interface)   (Apstraktne klase i interface, zadatak 12)
// Tezina: ** (srednje)
// Pojmovi: interface (cisto apstraktna klasa), cisto virtualne metode, polimorfizam, niz pokazivaca, virtualni destruktor
// ------------------------------------------------------------
// Bazna klasa Vehicle je interface: nema podataka, samo cisto virtualne
// metode getMaxSpeed() i printInfo(). Klase Car i Bike ih implementiraju s
// razlicitim maksimalnim brzinama. U main-u se stvori niz pokazivaca na
// Vehicle s nekoliko automobila i bicikala te se u petlji ispisu podaci.
// ============================================================

#include <iostream>
#include <string>

using namespace std;

// Interface: klasa BEZ clanova-podataka koja ima SAMO cisto virtualne metode.
// Sluzi kao "ugovor" - svaka klasa koja ga implementira mora imati ove metode.
class Vehicle {
public:
    virtual ~Vehicle() {}   // virtualni destruktor - brisanje preko Vehicle*
    virtual double getMaxSpeed() const = 0;   // km/h
    virtual void printInfo() const = 0;
};

// Automobil: maksimalna brzina zadaje se pri stvaranju.
class Car : public Vehicle {
    string brand;
    double maxSpeed;
public:
    Car(const string& b, double speed) : brand(b), maxSpeed(speed) {}

    double getMaxSpeed() const override { return maxSpeed; }
    void printInfo() const override {
        cout << "Automobil " << brand << ", max. brzina " << getMaxSpeed() << " km/h" << endl;
    }
};

// Bicikl: brzina ovisi o vrsti (cestovni je brzi od brdskog).
class Bike : public Vehicle {
    string brand;
    bool roadBike;   // true = cestovni, false = brdski
public:
    Bike(const string& b, bool road) : brand(b), roadBike(road) {}

    double getMaxSpeed() const override { return roadBike ? 45.0 : 30.0; }
    void printInfo() const override {
        cout << (roadBike ? "Cestovni" : "Brdski") << " bicikl " << brand
             << ", max. brzina " << getMaxSpeed() << " km/h" << endl;
    }
};

int main() {
    // Niz pokazivaca na interface Vehicle - u njega stanu i Car i Bike objekti.
    Vehicle* vozila[] = {
        new Car("Golf", 210.0),
        new Bike("Trek", true),
        new Car("Ferrari", 320.0),
        new Bike("Scott", false),
        new Car("Fiat 500", 160.0)
    };
    const int n = sizeof(vozila) / sizeof(vozila[0]);   // broj elemenata niza

    // Polimorfizam: poziv printInfo() preko Vehicle* razrjesava se u vrijeme
    // izvodjenja, pa se za svaki element poziva verzija njegove stvarne klase.
    for (int i = 0; i < n; ++i)
        vozila[i]->printInfo();

    // Sve sto je stvoreno s new treba obrisati (virtualni destruktor osigurava
    // da se pozove destruktor izvedene klase).
    for (int i = 0; i < n; ++i)
        delete vozila[i];

    return 0;
}
