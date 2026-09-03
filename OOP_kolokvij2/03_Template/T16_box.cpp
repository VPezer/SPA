// ============================================================
// Zadatak T16 - Box   (Template, zadatak 16)
// Tezina: *  (lako)
// Pojmovi: template klasa, set/get metode, const metoda,
//          prijenos po const referenci, T() kao zadana vrijednost,
//          instanciranje templata (int, double, string)
// ------------------------------------------------------------
// Template klasa Box<T> cuva jedan element tipa T. set() postavlja
// vrijednost, get() je vraca. U main() se stvaraju Box<int>,
// Box<double> i Box<string> i demonstrira rad obje funkcije.
// ============================================================
#include <iostream>
#include <string>

using namespace std;

// T je "parametar tipa": kompajler za svaki upotrijebljeni tip
// (Box<int>, Box<double>, ...) generira zasebnu klasu.
template <typename T>
class Box {
private:
    T value;

public:
    // T() je vrijednost "nula" za brojeve, prazan string za std::string...
    // pa Box<int> b; ne ostavlja smece u value.
    Box() : value(T()) {}
    explicit Box(const T& v) : value(v) {}

    // const referenca: za velike tipove (string) izbjegavamo kopiranje.
    void set(const T& v) { value = v; }

    // const metoda: dohvat ne smije mijenjati objekt, pa get() radi i
    // nad const objektom. Vraca const referencu -> nema kopije, a
    // pozivatelj ne moze kroz nju promijeniti sadrzaj kutije.
    const T& get() const { return value; }
};

int main() {
    // Box<int>: prazna kutija, pa set()
    Box<int> bi;
    cout << "Box<int> prije set(): " << bi.get() << endl;   // 0 (T() = int() = 0)
    bi.set(42);
    cout << "Box<int> nakon set(42): " << bi.get() << endl;

    // Box<double>: vrijednost zadana u konstruktoru, pa promijenjena
    Box<double> bd(3.14);
    cout << "Box<double>: " << bd.get() << endl;
    bd.set(bd.get() * 2);                 // get() se moze koristiti u izrazu
    cout << "Box<double> nakon set(2 * 3.14): " << bd.get() << endl;

    // Box<string>: "Pozdrav" (const char*) implicitno postaje std::string
    Box<string> bs;
    bs.set("Pozdrav");
    cout << "Box<string>: " << bs.get()
         << " (duljina " << bs.get().size() << ")" << endl;

    // get() radi i nad const objektom jer je const metoda
    const Box<string> bc("Konstantna kutija");
    cout << "const Box<string>: " << bc.get() << endl;

    return 0;
}
