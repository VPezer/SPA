// ============================================================
// Zadatak D02 - names.txt: Person, sortiranje po prezimenu   (Datoteke, zadatak 2)
// Tezina: **  (srednje)
// Pojmovi: klasa Person, operator>> i operator<< (friend), istream_iterator/ostream_iterator, std::copy, std::sort s lambdom
// ------------------------------------------------------------
// Datoteka names.txt sadrzi u svakom retku ime i prezime. Ucitati osobe u
// vector<Person> pomocu std::copy i istream_iterator, sortirati ih po
// prezimenu pomocu std::sort te ispisati vektor u konzolu pomocu std::copy
// i ostream_iterator.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <stdexcept>

using namespace std;

class Person {
    string ime;
    string prezime;
public:
    Person() = default;                         // potreban za istream_iterator (stvara privremeni objekt)
    Person(const string& i, const string& p) : ime(i), prezime(p) {}

    const string& getIme() const { return ime; }
    const string& getPrezime() const { return prezime; }

    // Operatori su friend jer je lijevi operand tok (ne Person), a trebaju
    // pristup privatnim clanovima. operator>> prima Person& jer ga puni,
    // operator<< prima const Person& jer ga samo cita.
    friend istream& operator>>(istream& is, Person& p) {
        return is >> p.ime >> p.prezime;        // "Ime Prezime" - dva stringa odvojena razmakom
    }
    friend ostream& operator<<(ostream& os, const Person& p) {
        return os << p.ime << ' ' << p.prezime;
    }
};

// Ucitava osobe iz datoteke pomocu std::copy + istream_iterator<Person>.
// Baca iznimku ako datoteku nije moguce otvoriti.
vector<Person> ucitaj(const string& naziv) {
    ifstream dat(naziv);
    if (!dat)
        throw runtime_error("Datoteka '" + naziv + "' ne postoji!");

    vector<Person> osobe;
    // istream_iterator<Person> poziva operator>> sve dok citanje ne zakaze (kraj datoteke);
    // istream_iterator<Person>() je "end" iterator. back_inserter dodaje push_back-om.
    copy(istream_iterator<Person>(dat), istream_iterator<Person>(), back_inserter(osobe));
    return osobe;
}

// Sortira vektor po prezimenu pomocu std::sort i lambde; kod jednakih
// prezimena odlucuje ime (deterministican redoslijed).
void sortirajPoPrezimenu(vector<Person>& osobe) {
    sort(osobe.begin(), osobe.end(), [](const Person& a, const Person& b) {
        if (a.getPrezime() != b.getPrezime())
            return a.getPrezime() < b.getPrezime();
        return a.getIme() < b.getIme();
    });
}

// Ispisuje vektor u konzolu pomocu std::copy + ostream_iterator<Person>
// (drugi argument je separator koji se pise iza SVAKOG elementa).
void ispisi(const vector<Person>& osobe) {
    copy(osobe.begin(), osobe.end(), ostream_iterator<Person>(cout, "\n"));
}

int main() {
    try {
        vector<Person> osobe = ucitaj("names.txt");
        cout << "Ucitano " << osobe.size() << " osoba:\n";
        ispisi(osobe);

        sortirajPoPrezimenu(osobe);
        cout << "\nSortirano po prezimenu:\n";
        ispisi(osobe);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke - datoteka koja ne postoji
    try {
        vector<Person> osobe = ucitaj("nepostojeca.txt");
        ispisi(osobe);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
