// ============================================================
// Zadatak K08 - TimeSpan   (Klase, zadatak 8)
// Tezina: ***  (tesko)
// Pojmovi: klasa, parsiranje i validacija stringa, normalizacija,
//          preopterecenje operatora (+, -, <, ==), friend operator<<,
//          iznimke (invalid_argument), std::stoi / std::stoll, setw/setfill
// ------------------------------------------------------------
// Klasa TimeSpan predstavlja vremenski interval (sati, minute, sekunde).
// Gradi se iz (h, m, s) ili iz stringa oblika "H+:MM:SS" (sati smiju imati
// vise znamenki, MM i SS tocno dvije znamenke u [0,59], inace iznimka).
// Interno cuva ukupan broj sekundi pa su rezultati svih operacija
// automatski normalizirani (minute i sekunde u [0,59]). Negativna razlika
// (a - b kada je a < b) ispisuje se s vodecim znakom '-', npr. -00:35:20.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <cctype>

using namespace std;

class TimeSpan {
private:
    // Jedini podatak: ukupan broj sekundi (moze biti i negativan).
    // Time je normalizacija trivijalna: sati/minute/sekunde racunamo tek
    // pri ispisu, a zbrajanje, oduzimanje i usporedbe rade nad jednim brojem.
    long long ukupnoSekundi;

    // Privatni konstruktor iz ukupnih sekundi - koriste ga operatori + i -
    explicit TimeSpan(long long sekunde) : ukupnoSekundi(sekunde) {}

    // true ako je s neprazan i sadrzi iskljucivo znamenke
    static bool sveZnamenke(const string& s) {
        if (s.empty()) return false;
        for (char c : s)
            if (!isdigit(static_cast<unsigned char>(c))) return false;
        return true;
    }

public:
    // Komponente ne moraju biti u rasponu: TimeSpan(1, 70, 125) -> 02:12:05.
    // 3600LL da se mnozenje obavi u long long (bez preljeva int-a).
    TimeSpan(int h, int m, int s) : ukupnoSekundi(3600LL * h + 60LL * m + s) {}

    // Parsira "H+:MM:SS". explicit: bez tihe pretvorbe string -> TimeSpan
    // (konstruktor moze baciti iznimku, pa neka poziv bude vidljiv u kodu).
    explicit TimeSpan(const string& hhmmss) {
        const size_t n = hhmmss.size();
        // Zadnjih 6 znakova mora biti ":MM:SS", a ispred toga barem jedna znamenka
        if (n < 7 || hhmmss[n - 6] != ':' || hhmmss[n - 3] != ':')
            throw invalid_argument("Neispravan format (ocekujem H+:MM:SS): \"" + hhmmss + "\"");

        const string hh = hhmmss.substr(0, n - 6);   // sve ispred ":MM:SS"
        const string mm = hhmmss.substr(n - 5, 2);
        const string ss = hhmmss.substr(n - 2, 2);
        // Provjera znamenki prije stoi: tako stoi nikad ne dobije npr. "0a" ili "-1"
        if (!sveZnamenke(hh) || !sveZnamenke(mm) || !sveZnamenke(ss))
            throw invalid_argument("Neispravan format (ocekujem H+:MM:SS): \"" + hhmmss + "\"");

        const int m = stoi(mm);
        const int s = stoi(ss);
        if (m > 59 || s > 59)
            throw invalid_argument("Minute i sekunde moraju biti u [0,59]: \"" + hhmmss + "\"");

        ukupnoSekundi = 3600LL * stoll(hh) + 60LL * m + s;   // stoll: sati smiju biti veliki
    }

    // Aritmetika: const clanske funkcije, operandi se ne mijenjaju,
    // rezultat je novi objekt koji je automatski normaliziran.
    TimeSpan operator+(const TimeSpan& d) const {
        return TimeSpan(ukupnoSekundi + d.ukupnoSekundi);
    }
    TimeSpan operator-(const TimeSpan& d) const {
        return TimeSpan(ukupnoSekundi - d.ukupnoSekundi);
    }

    // Usporedbe su trivijalne jer je sve svedeno na jedan broj
    bool operator<(const TimeSpan& d) const { return ukupnoSekundi < d.ukupnoSekundi; }
    bool operator==(const TimeSpan& d) const { return ukupnoSekundi == d.ukupnoSekundi; }

    // Ispis HH:MM:SS s vodecim nulama; friend jer je lijevi operand ostream
    // (ne moze biti clanska funkcija), a treba pristup privatnom podatku.
    friend ostream& operator<<(ostream& os, const TimeSpan& t) {
        long long sek = t.ukupnoSekundi;
        if (sek < 0) {              // negativan interval: predznak pa apsolutna vrijednost
            os << '-';
            sek = -sek;
        }
        const char stariFill = os.fill('0');   // setfill je "ljepljiv" - pamtimo i vracamo stari
        os << setw(2) << sek / 3600 << ':'     // setw(2): "02", ali "123" ostaje cijelo
           << setw(2) << sek % 3600 / 60 << ':'
           << setw(2) << sek % 60;
        os.fill(stariFill);
        return os;
    }
};

int main() {
    // Primjeri iz zadatka
    TimeSpan a("01:20:50"), b(0, 45, 30);
    cout << "a = " << a << ", b = " << b << endl;
    cout << "a - b = " << a - b << endl;                       // 00:35:20
    cout << "a + b = " << a + b << endl;                       // 02:06:20
    cout << "a - b == 00:35:20 ? "
         << ((a - b) == TimeSpan("00:35:20") ? "da" : "ne") << endl;

    // Normalizacija komponenti izvan raspona
    cout << "TimeSpan(1, 70, 125) = " << TimeSpan(1, 70, 125) << endl;   // 02:12:05

    // Sati s vise znamenki
    TimeSpan velik("123:04:59");
    cout << "velik = " << velik
         << ", velik + 00:00:01 = " << velik + TimeSpan(0, 0, 1) << endl;  // 123:05:00

    // Negativna razlika (b < a): ispis s predznakom '-'
    cout << "b - a = " << b - a << endl;                       // -00:35:20

    // Usporedbe (zagrade su nuzne: << ima veci prioritet od < i ==)
    cout << boolalpha;
    cout << "a < b: " << (a < b) << ", b < a: " << (b < a) << endl;
    cout << "a == TimeSpan(1, 20, 50): " << (a == TimeSpan(1, 20, 50)) << endl;

    // Parsiranje: ispravni i neispravni stringovi (neispravni -> invalid_argument)
    const string primjeri[] = {
        "03:07:05", "1:02:03", "0:00:00",                       // ispravni
        "1:2:03", "01:60:00", "01:00:75", "01:00", "abc",       // neispravni
        "-01:00:00", "01:0a:00", "01:00:00:00", "01:00:00 "
    };
    for (const string& s : primjeri) {
        try {
            TimeSpan t(s);
            cout << "\"" << s << "\" -> " << t << endl;
        } catch (const invalid_argument& e) {
            cout << "Greska: " << e.what() << endl;
        }
    }

    return 0;
}
