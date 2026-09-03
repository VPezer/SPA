// ============================================================
// Zadatak K16 - Flight / InternationalFlight / DomesticFlight / Airport   (Klase, zadatak 16)
// Tezina: **  (srednje)
// Pojmovi: nasljedjivanje, apstraktna bazna klasa (pure virtual), virtualni
//          destruktor, polimorfizam preko vector<Flight*>, klasa koja
//          posjeduje dinamicke objekte (destruktor + zabranjeno kopiranje)
// ------------------------------------------------------------
// Svaki let ima oznaku, broj putnika, trajanje i terminal; medjunarodni let
// jos i procijenjeno vrijeme (min) da jedan putnik prodje carinu.
// Airport prima letove (preuzima vlasnistvo i brise ih u destruktoru) i
// racuna ukupno vrijeme carinske obrade svih putnika. Zadani main bez izmjena.
// ============================================================
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ---------- bazna klasa ----------
class Flight {
private:
    string code;        // oznaka leta, npr. "DF101"
    int passengers;     // broj putnika
    double duration;    // trajanje leta u satima
    string terminal;

public:
    Flight(const string& code, int passengers, double duration, const string& terminal)
        : code(code), passengers(passengers), duration(duration), terminal(terminal) {}

    // virtualni destruktor: Airport brise letove preko Flight*, pa se mora
    // pozvati destruktor stvarne (izvedene) klase
    virtual ~Flight() {}

    const string& getCode() const { return code; }
    int getPassengers() const { return passengers; }
    double getDuration() const { return duration; }
    const string& getTerminal() const { return terminal; }

    // ukupno vrijeme carinske kontrole za SVE putnike ovog leta (minute);
    // pure virtual: svaki konkretni let mora reci koliko mu treba, a sam
    // "Flight" se ne moze instancirati (let je ili domaci ili medjunarodni)
    virtual int customsProcessingTime() const = 0;
};

// ---------- domaci let ----------
class DomesticFlight : public Flight {
public:
    DomesticFlight(const string& code, int passengers, double duration, const string& terminal)
        : Flight(code, passengers, duration, terminal) {}

    // domaci let nema carinsku kontrolu
    int customsProcessingTime() const override { return 0; }
};

// ---------- medjunarodni let ----------
class InternationalFlight : public Flight {
private:
    int customsMinutesPerPassenger;   // procijenjeno vrijeme po putniku (min)

public:
    InternationalFlight(const string& code, int passengers, double duration,
                        const string& terminal, int customsMinutesPerPassenger)
        : Flight(code, passengers, duration, terminal),
          customsMinutesPerPassenger(customsMinutesPerPassenger) {}

    int getCustomsMinutesPerPassenger() const { return customsMinutesPerPassenger; }

    // svaki putnik prolazi carinu -> putnici * minute po putniku
    int customsProcessingTime() const override {
        return getPassengers() * customsMinutesPerPassenger;
    }
};

// ---------- zracna luka ----------
class Airport {
private:
    string date;
    vector<Flight*> flights;    // Airport je VLASNIK letova (brise ih)

public:
    explicit Airport(const string& date) : date(date) {}

    // pravilo tri: klasa posjeduje sirove pokazivace, pa kopiranje zabranjujemo
    // (plitka kopija bi dovela do dvostrukog delete-a)
    Airport(const Airport&) = delete;
    Airport& operator=(const Airport&) = delete;

    // "Airport class is responsible for deleting the flights"
    ~Airport() {
        for (Flight* f : flights)
            delete f;
    }

    void addFlight(Flight* flight) {
        if (flight != nullptr)
            flights.push_back(flight);
    }

    const string& getDate() const { return date; }

    // zbroj carinske obrade svih letova; virtualni poziv bira pravu verziju
    // (domaci let doprinosi 0, medjunarodni putnici * minute)
    int calculateCustomsProcessingTime() const {
        int total = 0;
        for (const Flight* f : flights)
            total += f->customsProcessingTime();
        return total;
    }
};

int main() {
    vector<Flight*> flights = {
        new DomesticFlight("DF101", 150, 2.5, "A"),
        new InternationalFlight("IF201", 200, 8, "B", 5),
        new InternationalFlight("IF301", 250, 12, "C", 6)
    };
    Airport airport("2024-02-14");
    for (Flight* flight : flights) {
        airport.addFlight(flight);
    }
    cout << "Date " << airport.getDate() << ": "
         << airport.calculateCustomsProcessingTime() << " minutes." << endl;
    // Airport class is responsible for deleting the flights
    return 0;
}
