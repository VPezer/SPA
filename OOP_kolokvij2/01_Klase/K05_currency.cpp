// ============================================================
// Zadatak K05 - Currency   (Klase, zadatak 5)
// Tezina: * (lako)
// Pojmovi: klasa, preopterecenje operatora (clanske funkcije),
//          iznimke (invalid_argument), const metode, friend operator<<
// ------------------------------------------------------------
// Klasa Currency predstavlja novcani iznos u nekoj valuti (npr. 100 EUR).
// Ima konstruktor (iznos, oznaka valute), operatore + i - koji rade
// samo nad istom valutom (inace bacaju iznimku) te metodu convert()
// koja uz zadani tecaj vraca isti iznos izrazen u drugoj valuti.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>

using namespace std;

class Currency {
private:
    double amount;   // iznos
    string code;     // oznaka valute, npr. "EUR", "USD"

    // Pomocna provjera: zbrajati i oduzimati smiju se samo iste valute.
    // Umjesto tihog krivog rezultata bacamo iznimku.
    void provjeriIstuValutu(const Currency& other) const {
        if (code != other.code)
            throw invalid_argument("Razlicite valute: " + code + " i " + other.code);
    }

public:
    // string primamo po const referenci (bez nepotrebnog kopiranja)
    Currency(double amount, const string& code) : amount(amount), code(code) {}

    double getAmount() const { return amount; }
    const string& getCode() const { return code; }

    // Operatori kao const clanske funkcije: lijevi operand je *this,
    // rezultat je novi objekt (operandi se ne mijenjaju).
    Currency operator+(const Currency& other) const {
        provjeriIstuValutu(other);
        return Currency(amount + other.amount, code);
    }

    Currency operator-(const Currency& other) const {
        provjeriIstuValutu(other);
        return Currency(amount - other.amount, code);
    }

    // Konverzija u drugu valutu. tecaj = koliko jedinica nove valute
    // vrijedi 1 jedinica ove valute (npr. 1 EUR = 1.08 USD -> tecaj 1.08).
    // Vraca novi objekt, izvorni ostaje nepromijenjen (zato const).
    Currency convert(const string& novaOznaka, double tecaj) const {
        if (tecaj <= 0)
            throw invalid_argument("Tecaj mora biti pozitivan");
        return Currency(amount * tecaj, novaOznaka);
    }

    // ispis npr. "1500.00 EUR"; friend jer je lijevi operand ostream.
    // fixed/setprecision su "ljepljivi" (ostaju na streamu), pa stanje
    // spremimo i vratimo da ispis ne mijenja format kasnijih double-ova.
    friend ostream& operator<<(ostream& os, const Currency& c) {
        ios::fmtflags stareZastavice = os.flags();
        streamsize staraPreciznost = os.precision();
        os << fixed << setprecision(2) << c.amount << " " << c.code;
        os.flags(stareZastavice);
        os.precision(staraPreciznost);
        return os;
    }
};

int main() {
    Currency placa(1500.0, "EUR");
    Currency bonus(250.50, "EUR");
    Currency dug(100.0, "USD");

    cout << "placa = " << placa << endl;
    cout << "bonus = " << bonus << endl;
    cout << "dug   = " << dug << endl;

    Currency ukupno = placa + bonus;
    cout << "placa + bonus = " << ukupno << endl;
    cout << "placa - bonus = " << placa - bonus << endl;

    // konverzija po tecaju 1 EUR = 1.08 USD
    Currency ukupnoUsd = ukupno.convert("USD", 1.08);
    cout << ukupno << " = " << ukupnoUsd << endl;

    // nakon konverzije obje su u USD pa se smiju zbrojiti
    cout << ukupnoUsd << " + " << dug << " = " << ukupnoUsd + dug << endl;

    // zbrajanje razlicitih valuta -> iznimka
    try {
        Currency krivo = placa + dug;
        cout << krivo << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // neispravan tecaj -> iznimka
    try {
        Currency krivo = placa.convert("USD", -1.0);
        cout << krivo << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // operator<< ne smije promijeniti format cout-a: obican double se
    // i dalje ispisuje kao 1500, a ne 1500.00
    cout << "Iznos place kao broj: " << placa.getAmount() << endl;

    return 0;
}
