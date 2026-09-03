// ============================================================
// Zadatak K18 - Employee / FullTimeEmployee / PartTimeEmployee   (Klase, zadatak 18)
// Tezina: **  (srednje)
// Pojmovi: nasljedjivanje, apstraktna klasa (cisto virtualna funkcija),
//          polimorfizam preko vector<Employee*>, virtualni destruktor,
//          override, poziv metode bazne klase iz izvedene, iznimke
// ------------------------------------------------------------
// Bazna klasa Employee (ime, ID) zna prikazati podatke i ima virtualnu
// funkciju za izracun place. FullTimeEmployee ima fiksnu mjesecnu placu,
// PartTimeEmployee placu racuna kao radni sati * satnica. U main-u se
// vector<Employee*> puni objektima izvedenih klasa i za svakog se
// polimorfno ispisuju podaci i placa.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

// Bazna klasa: ono sto je zajednicko svim zaposlenicima.
class Employee {
protected:              // izvedene klase smiju citati ime i id
    string ime;
    int id;

public:
    Employee(const string& ime, int id) : ime(ime), id(id) {}

    // Virtualni destruktor: objekte brisemo kroz Employee* (delete e),
    // pa se mora pozvati destruktor STVARNE (izvedene) klase.
    virtual ~Employee() = default;

    // Cisto virtualna: "opceniti zaposlenik" ne zna kako se racuna
    // njegova placa - to zna tek konkretna vrsta. Employee je time
    // apstraktna klasa (ne moze se stvoriti "obican" Employee).
    virtual double calculateSalary() const = 0;

    // Virtualna: bazni dio ispisa je zajednicki, a izvedene klase ga
    // prosiruju svojim podacima (i pozivaju Employee::displayInfo()).
    virtual void displayInfo() const {
        cout << "ID: " << id << ", ime: " << ime;
    }

    const string& getIme() const { return ime; }
    int getId() const { return id; }
};

// Zaposlenik s fiksnom mjesecnom placom.
class FullTimeEmployee : public Employee {
    double fiksnaPlaca;

public:
    // Zajednicki dio (ime, id) predajemo konstruktoru bazne klase.
    FullTimeEmployee(const string& ime, int id, double fiksnaPlaca)
        : Employee(ime, id), fiksnaPlaca(fiksnaPlaca) {
        if (fiksnaPlaca < 0)
            throw invalid_argument("fiksna placa ne moze biti negativna");
    }

    // override: prevodilac provjerava da stvarno nadjacavamo virtualnu
    // funkciju iz Employee (isti potpis, ukljucivo const).
    double calculateSalary() const override { return fiksnaPlaca; }

    void displayInfo() const override {
        cout << "[Stalni]    ";
        Employee::displayInfo();          // zajednicki dio ispisa
        cout << ", fiksna placa: " << fiksnaPlaca << endl;
    }
};

// Honorarni zaposlenik: placa = radni sati * satnica.
class PartTimeEmployee : public Employee {
    double radniSati;
    double satnica;

public:
    PartTimeEmployee(const string& ime, int id, double radniSati, double satnica)
        : Employee(ime, id), radniSati(radniSati), satnica(satnica) {
        if (radniSati < 0 || satnica < 0)
            throw invalid_argument("radni sati i satnica ne mogu biti negativni");
    }

    double calculateSalary() const override { return radniSati * satnica; }

    void displayInfo() const override {
        cout << "[Honorarni] ";
        Employee::displayInfo();
        cout << ", sati: " << radniSati << ", satnica: " << satnica << endl;
    }
};

int main()
{
    cout << fixed << setprecision(2);

    // Vector pokazivaca na BAZNU klasu: u njega stanu objekti svih
    // izvedenih klasa (ne bi bilo moguce s vector<Employee> - Employee
    // je apstraktna, a kopiranje bi "odrezalo" izvedeni dio - slicing).
    vector<Employee*> zaposlenici;
    zaposlenici.push_back(new FullTimeEmployee("Ana Anic", 1, 1500.0));
    zaposlenici.push_back(new PartTimeEmployee("Marko Maric", 2, 80, 12.5));
    zaposlenici.push_back(new FullTimeEmployee("Ivana Ivic", 3, 2100.0));
    zaposlenici.push_back(new PartTimeEmployee("Petar Peric", 4, 40, 15.0));

    // Prolazak kroz vector: pozivi displayInfo() i calculateSalary()
    // su virtualni, pa se za svaki objekt izvrsava verzija iz njegove
    // STVARNE klase, bez ikakve provjere tipa u main-u.
    double ukupno = 0.0;
    for (const Employee* e : zaposlenici) {
        e->displayInfo();
        double placa = e->calculateSalary();
        cout << "            Placa: " << placa << " EUR" << endl;
        ukupno += placa;
    }
    cout << "Ukupni trosak placa: " << ukupno << " EUR" << endl;

    // Rubni slucaj: neispravni podaci -> iznimka iz konstruktora
    try {
        Employee* e = new PartTimeEmployee("Greska", 5, -10, 20.0);
        zaposlenici.push_back(e);
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // Sve sto smo stvorili s new moramo i obrisati (virtualni destruktor
    // osigurava da se brise cijeli izvedeni objekt).
    for (Employee* e : zaposlenici) delete e;
    zaposlenici.clear();

    return 0;
}
