// ============================================================
// Zadatak T13 - point i tangens   (Template, zadatak 13)
// Tezina: *  (lako)
// Pojmovi: template struktura, obicna funkcija nad instancom
//          templata (point<double>), bacanje i hvatanje iznimke,
//          std::domain_error, provjera ulaza
// ------------------------------------------------------------
// Template struktura point<T> s clanovima x i y. Funkcija tg prima
// point<double> i vraca tangens y/x; ako je x == 0 tangens nije
// definiran pa se baca iznimka. main cita x i y, ispisuje
// "tan(x, y) = y/x", a u slucaju iznimke poruku o greski.
// ============================================================
#include <iostream>
#include <stdexcept>

using namespace std;

// Struktura: clanovi su javni (za razliku od klase), pa se
// koordinate mogu citati/pisati izravno (p.x, p.y).
template <typename T>
struct point {
    T x, y;
};

// Zadatak trazi tangens za koordinate tipa double, pa je tg obicna
// (ne-template) funkcija koja prima konkretnu instancu point<double>.
// const referenca: ne kopiramo i ne mijenjamo tocku.
double tg(const point<double>& p) {
    // Tangens = y/x nije definiran kad je x == 0 (dijeljenje nulom
    // s double ne rusi program nego daje inf/nan, zato provjeravamo sami).
    // domain_error je standardna iznimka za argument izvan domene funkcije.
    if (p.x == 0.0)
        throw domain_error("tangens nije definiran (x = 0)");
    return p.y / p.x;
}

int main() {
    point<double> p;

    // Unos koordinata (format kao u primjeru: svaka koordinata u svom retku)
    if (!(cin >> p.x >> p.y)) {
        cout << "Greska: neispravan unos koordinata." << endl;
        return 1;
    }

    // Poziv koji moze baciti iznimku stavljamo u try blok;
    // hvatamo po const referenci da izbjegnemo kopiranje i "slicing".
    try {
        double t = tg(p);
        cout << "tan(" << p.x << ", " << p.y << ") = " << t << endl;
    }
    catch (const domain_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
