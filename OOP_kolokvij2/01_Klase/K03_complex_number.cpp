// ============================================================
// Zadatak K03 - ComplexNumber   (Klase, zadatak 3)
// Tezina: *  (lako)
// Pojmovi: klasa, konstruktor s podrazumijevanim vrijednostima,
//          preopterecenje operatora, friend funkcija, const metode
// ------------------------------------------------------------
// Klasa ComplexNumber predstavlja kompleksni broj z = re + im*i.
// Ima konstruktor s realnim i imaginarnim dijelom, preopterecene
// operatore +, - i * te metodu modulus() koja vraca apsolutnu
// vrijednost |z| = sqrt(re^2 + im^2).
// ============================================================
#include <iostream>
#include <cmath>

using namespace std;

class ComplexNumber {
private:
    double re;   // realni dio
    double im;   // imaginarni dio

public:
    // podrazumijevane vrijednosti: radi i ComplexNumber() i ComplexNumber(3)
    ComplexNumber(double re = 0.0, double im = 0.0) : re(re), im(im) {}

    double getRe() const { return re; }
    double getIm() const { return im; }

    // apsolutna vrijednost (modul): |z| = sqrt(re^2 + im^2)
    // const jer ne mijenja objekt
    double modulus() const { return sqrt(re * re + im * im); }

    // Binarni operatori kao friend funkcije: oba operanda se tretiraju
    // jednako (radi i 2 + z zahvaljujuci implicitnoj konverziji preko
    // konstruktora), primaju const referencu i vracaju NOVI objekt po
    // vrijednosti - operande ne mijenjaju.
    friend ComplexNumber operator+(const ComplexNumber& a, const ComplexNumber& b) {
        return ComplexNumber(a.re + b.re, a.im + b.im);
    }

    friend ComplexNumber operator-(const ComplexNumber& a, const ComplexNumber& b) {
        return ComplexNumber(a.re - b.re, a.im - b.im);
    }

    // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    friend ComplexNumber operator*(const ComplexNumber& a, const ComplexNumber& b) {
        return ComplexNumber(a.re * b.re - a.im * b.im,
                             a.re * b.im + a.im * b.re);
    }

    // ispis u obliku "3 + 4i" odnosno "1 - 2i"
    // friend (a ne clan) jer je lijevi operand ostream, a ne ComplexNumber
    friend ostream& operator<<(ostream& os, const ComplexNumber& z) {
        os << z.re << (z.im < 0 ? " - " : " + ") << fabs(z.im) << "i";
        return os;
    }
};

int main() {
    ComplexNumber z1(3, 4);
    ComplexNumber z2(1, -2);

    cout << "z1 = " << z1 << endl;
    cout << "z2 = " << z2 << endl;

    cout << "z1 + z2 = " << z1 + z2 << endl;
    cout << "z1 - z2 = " << z1 - z2 << endl;
    cout << "z1 * z2 = " << z1 * z2 << endl;

    cout << "|z1| = " << z1.modulus() << endl;
    cout << "|z2| = " << z2.modulus() << endl;

    // realni broj se implicitno pretvara u ComplexNumber(2, 0)
    cout << "2 + z1 = " << 2 + z1 << endl;
    cout << "|z1 * z2| = |z1| * |z2| = " << (z1 * z2).modulus() << endl;

    return 0;
}
