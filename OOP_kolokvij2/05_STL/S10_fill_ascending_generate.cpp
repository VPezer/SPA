// ============================================================
// Zadatak S10 - FillAscending (generate, funkcijski objekt)   (STL, zadatak 10)
// Tezina: *  (lako)
// Pojmovi: std::generate, funkcijski objekt sa stanjem (operator()),
//          predlozak funkcije nad iteratorima, defaultni argumenti,
//          ostream_iterator
// ------------------------------------------------------------
// Funkcija FillAscending prima dva iteratora i pomocu std::generate i
// funkcijskog objekta puni elemente [first, last) rastucim vrijednostima:
// prvi element 0, drugi 1, treci 2, ... Funkcijski objekt pamti sljedecu
// vrijednost i korak, pa se lako dobije i niz 2 4 6 8 ... iz ispisa zadatka.
// NAPOMENA: u zadatku postoji nesklad - tekst trazi 0, 1, 2, ..., a
// prikazani ispis je "0 0 0 0 2 4 6 8 10 12" (pocetak 2, korak 2).
// Rjesenje podrzava oboje: zadani main daje 0 1 2 3 4 5 (prema tekstu),
// a drugi primjer s pocetkom 2 i korakom 2 daje ispis iz zadatka.
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>   // std::generate
#include <iterator>    // std::ostream_iterator
using namespace std;

// Funkcijski objekt (generator): svaki poziv operator() vraca trenutnu
// vrijednost i povecava je za korak. Stanje (value) mora biti u objektu,
// jer std::generate poziva generator bez argumenata - jednom po elementu.
class Ascending {
    int value;   // vrijednost koju ce vratiti sljedeci poziv
    int step;    // korak izmedju dva uzastopna elementa
public:
    explicit Ascending(int start = 0, int increment = 1) : value(start), step(increment) {}

    // nije const jer mijenja stanje objekta
    int operator()() {
        int trenutna = value;
        value += step;
        return trenutna;
    }
};

// Predlozak: radi s bilo kojim iteratorom (vector, list, deque, obicno polje).
// std::generate prima generator PO VRIJEDNOSTI (radi na vlastitoj kopiji),
// pa svaki poziv FillAscending krece ispocetka od 'start'.
template <typename Iterator>
void FillAscending(Iterator first, Iterator last, int start = 0, int step = 1) {
    generate(first, last, Ascending(start, step));
}

int main() {
    // --- zadani main, doslovno (tekst zadatka: 0, 1, 2, ...) ---
    std::vector<int> v(10, 0);
    FillAscending(v.begin() + 4, v.end());
    std::copy(v.begin(), v.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    // --- dodatni primjer: ispis iz zadatka "0 0 0 0 2 4 6 8 10 12" ---
    // isti funkcijski objekt, samo s pocetkom 2 i korakom 2
    std::vector<int> w(10, 0);
    FillAscending(w.begin() + 4, w.end(), 2, 2);
    std::copy(w.begin(), w.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    // --- radi i na obicnom polju (pokazivaci su iteratori) ---
    int polje[5] = {};
    FillAscending(polje, polje + 5, 10, -3);   // korak moze biti i negativan
    std::copy(polje, polje + 5, std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;
    return 0;
}
