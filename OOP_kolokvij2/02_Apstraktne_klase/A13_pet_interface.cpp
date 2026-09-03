// ============================================================
// Zadatak A13 - Pet / Dog / Cat (interface)   (Apstraktne klase i interface, zadatak 13)
// Tezina: **  (srednje)
// Pojmovi: interface (sucelje), cisto virtualne funkcije, polimorfizam, niz pokazivaca na baznu klasu, virtualni destruktor
// ------------------------------------------------------------
// Interface Pet sadrzi samo cisto virtualne funkcije makeSound() i printInfo()
// i nema podatkovnih clanova. Klase Dog i Cat implementiraju sucelje i imaju
// vlastite podatke. U main-u niz pokazivaca na Pet sadrzi pse i macke te se
// polimorfno pozivaju njihove funkcije.
// ============================================================
#include <iostream>
#include <string>
using namespace std;

// Interface u C++-u: klasa BEZ podatkovnih clanova u kojoj su sve funkcije
// cisto virtualne. Sluzi samo kao "ugovor" koji izvedene klase moraju ispuniti.
class Pet {
public:
    virtual ~Pet() {}                     // virtualni destruktor: brisanje preko Pet* je sigurno
    virtual void makeSound() const = 0;
    virtual void printInfo() const = 0;
};

class Dog : public Pet {
    string ime;                           // podaci zive u izvedenim klasama, ne u sucelju
    string pasmina;
public:
    Dog(const string& ime, const string& pasmina) : ime(ime), pasmina(pasmina) {}

    void makeSound() const override { cout << "Vau! Vau!" << endl; }
    void printInfo() const override {
        cout << "Pas " << ime << " (pasmina: " << pasmina << ")" << endl;
    }
};

class Cat : public Pet {
    string ime;
    int zivoti;
public:
    Cat(const string& ime, int zivoti) : ime(ime), zivoti(zivoti) {}

    void makeSound() const override { cout << "Mijau!" << endl; }
    void printInfo() const override {
        cout << "Macka " << ime << " (preostalo zivota: " << zivoti << ")" << endl;
    }
};

int main() {
    // niz pokazivaca na sucelje Pet - stvarni objekti su Dog i Cat
    Pet* ljubimci[] = {
        new Dog("Rex", "labrador"),
        new Cat("Tom", 9),
        new Dog("Bela", "pudl"),
        new Cat("Cica", 7)
    };

    // polimorfni poziv: kroz Pet* se za svaki element poziva
    // funkcija STVARNOG tipa (Dog::printInfo, Cat::makeSound, ...)
    for (const Pet* p : ljubimci) {
        p->printInfo();
        p->makeSound();
        cout << "---" << endl;
    }

    // sve sto je stvoreno s new mora se obrisati (virtualni destruktor!)
    for (Pet* p : ljubimci) delete p;

    return 0;
}
