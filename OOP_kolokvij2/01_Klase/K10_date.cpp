// ============================================================
// Zadatak K10 - Date   (Klase, zadatak 10)
// Tezina: ***  (tesko)
// Pojmovi: klasa, validacija u konstruktoru, iznimke (invalid_argument),
//          prijestupna godina, static clanske funkcije,
//          preopterecenje operatora (<, ==, prefiksni ++), friend operator<<
// ------------------------------------------------------------
// Klasa Date(y, m, d) u konstruktoru provjerava ispravnost datuma
// (mjesec 1-12, dan 1-days_in_month uz pravilo prijestupne godine) i za
// neispravan datum baca std::invalid_argument. Ima kronoloske usporedbe
// < i == te prefiksni ++ koji prelazi na sljedeci dan (uz prijelaz
// mjeseca i godine). U main-u se testira 29.2. u prijestupnoj i
// neprijestupnoj godini, 1900/2000, prijelaz 31.12. -> 1.1. i usporedbe.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Date {
private:
    int godina, mjesec, dan;

public:
    // static: ovise samo o argumentima, a ne o konkretnom objektu, pa se
    // mogu pozvati i bez objekta (Date::is_leap(2024)) i u konstruktoru.
    // Prijestupna: djeljiva s 4 i nije djeljiva sa 100, osim ako je djeljiva s 400.
    static bool is_leap(int y) {
        return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    }

    // Pretpostavlja ispravan mjesec (1-12); veljaca ovisi o godini
    static int days_in_month(int y, int m) {
        static const int dani[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if (m == 2 && is_leap(y)) return 29;
        return dani[m - 1];
    }

    // Provjera ispravnosti. Redoslijed uvjeta je bitan: days_in_month se
    // poziva tek kada znamo da je mjesec u rasponu (kratki spoj &&).
    static bool is_valid(int y, int m, int d) {
        return m >= 1 && m <= 12 && d >= 1 && d <= days_in_month(y, m);
    }

    // Konstruktor validira datum; neispravan datum -> iznimka.
    // Tako nikad ne postoji objekt Date s neispravnim vrijednostima.
    Date(int y, int m, int d) : godina(y), mjesec(m), dan(d) {
        if (!is_valid(y, m, d))
            throw invalid_argument("Neispravan datum: " + to_string(d) + "." +
                                   to_string(m) + "." + to_string(y) + ".");
    }

    // Kronoloska usporedba: odlucuje godina, pa mjesec, pa dan.
    // const: usporedba ne mijenja operande.
    bool operator<(const Date& o) const {
        if (godina != o.godina) return godina < o.godina;
        if (mjesec != o.mjesec) return mjesec < o.mjesec;
        return dan < o.dan;
    }
    bool operator==(const Date& o) const {
        return godina == o.godina && mjesec == o.mjesec && dan == o.dan;
    }
    // (ostale usporedbe lako se izvedu: != je !(a == b), > je b < a, ...)

    // Prefiksni ++ (kao ++i): mijenja objekt i vraca referencu na njega,
    // pa je moguce i ++(++d). Nema parametra - to ga razlikuje od postfiksnog.
    Date& operator++() {
        if (dan < days_in_month(godina, mjesec)) {
            ++dan;
        } else {                 // zadnji dan u mjesecu -> 1. dan sljedeceg mjeseca
            dan = 1;
            if (mjesec < 12) {
                ++mjesec;
            } else {             // 31.12. -> 1.1. sljedece godine
                mjesec = 1;
                ++godina;
            }
        }
        return *this;
    }

    // Postfiksni ++ (d++) nije trazen u zadatku, ali cesto dolazi u paru:
    // prepoznaje se po "int" parametru koji se ne koristi; vraca STARU
    // vrijednost (kopiju), pa se vraca po vrijednosti, a ne referencom.
    Date operator++(int) {
        Date stari = *this;
        ++(*this);               // iskoristimo vec napisani prefiksni ++
        return stari;
    }

    // Ispis d.m.gggg. - friend jer je lijevi operand ostream (ne moze biti
    // clanska funkcija), a treba pristup privatnim clanovima.
    friend ostream& operator<<(ostream& os, const Date& dt) {
        return os << dt.dan << '.' << dt.mjesec << '.' << dt.godina << '.';
    }
};

