// ============================================================
// Zadatak T17 - Pair (usporedba)   (Template, zadatak 17)
// Tezina: *  (lako)
// Pojmovi: template klasa s dva parametra tipa, zadani template
//          argument (T2 = T1), const get metode, funkcija za usporedbu,
//          operator== i operator!=, friend operator<<
// ------------------------------------------------------------
// Template klasa Pair<T1, T2> cuva par vrijednosti. getFirst() i
// getSecond() vracaju elemente, isEqual() (i operator==/!=) usporedjuje
// dva para: jednaki su ako su im jednaki i prvi i drugi element.
// Testira se s int, double, string i mjesovitim parom (int, string).
// ============================================================
#include <iostream>
#include <string>

using namespace std;

// Dva parametra tipa da par moze cuvati i razlicite tipove (int, string).
// Zadani argument T2 = T1 dopusta kraci zapis Pair<int> umjesto Pair<int, int>.
template <typename T1, typename T2 = T1>
class Pair {
private:
    T1 first;
    T2 second;

public:
    Pair(const T1& f, const T2& s) : first(f), second(s) {}

    // const metode: dohvat ne mijenja par; const referenca -> bez kopiranja
    const T1& getFirst() const { return first; }
    const T2& getSecond() const { return second; }

    // Funkcija za usporedbu: parovi su jednaki kad su im jednaki oba
    // elementa. Radi za svaki tip koji ima operator== (int, double,
    // string...). Parametar je const referenca, metoda je const jer
    // ne mijenja ni jedan od dva para.
    bool isEqual(const Pair& other) const {
        return first == other.first && second == other.second;
    }

    // Operatori su samo "ljepsi" zapis iste usporedbe.
    bool operator==(const Pair& other) const { return isEqual(other); }
    bool operator!=(const Pair& other) const { return !isEqual(other); }

    // friend jer je lijevi operand ostream. Definiran unutar templata pa
    // za svaki Pair<T1,T2> nastaje obicna funkcija s pristupom privatnim
    // clanovima (bez komplicirane sintakse za friend template).
    friend ostream& operator<<(ostream& os, const Pair& p) {
        return os << "(" << p.first << ", " << p.second << ")";
    }
};

// Pomocna template funkcija: ispisuje rezultat usporedbe dva para
// bilo kojeg tipa (T1, T2 se izvode iz argumenata).
template <typename T1, typename T2>
void usporedi(const Pair<T1, T2>& a, const Pair<T1, T2>& b) {
    cout << a << " i " << b << " su "
         << (a.isEqual(b) ? "jednaki" : "razliciti") << endl;
}

int main() {
    // Pair<int> = Pair<int, int> zahvaljujuci zadanom argumentu T2 = T1
    Pair<int> a(1, 2), b(1, 2), c(2, 1);
    cout << "a = " << a << ": prvi = " << a.getFirst()
         << ", drugi = " << a.getSecond() << endl;
    usporedi(a, b);
    usporedi(a, c);       // isti elementi, drugi redoslijed -> razliciti

    Pair<double> d1(1.5, 2.25), d2(1.5, 2.5);
    usporedi(d1, d2);
    cout << "d1 != d2 ? " << (d1 != d2 ? "da" : "ne") << endl;

    // string: usporedba je osjetljiva na velika/mala slova ("Ivo" != "ivo")
    Pair<string> s1("Ana", "Ivo"), s2("Ana", "Ivo"), s3("Ana", "ivo");
    usporedi(s1, s2);
    usporedi(s1, s3);
    cout << "s1 == s2 ? " << (s1 == s2 ? "da" : "ne") << endl;

    // mjesoviti par: razliciti tipovi prvog i drugog elementa
    Pair<int, string> m1(1, "jedan"), m2(1, "jedan"), m3(2, "dva");
    cout << "m1 = " << m1 << ", drugi element ima "
         << m1.getSecond().size() << " slova" << endl;
    usporedi(m1, m2);
    usporedi(m1, m3);

    return 0;
}
