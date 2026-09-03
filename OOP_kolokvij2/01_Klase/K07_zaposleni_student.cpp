// ============================================================
// Zadatak K07 - ZaposleniStudent (ukupni sati, vektor pokazivaca na baznu klasu)   (Klase, zadatak 7)
// Tezina: ***  (tesko)
// Pojmovi: visestruko nasljedjivanje, dijamantno (virtualno) nasljedjivanje,
//          konstruktor virtualne bazne klase, obavezno nadjacavanje kod
//          visesmislenosti, vector<Osoba*> + polimorfizam, virtualni destruktor
// ------------------------------------------------------------
// Na hijerarhiju Osoba <- Zaposlenik, Osoba <- Student (zadatak K06) dodaje
// se klasa ZaposleniStudent koja nasljedjuje OBJE i ima funkciju koja racuna
// koliko ukupno sati tjedno provodi na poslu i fakultetu. U main-u je
// vector<Osoba*> s osobama razlicitog tipa; sati se ispisuju preko
// virtualne funkcije, a svi objekti se na kraju brisu.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

// ---------- bazna klasa (ista kao u K06) ----------
class Osoba {
private:
    string ime;
    string prezime;
    string oib;

public:
    Osoba(const string& ime, const string& prezime, const string& oib)
        : ime(ime), prezime(prezime), oib(oib) {}

    // virtualni destruktor: brisemo preko Osoba*, pa se mora pozvati destruktor izvedene klase
    virtual ~Osoba() {}

    const string& getIme() const { return ime; }
    const string& getPrezime() const { return prezime; }
    const string& getOib() const { return oib; }

    // tjedni broj sati obveza; obicna osoba ih nema, izvedene klase nadjacavaju
    virtual int tjedniSati() const { return 0; }

    // virtualni ispis da operator<< (nije clan, ne moze biti virtualan) ispise i izvedene klase
    virtual void ispis(ostream& os) const {
        os << ime << " " << prezime << " (OIB: " << oib << ")";
    }

    friend ostream& operator<<(ostream& os, const Osoba& o) {
        o.ispis(os);
        return os;
    }
};

// ---------- dijamant ----------
//              Osoba
//             /     \     (obje grane: virtual public Osoba)
//     Zaposlenik   Student
//             \     /
//         ZaposleniStudent
//
// "virtual public Osoba" u OBJE srednje klase: ZaposleniStudent tada sadrzi
// samo JEDNU Osobu (jedno ime, prezime, oib). Bez virtual bi imao dvije,
// pa bi zs.getIme() ili pretvorba ZaposleniStudent* -> Osoba* bila visesmislena.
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

    int tjedniSati() const override { return radniSati; }

    void ispis(ostream& os) const override {
        Osoba::ispis(os);
        os << ", radni sati: " << radniSati;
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

// Visestruko nasljedjivanje: osoba koja je i zaposlenik i student.
class ZaposleniStudent : public Zaposlenik, public Student {
public:
    // Virtualnu baznu klasu konstruira NAJIZVEDENIJA klasa - zato ovdje sami
    // zovemo Osoba(...). Pozivi Osoba(...) unutar konstruktora Zaposlenika i
    // Studenta se u tom slucaju ignoriraju (inace bi se Osoba gradila dvaput).
    ZaposleniStudent(const string& ime, const string& prezime, const string& oib,
                     int radniSati, int satiNastave)
        : Osoba(ime, prezime, oib),
          Zaposlenik(ime, prezime, oib, radniSati),
          Student(ime, prezime, oib, satiNastave) {}

    // Trazena funkcija: ukupno sati tjedno na poslu i na fakultetu
    int ukupniSati() const { return getRadniSati() + getSatiNastave(); }

    // Override je OBAVEZAN: i Zaposlenik i Student nadjacavaju tjedniSati(),
    // pa bi klasa bez vlastite verzije imala dva "konacna" nadjacavanja
    // -> greska prevodenja. Preko Osoba* se tako dobiju ukupni sati.
    int tjedniSati() const override { return ukupniSati(); }

    // Isti razlog za ispis(). Zovemo Osoba::ispis samo JEDNOM (a ne
    // Zaposlenik::ispis + Student::ispis, jer bi se ime ispisalo dvaput).
    void ispis(ostream& os) const override {
        Osoba::ispis(os);
        os << ", radni sati: " << getRadniSati()
           << ", sati nastave: " << getSatiNastave();
    }
};

int main() {
    // Vektor pokazivaca na BAZNU klasu: u njega stanu objekti svih izvedenih
    // klasa. Pretvorba ZaposleniStudent* -> Osoba* je jednoznacna samo zato
    // sto je Osoba virtualna baza (postoji jedna Osoba u objektu).
    vector<Osoba*> osobe;
    osobe.push_back(new Osoba("Ana", "Anic", "12345678901"));
    osobe.push_back(new Zaposlenik("Marko", "Markovic", "23456789012", 40));
    osobe.push_back(new Student("Iva", "Ivic", "34567890123", 22));
    osobe.push_back(new ZaposleniStudent("Petar", "Peric", "45678901234", 20, 18));
    osobe.push_back(new ZaposleniStudent("Lucija", "Lucic", "56789012345", 8, 25));

    // Preko Osoba* se zove prava (virtualna) verzija ispis() i tjedniSati():
    // za ZaposleniStudenta to su ukupni sati (posao + fakultet).
    cout << "Tjedni sati:" << endl;
    for (const Osoba* p : osobe)
        cout << "  " << *p << " -> " << p->tjedniSati() << " sati tjedno" << endl;

    // Izravno preko objekta: dostupne su funkcije OBIJU baznih klasa,
    // a getOib() nije visesmislen jer je Osoba samo jedna.
    ZaposleniStudent zs("Josip", "Josipovic", "67890123456", 30, 12);
    cout << endl << zs.getIme() << " " << zs.getPrezime() << " (OIB " << zs.getOib() << "): "
         << "posao " << zs.getRadniSati() << " h + fakultet " << zs.getSatiNastave()
         << " h = ukupno " << zs.ukupniSati() << " h tjedno" << endl;

    // negativan broj sati -> iznimka iz konstruktora bazne klase
    cout << endl;
    try {
        ZaposleniStudent krivo("Ivo", "Ivic", "78901234567", 10, -3);
        cout << krivo << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // sve sto smo stvorili s new brisemo; delete preko Osoba* je ispravan
    // jer je destruktor virtualan
    for (Osoba* p : osobe)
        delete p;
    osobe.clear();

    return 0;
}
