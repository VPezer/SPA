// ============================================================
// Zadatak T06b - SafeArray<T, N>   (Template, zadatak 6b)
// Tezina: **  (srednje)
// Pojmovi: template klasa s non-type parametrom (std::size_t N),
//          iznimke (std::out_of_range), operator[] s const i non-const
//          verzijom, begin()/end() za range-based for, static_assert
// ------------------------------------------------------------
// Template klasa SafeArray<T, N> je polje FIKSNE duljine N (N je
// parametar predloska, poznat u vrijeme prevodjenja). Nudi size(),
// at() koji provjerava granice i baca std::out_of_range, operator[]
// bez provjere, begin()/end() da radi range-based for petlja te
// fill(value) koji vraca NOVO polje popunjeno zadanom vrijednoscu.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <string>
#include <cstddef>
#include <algorithm>

using namespace std;

// N je "non-type" parametar predloska: SafeArray<int, 5> i
// SafeArray<int, 10> su DVA razlicita tipa, a velicina se zna vec pri
// prevodjenju pa polje moze biti obicno C-polje (bez new/delete).
template <typename T, size_t N>
class SafeArray {
private:
    T data[N]{};   // {} -> svi elementi inicijalizirani na T() (npr. 0)

public:
    // polje duljine 0 nema smisla (T data[0] nije dopusteno)
    static_assert(N > 0, "SafeArray mora imati barem jedan element");

    // velicina je konstanta predloska - ne treba je pamtiti u clanu
    size_t size() const { return N; }

    // Pristup S provjerom granica: indeks izvan [0, N) -> iznimka.
    // Vraca referencu da se moze i citati i pisati: a.at(2) = 7;
    T& at(size_t i) {
        if (i >= N)
            throw out_of_range("SafeArray::at: indeks " + to_string(i) +
                               " izvan granica [0, " + to_string(N) + ")");
        return data[i];
    }
    // const verzija - da at() radi i nad const objektom (samo citanje)
    const T& at(size_t i) const {
        if (i >= N)
            throw out_of_range("SafeArray::at: indeks " + to_string(i) +
                               " izvan granica [0, " + to_string(N) + ")");
        return data[i];
    }

    // Pristup BEZ provjere (brzi, kao kod obicnog polja) - odgovornost
    // je na pozivatelju. Obje verzije (const i non-const) su potrebne.
    T& operator[](size_t i) { return data[i]; }
    const T& operator[](size_t i) const { return data[i]; }

    // Za range-based for kompajler trazi begin() i end(); obicni
    // pokazivaci T* su sasvim dobri iteratori nad C-poljem.
    // end() pokazuje na element IZA zadnjeg (data + N), ne na zadnji!
    T* begin() { return data; }
    T* end() { return data + N; }
    const T* begin() const { return data; }
    const T* end() const { return data + N; }

    // Vraca NOVO polje iste velicine popunjeno vrijednoscu value;
    // ovaj objekt (this) se NE mijenja - zato je metoda const.
    // (Tako pise u zadatku; std::array::fill za usporedbu mijenja
    // samo sebe i vraca void.)
    SafeArray fill(const T& value) const {
        SafeArray rezultat;
        std::fill(rezultat.begin(), rezultat.end(), value);
        return rezultat;   // kopira se po vrijednosti (nema dinamicke memorije)
    }

    // Ispis u obliku [1, 2, 3] - friend jer je lijevi operand ostream.
    friend ostream& operator<<(ostream& os, const SafeArray& a) {
        os << "[";
        for (size_t i = 0; i < N; ++i) {
            if (i > 0) os << ", ";
            os << a.data[i];
        }
        return os << "]";
    }
};

int main() {
    SafeArray<int, 5> a;
    cout << "size() = " << a.size() << endl;
    cout << "Prazno polje: " << a << endl;

    // operator[] bez provjere - pisanje
    for (size_t i = 0; i < a.size(); ++i)
        a[i] = static_cast<int>(i * i);
    cout << "Nakon a[i] = i*i: " << a << endl;

    // at() s provjerom - pisanje i citanje
    a.at(1) = 100;
    cout << "a.at(1) = " << a.at(1) << ", a[4] = " << a[4] << endl;

    // range-based for koristi begin()/end()
    cout << "Range-for: ";
    for (int x : a)
        cout << x << " ";
    cout << endl;

    // preko begin()/end() mozemo koristiti i STL algoritme
    sort(a.begin(), a.end());
    cout << "Sortirano:  " << a << endl;

    // indeks izvan granica -> at() baca std::out_of_range
    try {
        cout << "a.at(10) = ";
        cout << a.at(10) << endl;      // ne ispisuje se
    } catch (const out_of_range& e) {
        cout << "\nGreska: " << e.what() << endl;
    }

    // fill() vraca novo polje, original ostaje nepromijenjen
    SafeArray<int, 5> b = a.fill(7);
    cout << "b = a.fill(7): " << b << endl;
    cout << "a (nepromijenjen): " << a << endl;

    // radi i za druge tipove i velicine; const objekt koristi const verzije
    const SafeArray<string, 3> imena = SafeArray<string, 3>().fill("ana");
    cout << "imena = " << imena << ", imena.at(2) = " << imena.at(2)
         << ", size = " << imena.size() << endl;

    return 0;
}
