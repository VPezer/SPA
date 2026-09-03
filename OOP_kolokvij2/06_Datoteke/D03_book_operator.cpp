// ============================================================
// Zadatak D03 - Book (operator<<, citanje iz datoteke)   (Datoteke, zadatak 3)
// Tezina: **  (srednje)
// Pojmovi: ifstream, getline, string::find/substr, preopterecenje operator<<,
//          friend funkcija, iznimke (runtime_error), vector
// ------------------------------------------------------------
// Klasa Book cuva naslov i autora knjige i ispisuje se preopterecenim
// operatorom <<. Funkcija ucitajKnjige() cita knjige iz datoteke u kojoj je
// svaki redak oblika "Naslov;Autor" i vraca vector<Book>. Ako se datoteka
// ne moze otvoriti, baca se iznimka koju main hvata i ispisuje poruku.
// ============================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

class Book {
private:
    string naslov;
    string autor;

public:
    // string primamo po const referenci da se izbjegne nepotrebno kopiranje
    Book(const string& naslov = "", const string& autor = "")
        : naslov(naslov), autor(autor) {}

    const string& getNaslov() const { return naslov; }
    const string& getAutor() const { return autor; }

    // operator<< mora biti slobodna (ne-clanska) funkcija jer je lijevi
    // operand ostream, a ne Book; friend je da smije citati privatne clanove.
    // Vraca referencu na stream kako bi se ispisi mogli ulancavati.
    friend ostream& operator<<(ostream& os, const Book& b) {
        os << "\"" << b.naslov << "\", " << b.autor;
        return os;
    }
};

// Cita knjige iz datoteke (redak = "Naslov;Autor") i vraca ih u vektoru.
// Ako datoteku nije moguce otvoriti, baca runtime_error - pozivatelj
// odlucuje sto ce s greskom (ovdje main ispisuje poruku).
vector<Book> ucitajKnjige(const string& imeDatoteke) {
    ifstream dat(imeDatoteke);
    if (!dat)
        throw runtime_error("Datoteka '" + imeDatoteke + "' ne moze biti otvorena!");

    vector<Book> knjige;
    string redak;
    // getline citamo cijeli redak jer naslov i autor sadrze razmake,
    // pa citanje s >> ne bi radilo
    while (getline(dat, redak)) {
        if (redak.empty()) continue;              // preskoci prazne retke

        size_t pos = redak.find(';');
        if (pos == string::npos) continue;        // neispravan redak - preskoci

        string naslov = redak.substr(0, pos);     // dio prije ';'
        string autor  = redak.substr(pos + 1);    // dio poslije ';'
        knjige.push_back(Book(naslov, autor));
    }
    return knjige;   // ifstream se automatski zatvara u destruktoru
}

int main() {
    // 1) uspjesno citanje postojece datoteke
    try {
        vector<Book> knjige = ucitajKnjige("knjige.txt");
        cout << "Ucitano knjiga: " << knjige.size() << endl;
        for (const Book& b : knjige)
            cout << "  " << b << endl;   // koristi preopterecen operator<<
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    cout << endl;

    // 2) datoteka koja ne postoji -> funkcija baca iznimku, ovdje je hvatamo
    try {
        vector<Book> knjige = ucitajKnjige("ne_postoji.txt");
        cout << "Ucitano knjiga: " << knjige.size() << endl;
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
