// ============================================================
// Zadatak A04b - BankAccount / SavingsAccount / CheckingAccount   (Apstraktne klase i interface, zadatak 4b)
// Tezina: **  (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, polimorfizam, iznimke, virtualni destruktor, operator<< preko virtualnog print()
// ------------------------------------------------------------
// Apstraktna klasa BankAccount cuva vlasnika i (inicijalno) stanje te
// propisuje cisto virtualne metode deposit() i withdraw(). SavingsAccount
// ima kamatnu stopu (addInterest()) i ne smije u minus, a CheckingAccount
// ima dozvoljeni minus do kojeg withdraw() smije spustiti stanje. Racuni se
// koriste preko pokazivaca na baznu klasu, nedozvoljene operacije bacaju iznimke.
// ============================================================
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class BankAccount {
protected:                       // izvedene klase mijenjaju stanje u deposit/withdraw
    string owner;
    double balance;              // inicijalno stanje se zadaje u konstruktoru

    // zajednicka provjera za sve racune: iznos mora biti pozitivan
    static void provjeriIznos(double amount) {
        if (amount <= 0.0)
            throw invalid_argument("iznos mora biti pozitivan");
    }
public:
    BankAccount(const string& owner, double initialBalance)
        : owner(owner), balance(initialBalance) {}

    // objekti se brisu preko BankAccount* -> destruktor mora biti virtualan
    virtual ~BankAccount() {}

    // cisto virtualne metode (= 0): pravila uplate/isplate ovise o vrsti racuna,
    // pa ih bazna klasa samo propisuje, a klasa time postaje apstraktna
    virtual void deposit(double amount) = 0;
    virtual void withdraw(double amount) = 0;

    double getBalance() const { return balance; }
    const string& getOwner() const { return owner; }

    // zajednicki dio ispisa; izvedene klase ga prosiruju svojim podacima
    virtual void print(ostream& os) const {
        os << owner << ": stanje = " << balance << " EUR";
    }

    // operator<< ne moze biti virtualan (nije clanska funkcija), pa je friend
    // koji delegira na virtualni print() - ispis ovisi o stvarnom tipu racuna
    friend ostream& operator<<(ostream& os, const BankAccount& a) {
        a.print(os);
        return os;
    }
};

// Stedni racun: ima kamatnu stopu, ali nikad ne smije otici u minus
class SavingsAccount : public BankAccount {
    double interestRate;         // kamata u postocima, npr. 2.5 znaci 2.5 %
public:
    SavingsAccount(const string& owner, double initialBalance, double interestRate)
        : BankAccount(owner, initialBalance), interestRate(interestRate) {}

    void deposit(double amount) override {
        provjeriIznos(amount);
        balance += amount;
    }

    // isplata je dozvoljena samo do visine stanja
    void withdraw(double amount) override {
        provjeriIznos(amount);
        if (amount > balance)
            throw runtime_error("nedovoljno sredstava na stednji (" + owner + ")");
        balance -= amount;
    }

    // pripis kamate: stanje se uveca za interestRate posto
    void addInterest() {
        balance += balance * interestRate / 100.0;
    }

    void print(ostream& os) const override {
        os << "[Stednja] ";
        BankAccount::print(os);              // zajednicki dio iz bazne klase
        os << ", kamata " << interestRate << " %";
    }
};

// Tekuci racun: smije u minus, ali najvise do dozvoljenog limita
class CheckingAccount : public BankAccount {
    double overdraftLimit;       // dozvoljeni minus (pozitivan broj), npr. 500 -> stanje do -500
public:
    CheckingAccount(const string& owner, double initialBalance, double overdraftLimit)
        : BankAccount(owner, initialBalance), overdraftLimit(overdraftLimit) {}

    void deposit(double amount) override {
        provjeriIznos(amount);
        balance += amount;
    }

    // stanje nakon isplate ne smije pasti ispod -overdraftLimit
    void withdraw(double amount) override {
        provjeriIznos(amount);
        if (balance - amount < -overdraftLimit)
            throw runtime_error("prekoracen dozvoljeni minus (" + owner + ")");
        balance -= amount;
    }

    void print(ostream& os) const override {
        os << "[Tekuci]  ";
        BankAccount::print(os);
        os << ", dozvoljeni minus " << overdraftLimit << " EUR";
    }
};

int main() {
    cout << fixed << setprecision(2);

    // BankAccount b("X", 0.0);   // GRESKA: apstraktna klasa se ne moze instancirati

    // izvedene pokazivace cuvamo i zasebno jer addInterest() postoji samo na stednji
    SavingsAccount* stednja = new SavingsAccount("Ana Anic", 500.0, 2.5);
    CheckingAccount* tekuci = new CheckingAccount("Ivo Ivic", 200.0, 500.0);

    // vektor pokazivaca na BAZNU klasu - u njemu su obje vrste racuna
    vector<BankAccount*> racuni;
    racuni.push_back(stednja);
    racuni.push_back(tekuci);

    cout << "Pocetno stanje:" << endl;
    for (const BankAccount* r : racuni) cout << "  " << *r << endl;

    // polimorfizam: deposit/withdraw se biraju prema STVARNOM tipu objekta
    for (BankAccount* r : racuni) {
        r->deposit(300.0);
        r->withdraw(150.0);
    }
    cout << "\nNakon uplate 300 i isplate 150:" << endl;
    for (const BankAccount* r : racuni) cout << "  " << *r << endl;

    // isplata veca od stanja: stednja je odbija, tekuci ulazi u dozvoljeni minus
    cout << "\nIsplata 700 sa svakog racuna:" << endl;
    for (BankAccount* r : racuni) {
        try {
            r->withdraw(700.0);
            cout << "  OK     -> " << *r << endl;
        } catch (const runtime_error& e) {
            cout << "  Greska -> " << e.what() << endl;
        }
    }

    // tekuci je na -350; jos 200 bi ga spustilo na -550, sto je ispod limita -500
    cout << "\nJos 200 s tekuceg racuna:" << endl;
    try {
        tekuci->withdraw(200.0);
        cout << "  OK     -> " << *tekuci << endl;
    } catch (const runtime_error& e) {
        cout << "  Greska -> " << e.what() << endl;
    }

    // kamata postoji samo na stednji, pa se zove preko SavingsAccount*
    cout << "\nPripis kamate na stednju:" << endl;
    stednja->addInterest();
    cout << "  " << *stednja << endl;

    // negativan iznos - provjera je zajednicka za sve racune
    cout << "\nUplata negativnog iznosa:" << endl;
    try {
        racuni[0]->deposit(-50.0);
    } catch (const invalid_argument& e) {
        cout << "  Greska -> " << e.what() << endl;
    }

    cout << "\nZavrsno stanje:" << endl;
    for (const BankAccount* r : racuni) cout << "  " << *r << endl;

    // sve sto je stvoreno s new mora se obrisati; virtualni destruktor
    // osigurava da se preko BankAccount* obrise cijeli objekt
    for (BankAccount* r : racuni) delete r;
    racuni.clear();

    return 0;
}
