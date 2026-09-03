// ============================================================
// Zadatak A02 - Vehicle / Car / Truck (potrosnja goriva)   (Apstraktne klase i interface, zadatak 2)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualna metoda, polimorfizam, vector pokazivaca, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Vehicle ima cisto virtualne metode fuel_consumption() i
// print(). Iz nje su izvedene klase Car i Truck. U main-u se u vektor
// pokazivaca na Vehicle dodaje nekoliko vozila, ispisu se informacije o
// svakom vozilu te ukupna potrosnja goriva svih vozila.
// ============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

// Apstraktna klasa: ima barem jednu cisto virtualnu metodu (= 0),
// pa se objekt tipa Vehicle ne moze stvoriti - samo objekti izvedenih klasa.
class Vehicle {
    string brand;
public:
    explicit Vehicle(const string& b) : brand(b) {}

    // Virtualni destruktor je OBAVEZAN kad se objekti izvedenih klasa
    // brisu preko pokazivaca na baznu klasu (delete Vehicle*).
    virtual ~Vehicle() {}

    // Cisto virtualne metode - izvedene klase ih MORAJU implementirati.
    virtual double fuel_consumption() const = 0;   // potrosnja u L/100 km
    virtual void print() const = 0;

    const string& getBrand() const { return brand; }
};

// Automobil: potrosnja ovisi o obujmu motora.
class Car : public Vehicle {
    double engineLiters;   // obujam motora u litrama
public:
    Car(const string& b, double engine) : Vehicle(b), engineLiters(engine) {}

    // override: kompajler provjerava da metoda stvarno nadjacava baznu
    double fuel_consumption() const override {
        return 4.0 + 1.5 * engineLiters;   // npr. 1.6 L motor -> 6.4 L/100 km
    }
    void print() const override {
        cout << "Automobil " << getBrand() << ", motor " << engineLiters
             << " L, potrosnja " << fuel_consumption() << " L/100 km" << endl;
    }
};

// Kamion: potrosnja ovisi o teretu koji prevozi.
class Truck : public Vehicle {
    double loadTons;   // teret u tonama
public:
    Truck(const string& b, double load) : Vehicle(b), loadTons(load) {}

    double fuel_consumption() const override {
        return 20.0 + 2.0 * loadTons;   // prazan kamion 20 L/100 km + 2 L po toni
    }
    void print() const override {
        cout << "Kamion " << getBrand() << ", teret " << loadTons
             << " t, potrosnja " << fuel_consumption() << " L/100 km" << endl;
    }
};

int main() {
    cout << fixed << setprecision(1);

    // Vektor pokazivaca na baznu klasu - u njega stanu SVE vrste vozila.
    vector<Vehicle*> vozila;
    vozila.push_back(new Car("Skoda", 1.6));
    vozila.push_back(new Truck("MAN", 12.0));
    vozila.push_back(new Car("BMW", 3.0));
    vozila.push_back(new Truck("Volvo", 24.5));

    // Polimorfizam: preko Vehicle* poziva se print()/fuel_consumption()
    // izvedene klase (virtualne funkcije se razrjesavaju u vrijeme izvodjenja).
    double ukupno = 0.0;
    for (const Vehicle* v : vozila) {
        v->print();
        ukupno += v->fuel_consumption();
    }
    cout << "Ukupna potrosnja goriva svih vozila: " << ukupno << " L/100 km" << endl;

    // Sve sto je stvoreno s new mora se obrisati - zahvaljujuci virtualnom
    // destruktoru poziva se ispravan destruktor izvedene klase.
    for (Vehicle* v : vozila)
        delete v;
    vozila.clear();

    return 0;
}
