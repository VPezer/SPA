// ============================================================
// Zadatak K06 - Osoba / Zaposlenik / Student (visestruko nasljedjivanje)   (Klase, zadatak 6)
// Tezina: **  (srednje)
// Pojmovi: nasljedjivanje, virtualne funkcije + override, virtualni destruktor,
//          virtualno nasljedjivanje (priprema za dijamant), polimorfizam
//          preko reference/pokazivaca na baznu klasu, friend operator<<
// ------------------------------------------------------------
// Bazna klasa Osoba (ime, prezime, oib). Zaposlenik dodaje broj tjednih
// radnih sati, Student tjedni broj sati u nastavi. Obje nasljedjuju Osoba
// VIRTUALNO, da bi klasa koja ce (u zadatku K07) naslijediti oboje imala
// samo jednu Osobu - to je temelj visestrukog (dijamantnog) nasljedjivanja.
// ============================================================
#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

class Osoba {
private:
    string ime;
    string prezime;
    string oib;

public:
    // stringove primamo po const referenci (bez nepotrebnog kopiranja)
    Osoba(const string& ime, const string& prezime, const string& oib)
        : ime(ime), prezime(prezime), oib(oib) {}

    // Virtualni destruktor: objekti izvedenih klasa brisat ce se preko
    // Osoba*, pa se mora pozvati destruktor prave (izvedene) klase.
    virtual ~Osoba() {}

    const string& getIme() const { return ime; }
    const string& getPrezime() const { return prezime; }
    const string& getOib() const { return oib; }

    // Tjedni broj sati obveza. Obicna osoba ih nema (0), izvedene klase
    // nadjacavaju. Virtualna da se preko Osoba& / Osoba* zove prava verzija.
    virtual int tjedniSati() const { return 0; }

    // Ispis je virtualan da bi operator<< (koji ne moze biti virtualan jer
    // nije clanska funkcija) ispisao i podatke izvedene klase.
    virtual void ispis(ostream& os) const {
        os << ime << " " << prezime << " (OIB: " << oib << ")";
    }

    // friend: lijevi operand je ostream, a treba pristup privatnim clanovima
    friend ostream& operator<<(ostream& os, const Osoba& o) {
        o.ispis(os);   // dinamicki se bira Osoba::ispis / Zaposlenik::ispis / ...
        return os;
    }
};

// "virtual public Osoba": Osoba je VIRTUALNA bazna klasa. Klasa koja
// naslijedi i Zaposlenika i Studenta tada sadrzi samo JEDAN primjerak Osobe
// (jedno ime, prezime, oib), a ne dva - bez toga bi npr. getIme() na takvom
// objektu bio visesmislen. Za sam Zaposlenik/Student to nista ne mijenja.
class Zaposlenik : virtual public Osoba {
private:
    int radniSati;   // tjedni broj radnih sati

public:
    Zaposlenik(const string& ime, const string& prezime, const string& oib, int radniSati)
        : Osoba(ime, prezime, oib), radniSati(radniSati) {
        if (radniSati < 0)
            throw invalid_argument("Broj radnih sati ne moze biti negativan");
    }

    int getRadniSati() const { return radniSati; }

    // override: prevoditelj provjerava da doista nadjacavamo virtualnu funkciju baze
    int tjedniSati() const override { return radniSati; }

    void ispis(ostream& os) const override {
        Osoba::ispis(os);                     // zajednicki dio (ime, prezime, oib)
        os << ", radni sati: " << radniSati;  // pa vlastiti podaci
    }
};

class Student : virtual public Osoba {
private:
    int satiNastave;   // tjedni broj sati u nastavi

public:
    Student(const string& ime, const string& prezime, const string& oib, int satiNastave)
        : Osoba(ime, prezime, oib), satiNastave(satiNastave) {
        if (satiNastave < 0)
            throw invalid_argument("Broj sati nastave ne moze biti negativan");
    }

    int getSatiNastave() const { return satiNastave; }

    int tjedniSati() const override { return satiNastave; }

    void ispis(ostream& os) const override {
        Osoba::ispis(os);
        os << ", sati nastave: " << satiNastave;
    }
};

// Prima Osoba po const referenci -> radi za sve izvedene klase (polimorfizam):
// koja ce se verzija tjedniSati() i ispis() pozvati odlucuje se u vrijeme izvodjenja.
void prikazi(const Osoba& o) {
    cout << o << " -> " << o.tjedniSati() << " sati tjedno" << endl;
}

int main() {
    Osoba o("Ana", "Anic", "12345678901");
    Zaposlenik z("Marko", "Markovic", "23456789012", 40);
    Student s("Iva", "Ivic", "34567890123", 22);

    // ista funkcija, razlicito ponasanje - virtualne funkcije preko Osoba&
    prikazi(o);
    prikazi(z);
    prikazi(s);

    // pristup podacima izvedenih klasa preko getter-a
    cout << endl;
    cout << z.getIme() << " " << z.getPrezime() << " radi "
         << z.getRadniSati() << " h tjedno" << endl;
    cout << s.getIme() << " " << s.getPrezime() << " ima "
         << s.getSatiNastave() << " h nastave tjedno" << endl;

    // Polje pokazivaca na baznu klasu: objekti razlicitog tipa na jednom mjestu.
    // Brisanje preko Osoba* je ispravno jer je destruktor virtualan.
    Osoba* osobe[] = { new Zaposlenik("Petar", "Peric", "45678901234", 20),
                       new Student("Lucija", "Lucic", "56789012345", 18),
                       new Osoba("Josip", "Josipovic", "67890123456") };
    cout << endl;
    for (Osoba* p : osobe) {
        cout << *p << " -> " << p->tjedniSati() << " sati tjedno" << endl;
        delete p;
    }

    // negativan broj sati -> iznimka iz konstruktora
    cout << endl;
    try {
        Zaposlenik krivo("Ivo", "Ivic", "78901234567", -5);
        cout << krivo << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
