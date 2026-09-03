// ============================================================
// Zadatak K21 - Rectangle / Manager (staticka metoda)   (Klase, zadatak 21)
// Tezina: *  (lako)
// Pojmovi: staticka metoda, vector pokazivaca (bez vlasnistva),
//          const referenca kao parametar, delegiranje, zadani main bez izmjena
// ------------------------------------------------------------
// Pravokutnik ima visinu i sirinu. Rectangle::total_area je STATICKA
// metoda koja zbraja povrsine svih pravokutnika iz vektora pokazivaca.
// Klasa Manager ima metodu total_area koja samo delegira posao toj
// statickoj metodi. Zadani main mora raditi bez izmjena
// (ocekivani ispis: "Total area: 56").
// ============================================================
#include <iostream>
#include <vector>

using namespace std;

class Rectangle {
    double visina;
    double sirina;

public:
    // Redoslijed argumenata prema tekstu zadatka: visina pa sirina.
    Rectangle(double visina, double sirina) : visina(visina), sirina(sirina) {}

    double getVisina() const { return visina; }
    double getSirina() const { return sirina; }

    // Povrsina jednog pravokutnika; const jer ne mijenja objekt.
    double area() const { return visina * sirina; }

    // STATICKA metoda: pripada klasi, a ne pojedinom objektu - zove se
    // Rectangle::total_area(v) i nema this, pa moze raditi i kad nijedan
    // pravokutnik nije stvoren. Vektor primamo po const referenci
    // (bez kopiranja vektora), a pravokutnike samo citamo (const Rectangle*).
    static double total_area(const vector<Rectangle*>& pravokutnici) {
        double ukupno = 0;
        for (const Rectangle* r : pravokutnici) ukupno += r->area();
        return ukupno;
    }
};

class Manager {
public:
    // Manager samo delegira posao statickoj metodi klase Rectangle.
    // Metoda je obicna (ne staticka) jer je main zove preko objekta
    // (manager.total_area), a const jer ne mijenja Managera.
    double total_area(const vector<Rectangle*>& pravokutnici) const {
        return Rectangle::total_area(pravokutnici);
    }
};

// Zadani main - pravokutnike stvara i brise main, Rectangle/Manager
// nisu vlasnici pa im ne treba destruktor s delete.
int main() {
vector<Rectangle*> rectangles = {
new Rectangle(3, 4),
new Rectangle(5, 6),
new Rectangle(2, 7)
};

Manager manager;
cout << "Total area: " << manager.total_area(rectangles) << endl;
for(auto rect : rectangles) delete rect;
}
