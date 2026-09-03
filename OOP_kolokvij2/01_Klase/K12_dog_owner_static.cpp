// ============================================================
// Zadatak K12 - Dog i Owner (staticka varijabla)   (Klase, zadatak 12)
// Tezina: *  (lako)
// Pojmovi: staticki clan klase, definicija statickog clana izvan klase,
//          defaultni argument konstruktora, referenca kao parametar,
//          vector pokazivaca (bez vlasnistva), zadani main bez izmjena
// ------------------------------------------------------------
// Klase Dog (ime, pasmina, godine) i Owner (ime + popis pasa). Zvuk
// "vau-vau" zajednicki je svim psima pa je staticki clan klase Dog
// (jedna kopija za cijelu klasu, a ne po objektu). Owner::add prima
// psa po referenci, a barking() ispisuje "Ime:vau-vau" za svakog psa.
// ============================================================
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Dog {
    string ime;
    string pasmina;
    int godine;

public:
    // static: svojstvo KLASE, a ne pojedinog objekta - svi psi dijele
    // jednu te istu vrijednost, pa se ne sprema u svaki objekt posebno.
    // const: zvuk se ne mijenja.
    static const string zvuk;

    // Defaultni argument za godine: main poziva konstruktor i s 2 i s 3
    // argumenta (Dog("Kira", "Wheaten Terrier") i Dog("Remi", ..., 14)).
    // 0 znaci "nepoznato".
    Dog(const string& ime, const string& pasmina, int godine = 0)
        : ime(ime), pasmina(pasmina), godine(godine) {}

    const string& getIme() const { return ime; }
    const string& getPasmina() const { return pasmina; }
    int getGodine() const { return godine; }

    // Pas laje: "Ime:vau-vau". const jer ne mijenja psa.
    // Staticki clan smije se koristiti i u obicnoj (nestatickoj) metodi.
    void bark() const { cout << ime << ":" << zvuk << endl; }
};

// Definicija statickog clana - tocno jednom, izvan klase (u .cpp datoteci).
// Sama deklaracija u klasi ne zauzima memoriju.
const string Dog::zvuk = "vau-vau";

class Owner {
    string ime;
    vector<Dog*> psi;   // pokazivaci na pse; Owner NIJE vlasnik memorije

public:
    explicit Owner(const string& ime) : ime(ime) {}

    const string& getIme() const { return ime; }

    // Prima psa po referenci (main zove o1.add(*dog)) i pamti njegovu
    // adresu. Ne kopiramo psa i ne brisemo ga - pse je stvorio i brise
    // main (for(auto dog : v) delete dog;), pa je Owner samo "korisnik".
    // Zato klasa nema destruktor s delete niti treba pravilo tri:
    // kopija vlasnika smije dijeliti iste pokazivace.
    void add(Dog& d) { psi.push_back(&d); }

    // Svi psi vlasnika laju, redom kojim su dodani.
    void barking() const {
        for (const Dog* d : psi) d->bark();
    }
};

int main()
{
vector<Dog*> v = {new Dog("Kira", "Wheaten Terrier"),
new Dog("Remi", "Russian Terrier", 14),
new Dog("Lea", "Mixed breed", 13)};
Owner o1("Mate");
for(auto dog : v) o1.add(*dog);
o1.barking();
for(auto dog : v) delete dog;
}
