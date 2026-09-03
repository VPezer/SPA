// ============================================================
// Zadatak T12 - Red s ogranicenom velicinom   (Template, zadatak 12)
// Tezina: ** (srednje)
// Pojmovi: template klasa, kruzni buffer (modulo indeksiranje), vlastite klase
//          iznimaka (nasljedjivanje std::runtime_error), friend operator<<,
//          explicit konstruktor, const metode
// ------------------------------------------------------------
// Template klasa BoundedQueue<T> je red (FIFO) s maksimalnom velicinom zadanom
// u konstruktoru. Elementi se cuvaju u kruznom bufferu fiksne velicine:
// enqueue() dodaje na kraj (iznimka ako je red pun), dequeue() skida s
// pocetka i vraca element (iznimka ako je red prazan), front() vraca prvi
// element. Klasa nudi i size(), maxSize(), empty(), full() te ispis.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// Vlastite iznimke: nasljedjuju runtime_error pa ih se moze uhvatiti i posebno
// (catch QueueFullException) i opcenito (catch exception&, radi e.what()).
class QueueFullException : public runtime_error {
public:
    explicit QueueFullException(const string& poruka) : runtime_error(poruka) {}
};

class QueueEmptyException : public runtime_error {
public:
    explicit QueueEmptyException(const string& poruka) : runtime_error(poruka) {}
};

template <typename T>
class BoundedQueue {
    // KRUZNI BUFFER: spremnik ima fiksno 'kapacitet' mjesta. Elementi zauzimaju
    // indekse pocetak, pocetak+1, ... (modulo kapacitet) pa se nakon dequeue()
    // oslobodjeno mjesto na pocetku ponovno koristi - nista se ne pomice.
    vector<T> spremnik;
    size_t kapacitet;       // maksimalna velicina reda
    size_t pocetak;         // indeks prvog elementa (odavde se skida)
    size_t brojElemenata;   // trenutna velicina

    // indeks na koji dolazi sljedeci novi element (kraj reda)
    size_t indeksKraja() const { return (pocetak + brojElemenata) % kapacitet; }

public:
    // explicit: sprjecava tihu pretvorbu int -> BoundedQueue (npr. q = 5;)
    explicit BoundedQueue(size_t maxVelicina)
        : spremnik(maxVelicina), kapacitet(maxVelicina), pocetak(0), brojElemenata(0) {
        if (maxVelicina == 0)
            throw invalid_argument("maksimalna velicina reda mora biti veca od 0");
    }

    // Dodavanje na kraj reda; ako je red dosegao maksimalnu velicinu -> iznimka.
    void enqueue(const T& x) {
        if (full())
            throw QueueFullException("enqueue(): red je pun (max " + to_string(kapacitet) + ")");
        spremnik[indeksKraja()] = x;
        ++brojElemenata;
    }

    // Skidanje s pocetka reda; vraca skinuti element. Pocetak se "vrti" u krug.
    T dequeue() {
        if (empty())
            throw QueueEmptyException("dequeue(): red je prazan");
        T vrijednost = spremnik[pocetak];
        pocetak = (pocetak + 1) % kapacitet;
        --brojElemenata;
        return vrijednost;
    }

    // Prvi element bez skidanja; const jer ne mijenja red.
    const T& front() const {
        if (empty())
            throw QueueEmptyException("front(): red je prazan");
        return spremnik[pocetak];
    }

    size_t size() const { return brojElemenata; }
    size_t maxSize() const { return kapacitet; }
    bool empty() const { return brojElemenata == 0; }
    bool full() const { return brojElemenata == kapacitet; }

    // friend jer lijevi operand nije BoundedQueue nego ostream, a treba pristup
    // privatnim clanovima. Ispisuje od pocetka prema kraju (modulo indeksiranje).
    friend ostream& operator<<(ostream& os, const BoundedQueue& q) {
        os << "[";
        for (size_t i = 0; i < q.brojElemenata; ++i) {
            if (i > 0) os << ", ";
            os << q.spremnik[(q.pocetak + i) % q.kapacitet];
        }
        return os << "] (" << q.brojElemenata << "/" << q.kapacitet << ")";
    }
};

int main() {
    BoundedQueue<int> q(3);
    cout << boolalpha;
    cout << "Novi red: " << q << ", prazan? " << q.empty() << '\n';

    for (int i = 1; i <= 3; ++i) {
        q.enqueue(i * 10);
        cout << "enqueue(" << i * 10 << ")  ->  " << q << '\n';
    }
    cout << "Pun? " << q.full() << ", front = " << q.front() << '\n';

    // enqueue() u pun red -> iznimka, red ostaje nepromijenjen
    try {
        q.enqueue(40);
        cout << "Ovo se nece ispisati.\n";
    } catch (const QueueFullException& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // nakon dequeue() ima mjesta: novi element ide na oslobodjeno mjesto
    // na pocetku spremnika (kruzni buffer), a redoslijed ostaje FIFO
    int skinut = q.dequeue();   // prvo skinemo, pa ispisemo (ne oslanjamo se na redoslijed u lancu <<)
    cout << "dequeue() -> " << skinut << ", sada " << q << '\n';
    q.enqueue(40);
    cout << "enqueue(40) -> " << q << '\n';
    skinut = q.dequeue();
    cout << "dequeue() -> " << skinut << ", sada " << q << '\n';
    q.enqueue(50);
    cout << "enqueue(50) -> " << q << '\n';

    // praznjenje reda: elementi izlaze redoslijedom kojim su usli
    cout << "Praznjenje: ";
    while (!q.empty())
        cout << q.dequeue() << ' ';
    cout << "-> " << q << '\n';

    // dequeue() i front() nad praznim redom -> iznimka
    try {
        q.dequeue();
        cout << "Ovo se nece ispisati.\n";
    } catch (const QueueEmptyException& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    try {
        int prvi = q.front();   // baca iznimku prije nego ista ispisemo
        cout << "front = " << prvi << '\n';
    } catch (const QueueEmptyException& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // maksimalna velicina 0 nema smisla -> iznimka iz konstruktora
    try {
        BoundedQueue<int> los(0);
        cout << "Ovo se nece ispisati.\n";
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // isti predlozak radi i za string; sve iznimke reda su i std::exception
    BoundedQueue<string> cekaonica(2);
    try {
        cekaonica.enqueue("Ana");
        cekaonica.enqueue("Marko");
        cout << "Cekaonica: " << cekaonica << '\n';
        cekaonica.enqueue("Ivana");   // treci pacijent ne stane
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    string posluzen = cekaonica.dequeue();
    cout << "Na redu je: " << posluzen << ", ostaje " << cekaonica << '\n';

    return 0;
}
