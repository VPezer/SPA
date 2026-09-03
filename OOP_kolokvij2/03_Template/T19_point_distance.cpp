// ============================================================
// Zadatak T19 - Point (udaljenost od ishodista)   (Template, zadatak 19)
// Tezina: *  (lako)
// Pojmovi: template klasa, const metoda, sqrt iz <cmath>,
//          bacanje iznimke s porukom (std::runtime_error),
//          try/catch u main-u
// ------------------------------------------------------------
// Predlozak klase Point<T> s clanovima x i y. Metoda
// distance_to_origin() vraca euklidsku udaljenost sqrt(x*x + y*y)
// od ishodista; ako je tocka u ishodistu (x == 0 i y == 0) baca
// iznimku s porukom. main cita x i y i ispisuje udaljenost ili poruku.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <cmath>

using namespace std;

template <typename T>
class Point {
private:
    T x, y;

public:
    // T() je "nula" za brojevne tipove -> radi i Point<int> p;
    Point(T x = T(), T y = T()) : x(x), y(y) {}

    T getX() const { return x; }
    T getY() const { return y; }

    // const: racunanje udaljenosti ne mijenja tocku.
    // Vraca double neovisno o T, jer sqrt daje realan broj
    // (npr. Point<int>(1, 1) ima udaljenost 1.41421...).
    double distance_to_origin() const {
        // Iznimka se baca PRIJE racunanja; runtime_error nosi poruku
        // koju main dohvaca preko e.what().
        if (x == T() && y == T())
            throw runtime_error("tocka je u ishodistu - udaljenost nije definirana");

        // Pretvorba u double prije mnozenja: izbjegava int overflow
        // i osigurava da se poziva sqrt(double) na svakom kompajleru.
        double dx = static_cast<double>(x);
        double dy = static_cast<double>(y);
        return sqrt(dx * dx + dy * dy);
    }
};

int main() {
    double x, y;

    cout << "Unesi x: ";
    cin >> x;
    cout << "Unesi y: ";
    cin >> y;

    if (!cin) {
        cout << "Greska: neispravan unos." << endl;
        return 1;
    }

    Point<double> p(x, y);

    // Udaljenost najprije spremimo u varijablu pa tek onda ispisujemo:
    // da je poziv unutar lanca "cout << ... << p.distance_to_origin()",
    // tekst "Udaljenost od ishodista: " bi se ispisao PRIJE bacanja iznimke
    // (C++17 lanac << evaluira slijeva nadesno) i poruka o greski bi bila
    // nalijepljena na isti redak.
    // cout po defaultu ispisuje 5 (a ne 5.0) za sqrt(25) -> format iz primjera
    try {
        double d = p.distance_to_origin();
        cout << "Udaljenost od ishodista: " << d << endl;
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
