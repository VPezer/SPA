// ============================================================
// Zadatak K20 - ArrayManager (RAII, int*)   (Klase, zadatak 20)
// Tezina: **  (srednje)
// Pojmovi: RAII, new[]/delete[], pravilo tri (destruktor, kopirajuci
//          konstruktor, operator=), duboka kopija, samododjela, doseg (scope)
// ------------------------------------------------------------
// Klasa ArrayManager sama zauzima (new[]) i oslobadja (delete[]) niz
// cijelih brojeva: konstruktor zauzima, destruktor oslobadja, pa
// korisnik nikad ne zove delete[]. Jer klasa drzi sirovi pokazivac,
// mora imati i kopirajuci konstruktor i operator= koji rade DUBOKU
// kopiju (pravilo tri). fill() puni niz vrijednoscu, print() ispisuje.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <cstddef>

using namespace std;

class ArrayManager {
    int* podaci;   // sirovi pokazivac -> klasa je VLASNIK memorije
    size_t n;

public:
    // Konstruktor: zauzimanje resursa (RAII). Niz se odmah puni pocetnom
    // vrijednoscu da nikad ne sadrzi smece.
    explicit ArrayManager(size_t velicina, int pocetna = 0)
        : podaci(new int[velicina]), n(velicina) {
        fill(pocetna);
        cout << "Konstruktor: zauzet niz od " << n << " elemenata" << endl;
    }

    // Destruktor: oslobadjanje resursa. Poziva se automatski kad objekt
    // izadje iz dosega - nema curenja memorije cak i ako korisnik zaboravi.
    ~ArrayManager() {
        cout << "Destruktor: delete[] niza od " << n << " elemenata" << endl;
        delete[] podaci;   // delete[] jer je zauzeto s new[]
    }

    // PRAVILO TRI: cim imamo destruktor s delete[], trebamo i vlastito
    // kopiranje. Defaultna kopija bi kopirala samo POKAZIVAC -> dva
    // objekta dijele isti niz -> dvostruki delete[] i rusenje programa.
    ArrayManager(const ArrayManager& drugi)
        : podaci(new int[drugi.n]), n(drugi.n) {
        for (size_t i = 0; i < n; ++i) podaci[i] = drugi.podaci[i];
        cout << "Kopirajuci konstruktor: duboka kopija " << n << " elemenata" << endl;
    }

    ArrayManager& operator=(const ArrayManager& drugi) {
        if (this != &drugi) {              // zastita od samododjele (a = a)
            int* novi = new int[drugi.n];  // PRVO zauzmi novo (ako new baci iznimku, stari niz je netaknut)
            for (size_t i = 0; i < drugi.n; ++i) novi[i] = drugi.podaci[i];
            delete[] podaci;               // PA oslobodi staro
            podaci = novi;
            n = drugi.n;
            cout << "operator=: duboka kopija " << n << " elemenata" << endl;
        }
        return *this;   // omogucuje ulancavanje a = b = c
    }

    size_t size() const { return n; }

    // Popunjavanje cijelog niza jednom vrijednoscu.
    void fill(int vrijednost) {
        for (size_t i = 0; i < n; ++i) podaci[i] = vrijednost;
    }

    // Postavljanje jednog elementa uz provjeru granica.
    void set(size_t i, int vrijednost) {
        if (i >= n) throw out_of_range("Indeks izvan granica niza");
        podaci[i] = vrijednost;
    }

    // Ispis niza; const jer ne mijenja objekt.
    void print() const {
        cout << "[";
        for (size_t i = 0; i < n; ++i) cout << (i ? ", " : "") << podaci[i];
        cout << "]" << endl;
    }
};

int main() {
    cout << "--- blok: objekt zivi samo unutar bloka ---" << endl;
    {
        ArrayManager a(5);
        a.fill(7);
        cout << "a nakon fill(7): "; a.print();
        a.set(2, 42);
        cout << "a nakon set(2, 42): "; a.print();
    }   // a izlazi iz dosega -> destruktor -> delete[] (bez rucnog poziva)
    cout << "--- blok gotov, memorija je vec oslobodjena ---" << endl;

    cout << "--- kopiranje (pravilo tri) ---" << endl;
    ArrayManager b(3, 1);
    ArrayManager c = b;   // kopirajuci konstruktor - duboka kopija
    c.fill(9);            // mijenja samo c, b ostaje netaknut
    cout << "b = "; b.print();
    cout << "c = "; c.print();

    ArrayManager d(2);
    d = b;                // operator= - d-ov stari niz se oslobadja, d dobiva kopiju b
    d.set(0, 100);        // mijenja samo d
    cout << "b = "; b.print();
    cout << "d = "; d.print();

    cout << "--- iznimka ---" << endl;
    try {
        d.set(5, 1);
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << endl;
    }

    cout << "--- kraj main: d, c, b se unistavaju obrnutim redom ---" << endl;
    return 0;
}
