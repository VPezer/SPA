// ============================================================
// Zadatak A06a - Employee / Engineer / Manager (for_each)   (Apstraktne klase i interface, zadatak 6a)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualna metoda, upcasting, std::for_each, lambda s capture, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Employee ima cisto virtualnu metodu getSalary() i metodu
// print(). Engineer ima fiksnu placu, Manager na osnovnu placu dobiva bonus u
// postocima. U main-u se zaposlenici spremaju u vector<Employee*> (upcasting)
// i pomocu std::for_each i lambde ispisuju oni s placom vecom od zadanog iznosa.
// ============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Apstraktna klasa: ima cisto virtualnu metodu getSalary(), pa se objekt
// tipa Employee ne moze stvoriti - samo objekti izvedenih klasa.
class Employee {
protected:
    string name;
    double baseSalary;   // osnovna placa
public:
    Employee(const string& n, double base) : name(n), baseSalary(base) {}

    // Virtualni destruktor - objekti se brisu preko pokazivaca Employee*.
    virtual ~Employee() {}

    // Cisto virtualna: svaka izvedena klasa racuna placu na svoj nacin.
    virtual double getSalary() const = 0;

    // Virtualna s gotovom implementacijom: poziva getSalary() koja se
    // razrjesava u vrijeme izvodjenja, pa uvijek ispisuje ispravnu placu.
    virtual void print() const {
        cout << name << ", placa: " << getSalary() << " EUR" << endl;
    }
};

// Inzenjer: placa je fiksna (jednaka osnovnoj).
class Engineer : public Employee {
public:
    Engineer(const string& n, double salary) : Employee(n, salary) {}

    double getSalary() const override { return baseSalary; }

    void print() const override {
        cout << "Inzenjer ";
        Employee::print();   // zajednicki dio ispisa iz bazne klase
    }
};

// Menadzer: osnovna placa + bonus zadan u postocima.
class Manager : public Employee {
    double bonusPercent;
public:
    Manager(const string& n, double base, double bonus)
        : Employee(n, base), bonusPercent(bonus) {}

    double getSalary() const override {
        return baseSalary * (1.0 + bonusPercent / 100.0);
    }

    void print() const override {
        cout << "Menadzer ";
        Employee::print();
        cout << "   (osnovica " << baseSalary << " EUR + bonus "
             << bonusPercent << " %)" << endl;
    }
};

int main() {
    cout << fixed << setprecision(2);

    // Upcasting: pokazivac na izvedenu klasu (Engineer*, Manager*) implicitno
    // se pretvara u pokazivac na baznu klasu (Employee*).
    vector<Employee*> zaposlenici;
    zaposlenici.push_back(new Engineer("Ana Anic", 2500.0));
    zaposlenici.push_back(new Manager("Marko Markic", 3000.0, 20.0));   // 3600.00
    zaposlenici.push_back(new Engineer("Ivan Ivic", 3200.0));
    zaposlenici.push_back(new Manager("Petra Peric", 2400.0, 10.0));    // 2640.00
    zaposlenici.push_back(new Engineer("Luka Lukic", 3000.0));           // tocno na granici

    cout << "Svi zaposlenici:" << endl;
    for_each(zaposlenici.begin(), zaposlenici.end(),
             [](const Employee* e) { e->print(); });

    const double granica = 3000.0;
    cout << "\nZaposlenici s placom vecom od " << granica << " EUR:" << endl;
    // Lambda hvata granicu po vrijednosti [granica]; poziv getSalary() preko
    // Employee* je polimorfan - za Managera se uracunava i bonus.
    for_each(zaposlenici.begin(), zaposlenici.end(),
             [granica](const Employee* e) {
                 if (e->getSalary() > granica)   // strogo vece: 3000.00 se ne ispisuje
                     e->print();
             });

    // Sve sto je stvoreno s new treba obrisati (virtualni destruktor
    // osigurava poziv destruktora izvedene klase).
    for (Employee* e : zaposlenici)
        delete e;

    return 0;
}
