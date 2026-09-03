// ============================================================
// Zadatak T07 - Matrix (unos, ispis, operator+)   (Template, zadatak 7)
// Tezina: **  (srednje)
// Pojmovi: template klasa, vector<vector<T>> kao spremnik, unos iz
//          istream& (isti kod za cin i ifstream), ispis u ostream&,
//          operator+ koji baca iznimku (std::invalid_argument),
//          std::runtime_error, try/catch
// ------------------------------------------------------------
// Template klasa Matrix<T> je matrica r x c. Konstruktor popunjava sve
// elemente zadanom vrijednoscu, unos(istream&) cita elemente s konzole
// ILI iz datoteke (cin i ifstream su oba istream), ispis(ostream&) ih
// ispisuje redak po redak, a operator+ zbraja dvije matrice i baca
// iznimku ako im dimenzije nisu jednake.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

template <typename T>
class Matrix {
private:
    size_t redaka, stupaca;
    vector<vector<T>> el;   // el[i][j] = element u i-tom retku i j-tom stupcu

public:
    // r redaka, c stupaca, svi elementi = init (podrazumijevano T{}, za int 0).
    // vector sam upravlja memorijom pa nam ne treba pravilo trojke.
    Matrix(size_t r, size_t c, const T& init = T{})
        : redaka(r), stupaca(c), el(r, vector<T>(c, init)) {}

    size_t rows() const { return redaka; }
    size_t cols() const { return stupaca; }

    // Unos iz BILO KOJEG ulaznog toka: cin i ifstream su oba istream, pa
    // isti kod cita i s konzole i iz datoteke. Elementi se citaju redak po
    // redak; ako podataka nema dovoljno (ili nisu brojevi), bacamo iznimku.
    void unos(istream& is) {
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                if (!(is >> el[i][j]))
                    throw runtime_error("Matrix::unos: neuspjelo citanje elementa (" +
                                        to_string(i) + "," + to_string(j) + ")");
    }

    // Ispis redak po redak. os je podrazumijevano cout, ali moze biti i
    // ofstream - ispis u datoteku ide istim kodom.
    void ispis(ostream& os = cout) const {
        for (size_t i = 0; i < redaka; ++i) {
            for (size_t j = 0; j < stupaca; ++j) {
                if (j > 0) os << ' ';
                os << el[i][j];
            }
            os << '\n';
        }
    }

    // Zbrajanje po elementima. Vraca NOVU matricu po vrijednosti, operande
    // ne mijenja (zato const). Razlicite dimenzije nemaju smisla -> iznimka.
    Matrix operator+(const Matrix& d) const {
        if (redaka != d.redaka || stupaca != d.stupaca)
            throw invalid_argument("Matrix::operator+: dimenzije ne odgovaraju (" +
                                   to_string(redaka) + "x" + to_string(stupaca) + " i " +
                                   to_string(d.redaka) + "x" + to_string(d.stupaca) + ")");
        Matrix rez(redaka, stupaca);
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                rez.el[i][j] = el[i][j] + d.el[i][j];
        return rez;
    }
};

int main() {
    try {
        // 1) unos s konzole (cin je istream)
        Matrix<int> a(2, 3);
        cout << "Unesite elemente matrice 2x3 (6 cijelih brojeva):" << endl;
        a.unos(cin);
        cout << "Matrica a (s konzole):" << endl;
        a.ispis();

        // 2) unos iz datoteke (ifstream je takodjer istream): prvi redak
        //    datoteke sadrzi dimenzije, zatim slijede elementi
        ifstream dat("T07_matrica.txt");
        if (!dat)
            throw runtime_error("ne mogu otvoriti datoteku T07_matrica.txt");
        size_t r, c;
        if (!(dat >> r >> c))
            throw runtime_error("neispravne dimenzije u datoteci");
        Matrix<int> b(r, c);
        b.unos(dat);
        cout << "Matrica b (iz datoteke, " << b.rows() << "x" << b.cols() << "):" << endl;
        b.ispis();

        // 3) zbrajanje matrica jednakih dimenzija
        Matrix<int> zbroj = a + b;
        cout << "a + b:" << endl;
        zbroj.ispis();

        // 4) razlicite dimenzije -> operator+ baca iznimku
        Matrix<int> d(3, 2, 1);
        cout << "Matrica d (3x2, sve jedinice):" << endl;
        d.ispis();
        try {
            Matrix<int> los = a + d;
            cout << "Ovo se nece ispisati." << endl;
            los.ispis();
        } catch (const invalid_argument& e) {
            cout << "Greska: " << e.what() << endl;
        }

        // 5) isti predlozak radi i za druge tipove
        Matrix<double> e(2, 2, 0.5);
        Matrix<double> f = e + e;
        cout << "Matrix<double> e + e:" << endl;
        f.ispis();
    } catch (const exception& e) {
        // greske pri citanju (datoteka, neispravan unos)
        cout << "Greska: " << e.what() << endl;
        return 1;
    }
    return 0;
}
