// ============================================================
// Zadatak T09 - Matrix (+, -, *)   (Template, zadatak 9)
// Tezina: **  (srednje)
// Pojmovi: template klasa, vector<vector<T>> kao spremnik, preopterecenje
//          operatora +, -, * (vracanje po vrijednosti, const metode),
//          friend operator<< definiran unutar predloska, iznimke
//          (std::invalid_argument, std::out_of_range), static_assert
//          s std::is_arithmetic, initializer_list konstruktor
// ------------------------------------------------------------
// Predlozak klase Matrix<T> je 2D matrica r x c za bilo koji numericki tip.
// Operatori + i - rade po elementima (matrice moraju biti jednakih
// dimenzija), operator * je matricno mnozenje (broj stupaca lijeve mora
// biti jednak broju redaka desne). Neusklacene dimenzije -> iznimka.
// main demonstrira rad s int i double te hvata iznimke.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <initializer_list>
#include <type_traits>

using namespace std;

template <typename T>
class Matrix {
    // "Radi za bilo koji numericki tip": za ne-numericki T (npr. string)
    // dobijemo jasnu poruku prevoditelja umjesto zbunjujuce greske u operatoru *.
    static_assert(is_arithmetic<T>::value, "Matrix<T>: T mora biti numericki tip");

    size_t redaka, stupaca;
    vector<vector<T>> el;   // el[i][j] = element u i-tom retku i j-tom stupcu
                            // vector sam upravlja memorijom -> ne treba pravilo trojke

    // Pomocne funkcije za poruke u iznimkama, npr. "2x3".
    string dim() const { return to_string(redaka) + "x" + to_string(stupaca); }

    // Zajednicka provjera za + i -: obje matrice moraju biti istih dimenzija.
    void provjeriIsteDimenzije(const Matrix& d, const char* op) const {
        if (redaka != d.redaka || stupaca != d.stupaca)
            throw invalid_argument(string("Matrix::operator") + op +
                                   ": dimenzije ne odgovaraju (" + dim() + " i " + d.dim() + ")");
    }

public:
    // r redaka, c stupaca, svi elementi = init (podrazumijevano T{}, tj. 0).
    Matrix(size_t r, size_t c, const T& init = T{})
        : redaka(r), stupaca(c), el(r, vector<T>(c, init)) {}

    // Konstruktor iz ugnijezdene liste, npr. Matrix<int> a = {{1,2},{3,4}};
    // Svi retci moraju imati jednak broj stupaca, inace iznimka.
    Matrix(initializer_list<initializer_list<T>> redovi)
        : redaka(redovi.size()), stupaca(redovi.size() ? redovi.begin()->size() : 0) {
        el.reserve(redaka);
        for (const auto& red : redovi) {
            if (red.size() != stupaca)
                throw invalid_argument("Matrix: svi retci moraju imati jednak broj stupaca");
            el.push_back(vector<T>(red));
        }
    }

    size_t rows() const { return redaka; }
    size_t cols() const { return stupaca; }

    // Pristup elementu m(i, j) uz provjeru granica. Dvije verzije:
    // const (samo citanje) i ne-const (vraca referencu pa se element moze mijenjati).
    const T& operator()(size_t i, size_t j) const {
        if (i >= redaka || j >= stupaca)
            throw out_of_range("Matrix::operator(): indeks (" + to_string(i) + "," +
                               to_string(j) + ") izvan matrice " + dim());
        return el[i][j];
    }
    T& operator()(size_t i, size_t j) {
        if (i >= redaka || j >= stupaca)
            throw out_of_range("Matrix::operator(): indeks (" + to_string(i) + "," +
                               to_string(j) + ") izvan matrice " + dim());
        return el[i][j];
    }

    // Zbrajanje i oduzimanje po elementima. Operatori su const (operande ne
    // mijenjaju) i vracaju NOVU matricu po vrijednosti.
    Matrix operator+(const Matrix& d) const {
        provjeriIsteDimenzije(d, "+");
        Matrix rez(redaka, stupaca);
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                rez.el[i][j] = el[i][j] + d.el[i][j];
        return rez;
    }

