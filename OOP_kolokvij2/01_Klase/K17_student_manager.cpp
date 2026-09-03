// ============================================================
// Zadatak K17 - StudentManager   (Klase, zadatak 17)
// Tezina: *  (lako)
// Pojmovi: klasa koja upravlja vectorom zapisa, struct kao zapis,
//          vector<double> u zapisu, find_if + lambda, erase preko
//          iteratora, iznimke (invalid_argument), const metode
// ------------------------------------------------------------
// Klasa StudentManager cuva studente u std::vector<Student>. Svaki
// student ima ID, ime i ocjene (vector<double>). Trazene funkcije:
// dodavanje studenta, uklanjanje studenta po ID-u i izracun prosjecne
// ocjene za svakog studenta.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>

using namespace std;

// Zapis o jednom studentu. Obican struct: nema nikakvih pravila koje
// bi trebalo cuvati (invarijanti), pa nema potrebe za private + getteri.
struct Student {
    int id;
    string ime;
    vector<double> ocjene;

    // Prosjek ovog studenta; 0.0 ako jos nema nijednu ocjenu
    // (inace bi bilo dijeljenje s nulom).
    double prosjek() const {
        if (ocjene.empty()) return 0.0;
        double zbroj = 0.0;
        for (double o : ocjene) zbroj += o;
        return zbroj / ocjene.size();
    }
};

class StudentManager {
    vector<Student> studenti;

    // Pomocna funkcija: trazi studenta po ID-u. Vraca iterator (end()
    // ako ga nema) da ga pozivatelj moze i obrisati, ne samo procitati.
    // Dvije verzije (const i ne-const) jer je treba i u const metodama.
    vector<Student>::iterator nadji(int id) {
        return find_if(studenti.begin(), studenti.end(),
                       [id](const Student& s) { return s.id == id; });
    }
    vector<Student>::const_iterator nadji(int id) const {
        return find_if(studenti.begin(), studenti.end(),
                       [id](const Student& s) { return s.id == id; });
    }

public:
    // Dodavanje studenta. ID mora biti jedinstven - duplikat je greska
    // koju javljamo iznimkom, a ne tihim preskakanjem.
    // Ocjene su neobavezne (defaultno prazan vector).
    void addStudent(int id, const string& ime,
                    const vector<double>& ocjene = vector<double>()) {
        if (nadji(id) != studenti.end())
            throw invalid_argument("student s ID-om " + to_string(id) + " vec postoji");
        studenti.push_back(Student{id, ime, ocjene});
    }

    // Uklanjanje po ID-u: find_if pronalazi zapis, erase ga brise.
    // Ako studenta nema, bacamo iznimku.
    void removeStudent(int id) {
        auto it = nadji(id);
        if (it == studenti.end())
            throw invalid_argument("student s ID-om " + to_string(id) + " ne postoji");
        studenti.erase(it);
    }

    // Prosjecna ocjena jednog studenta (po ID-u).
    double averageGrade(int id) const {
        auto it = nadji(id);
        if (it == studenti.end())
            throw invalid_argument("student s ID-om " + to_string(id) + " ne postoji");
        return it->prosjek();
    }

    // Prosjecna ocjena za SVAKOG studenta - ispis u obliku tablice.
    void printAverages() const {
        for (const Student& s : studenti) {
            cout << "  ID " << s.id << " - " << left << setw(8) << s.ime << right;
            if (s.ocjene.empty())
                cout << " prosjek: nema ocjena" << endl;
            else
                cout << " prosjek: " << s.prosjek() << endl;
        }
    }

    size_t size() const { return studenti.size(); }
};

int main()
{
    cout << fixed << setprecision(2);   // svi prosjeci na 2 decimale

    StudentManager sm;

    // dodavanje studenata
    sm.addStudent(1, "Ana",  {5.0, 4.0, 5.0});
    sm.addStudent(2, "Marko", {3.0, 2.0, 4.0, 3.0});
    sm.addStudent(3, "Ivana", {4.0, 4.0});
    sm.addStudent(4, "Petar");            // jos nema ocjena

    cout << "Studenti (" << sm.size() << ") i prosjeci:" << endl;
    sm.printAverages();

    // prosjek jednog studenta
    cout << "Prosjek studenta 2: " << sm.averageGrade(2) << endl;

    // uklanjanje po ID-u
    sm.removeStudent(2);
    cout << "\nNakon uklanjanja studenta 2 (" << sm.size() << " studenata):" << endl;
    sm.printAverages();

    // rubni slucajevi - greske se javljaju iznimkama
    try {
        sm.removeStudent(2);              // vise ne postoji
    } catch (const invalid_argument& e) {
        cout << "\nGreska: " << e.what() << endl;
    }
    try {
        sm.addStudent(1, "Ana2");         // ID 1 vec zauzet
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }
    try {
        cout << sm.averageGrade(99) << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