int main() {
    cout << boolalpha;

    // Pravilo prijestupne godine: 2024 da, 2023 ne, 1900 ne (djeljiva sa 100), 2000 da (s 400)
    cout << "Prijestupne godine: 2024 -> " << Date::is_leap(2024)
         << ", 2023 -> " << Date::is_leap(2023)
         << ", 1900 -> " << Date::is_leap(1900)
         << ", 2000 -> " << Date::is_leap(2000) << endl;

    // Validacija u konstruktoru: 29.2. u prijestupnoj / neprijestupnoj godini i drugi rubni slucajevi
    cout << "\nValidacija datuma:" << endl;
    struct Test { int y, m, d; };
    const Test testovi[] = {
        { 2024, 2, 29 },   // prijestupna -> ispravan
        { 2023, 2, 29 },   // neprijestupna -> iznimka
        { 2000, 2, 29 },   // djeljiva s 400 -> prijestupna -> ispravan
        { 1900, 2, 29 },   // djeljiva sa 100, ne s 400 -> iznimka
        { 2024, 4, 31 },   // travanj ima 30 dana -> iznimka
        { 2024, 13, 1 },   // mjesec izvan raspona -> iznimka
        { 2024, 1, 0 }     // dan izvan raspona -> iznimka
    };
    for (const Test& t : testovi) {
        try {
            Date d(t.y, t.m, t.d);
            cout << d << " je ispravan datum" << endl;
        } catch (const invalid_argument& e) {
            cout << "Greska: " << e.what() << endl;
        }
    }

    // Prefiksni ++: prijelaz dana, mjeseca i godine
    cout << "\nPrefiksni ++ (sljedeci dan):" << endl;
    const Date pocetni[] = {
        Date(2024, 2, 28),    // prijestupna: -> 29.2.2024.
        Date(2024, 2, 29),    // -> 1.3.2024.
        Date(2023, 2, 28),    // neprijestupna: -> 1.3.2023.
        Date(2024, 4, 30),    // -> 1.5.2024.
        Date(2023, 12, 31)    // -> 1.1.2024. (nova godina)
    };
    for (Date d : pocetni) {   // radimo na kopiji, originalni niz ostaje nepromijenjen
        cout << d << " -> ";
        ++d;
        cout << d << endl;
    }

    // Kronoloske usporedbe
    cout << "\nUsporedbe:" << endl;
    Date a(2024, 2, 29), b(2024, 3, 1), c(2024, 2, 29);
    cout << a << " < " << b << " : " << (a < b) << endl;     // true
    cout << b << " < " << a << " : " << (b < a) << endl;     // false
    cout << a << " == " << c << " : " << (a == c) << endl;   // true
    cout << a << " == " << b << " : " << (a == b) << endl;   // false

    Date staraGodina(2023, 12, 31), novaGodina(2024, 1, 1);
    cout << staraGodina << " < " << novaGodina << " : " << (staraGodina < novaGodina) << endl;  // true
    ++staraGodina;   // 31.12.2023. + 1 dan
    cout << "31.12.2023. + 1 dan = " << staraGodina
         << ", == 1.1.2024. : " << (staraGodina == novaGodina) << endl;                   // true

    // Postfiksni ++ za usporedbu: izraz vraca staru vrijednost, objekt se ipak poveca.
    // Rezultat p++ spremamo u varijablu umjesto da p++ i p pisemo u istom cout
    // izrazu: redoslijed evaluacije operanada od << propisan je tek od C++17.
    Date p(2024, 12, 31);
    const Date vraceno = p++;
    cout << "p++ vraca " << vraceno << ", p je sada " << p << endl;   // 31.12.2024., 1.1.2025.

    return 0;
}
