// ============================================================
// Zadatak A05 - Storage / CloudStorage / LocalStorage   (Apstraktne klase i interface, zadatak 5)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, virtualne metode s podrazumijevanom implementacijom, std::map, iznimke, operator<< preko virtualnog print()
// ------------------------------------------------------------
// Apstraktna klasa Storage predstavlja spremnik podataka (kljuc -> sadrzaj)
// ogranicenog kapaciteta u bajtovima. LocalStorage je obican disk, a
// CloudStorage svaki podatak cuva u vise kopija (replika) pa mu podatak
// zauzima vise prostora. Pohrana je store(), dohvat retrieve(), ispis ide
// preko operator<<, a capacity() vraca preostali prostor.
// ============================================================
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class Storage {
protected:
    string name;
    size_t maxSize;                 // ukupni kapacitet u bajtovima
    map<string, string> items;      // kljuc (ime podatka) -> sadrzaj

    // koliko bajtova sadrzaja je pohranjeno (bez obzira na replike)
    size_t used() const {
        size_t sum = 0;
        for (const auto& p : items) sum += p.second.size();
        return sum;
    }
public:
    Storage(const string& name, size_t maxSize) : name(name), maxSize(maxSize) {}
    virtual ~Storage() {}           // brisanje preko Storage* -> virtualni destruktor

    // cisto virtualna: pravilo "ima li mjesta" ovisi o vrsti spremnika,
    // pa svaka izvedena klasa mora sama implementirati pohranu
    virtual void store(const string& key, const string& value) = 0;

    // dohvat je jednak za sve spremnike, pa ga implementira bazna klasa
    string retrieve(const string& key) const {
        auto it = items.find(key);
        if (it == items.end())
            throw out_of_range("nema podatka s kljucem '" + key + "' u spremniku " + name);
        return it->second;
    }

    // preostali prostor; virtualna jer CloudStorage racuna zauzece drukcije
    virtual size_t capacity() const { return maxSize - used(); }

    const string& getName() const { return name; }

    // zajednicki dio ispisa; izvedene klase dodaju svoje zaglavlje
    virtual void print(ostream& os) const {
        os << name << " (" << maxSize << " B, preostalo " << capacity() << " B)";
        for (const auto& p : items)
            os << "\n    " << p.first << " [" << p.second.size() << " B]";
    }

    // operator<< nije clanska funkcija pa ne moze biti virtualan;
    // kao friend samo delegira na virtualni print()
    friend ostream& operator<<(ostream& os, const Storage& s) {
        s.print(os);
        return os;
    }
};

// Lokalni disk: podatak zauzima tocno onoliko koliko je velik
class LocalStorage : public Storage {
    string path;
public:
    LocalStorage(const string& path, size_t maxSize)
        : Storage("Lokalni disk " + path, maxSize), path(path) {}

    void store(const string& key, const string& value) override {
        if (items.count(key))
            throw invalid_argument("podatak '" + key + "' vec postoji u spremniku " + name);
        if (value.size() > capacity())
            throw runtime_error("nema dovoljno prostora na " + name + " za '" + key + "'");
        items[key] = value;
    }

    void print(ostream& os) const override {
        os << "[Local] ";
        Storage::print(os);
    }
};

// Oblak: radi sigurnosti svaki podatak cuva u 'replicas' kopija,
// pa mu stvarno zauzece iznosi replicas puta velicina sadrzaja
class CloudStorage : public Storage {
    string provider;
    size_t replicas;
public:
    CloudStorage(const string& provider, size_t maxSize, size_t replicas)
        : Storage("Oblak " + provider, maxSize), provider(provider), replicas(replicas) {}

    // nadjacana verzija: zauzece se mnozi brojem replika
    size_t capacity() const override { return maxSize - used() * replicas; }

    void store(const string& key, const string& value) override {
        if (items.count(key))
            throw invalid_argument("podatak '" + key + "' vec postoji u spremniku " + name);
        if (value.size() * replicas > capacity())
            throw runtime_error("nema dovoljno prostora u " + name + " za '" + key + "'");
        items[key] = value;
    }

    void print(ostream& os) const override {
        os << "[Cloud] ";
        Storage::print(os);
        os << "\n    (svaki podatak u " << replicas << " kopije)";
    }
};

int main() {
    // Storage s("x", 10);   // GRESKA: apstraktna klasa se ne moze instancirati

    LocalStorage disk("D:/podaci", 64);      // 64 bajta
    CloudStorage oblak("Dropbox", 100, 2);   // 100 bajtova, svaki podatak u 2 kopije

    // pokazivaci na baznu klasu: iste operacije za obje vrste spremnika
    vector<Storage*> spremnici;
    spremnici.push_back(&disk);
    spremnici.push_back(&oblak);

    // 1) pohrana - polimorfno, prema stvarnom tipu spremnika
    for (Storage* s : spremnici) {
        s->store("biljeska.txt", "Kupiti mlijeko i kruh.");   // 22 B
        s->store("pin", "1234");                               //  4 B
    }
    cout << "Stanje nakon pohrane:" << endl;
    for (const Storage* s : spremnici) cout << "  " << *s << endl;

    // 2) dohvat podataka
    cout << "\nDohvat:" << endl;
    cout << "  disk  / biljeska.txt -> " << disk.retrieve("biljeska.txt") << endl;
    cout << "  oblak / pin          -> " << oblak.retrieve("pin") << endl;

    // 3) preostali prostor: isti podaci, razlicito zauzece
    cout << "\nPreostali prostor:" << endl;
    for (const Storage* s : spremnici)
        cout << "  " << s->getName() << ": " << s->capacity() << " B" << endl;

    // 4) podatak od 30 B stane na disk (38 B slobodno), ali ne u oblak (2 x 30 > 48)
    cout << "\nPohrana podatka od 30 B:" << endl;
    for (Storage* s : spremnici) {
        try {
            s->store("slika.jpg", string(30, '#'));
            cout << "  OK     -> " << s->getName() << ", preostalo " << s->capacity() << " B" << endl;
        } catch (const runtime_error& e) {
            cout << "  Greska -> " << e.what() << endl;
        }
    }

    // 5) ostale greske: nepostojeci kljuc i duplikat kljuca
    cout << "\nDohvat nepostojeceg kljuca:" << endl;
    try {
        cout << disk.retrieve("tajna.txt") << endl;
    } catch (const out_of_range& e) {
        cout << "  Greska -> " << e.what() << endl;
    }
    cout << "\nPohrana pod postojecim kljucem:" << endl;
    try {
        oblak.store("pin", "0000");
    } catch (const invalid_argument& e) {
        cout << "  Greska -> " << e.what() << endl;
    }

    cout << "\nZavrsno stanje:" << endl;
    for (const Storage* s : spremnici) cout << "  " << *s << endl;

    return 0;   // objekti su na stogu, nema rucnog brisanja
}
