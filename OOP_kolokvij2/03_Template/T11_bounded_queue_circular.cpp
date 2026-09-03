// ============================================================
// Zadatak T11 - BoundedQueue<T, N> (kruzni red)   (Template, zadatak 11)
// Tezina: ***  (tesko)
// Pojmovi: template klasa s ne-tipskim parametrom (size_t N), kruzni buffer
//          (modulo indeksiranje), std::overflow_error / std::underflow_error,
//          front() vraca referencu, const metode, static_assert
// ------------------------------------------------------------
// Template klasa BoundedQueue<T, N> je red (FIFO) fiksne velicine N ostvaren
// kruznim bufferom: push() dodaje na kraj (overflow_error ako je pun), pop()
// skida s pocetka (underflow_error ako je prazan), front() vraca referencu na
// prvi element. Uz to: empty(), full(), size(). U main-u se demonstrira rad s
// BoundedQueue<std::string, 4> ukljucujuci obje iznimke i "kruzenje" indeksa.
// ============================================================
#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// N je NE-TIPSKI template parametar: velicina reda je dio tipa i poznata je
// vec pri prevodjenju, pa se spremnik moze drzati kao obicno polje T data[N]
// (bez new/delete -> nema potrebe za pravilom trojke).
template <typename T, size_t N>
class BoundedQueue {
    static_assert(N > 0, "BoundedQueue: velicina N mora biti veca od 0");

    // KRUZNI BUFFER: elementi zauzimaju indekse head, head+1, ... (modulo N).
    // Nakon pop() se pocetak samo pomakne, nista se ne kopira, a oslobodjeno
    // mjesto na pocetku polja ponovno koristi sljedeci push().
    T data[N];      // fiksni spremnik (T mora imati zadani konstruktor)
    size_t head;    // indeks prvog elementa (odavde se skida)
    size_t count;   // trenutni broj elemenata

    // indeks na koji dolazi sljedeci novi element (kraj reda, modulo N)
    size_t tailIndex() const { return (head + count) % N; }

public:
    BoundedQueue() : head(0), count(0) {}

    // Dodavanje na kraj; pun red -> overflow_error (prelijevanje), red ostaje
    // nepromijenjen jer se provjera radi PRIJE upisa.
    void push(const T& x) {
        if (full())
            throw overflow_error("push(): red je pun (N = " + to_string(N) + ")");
        data[tailIndex()] = x;
        ++count;
    }

    // Skidanje s pocetka; prazan red -> underflow_error (podlijevanje).
    // Kao i std::queue, pop() ne vraca element - prvo se cita front().
    void pop() {
        if (empty())
            throw underflow_error("pop(): red je prazan");
        head = (head + 1) % N;   // pocetak "krene u krug" kad dodje do N
        --count;
    }

    // Vraca REFERENCU na prvi element pa se on preko nje moze i mijenjati
    // (q.front() += "!"). Nad praznim redom nema sto vratiti -> iznimka.
    T& front() {
        if (empty())
            throw underflow_error("front(): red je prazan");
        return data[head];
    }
    // const verzija: da front() radi i nad const BoundedQueue (npr. u const&
    // parametru funkcije); vraca const referencu jer se objekt ne smije mijenjati.
    const T& front() const {
        if (empty())
            throw underflow_error("front(): red je prazan");
        return data[head];
    }

    bool empty() const { return count == 0; }
    bool full() const { return count == N; }
    size_t size() const { return count; }

    // Ispis logickog sadrzaja (od prvog prema zadnjem, modulo indeksiranje).
    // friend jer je lijevi operand ostream, a treba pristup privatnim clanovima.
    friend ostream& operator<<(ostream& os, const BoundedQueue& q) {
        os << "[";
        for (size_t i = 0; i < q.count; ++i) {
            if (i > 0) os << ", ";
            os << q.data[(q.head + i) % N];
        }
        return os << "] (" << q.count << "/" << N << ")";
    }

    // Pomocni ispis FIZICKOG rasporeda u polju - samo da se vidi kruzenje.
    // Mjesto i je zauzeto ako je udaljeno manje od count koraka od head-a.
    void ispisiSpremnik(ostream& os) const {
        os << "spremnik:";
        for (size_t i = 0; i < N; ++i) {
            bool zauzeto = (i + N - head) % N < count;
            os << " [" << i << "]=";
            if (zauzeto) os << data[i];
            else         os << "-";   // slobodno (moze sadrzavati stari, "mrtvi" podatak)
        }
        os << "  head=" << head << '\n';
    }
};

int main() {
    BoundedQueue<string, 4> red;
    cout << boolalpha;
    cout << "Novi red: " << red << ", prazan? " << red.empty() << '\n';

    // punjenje do vrha
    const string imena[] = { "Ana", "Marko", "Ivana", "Petar" };
    for (const string& ime : imena) {
        red.push(ime);
        cout << "push(" << ime << ")  ->  " << red << '\n';
    }
    cout << "Pun? " << red.full() << ", front = " << red.front()
         << ", size = " << red.size() << '\n';

    // 5. push u pun red -> overflow_error, red ostaje isti
    try {
        red.push("Luka");
        cout << "Ovo se nece ispisati.\n";
    } catch (const overflow_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // pop() skida s pocetka: head se pomice, elementi se NE kopiraju
    red.pop();
    red.pop();
    cout << "Nakon 2x pop(): " << red << ", front = " << red.front() << '\n';
    red.ispisiSpremnik(cout);

    // KRUZENJE: novi elementi idu na oslobodjena mjesta [0] i [1] na pocetku
    // polja, ali logicki su i dalje na KRAJU reda (FIFO ostaje ocuvan)
    red.push("Luka");
    red.push("Maja");
    cout << "push(Luka), push(Maja): " << red << '\n';
    red.ispisiSpremnik(cout);

    // front() vraca T& pa se prvi element moze mijenjati na mjestu
    red.front() += " (VIP)";
    cout << "Nakon front() += \" (VIP)\": " << red << '\n';

    // praznjenje: elementi izlaze redoslijedom kojim su usli
    cout << "Praznjenje:";
    while (!red.empty()) {
        cout << ' ' << red.front();
        red.pop();
    }
    cout << "  ->  " << red << ", prazan? " << red.empty() << '\n';

    // pop() i front() nad praznim redom -> underflow_error
    try {
        red.pop();
        cout << "Ovo se nece ispisati.\n";
    } catch (const underflow_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    try {
        string prvi = red.front();   // baca iznimku prije nego ista ispisemo
        cout << "front = " << prvi << '\n';
    } catch (const underflow_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // obje iznimke nasljedjuju std::runtime_error pa ih se moze uhvatiti i skupno
    try {
        BoundedQueue<int, 2> mali;
        mali.push(1);
        mali.push(2);
        mali.push(3);
    } catch (const runtime_error& e) {
        cout << "Greska (runtime_error): " << e.what() << '\n';
    }

    return 0;
}
