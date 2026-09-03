// ============================================================
// Zadatak S06a - Proizvodi iz datoteke (filtriranje po cijeni)   (STL, zadatak 6a)
// Tezina: **  (srednje)
// Pojmovi: struct s operator>> i operator<<, istream_iterator, ostream_iterator,
//          back_inserter, std::copy, std::copy_if, lambda s hvatanjem varijable,
//          ifstream/ofstream, std::runtime_error
// ------------------------------------------------------------
// Program iz datoteke proizvodi.txt (po retku: "naziv cijena") ucita
// proizvode u vector<Proizvod> pomocu std::copy + istream_iterator,
// s std::copy_if izdvoji one s cijenom vecom od zadane granice i rezultat
// pomocu std::copy + ostream_iterator zapise u novu datoteku S06a_skupi.txt.
// ============================================================
#include <iostream>
#include <fstream>
#include <iomanip>     // fixed, setprecision
#include <vector>
#include <string>
#include <algorithm>   // copy, copy_if
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
using namespace std;

// Jedan redak datoteke: naziv i cijena.
struct Proizvod {
    string naziv;
    double cijena = 0.0;
};

// istream_iterator<Proizvod> cita elemente operatorom >>, pa ga moramo
// definirati; format je isti kao u datoteci: "naziv cijena".
// Ne treba biti friend jer su clanovi strukture javni - obicna slobodna funkcija.
istream& operator>>(istream& is, Proizvod& p) {
    return is >> p.naziv >> p.cijena;
}

// ostream_iterator<Proizvod> ispisuje operatorom <<. Ispisujemo u istom
// formatu kao u ulaznoj datoteci, pa se izlazna datoteka moze ponovno
// ucitati istim kodom.
ostream& operator<<(ostream& os, const Proizvod& p) {
    return os << p.naziv << ' ' << fixed << setprecision(2) << p.cijena;
}

// Ucitavanje: istream_iterator<Proizvod>(ulaz) poziva nas operator>> za
// svaki element sve dok citanje ne uspije; prazan istream_iterator<Proizvod>()
// oznacava "kraj toka". back_inserter poziva push_back pa vektor ne treba
// unaprijed dimenzionirati.
vector<Proizvod> ucitajProizvode(const string& ime) {
    ifstream ulaz(ime);
    if (!ulaz)
        throw runtime_error("ne mogu otvoriti datoteku '" + ime + "'");

    vector<Proizvod> proizvodi;
    copy(istream_iterator<Proizvod>(ulaz), istream_iterator<Proizvod>(),
         back_inserter(proizvodi));

    // istream_iterator tiho stane i na neispravnom zapisu (npr. cijena koja
    // nije broj) - tada je postavljen failbit, ali ne i eofbit: javimo gresku
    if (!ulaz.eof())
        throw runtime_error("neispravan sadrzaj datoteke '" + ime + "'");
    return proizvodi;
}

// Filtriranje: copy_if u odrediste kopira samo elemente za koje predikat
// vrijedi (izvorni vektor ostaje netaknut). Lambda hvata granicu po
// vrijednosti ([granica]) jer joj treba vrijednost iz okolne funkcije.
vector<Proizvod> skupljiOd(const vector<Proizvod>& proizvodi, double granica) {
    vector<Proizvod> rezultat;
    copy_if(proizvodi.begin(), proizvodi.end(), back_inserter(rezultat),
            [granica](const Proizvod& p) { return p.cijena > granica; });
    return rezultat;
}

// Spremanje: ostream_iterator<Proizvod>(izlaz, "\n") nakon svakog elementa
// upise separator, pa copy u datoteku daje jedan proizvod po retku.
void spremiProizvode(const vector<Proizvod>& proizvodi, const string& ime) {
    ofstream izlaz(ime);
    if (!izlaz)
        throw runtime_error("ne mogu stvoriti datoteku '" + ime + "'");
    copy(proizvodi.begin(), proizvodi.end(), ostream_iterator<Proizvod>(izlaz, "\n"));
}

// Ispis na ekran - isti trik s ostream_iterator, samo na cout.
void ispisi(const vector<Proizvod>& proizvodi) {
    copy(proizvodi.begin(), proizvodi.end(), ostream_iterator<Proizvod>(cout, "\n"));
}

int main() {
    const string ulazna = "proizvodi.txt";
    const string izlazna = "S06a_skupi.txt";
    const double granica = 2.0;
    cout << fixed << setprecision(2);   // cijene s dvije decimale

    try {
        vector<Proizvod> proizvodi = ucitajProizvode(ulazna);
        cout << "Ucitano iz " << ulazna << " (" << proizvodi.size() << " proizvoda):\n";
        ispisi(proizvodi);

        vector<Proizvod> skupi = skupljiOd(proizvodi, granica);
        cout << "\nProizvodi s cijenom vecom od " << granica
             << " (" << skupi.size() << "):\n";
        ispisi(skupi);

        spremiProizvode(skupi, izlazna);
        cout << "\nRezultat spremljen u: " << izlazna << '\n';

        // provjera: ucitamo natrag ono sto smo upravo zapisali
        cout << "Sadrzaj datoteke " << izlazna << ":\n";
        ispisi(ucitajProizvode(izlazna));
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        ispisi(ucitajProizvode("nepostojeca.txt"));
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    return 0;
}
