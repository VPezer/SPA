// ============================================================
// Zadatak K09 - StatisticsInt   (Klase, zadatak 9)
// Tezina: **  (srednje)
// Pojmovi: klasa, const metode, iznimke (logic_error), std::vector,
//          std::min_element / std::max_element, std::accumulate, std::sort,
//          medijan (paran/neparan broj elemenata), citanje iz datoteke (ifstream)
// ------------------------------------------------------------
// Klasa StatisticsInt prima std::vector<int> i racuna min, max, aritmeticku
// sredinu (mean) i medijan. Ako je skup prazan, sve metode bacaju
// std::logic_error. U main-u se brojevi ucitavaju iz datoteke brojevi.txt,
// ispisuju se statistike, a zatim se demonstrira i prazan skup.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // min_element, max_element, sort
#include <numeric>     // accumulate
#include <stdexcept>   // logic_error

using namespace std;

class StatisticsInt {
private:
    vector<int> podaci;

    // Zajednicka provjera koju svaka metoda poziva prije racunanja.
    // Prazan skup nema min/max/mean/median -> logicka greska, ne greska unosa.
    void provjeriPrazan() const {
        if (podaci.empty())
            throw logic_error("Skup podataka je prazan");
    }

public:
    // explicit: sprjecava tihu pretvorbu vector<int> -> StatisticsInt.
    // Vektor primamo po const referenci (bez nepotrebnog kopiranja) i
    // spremamo vlastitu kopiju, pa objekt ne ovisi o originalnom vektoru.
    explicit StatisticsInt(const vector<int>& v) : podaci(v) {}

    // Sve metode su const: samo citaju podatke, ne mijenjaju objekt.
    int min() const {
        provjeriPrazan();
        return *min_element(podaci.begin(), podaci.end());   // iterator -> vrijednost
    }

    int max() const {
        provjeriPrazan();
        return *max_element(podaci.begin(), podaci.end());
    }

    double mean() const {
        provjeriPrazan();
        // Pocetna vrijednost 0.0 (a ne 0!) -> zbroj se racuna u double,
        // pa nema cjelobrojnog dijeljenja ni preljeva int-a.
        const double zbroj = accumulate(podaci.begin(), podaci.end(), 0.0);
        return zbroj / static_cast<double>(podaci.size());
    }

    double median() const {
        provjeriPrazan();
        // sort mijenja redoslijed, a metoda je const -> sortiramo kopiju
        vector<int> kopija = podaci;
        sort(kopija.begin(), kopija.end());
        const size_t n = kopija.size();
        if (n % 2 == 1)
            return kopija[n / 2];                          // neparan broj: srednji element
        // Paran broj: prosjek dva srednja. Prvi element pretvaramo u double PRIJE
        // zbrajanja, inace se dva int-a zbroje kao int i mogu prelijati.
        return (static_cast<double>(kopija[n / 2 - 1]) + kopija[n / 2]) / 2.0;
    }
};

int main() {
    // Ucitavanje brojeva iz datoteke u vector<int>
    const string imeDatoteke = "brojevi.txt";
    ifstream ulaz(imeDatoteke);
    if (!ulaz) {
        cerr << "Ne mogu otvoriti datoteku " << imeDatoteke << endl;
        return 1;
    }

    vector<int> brojevi;
    int x;
    while (ulaz >> x)          // cita dok ima brojeva (staje na kraju datoteke)
        brojevi.push_back(x);

    cout << "Ucitano " << brojevi.size() << " brojeva:";
    for (int b : brojevi) cout << ' ' << b;
    cout << endl;

    // Statistike ucitanog skupa (try za slucaj da je datoteka prazna).
    // Rezultate prvo spremamo u varijable, a tek onda ispisujemo: kod
    // cout << "min = " << s.min() tekst "min = " bi se ispisao PRIJE nego
    // metoda stigne baciti iznimku, pa bi ispis bio pokvaren.
    try {
        StatisticsInt s(brojevi);
        const int    najmanji = s.min();
        const int    najveci  = s.max();
        const double sredina  = s.mean();
        const double medijan  = s.median();
        cout << "min    = " << najmanji << endl;   // 3
        cout << "max    = " << najveci  << endl;   // 21
        cout << "mean   = " << sredina  << endl;   // 9.6
        cout << "median = " << medijan  << endl;   // 8.5
    } catch (const logic_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // Prazan skup: svaka od metoda mora baciti logic_error.
    // Rezultat prvo spremamo u varijablu, a tek onda ispisujemo, da se
    // "min = " ne ispise prije nego metoda baci iznimku.
    cout << "\nPrazan skup:" << endl;
    vector<int> prazniVektor;
    StatisticsInt prazan(prazniVektor);
    try {
        const int m = prazan.min();
        cout << "min = " << m << endl;
    } catch (const logic_error& e) {
        cout << "min():    greska - " << e.what() << endl;
    }
    try {
        const int m = prazan.max();
        cout << "max = " << m << endl;
    } catch (const logic_error& e) {
        cout << "max():    greska - " << e.what() << endl;
    }
    try {
        const double m = prazan.mean();
        cout << "mean = " << m << endl;
    } catch (const logic_error& e) {
        cout << "mean():   greska - " << e.what() << endl;
    }
    try {
        const double m = prazan.median();
        cout << "median = " << m << endl;
    } catch (const logic_error& e) {
        cout << "median(): greska - " << e.what() << endl;
    }

    return 0;
}
