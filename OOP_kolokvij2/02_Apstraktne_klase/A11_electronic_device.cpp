// ============================================================
// Zadatak A11 - ElectronicDevice / Laptop / Smartphone / Tablet   (Apstraktne klase i interface, zadatak 11)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, stanje objekta, privatni atribut u izvedenoj klasi, polimorfizam, vektor pokazivaca
// ------------------------------------------------------------
// Apstraktna klasa ElectronicDevice pamti je li uredjaj ukljucen i deklarira
// metode za ukljucivanje, iskljucivanje te pojacavanje i stisavanje zvuka.
// Laptop, Smartphone i Tablet imaju privatni int volume s razlicitom pocetnom
// vrijednoscu koji se mijenja za 10 dB (u granicama 0-100). U main-u se svi
// uredjaji iz vektora pokazivaca ukljuce, pojacaju i ispise im se glasnoca.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class ElectronicDevice {
    bool ukljucen;   // stanje uredjaja - zajednicko svim uredjajima, pa je u bazi
public:
    ElectronicDevice() : ukljucen(false) {}
    virtual ~ElectronicDevice() {}            // brisanje preko pokazivaca na bazu

    // ukljucivanje/iskljucivanje je isto za sve uredjaje - obicne metode
    void turnOn()  { ukljucen = true; }
    void turnOff() { ukljucen = false; }
    bool isOn() const { return ukljucen; }

    // volume je PRIVATNI atribut izvedenih klasa, pa baza ne moze mijenjati
    // glasnocu - te metode su cisto virtualne i klasa je time apstraktna
    virtual void volumeUp() = 0;
    virtual void volumeDown() = 0;
    virtual int getVolume() const = 0;
    virtual string name() const = 0;

    // ispis je isti za sve: koristi virtualne metode pa ispisuje pravi tip
    void print() const {
        cout << name() << " (" << (isOn() ? "ukljucen" : "iskljucen")
             << "): " << getVolume() << " dB" << endl;
    }
};

// Svaki uredjaj ima vlastiti privatni volume s razlicitom pocetnom vrijednoscu.
// Glasnoca se mijenja samo dok je uredjaj ukljucen i ostaje u granicama 0-100.
class Laptop : public ElectronicDevice {
    int volume;
public:
    Laptop() : volume(50) {}
    void volumeUp() override   { if (isOn() && volume < 100) volume += 10; }
    void volumeDown() override { if (isOn() && volume > 0)   volume -= 10; }
    int getVolume() const override { return volume; }
    string name() const override { return "Laptop"; }
};

class Smartphone : public ElectronicDevice {
    int volume;
public:
    Smartphone() : volume(30) {}
    void volumeUp() override   { if (isOn() && volume < 100) volume += 10; }
    void volumeDown() override { if (isOn() && volume > 0)   volume -= 10; }
    int getVolume() const override { return volume; }
    string name() const override { return "Smartphone"; }
};

class Tablet : public ElectronicDevice {
    int volume;
public:
    Tablet() : volume(40) {}
    void volumeUp() override   { if (isOn() && volume < 100) volume += 10; }
    void volumeDown() override { if (isOn() && volume > 0)   volume -= 10; }
    int getVolume() const override { return volume; }
    string name() const override { return "Tablet"; }
};

int main() {
    vector<ElectronicDevice*> uredjaji;
    uredjaji.push_back(new Laptop());
    uredjaji.push_back(new Smartphone());
    uredjaji.push_back(new Tablet());

    cout << "Pocetno stanje:" << endl;
    for (const ElectronicDevice* d : uredjaji) d->print();

    // ukljucimo sve uredjaje i svakome pojacamo zvuk (+10 dB)
    for (ElectronicDevice* d : uredjaji) {
        d->turnOn();
        d->volumeUp();
    }
    cout << "\nNakon ukljucivanja i pojacavanja:" << endl;
    for (const ElectronicDevice* d : uredjaji) d->print();

    // iskljucen uredjaj ne reagira na tipke za zvuk
    uredjaji[1]->turnOff();
    for (ElectronicDevice* d : uredjaji) d->volumeDown();
    cout << "\nNakon iskljucivanja smartphona i stisavanja svih:" << endl;
    for (const ElectronicDevice* d : uredjaji) d->print();

    // oslobadjanje memorije (virtualni destruktor u bazi)
    for (ElectronicDevice* d : uredjaji) delete d;
    uredjaji.clear();

    return 0;
}
