// ============================================================
// Zadatak S09a - Brojevi iz datoteke (istream_iterator, ostream_iterator)   (STL, zadatak 9a)
// Tezina: **  (srednje)
// Pojmovi: istream_iterator, ostream_iterator, back_inserter, std::copy,
//          erase-remove idiom (std::remove_if), std::transform, std::sort,
//          ifstream/ofstream, std::runtime_error
// ------------------------------------------------------------
// Funkcije koje cijele brojeve iz tekstualne datoteke ucitaju u vector<int>
// (istream_iterator + copy), uklone negativne (remove_if), kvadriraju
// preostale (transform), sortiraju (sort) i rezultat zapisu u novu datoteku
// (ostream_iterator). Datoteka koja se ne moze otvoriti -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // copy, remove_if, transform, sort
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
using namespace std;

// Ucitavanje: istream_iterator<int>(ulaz) cita brojeve iz toka operatorom >>
// sve do kraja datoteke (ili prvog znaka koji nije broj); prazan
// istream_iterator<int>() oznacava "kraj toka". back_inserter dodaje
// elemente na kraj vektora (poziva push_back), pa vektor ne treba
// unaprijed dimenzionirati.
vector<int> ucitajBrojeve(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<int> brojevi;
    copy(istream_iterator<int>(ulaz), istream_iterator<int>(), back_inserter(brojevi));
    return brojevi;
}

// Erase-remove idiom: remove_if samo "zbije" elemente koje zadrzavamo na
// pocetak i vrati iterator na novi logicki kraj - velicina vektora se NE
// mijenja. Stvarno brisanje repa radi erase. Vektor se prima po referenci
// jer ga mijenjamo.
void ukloniNegativne(vector<int>& v) {
    v.erase(remove_if(v.begin(), v.end(), [](int x) { return x < 0; }), v.end());
}

// Kvadriranje "na mjestu": izvorni i odredisni raspon smiju biti isti.
void kvadriraj(vector<int>& v) {
    transform(v.begin(), v.end(), v.begin(), [](int x) { return x * x; });
}

// Sortiranje pa zapis: ostream_iterator<int>(tok, " ") nakon svakog
// elementa ispise separator, pa copy u datoteku radi kao "ispis" vektora.
void sortirajISpremi(vector<int>& v, const string& imeDatoteke) {
    sort(v.begin(), v.end());

    ofstream izlaz(imeDatoteke);
    if (!izlaz)
        throw runtime_error("Ne mogu stvoriti datoteku: " + imeDatoteke);

    copy(v.begin(), v.end(), ostream_iterator<int>(izlaz, " "));
    izlaz << '\n';
}

// Pomocni ispis na ekran - isti trik s ostream_iterator, samo na cout.
void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << '\n';
}

int main() {
    const string ulazna = "brojevi.txt";
    const string izlazna = "S09a_kvadrati_sortirano.txt";

    try {
        vector<int> brojevi = ucitajBrojeve(ulazna);
        ispisi("Ucitano iz " + ulazna + ": ", brojevi);

        ukloniNegativne(brojevi);
        ispisi("Bez negativnih:          ", brojevi);

        kvadriraj(brojevi);
        ispisi("Kvadrirano:              ", brojevi);

        sortirajISpremi(brojevi, izlazna);
        ispisi("Sortirano:               ", brojevi);
        cout << "Rezultat spremljen u: " << izlazna << '\n';

        // provjera: ucitamo natrag ono sto smo upravo zapisali
        vector<int> provjera = ucitajBrojeve(izlazna);
        ispisi("Sadrzaj izlazne datoteke: ", provjera);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        vector<int> v = ucitajBrojeve("nepostojeca.txt");
        ispisi("Ucitano: ", v);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
