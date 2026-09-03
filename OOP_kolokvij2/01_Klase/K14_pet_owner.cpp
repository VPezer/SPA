// ============================================================
// Zadatak K14 - Pet / Dog / Cat / Owner   (Klase, zadatak 14)
// Tezina: **  (srednje)
// Pojmovi: nasljedjivanje, apstraktna klasa (cisto virtualna funkcija),
//          polimorfizam preko Pet*, virtualni destruktor, override,
//          pozivanje konstruktora bazne klase, vector pokazivaca,
//          zadani main bez izmjena
// ------------------------------------------------------------
// Apstraktna klasa Pet (ime, pasmina) s cisto virtualnom funkcijom
// sound(); Dog i Cat je nasljedjuju i svaki zna kako se glasa.
// Owner::add(Pet&) pamti ljubimce, a sounds() za svakog ispisuje
// "Ime:zvuk" - preko zajednickog sucelja Pet, bez provjere vrste.
// ============================================================
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Bazna klasa: ono sto je zajednicko svim ljubimcima.
class Pet {
protected:              // izvedene klase smiju citati ime i pasminu
    string ime;
    string pasmina;

public:
    Pet(const string& ime, const string& pasmina) : ime(ime), pasmina(pasmina) {}

    // Virtualni destruktor: main brise objekte kroz Pet* (delete pet),
    // pa se mora pozvati destruktor STVARNE klase (Dog/Cat), a ne samo Pet.
    virtual ~Pet() = default;

    const string& getIme() const { return ime; }
    const string& getPasmina() const { return pasmina; }

    // Cisto virtualna (= 0): "opceniti ljubimac" ne zna kako se glasa,
    // to zna tek konkretna vrsta. Time Pet postaje apstraktna klasa
    // (ne moze se stvoriti objekt tipa Pet), a Owner poziva sound()
    // kroz Pet* i dobiva verziju iz Dog-a ili Cat-a (polimorfizam).
    virtual string sound() const = 0;
};

class Dog : public Pet {
    string lavez;   // kako ovaj pas laje ("vau", "vau-vau", ...)

public:
    // Zajednicki dio (ime, pasmina) predajemo konstruktoru bazne klase.
    Dog(const string& ime, const string& pasmina, const string& lavez)
        : Pet(ime, pasmina), lavez(lavez) {}

    // override: prevodilac provjerava da stvarno nadjacavamo virtualnu
    // funkciju iz Pet (isti potpis, ukljucivo const).
    string sound() const override { return lavez; }
};

class Cat : public Pet {
    string mijauk;

public:
    Cat(const string& ime, const string& pasmina, const string& mijauk)
        : Pet(ime, pasmina), mijauk(mijauk) {}

    string sound() const override { return mijauk; }
};

class Owner {
    string ime;
    vector<Pet*> ljubimci;   // pokazivaci na bazu: moze pokazivati na Dog ili Cat

public:
    explicit Owner(const string& ime) : ime(ime) {}

    const string& getIme() const { return ime; }

    // Prima referencu na BAZNU klasu pa radi za svaku izvedenu (Dog, Cat).
    // Spremamo adresu, ne kopiju: kopija u vector<Pet> nije ni moguca
    // (Pet je apstraktna), a i "odrezala" bi izvedeni dio (slicing).
    // Owner nije vlasnik memorije - ljubimce stvara i brise main.
    void add(Pet& p) { ljubimci.push_back(&p); }

    // Za svakog ljubimca "Ime:zvuk". Poziv p->sound() je virtualan:
    // za psa se izvrsava Dog::sound, za macku Cat::sound.
    void sounds() const {
        for (const Pet* p : ljubimci)
            cout << p->getIme() << ":" << p->sound() << endl;
    }
};

// NAPOMENA: u zadatku pise "Leas", a ocekivani ispis kaze "Lea:vau-vau".
// main je zadrzan doslovno (ispisuje se "Leas:vau-vau").
int main()
{
vector<Pet*> v = {new Dog("Kira", "Wheaten Terrier", "vau"),
new Cat("Kiki", "House Cat", "mjau"),
new Dog("Leas", "Mixed breed", "vau-vau")};
Owner o1("Mate");
for(auto pet : v) o1.add(*pet);
o1.sounds();
for(auto pet : v) delete pet;
}
