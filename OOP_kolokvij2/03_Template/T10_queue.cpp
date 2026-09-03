// ============================================================
// Zadatak T10 - Queue   (Template, zadatak 10)
// Tezina: **  (srednje)
// Pojmovi: template klasa, jednostruko vezana lista (head/tail), pravilo trojke,
//          iznimke (std::out_of_range), const metode, try/catch
// ------------------------------------------------------------
// Template klasa Queue<T> je red (FIFO) ostvaren vezanom listom: enqueue()
// dodaje na kraj, dequeue() skida s pocetka i vraca element, front() vraca
// prvi element. dequeue() i front() nad praznim redom bacaju iznimku.
// Klasa posjeduje cvorove pa ima destruktor, kopirajuci konstruktor i operator=.
// ============================================================
#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

template <typename T>
class Queue {
    // Cvor jednostruko vezane liste: red je lanac cvorova od pocetka do kraja.
    struct Node {
        T value;
        Node* next;
        Node(const T& v) : value(v), next(nullptr) {}
    };

    Node* head;   // pocetak reda - odavde se skida (dequeue)
    Node* tail;   // kraj reda    - ovdje se dodaje (enqueue)
    size_t n;     // broj elemenata (da size() bude O(1))

    // Zajednicka provjera za dequeue() i front().
    void provjeriNijePrazan(const string& metoda) const {
        if (empty())
            throw out_of_range(metoda + ": red je prazan");
    }

public:
    Queue() : head(nullptr), tail(nullptr), n(0) {}

    // Klasa dinamicki alocira cvorove -> PRAVILO TROJKE: bez vlastitog kopiranja
    // dva bi reda dijelila iste cvorove i destruktor bi ih brisao dvaput.
    ~Queue() { clear(); }

    Queue(const Queue& d) : head(nullptr), tail(nullptr), n(0) {
        for (Node* p = d.head; p != nullptr; p = p->next)
            enqueue(p->value);           // kopija dobiva VLASTITE cvorove
    }

    Queue& operator=(const Queue& d) {
        if (this != &d) {                // zastita od q = q (inace bismo obrisali izvor)
            clear();
            for (Node* p = d.head; p != nullptr; p = p->next)
                enqueue(p->value);
        }
        return *this;
    }

    // Dodavanje na kraj reda: O(1) zahvaljujuci pokazivacu tail.
    void enqueue(const T& x) {
        Node* novi = new Node(x);
        if (empty())
            head = novi;                 // prvi element je i pocetak i kraj
        else
            tail->next = novi;
        tail = novi;
        ++n;
    }

    // Skidanje s pocetka reda; vraca skinuti element.
    // (std::queue umjesto toga ima pop() bez povratne vrijednosti + front().)
    T dequeue() {
        provjeriNijePrazan("dequeue()");
        Node* stari = head;
        T vrijednost = stari->value;     // kopiramo PRIJE brisanja cvora
        head = head->next;
        if (head == nullptr)
            tail = nullptr;              // red je ostao prazan
        delete stari;
        --n;
        return vrijednost;
    }

    // Prvi element bez skidanja; const jer ne mijenja red.
    const T& front() const {
        provjeriNijePrazan("front()");
        return head->value;
    }

    bool empty() const { return head == nullptr; }
    size_t size() const { return n; }

    // Brise sve cvorove; koristi se u destruktoru i operatoru =.
    void clear() {
        while (head != nullptr) {
            Node* sljedeci = head->next; // zapamti prije delete!
            delete head;
            head = sljedeci;
        }
        tail = nullptr;
        n = 0;
    }
};

int main() {
    Queue<int> q;
    cout << boolalpha;
    cout << "Prazan red? " << q.empty() << '\n';

    for (int i = 1; i <= 4; ++i) {
        q.enqueue(i * 10);
        cout << "enqueue(" << i * 10 << ")  ->  front = " << q.front()
             << ", velicina = " << q.size() << '\n';
    }

    // kopije su neovisne o originalu (kopirajuci konstruktor i operator=)
    Queue<int> kopija(q);
    Queue<int> druga;
    druga = q;

    // dequeue(): elementi izlaze istim redoslijedom kojim su usli (FIFO)
    cout << "Skidanje s pocetka: ";
    while (!q.empty())
        cout << q.dequeue() << ' ';
    cout << '\n';
    cout << "Original prazan? " << q.empty()
         << " | kopija: " << kopija.size() << " elemenata, front = " << kopija.front()
         << " | druga: " << druga.size() << " elemenata, front = " << druga.front() << '\n';

    // dequeue() nad praznim redom -> iznimka (hvata se po const referenci)
    try {
        q.dequeue();
        cout << "Ovo se nece ispisati.\n";
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // front() nad praznim redom -> iznimka
    try {
        int prvi = q.front();   // baca iznimku prije nego ista ispisemo
        cout << "front = " << prvi << '\n';
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // isti predlozak radi i za string: red cekanja na salteru
    Queue<string> salter;
    salter.enqueue("Ana");
    salter.enqueue("Marko");
    salter.enqueue("Ivana");
    cout << "Na redu je: " << salter.front() << '\n';
    cout << "Posluzen(a): " << salter.dequeue() << '\n';
    cout << "Na redu je: " << salter.front() << ", ceka jos " << salter.size() << '\n';

    return 0;
}
