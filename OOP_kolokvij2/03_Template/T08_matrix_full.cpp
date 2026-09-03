// ============================================================
// Zadatak T08 - Matrix<T> (at, transpose, operator<<)   (Template, zadatak 8)
// Tezina: **  (srednje)
// Pojmovi: template klasa, std::vector<T> kao spremnik (r*c elemenata,
//          "row-major" indeksiranje i*c+j), at() s provjerom granica
//          (std::out_of_range) u const i non-const verziji, operator+
//          koji baca std::invalid_argument, transpose(), friend operator<<
// ------------------------------------------------------------
// Template klasa Matrix<T> je pravokutna matrica r x c. Konstruktor sve
// elemente postavlja na init (podrazumijevano T{}), rows()/cols() vracaju
// dimenzije, at(i, j) vraca referencu uz provjeru granica, operator+
// zbraja matrice istih dimenzija, transpose() vraca novu transponiranu
// matricu, a operator<< ispisuje matricu tablicno (redak po redak).
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <cstddef>

using namespace std;

template <typename T>
class Matrix {
private:
    size_t redaka, stupaca;
    vector<T> data;   // svih r*c elemenata u JEDNOM vektoru, redak po redak:
                      // element (i, j) je na indeksu i*stupaca + j

    string dim() const { return to_string(redaka) + "x" + to_string(stupaca); }

    // zajednicka provjera granica za obje verzije at()
    void provjeri(size_t i, size_t j) const {
        if (i >= redaka || j >= stupaca)
            throw out_of_range("Matrix::at: indeks (" + to_string(i) + ", " +
                               to_string(j) + ") izvan raspona matrice " + dim());
    }

public:
    // r redaka, c stupaca, svi elementi = init. T{} je "nula" tipa T
    // (0 za int, 0.0 za double, "" za string). vector sam upravlja
    // memorijom pa nam ne trebaju destruktor ni pravilo trojke.
    Matrix(size_t r, size_t c, const T& init = T{})
        : redaka(r), stupaca(c), data(r * c, init) {}

    size_t rows() const { return redaka; }
    size_t cols() const { return stupaca; }

    // Pristup S provjerom granica. Vraca REFERENCU da se element moze i
    // citati i mijenjati: m.at(0, 1) = 5;
    T& at(size_t i, size_t j) {
        provjeri(i, j);
        return data[i * stupaca + j];
    }
    // const verzija - da at() radi i nad const matricom (samo citanje)
    const T& at(size_t i, size_t j) const {
        provjeri(i, j);
        return data[i * stupaca + j];
    }

    // Zbrajanje po elementima. Vraca NOVU matricu po vrijednosti, operande
    // ne mijenja (zato const). Razlicite dimenzije -> std::invalid_argument.
    Matrix operator+(const Matrix& d) const {
        if (redaka != d.redaka || stupaca != d.stupaca)
            throw invalid_argument("Matrix::operator+: dimenzije ne odgovaraju (" +
                                   dim() + " i " + d.dim() + ")");
        Matrix rez(redaka, stupaca);
        for (size_t k = 0; k < data.size(); ++k)   // isti raspored -> isti indeksi
            rez.data[k] = data[k] + d.data[k];
        return rez;
    }

    // Transponirana matrica ima dimenzije c x r: element (i, j) prelazi
    // na mjesto (j, i). Ovaj objekt se ne mijenja - vraca se nova matrica.
    Matrix transpose() const {
        Matrix t(stupaca, redaka);
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                t.at(j, i) = at(i, j);
        return t;
    }

    // Tablicni ispis: svaki redak u novom retku, elementi odvojeni razmakom.
    // friend jer je lijevi operand ostream (ne moze biti clanska funkcija),
    // a treba pristup privatnim clanovima.
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        for (size_t i = 0; i < m.redaka; ++i) {
            for (size_t j = 0; j < m.stupaca; ++j) {
                if (j > 0) os << ' ';
                os << m.data[i * m.stupaca + j];
            }
            os << '\n';
        }
        return os;   // vracamo tok da se moze ulancavati: cout << a << b;
    }
};

int main() {
    // 3x2 matrica; konstruktor je popuni nulama, a mi je preko at()
    // popunimo brojevima 1..6
    Matrix<int> a(3, 2);
    int v = 1;
    for (size_t i = 0; i < a.rows(); ++i)
        for (size_t j = 0; j < a.cols(); ++j)
            a.at(i, j) = v++;
    cout << "a (" << a.rows() << "x" << a.cols() << "):\n" << a;

    // treci argument konstruktora: sve elemente postavi na 10
    Matrix<int> b(3, 2, 10);
    cout << "b (3x2, sve 10):\n" << b;

    // zbrajanje matrica istih dimenzija
    Matrix<int> zbroj = a + b;
    cout << "a + b:\n" << zbroj;

    // transponiranje: 3x2 -> 2x3
    Matrix<int> t = a.transpose();
    cout << "transpose(a) (" << t.rows() << "x" << t.cols() << "):\n" << t;
    cout << "transpose(transpose(a)):\n" << t.transpose();

    // citanje i pisanje preko at()
    cout << "a.at(2, 1) = " << a.at(2, 1) << endl;
    a.at(2, 1) = 60;
    cout << "nakon a.at(2, 1) = 60:\n" << a;

    // indeks izvan raspona -> at() baca std::out_of_range
    try {
        cout << "Pokusaj a.at(3, 0)..." << endl;
        a.at(3, 0) = 99;
        cout << "Ovo se nece ispisati." << endl;
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // razlicite dimenzije (3x2 + 2x3) -> operator+ baca std::invalid_argument
    try {
        cout << "Pokusaj a + transpose(a)..." << endl;
        Matrix<int> los = a + t;
        cout << "Ovo se nece ispisati.\n" << los;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // isti predlozak radi i za druge tipove; const objekt koristi const at()
    const Matrix<double> d(2, 2, 1.5);
    cout << "d (const Matrix<double>, sve 1.5):\n" << d;
    cout << "d.at(1, 1) = " << d.at(1, 1) << endl;

    return 0;
}
