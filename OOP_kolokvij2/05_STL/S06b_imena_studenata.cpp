// ============================================================
// Zadatak S06b - Imena studenata (replace, find_if, transform)   (STL, zadatak 6b)
// Tezina: **  (srednje)
// Pojmovi: vector<string>, std::replace, std::find_if, std::transform,
//          lambda predikat s hvatanjem, toupper (unsigned char),
//          std::distance, ostream_iterator
// ------------------------------------------------------------
// Nad vektorom imena studenata: replace zamijeni jedno ime drugim (sve
// njegove pojave), find_if pronadje prvo ime duze od 5 slova (uz provjeru
// je li uopce pronadjeno), transform sva imena pretvori u velika slova
// (transform nad vektorom, a unutar njega transform nad znakovima stringa).
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // replace, find_if, transform, copy
#include <iterator>    // ostream_iterator, distance
#include <cctype>      // toupper
using namespace std;

// Vraca kopiju stringa s velikim slovima (parametar po vrijednosti = kopija
// koju smijemo mijenjati). transform nad znakovima: izvorni i odredisni
// raspon smiju biti isti. Znak primamo kao unsigned char jer toupper nije
// definiran za negativne vrijednosti char-a; toupper vraca int pa ga
// eksplicitno pretvaramo natrag u char.
string uVelika(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return s;
}

// find_if vraca iterator na prvi element za koji predikat vrijedi ili end()
// ako takvog nema - to OBAVEZNO provjeriti prije dereferenciranja *it.
// Lambda hvata n po vrijednosti ([n]) jer joj treba granica iz okolne funkcije.
void ispisiPrvoDuzeOd(const vector<string>& imena, size_t n) {
    auto it = find_if(imena.begin(), imena.end(),
                      [n](const string& ime) { return ime.size() > n; });
    if (it != imena.end())
        cout << "Prvo ime duze od " << n << " slova: " << *it
             << " (indeks " << distance(imena.begin(), it) << ")\n";
    else
        cout << "Nema imena duzeg od " << n << " slova.\n";
}

void ispisi(const string& naslov, const vector<string>& imena) {
    cout << naslov;
    copy(imena.begin(), imena.end(), ostream_iterator<string>(cout, " "));
    cout << '\n';
}

int main() {
    vector<string> imena = { "Ana", "Marko", "Ivana", "Petar", "Ana", "Kristina", "Luka" };
    ispisi("Pocetna imena:  ", imena);

    // 1) replace: SVE elemente jednake staroj vrijednosti zamijeni novom
    // (zato su obje "Ana" postale "Anja"). Obje vrijednosti moraju biti istog
    // tipa (string): tip T dedukcijom se odredjuje iz oba argumenta, a "Ana"
    // i "Anja" su nizovi znakova razlicite duljine (const char[4] i const
    // char[5]) pa gola slova ne bi prosla kompilaciju.
    replace(imena.begin(), imena.end(), string("Ana"), string("Anja"));
    ispisi("Nakon replace:  ", imena);

    // 2) find_if: prvo ime duze od 5 slova; drugi poziv pokazuje sto se
    // ispise kad takvog imena nema (find_if vrati end()).
    ispisiPrvoDuzeOd(imena, 5);
    ispisiPrvoDuzeOd(imena, 10);

    // 3) transform: svaki element izvornog raspona preslika funkcijom uVelika
    // u odredisni raspon; odrediste je isti vektor pa se mijenja "na mjestu".
    transform(imena.begin(), imena.end(), imena.begin(), uVelika);
    ispisi("Velika slova:   ", imena);

    return 0;
}