    Matrix operator-(const Matrix& d) const {
        provjeriIsteDimenzije(d, "-");
        Matrix rez(redaka, stupaca);
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                rez.el[i][j] = el[i][j] - d.el[i][j];
        return rez;
    }

    // Matricno mnozenje: (r x n) * (n x c) = (r x c). Broj stupaca lijeve
    // matrice mora biti jednak broju redaka desne. Element rezultata je
    // skalarni produkt i-tog retka lijeve i j-tog stupca desne matrice.
    Matrix operator*(const Matrix& d) const {
        if (stupaca != d.redaka)
            throw invalid_argument("Matrix::operator*: dimenzije ne odgovaraju (" + dim() +
                                   " i " + d.dim() + "): broj stupaca lijeve mora biti "
                                   "jednak broju redaka desne");
        Matrix rez(redaka, d.stupaca);   // svi elementi su T{} = 0
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < d.stupaca; ++j)
                for (size_t k = 0; k < stupaca; ++k)
                    rez.el[i][j] += el[i][k] * d.el[k][j];
        return rez;
    }

    // Ispis: friend jer je lijevi operand ostream (ne moze biti clanica).
    // Definiran UNUTAR predloska: svaka instanca Matrix<T> dobije svoj
    // obicni (ne-template) operator<<, pa nije potrebna prethodna deklaracija
    // predloska funkcije. Redak po redak, elementi odvojeni razmakom.
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        for (size_t i = 0; i < m.redaka; ++i) {
            for (size_t j = 0; j < m.stupaca; ++j) {
                if (j > 0) os << ' ';
                os << m.el[i][j];
            }
            os << '\n';
        }
        return os;
    }
};

int main() {
    // 1) cjelobrojne matrice
    Matrix<int> a = {{1, 2, 3},
                     {4, 5, 6}};          // 2x3
    Matrix<int> b = {{6, 5, 4},
                     {3, 2, 1}};          // 2x3
    Matrix<int> c = {{1, 2},
                     {3, 4},
                     {5, 6}};             // 3x2

    cout << "a (" << a.rows() << "x" << a.cols() << "):\n" << a;
    cout << "b (" << b.rows() << "x" << b.cols() << "):\n" << b;
    cout << "c (" << c.rows() << "x" << c.cols() << "):\n" << c;

    cout << "a + b:\n" << a + b;
    cout << "a - b:\n" << a - b;
    cout << "a * c (2x3 * 3x2 = 2x2):\n" << a * c;
    cout << "c * a (3x2 * 2x3 = 3x3):\n" << c * a;

    // 2) neusklacene dimenzije -> iznimke (svaka se hvata zasebno)
    try {
        Matrix<int> los = a + c;   // 2x3 + 3x2
        cout << "Ovo se nece ispisati.\n" << los;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    try {
        Matrix<int> los = a * b;   // 2x3 * 2x3: 3 != 2
        cout << "Ovo se nece ispisati.\n" << los;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    try {
        int x = a(5, 0);   // indeks izvan matrice -> iznimka prije ispisa
        cout << "a(5,0) = " << x << '\n';
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    try {
        Matrix<int> los = {{1, 2, 3}, {4, 5}};   // retci razlicite duljine
        cout << "Ovo se nece ispisati.\n" << los;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // 3) isti predlozak radi i za realne brojeve
    Matrix<double> d = {{0.5, 1.5},
                        {2.5, 3.5}};
    Matrix<double> e(2, 2, 2.0);   // 2x2, svi elementi 2.0
    e(0, 0) = 1.0;                 // ne-const operator() vraca referencu

    cout << "d:\n" << d;
    cout << "e:\n" << e;
    cout << "d + e:\n" << d + e;
    cout << "d - e:\n" << d - e;
    cout << "d * e:\n" << d * e;

    return 0;
}
