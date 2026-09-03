// ============================================================
// Zadatak K11 - Domino   (Klase, zadatak 11)
// Tezina: ***  (tesko)
// Pojmovi: konstruktori (defaultni, kopirajuci, s parametrima),
//          unarni operator-, asimetricni operator==, operator>> i
//          operator<< kao friend funkcije, zadani main bez izmjena
// ------------------------------------------------------------
// Prosiriti klasu Domino {int left, right;} tako da zadani main radi:
// s tipkovnice citamo plocice dok ne nadjemo onu koja se moze staviti
// na kraj reda (d1 == d2 znaci "d1 se nastavlja na d2"), pri cemu se
// plocica smije i okrenuti (-d1 je flipana domina).
// ============================================================
#include <iostream>
#include <vector>

using namespace std;

class Domino {
    int left, right;    // u class-u su clanovi privatni po defaultu

public:
    // defaultni konstruktor - treba ga jer main radi "Domino d1;"
    Domino() : left(0), right(0) {}

    // konstruktor s dva parametra - omogucuje zapis {0, 1} u vectoru
    Domino(int l, int r) : left(l), right(r) {}

    // kopirajuci konstruktor - "Domino d2(v.back());"
    // (klasa nema dinamicku memoriju pa bi i generirani bio isti,
    //  ali zadatak trazi da ga napisemo)
    Domino(const Domino& d) : left(d.left), right(d.right) {}

    // pridruzivanje ostavljamo generirano (clanovi su obicni int-ovi), ali
    // ga eksplicitno navodimo: kad sami pisemo kopirajuci konstruktor,
    // implicitno generirano pridruzivanje je "deprecated" (pravilo tri)
    Domino& operator=(const Domino& d) = default;

    // unarni minus: vraca NOVU, okrenutu plocicu; ovu ne mijenja (const)
    Domino operator-() const { return Domino(right, left); }

    // a == b znaci "a se moze nastaviti na b", tj. lijevi broj od a
    // jednak je desnom broju od b. Relacija NIJE simetricna!
    // friend: pristupa privatnim clanovima oba operanda; const& jer
    // operande ne mijenja, a desni/lijevi moze biti i privremeni (-d1)
    friend bool operator==(const Domino& a, const Domino& b) {
        return a.left == b.right;
    }

    // ucitavanje: dva cijela broja, npr. "7 4"
    // friend jer je lijevi operand istream; d se mijenja pa nije const
    friend istream& operator>>(istream& is, Domino& d) {
        is >> d.left >> d.right;
        return is;
    }

    // ispis u obliku [left|right]
    friend ostream& operator<<(ostream& os, const Domino& d) {
        os << "[" << d.left << "|" << d.right << "]";
        return os;
    }
};

int main() {
    vector<Domino> v {{0, 1}, {1, 3}, {3, 4}};
    Domino d1, d2(v.back());        // d2 = zadnja plocica u redu, [3|4]
    while (1) {
        cin >> d1;      // (na kraju ulaza bez pogotka petlja bi se vrtjela
                        //  beskonacno; zadani main to ne provjerava)
        // NAPOMENA: u zadatku pise "d1 = d2 || -d1 == d2", ispravljeno na
        // "d1 == d2 || -d1 == d2" (pridruzivanje umjesto usporedbe je tipfeler)
        if (d1 == d2 || -d1 == d2) {   // -d1 je flipana domina
            cout << d1;
            break;
        }
    }
}
