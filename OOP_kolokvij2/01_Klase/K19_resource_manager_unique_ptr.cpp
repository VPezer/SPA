// ============================================================
// Zadatak K19 - ResourceManager (RAII, unique_ptr)   (Klase, zadatak 19)
// Tezina: *  (lako)
// Pojmovi: RAII, std::unique_ptr<int[]>, zabranjeno kopiranje (= delete),
//          move konstruktor i move operator=, initializer_list, doseg (scope)
// ------------------------------------------------------------
// Klasa ResourceManager upravlja dinamickim nizom cijelih brojeva preko
// std::unique_ptr<int[]>. Memorija se zauzima u konstruktoru i sama se
// oslobadja kad objekt izadje iz dosega (RAII) - destruktor ne mora
// zvati delete[]. Kopiranje je zabranjeno (unique_ptr ima jednog
// vlasnika), a vlasnistvo se moze prenijeti move semantikom.
// ============================================================
#include <iostream>
#include <memory>
#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <cstddef>

using namespace std;

class ResourceManager {
    unique_ptr<int[]> podaci;   // unique_ptr<int[]> pri unistenju zove delete[], ne delete
    size_t n;

public:
    // Konstruktor: zauzimanje resursa = inicijalizacija objekta (RAII).
    // Svi elementi dobiju pocetnu vrijednost (default 0).
    explicit ResourceManager(size_t velicina, int pocetna = 0)
        : podaci(new int[velicina]), n(velicina) {
        for (size_t i = 0; i < n; ++i) podaci[i] = pocetna;
        cout << "Konstruktor: zauzet niz od " << n << " elemenata" << endl;
    }

    // Konstruktor iz liste vrijednosti: ResourceManager r{3, 1, 4};
    ResourceManager(initializer_list<int> lista)
        : podaci(new int[lista.size()]), n(lista.size()) {
        size_t i = 0;
        for (int v : lista) podaci[i++] = v;
        cout << "Konstruktor: zauzet niz od " << n << " elemenata (iz liste)" << endl;
    }

    // Destruktor: NE zove delete[] - unique_ptr to napravi sam kad se
    // unisti kao clan. Tijelo sluzi samo da u ispisu vidimo TRENUTAK
    // oslobadjanja (izlazak iz dosega).
    ~ResourceManager() {
        if (podaci)
            cout << "Destruktor: unique_ptr oslobadja niz od " << n << " elemenata" << endl;
        else
            cout << "Destruktor: objekt je prazan (premjesten), nema sto osloboditi" << endl;
    }

    // Kopiranje je zabranjeno: dva objekta ne smiju biti vlasnici istog
    // niza (dvostruki delete[]). unique_ptr bi to ionako zabranio, ali
    // = delete daje jasnu poruku prevoditelja ako netko pokusa kopirati.
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // Premjestanje (move): vlasnistvo prelazi na novi objekt, stari ostaje
    // prazan (nullptr, n = 0). Pisemo ga rucno jer bi = default kopirao n,
    // pa bi premjesteni objekt "mislio" da jos ima elemente.
    // noexcept: premjestanje ne moze baciti iznimku (samo se prepisu pokazivaci).
    ResourceManager(ResourceManager&& drugi) noexcept
        : podaci(std::move(drugi.podaci)), n(drugi.n) {
        drugi.n = 0;
    }
    ResourceManager& operator=(ResourceManager&& drugi) noexcept {
        if (this != &drugi) {
            podaci = std::move(drugi.podaci);   // stari niz ovog objekta ovdje se sam oslobadja
            n = drugi.n;
            drugi.n = 0;
        }
        return *this;
    }

    size_t size() const { return n; }

    // Postavljanje elementa uz provjeru granica.
    void set(size_t i, int vrijednost) {
        if (i >= n) throw out_of_range("Indeks izvan granica niza");
        podaci[i] = vrijednost;
    }

    // Prikaz sadrzaja niza; const jer ne mijenja objekt.
    void print() const {
        cout << "[";
        for (size_t i = 0; i < n; ++i) cout << (i ? ", " : "") << podaci[i];
        cout << "]" << endl;
    }
};

int main() {
    cout << "--- blok: objekt zivi samo unutar bloka ---" << endl;
    {
        ResourceManager a(5, 7);   // OBLE zagrade: 5 elemenata, svi 7
        a.set(0, 1);
        a.set(4, 9);
        cout << "a = "; a.print();
    }   // a izlazi iz dosega -> destruktor -> unique_ptr zove delete[]
    cout << "--- blok gotov, memorija je vec oslobodjena ---" << endl;

    cout << "--- initializer_list i move ---" << endl;
    ResourceManager b{3, 1, 4, 1, 5};   // VITICASTE zagrade: lista vrijednosti
    cout << "b = "; b.print();

    // ResourceManager c = b;           // GRESKA prevodjenja: kopiranje je izbrisano
    ResourceManager c = std::move(b);   // vlasnistvo niza prelazi s b na c
    cout << "c = "; c.print();
    cout << "b nakon move: velicina " << b.size() << endl;

    ResourceManager d(2);
    d = std::move(c);   // d-ov stari niz od 2 elementa se oslobadja, d preuzima c-ov niz
    cout << "d = "; d.print();

    cout << "--- iznimka ---" << endl;
    try {
        d.set(10, 1);
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << endl;
    }

    cout << "--- kraj main: d, c, b se unistavaju obrnutim redom ---" << endl;
    return 0;
}
