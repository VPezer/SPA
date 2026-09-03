// ============================================================
// Zadatak O01 - Document (unique_ptr)   (Ostale teme, zadatak 1)
// Tezina: *  (lako)
// Pojmovi: std::unique_ptr, std::make_unique, vector pametnih pokazivaca,
//          std::move (unique_ptr se ne moze kopirati), RAII / automatsko
//          oslobadjanje memorije, const metoda
// ------------------------------------------------------------
// Klasa Document ima konstruktor koji prima string (sadrzaj) i metodu
// print() koja ga ispisuje. U main-u se dinamicki stvara vise dokumenata
// preko std::unique_ptr, spremaju se u vector i ispisuju iteracijom.
// Memorija se oslobadja automatski - nema new/delete u kodu.
// ============================================================
#include <iostream>
#include <memory>    // unique_ptr, make_unique
#include <string>
#include <utility>   // move
#include <vector>
using namespace std;

class Document {
    string sadrzaj;

public:
    // explicit: sprjecava tihu pretvorbu string -> Document
    explicit Document(const string& s) : sadrzaj(s) {}

    // const: ispis ne mijenja dokument
    void print() const {
        cout << "Dokument: " << sadrzaj << endl;
    }
};

int main() {
    // vector pametnih pokazivaca: svaki unique_ptr je JEDINI vlasnik
    // svog Document objekta na heapu
    vector<unique_ptr<Document>> dokumenti;

    // make_unique = new Document(...) umotan u unique_ptr (bez golog new)
    dokumenti.push_back(make_unique<Document>("Ugovor o radu"));
    dokumenti.push_back(make_unique<Document>("Zapisnik sa sastanka"));
    dokumenti.push_back(make_unique<Document>("Izvjestaj za rujan"));

    // unique_ptr se NE moze kopirati (samo jedan vlasnik), pa se u vector
    // prebacuje sa std::move - nakon toga je 'd' prazan (nullptr)
    unique_ptr<Document> d = make_unique<Document>("Ponuda br. 17");
    dokumenti.push_back(std::move(d));

    cout << "Broj dokumenata: " << dokumenti.size() << endl;

    // const auto&: ne kopiramo unique_ptr (ne bi ni proslo), samo ga citamo
    for (const auto& dok : dokumenti)
        dok->print();

    // Na kraju main-a vector unistava svoje unique_ptr-ove, a svaki od njih
    // automatski poziva delete nad svojim Document objektom - nema curenja
    // memorije i nema rucnog delete.
    return 0;
}
