// ============================================================
// Zadatak D04 - Complex (operatori, citanje iz datoteke)   (Datoteke, zadatak 4)
// Tezina: **  (srednje)
// Pojmovi: preopterecenje operatora +, -, *, operator<< i operator>>,
//          friend funkcija, ifstream, iznimke (runtime_error), vector
// ------------------------------------------------------------
// Klasa Complex predstavlja kompleksni broj re + im*i s preopterecenim
// operatorima +, -, * te << i >>. Funkcija ucitajKompleksne() cita brojeve
// iz datoteke (redak = "re im") i vraca vector<Complex>. Ako se datoteka
// ne moze otvoriti, baca se iznimka koju main hvata i ispisuje poruku.
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>

using namespace std;

class Complex {
private:
    double re;   // realni dio
    double im;   // imaginarni dio

public:
    // podrazumijevane vrijednosti: radi i Complex() i Complex(3)
    Complex(double re = 0.0, double im = 0.0) : re(re), im(im) {}

    double getRe() const { return re; }
    double getIm() const { return im; }

    // Binarni operatori kao friend funkcije: oba operanda su const referenca,
    // rezultat je NOVI objekt vracen po vrijednosti - operandi se ne mijenjaju.
    friend Complex operator+(const Complex& a, const Complex& b) {
        return Complex(a.re + b.re, a.im + b.im);
    }

    friend Complex operator-(const Complex& a, const Complex& b) {
        return Complex(a.re - b.re, a.im - b.im);
    }

    // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    friend Complex operator*(const Complex& a, const Complex& b) {
        return Complex(a.re * b.re - a.im * b.im,
                       a.re * b.im + a.im * b.re);
    }

    // Ispis u obliku "3 + 4i" odnosno "1 - 2i".
    // friend (a ne clan) jer je lijevi operand ostream; vraca referencu
    // na stream radi ulancavanja (cout << z1 << z2).
    friend ostream& operator<<(ostream& os, const Complex& z) {
        os << z.re << (z.im < 0 ? " - " : " + ") << fabs(z.im) << "i";
        return os;
    }

    // Citanje iz streama u obliku "re im" (isti format kao u datoteci).
    // Complex se prima po NE-const referenci jer ga punimo.
    // Radi i s cin i s ifstream jer je parametar opceniti istream.
    friend istream& operator>>(istream& is, Complex& z) {
        is >> z.re >> z.im;
        return is;
    }
};

// Cita kompleksne brojeve iz datoteke i vraca ih u vektoru.
// Ako datoteku nije moguce otvoriti, baca runtime_error - main hvata
// iznimku i ispisuje poruku.
vector<Complex> ucitajKompleksne(const string& imeDatoteke) {
    ifstream dat(imeDatoteke);
    if (!dat)
        throw runtime_error("Datoteka '" + imeDatoteke + "' ne moze biti otvorena!");

    vector<Complex> brojevi;
    Complex z;
    // operator>> vraca stream; u uvjetu petlje stream se pretvara u bool
    // (false na kraju datoteke ili kod neispravnog podatka)
    while (dat >> z)
        brojevi.push_back(z);

    return brojevi;   // ifstream se automatski zatvara u destruktoru
}

int main() {
    // 1) uspjesno citanje postojece datoteke i demonstracija operatora
    try {
        vector<Complex> brojevi = ucitajKompleksne("kompleksni.txt");

        cout << "Ucitano kompleksnih brojeva: " << brojevi.size() << endl;
        for (size_t i = 0; i < brojevi.size(); ++i)
            cout << "  z" << i + 1 << " = " << brojevi[i] << endl;

        if (brojevi.size() >= 2) {
            const Complex& z1 = brojevi[0];
            const Complex& z2 = brojevi[1];
            cout << "\nOperacije nad z1 i z2:" << endl;
            cout << "  z1 + z2 = " << z1 + z2 << endl;
            cout << "  z1 - z2 = " << z1 - z2 << endl;
            cout << "  z1 * z2 = " << z1 * z2 << endl;
        }

        // zbroj i umnozak svih ucitanih brojeva
        Complex zbroj;            // 0 + 0i - neutralni element za zbrajanje
        Complex umnozak(1.0);     // 1 + 0i - neutralni element za mnozenje
        for (const Complex& z : brojevi) {
            zbroj = zbroj + z;
            umnozak = umnozak * z;
        }
        cout << "\nZbroj svih:   " << zbroj << endl;
        cout << "Umnozak svih: " << umnozak << endl;
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    cout << endl;

    // 2) datoteka koja ne postoji -> funkcija baca iznimku, ovdje je hvatamo
    try {
        vector<Complex> brojevi = ucitajKompleksne("ne_postoji.txt");
        cout << "Ucitano kompleksnih brojeva: " << brojevi.size() << endl;
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
