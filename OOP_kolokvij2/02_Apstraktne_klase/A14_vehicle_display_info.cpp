// ============================================================
// Zadatak A14 - Vehicle / Car / Bike (displayInfo, operator<<)   (Apstraktne klase i interface, zadatak 14)
// Tezina: **  (srednje)
// Pojmovi: interface (cisto apstraktna klasa), cisto virtualna metoda, polimorfizam, vector pokazivaca, friend operator<<
// ------------------------------------------------------------
// Interface Vehicle ima samo cisto virtualnu metodu displayInfo(). Klasa Car
// (brand, model, year) i klasa Bike (type, gearCount) je implementiraju, a za
// obje je preopterecen operator<< za kratki ispis. U main-u se objekti stvaraju
// konstruktorima, spremaju u vector<Vehicle*>, polimorfno se poziva
// displayInfo(), a zatim se svaki objekt ispisuje operatorom <<.
// ============================================================

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Interface: klasa BEZ clanova-podataka, samo cisto virtualna metoda.
class Vehicle {
public:
    virtual ~Vehicle() {}   // virtualni destruktor - obavezan u polimorfnoj baznoj klasi
    virtual void displayInfo() const = 0;
};

class Car : public Vehicle {
    string brand;
    string model;
    int year;
public:
    Car(const string& b, const string& m, int y) : brand(b), model(m), year(y) {}

    // Detaljan ispis - poziva se polimorfno preko Vehicle*.
    void displayInfo() const override {
        cout << "Automobil:" << endl
             << "  marka:  " << brand << endl
             << "  model:  " << model << endl
             << "  godina: " << year << endl;
    }

    // friend: operator<< nije clanica (lijevi operand je ostream), a treba
    // pristup privatnim clanovima; vraca os da se pozivi mogu ulancavati.
    friend ostream& operator<<(ostream& os, const Car& c) {
        return os << "Car[" << c.brand << " " << c.model << ", " << c.year << "]";
    }
};

class Bike : public Vehicle {
    string type;     // npr. "brdski", "gradski"
    int gearCount;   // broj brzina
public:
    Bike(const string& t, int gears) : type(t), gearCount(gears) {}

    void displayInfo() const override {
        cout << "Bicikl:" << endl
             << "  vrsta:  " << type << endl
             << "  brzine: " << gearCount << endl;
    }

    friend ostream& operator<<(ostream& os, const Bike& b) {
        return os << "Bike[" << b.type << ", " << b.gearCount << " brzina]";
    }
};

int main() {
    // Objekti stvoreni konstruktorima s argumentima.
    Car golf("Volkswagen", "Golf", 2018);
    Car tesla("Tesla", "Model 3", 2022);
    Bike trek("brdski", 21);
    Bike gradski("gradski", 7);

    // Polimorfizam: u vektor pokazivaca na Vehicle stanu i Car* i Bike*
    // (upcasting). Spremamo adrese lokalnih objekata, pa nema new/delete -
    // objekti se sami uniste na kraju main-a.
    vector<Vehicle*> vozila = { &golf, &tesla, &trek, &gradski };

    cout << "--- displayInfo() preko Vehicle* ---" << endl;
    for (const Vehicle* v : vozila)
        v->displayInfo();   // poziva se verzija stvarne klase (Car ili Bike)

    // operator<< je definiran za Car i Bike (ne za Vehicle), pa se
    // primjenjuje na konkretne objekte.
    cout << "--- kratki ispis operatorom << ---" << endl;
    cout << golf << endl;
    cout << tesla << endl;
    cout << trek << endl;
    cout << gradski << endl;

    return 0;
}
