// ============================================================
// Zadatak T18 - Pair (getFirst, getSecond)   (Template, zadatak 18)
// Tezina: *  (lako)
// Pojmovi: template klasa s dva parametra tipa, const get metode,
//          konstruktor s listom inicijalizacije, template funkcija
//          nad template klasom, dedukcija argumenata templata
// ------------------------------------------------------------
// Template klasa Pair<T1, T2> cuva dva elementa (mogu biti razlicitih
// tipova). getFirst() i getSecond() vracaju elemente. U main() se
// stvaraju parovi Pair<int, string>, Pair<string, double>, ... i
// ispisuju im se vrijednosti pomocu get funkcija.
// ============================================================
#include <iostream>
#include <string>

using namespace std;

// Dva parametra tipa: prvi i drugi element smiju biti razlicitih tipova
// (npr. Pair<int, string>). Za isti tip pise se Pair<int, int>.
template <typename T1, typename T2>
class Pair {
private:
    T1 first;
    T2 second;

public:
    // Lista inicijalizacije: clanovi se izravno konstruiraju iz argumenata
    // (bez zadanog konstruktora + naknadnog pridruzivanja).
    // const referenca: bez kopiranja velikih tipova (string).
    Pair(const T1& f, const T2& s) : first(f), second(s) {}

    // const metode: dohvat ne mijenja par, pa rade i nad const objektom.
    // Vracaju const referencu -> nema kopije, a par se izvana ne moze
    // promijeniti kroz vracenu referencu.
    const T1& getFirst() const { return first; }
    const T2& getSecond() const { return second; }
};

// Template funkcija koja radi s bilo kojim Pair<T1, T2>: tipove T1 i T2
// kompajler sam izvodi iz argumenta (dedukcija), pa se poziva samo
// ispisi(p). Ispis ide iskljucivo preko javnih get funkcija.
template <typename T1, typename T2>
void ispisi(const string& ime, const Pair<T1, T2>& p) {
    cout << ime << ": prvi = " << p.getFirst()
         << ", drugi = " << p.getSecond() << endl;
}

int main() {
    // int i string: "jedan" (const char*) implicitno postaje std::string
    Pair<int, string> p1(1, "jedan");
    ispisi("p1 <int, string>", p1);

    // string i double
    Pair<string, double> p2("pi", 3.14159);
    ispisi("p2 <string, double>", p2);

    // dva ista tipa
    Pair<int, int> p3(10, 20);
    ispisi("p3 <int, int>", p3);
    cout << "  zbroj elemenata p3: " << p3.getFirst() + p3.getSecond() << endl;

    // char i bool
    Pair<char, bool> p4('A', true);
    cout << "p4 <char, bool>: prvi = " << p4.getFirst()
         << ", drugi = " << boolalpha << p4.getSecond() << endl;

    // get funkcije su const pa rade i nad const objektom
    const Pair<string, string> p5("ime", "prezime");
    ispisi("p5 const <string, string>", p5);
    cout << "  spojeno: " << p5.getFirst() + " " + p5.getSecond() << endl;

    return 0;
}
