// ============================================================
// Zadatak A06b - Animal / Dog / Cat (ime i glas)   (Apstraktne klase i interface, zadatak 6b)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualna funkcija, polimorfizam, pokazivac na baznu klasu, override
// ------------------------------------------------------------
// Apstraktna klasa Animal ima ime i cisto virtualnu funkciju glas().
// Dog::glas() ispisuje "Vau!", Cat::glas() ispisuje "Mijau!".
// Slobodna funkcija predstavi(const Animal*) prima pokazivac na baznu
// klasu, ispise ime i polimorfno pozove glas().
// ============================================================
#include <iostream>
#include <string>
using namespace std;

class Animal {
    string ime;
public:
    explicit Animal(const string& ime) : ime(ime) {}
    virtual ~Animal() {}                 // virtualni destruktor u polimorfnoj baznoj klasi

    const string& getIme() const { return ime; }

    // cisto virtualna funkcija -> Animal je apstraktna klasa;
    // svaka izvedena klasa MORA je implementirati da bi se mogla instancirati
    virtual void glas() const = 0;
};

class Dog : public Animal {
public:
    explicit Dog(const string& ime) : Animal(ime) {}
    void glas() const override { cout << "Vau!" << endl; }
};

class Cat : public Animal {
public:
    explicit Cat(const string& ime) : Animal(ime) {}
    void glas() const override { cout << "Mijau!" << endl; }
};

// Funkcija prima pokazivac na BAZNU klasu: ista funkcija radi za sve
// izvedene klase, a glas() se odabire tek u izvodjenju (kasno vezivanje)
// prema stvarnom tipu objekta na koji pokazivac pokazuje.
void predstavi(const Animal* a) {
    cout << a->getIme() << " kaze: ";
    a->glas();
}

int main() {
    Dog rex("Rex");
    Cat tom("Tom");
    Dog floki("Floki");

    // Animal a("X");   // GRESKA: apstraktnu klasu nije moguce instancirati

    // pokazivac na Dog/Cat implicitno se pretvara u pokazivac na Animal
    predstavi(&rex);
    predstavi(&tom);

    cout << "--- polje pokazivaca na baznu klasu ---" << endl;
    const Animal* zivotinje[] = { &rex, &tom, &floki };
    for (const Animal* a : zivotinje)
        predstavi(a);

    return 0;
}
