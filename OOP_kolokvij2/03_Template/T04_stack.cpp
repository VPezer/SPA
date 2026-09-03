// ============================================================
// Zadatak T04 - Stack   (Template, zadatak 4)
// Tezina: **  (srednje)
// Pojmovi: template klasa, std::vector kao spremnik, iznimke (std::out_of_range),
//          const metode i const/ne-const preopterecenje, try/catch
// ------------------------------------------------------------
// Template klasa Stack<T> je stog (LIFO): push() stavlja element na vrh,
// top() vraca element s vrha, pop() skida vrh. Ako je stog prazan,
// pop() i top() bacaju iznimku. main demonstrira rad s int i string
// te hvata iznimke.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

template <typename T>
class Stack {
    // Vrh stoga je ZADNJI element vektora: push_back/pop_back/back su O(1).
    // vector sam upravlja memorijom, pa nam ne treba pravilo trojke.
    vector<T> elementi;

    // Zajednicka provjera za pop() i top(): iznimka umjesto nedefiniranog ponasanja.
    void provjeriNijePrazan(const string& metoda) const {
        if (empty())
            throw out_of_range(metoda + ": stog je prazan");
    }

public:
    // Element se prima po const referenci (bez nepotrebne kopije za velike T).
    void push(const T& x) { elementi.push_back(x); }

    // Skidanje s vrha. Kao i std::stack, pop() ne vraca vrijednost:
    // tko treba vrijednost, prvo pozove top(), a zatim pop().
    void pop() {
        provjeriNijePrazan("pop()");
        elementi.pop_back();
    }

    // Dvije verzije top(): const (samo citanje, radi i nad const stogom)
    // i ne-const (vraca referencu pa se vrh moze i mijenjati).
    const T& top() const {
        provjeriNijePrazan("top()");
        return elementi.back();
    }
    T& top() {
        provjeriNijePrazan("top()");
        return elementi.back();
    }

    bool empty() const { return elementi.empty(); }
    size_t size() const { return elementi.size(); }
};

int main() {
    Stack<int> s;
    cout << boolalpha;
    cout << "Prazan stog? " << s.empty() << '\n';

    for (int i = 1; i <= 5; ++i) {
        s.push(i * 10);
        cout << "push(" << i * 10 << ")  ->  vrh = " << s.top()
             << ", velicina = " << s.size() << '\n';
    }

    // top() + pop(): elementi izlaze obrnutim redoslijedom (LIFO)
    cout << "Skidanje s vrha: ";
    while (!s.empty()) {
        cout << s.top() << ' ';
        s.pop();
    }
    cout << '\n';
    cout << "Prazan stog? " << s.empty() << '\n';

    // pop() na praznom stogu -> iznimka (hvata se po const referenci)
    try {
        s.pop();
        cout << "Ovo se nece ispisati.\n";
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // top() na praznom stogu -> iznimka
    try {
        int vrh = s.top();   // baca iznimku prije nego ista ispisemo
        cout << "vrh = " << vrh << '\n';
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // isti predlozak radi i za string
    Stack<string> rijeci;
    rijeci.push("prvi");
    rijeci.push("drugi");
    rijeci.push("treci");
    rijeci.top() += "!";   // ne-const top() vraca referencu -> vrh se moze mijenjati
    cout << "Stog stringova (s vrha prema dnu): ";
    while (!rijeci.empty()) {
        cout << rijeci.top() << ' ';
        rijeci.pop();
    }
    cout << '\n';

    return 0;
}
