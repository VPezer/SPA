// ============================================================
// Zadatak A03 - Appliance / WashingMachine / Refrigerator   (Apstraktne klase i interface, zadatak 3)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, polimorfizam, vektor pokazivaca, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Appliance ima cisto virtualne metode powerUsage() i
// print(). Izvedene klase WashingMachine i Refrigerator ih implementiraju
// svaka na svoj nacin. U main-u se puni vektor pokazivaca na Appliance i
// polimorfno se ispisuju podaci i potrosnja svakog uredjaja.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

class Appliance {
protected:                     // izvedene klase smiju citati marku
    string marka;
public:
    Appliance(const string& marka) : marka(marka) {}

    // virtualni destruktor: objekti se brisu preko Appliance*, pa se mora
    // pozvati i destruktor izvedene klase
    virtual ~Appliance() {}

    // cisto virtualne metode (= 0) cine klasu apstraktnom -
    // Appliance se ne moze instancirati, samo izvedene klase
    virtual double powerUsage() const = 0;   // potrosnja u kWh po danu
    virtual void print() const = 0;
};

// Perilica rublja: trosi energiju samo dok radi ciklus pranja
class WashingMachine : public Appliance {
    double kapacitet;          // kg rublja
    double kwhPoCiklusu;       // potrosnja jednog ciklusa pranja
    int ciklusaTjedno;         // koliko puta tjedno se pere
public:
    WashingMachine(const string& marka, double kapacitet, double kwhPoCiklusu, int ciklusaTjedno)
        : Appliance(marka), kapacitet(kapacitet), kwhPoCiklusu(kwhPoCiklusu), ciklusaTjedno(ciklusaTjedno) {}

    // prosjecna dnevna potrosnja = tjedna potrosnja / 7
    double powerUsage() const override { return kwhPoCiklusu * ciklusaTjedno / 7.0; }

    void print() const override {
        cout << "Perilica rublja " << marka << ", " << kapacitet << " kg, "
             << kwhPoCiklusu << " kWh/ciklus, " << ciklusaTjedno << "x tjedno"
             << " -> potrosnja: " << powerUsage() << " kWh/dan" << endl;
    }
};

// Hladnjak: radi neprekidno, pa mu potrosnja ovisi o prosjecnoj snazi
class Refrigerator : public Appliance {
    int volumen;               // litre
    double snagaW;             // prosjecna snaga u vatima
public:
    Refrigerator(const string& marka, int volumen, double snagaW)
        : Appliance(marka), volumen(volumen), snagaW(snagaW) {}

    // W * 24 h / 1000 = kWh po danu
    double powerUsage() const override { return snagaW * 24.0 / 1000.0; }

    void print() const override {
        cout << "Hladnjak " << marka << ", " << volumen << " L, "
             << snagaW << " W prosjecno"
             << " -> potrosnja: " << powerUsage() << " kWh/dan" << endl;
    }
};

int main() {
    // Appliance a("X");   // GRESKA: apstraktna klasa se ne moze instancirati

    // vektor pokazivaca na BAZNU klasu - u njega stanu objekti svih izvedenih klasa
    vector<Appliance*> uredjaji;
    uredjaji.push_back(new WashingMachine("Gorenje", 7.0, 1.2, 4));
    uredjaji.push_back(new Refrigerator("Bosch", 320, 45.0));
    uredjaji.push_back(new WashingMachine("Samsung", 9.0, 0.9, 6));
    uredjaji.push_back(new Refrigerator("LG", 250, 38.0));

    cout << fixed << setprecision(2);

    // polimorfizam: print() se razrjesava u vrijeme izvodjenja prema
    // STVARNOM tipu objekta (kasno vezivanje)
    double ukupno = 0.0;
    for (const Appliance* a : uredjaji) {
        a->print();
        ukupno += a->powerUsage();
    }
    cout << "Ukupna dnevna potrosnja: " << ukupno << " kWh" << endl;

    // sve sto je stvoreno s new mora se obrisati; virtualni destruktor
    // osigurava da se obrise cijeli objekt, a ne samo Appliance dio
    for (Appliance* a : uredjaji) delete a;
    uredjaji.clear();

    return 0;
}
