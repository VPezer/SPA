// ============================================================
// Zadatak A01 - Animal / Dog / Cat   (Apstraktne klase i interface, zadatak 1)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualna funkcija, polimorfizam, vektor pokazivaca, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Animal ima cisto virtualne metode sound() i print().
// Iz nje su izvedene klase Dog i Cat. U main-u se puni vektor pokazivaca
// na Animal objektima Dog i Cat te se polimorfno ispisuju zvuk i podaci.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Animal {
protected:                 // izvedene klase smiju pristupati imenu i godinama
    string ime;
    int godine;
public:
    Animal(const string& ime, int godine) : ime(ime), godine(godine) {}

    // virtualni destruktor: kad se objekt brise preko Animal*, mora se
    // pozvati i destruktor izvedene klase (inace bi bilo nedefinirano ponasanje)
    virtual ~Animal() {}

    // cisto virtualne funkcije (= 0) cine klasu APSTRAKTNOM:
    // objekt tipa Animal se ne moze stvoriti, samo objekti izvedenih klasa
    virtual string sound() const = 0;
    virtual void print() const = 0;
};

class Dog : public Animal {
    string pasmina;
public:
    Dog(const string& ime, int godine, const string& pasmina)
        : Animal(ime, godine), pasmina(pasmina) {}

    // override: kompajler provjerava da doista nadjacavamo virtualnu funkciju iz baze
    string sound() const override { return "Vau!"; }
    void print() const override {
        cout << "Pas " << ime << ", " << godine << " god., pasmina: " << pasmina << endl;
    }
};

class Cat : public Animal {
    bool kucna;            // zivi li macka u kuci ili vani
public:
    Cat(const string& ime, int godine, bool kucna)
        : Animal(ime, godine), kucna(kucna) {}

    string sound() const override { return "Mijau!"; }
    void print() const override {
        cout << "Macka " << ime << ", " << godine << " god., "
             << (kucna ? "kucna" : "vanjska") << endl;
    }
};

int main() {
    // Animal a("X", 1);   // GRESKA: apstraktna klasa se ne moze instancirati

    vector<Animal*> zivotinje;
    zivotinje.push_back(new Dog("Rex", 3, "labrador"));
    zivotinje.push_back(new Cat("Tom", 5, true));
    zivotinje.push_back(new Dog("Floki", 1, "haski"));
    zivotinje.push_back(new Cat("Garfield", 7, false));

    // polimorfizam: preko pokazivaca na baznu klasu poziva se
    // metoda STVARNOG tipa objekta (Dog ili Cat) - kasno vezivanje
    for (const Animal* a : zivotinje) {
        cout << "Zvuk: " << a->sound() << endl;
        a->print();
        cout << "-----" << endl;
    }

    // sve sto je stvoreno s new mora se obrisati; zbog virtualnog
    // destruktora brise se cijeli Dog/Cat, a ne samo Animal dio
    for (Animal* a : zivotinje) delete a;
    zivotinje.clear();

    return 0;
}
