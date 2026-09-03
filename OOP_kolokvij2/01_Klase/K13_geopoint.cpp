// ============================================================
// Zadatak K13 - GeoPoint   (Klase, zadatak 13)
// Tezina: **  (srednje)
// Pojmovi: klasa, konstruktor s validacijom (invalid_argument),
//          predznacena geografska duzina, operatori ==, <, >,
//          binarni operator- koji vraca double, const metode
// ------------------------------------------------------------
// Klasa GeoPoint predstavlja tocku na Zemlji: sirina + 'N'/'S' i
// duzina + 'E'/'W'. Tocke su jednake ako imaju istu geografsku duzinu,
// a manja je ona koja je istocnije. Razlika dviju tocaka (operator-)
// je razlika njihovih geografskih duzina u stupnjevima.
// ============================================================
#include <iostream>
#include <stdexcept>

class GeoPoint {
    double latitude;    // geografska sirina  (0..90)
    double longitude;   // geografska duzina  (0..180)
    char latHem;        // 'N' ili 'S' - polutka
    char lonHem;        // 'E' ili 'W' - istocno/zapadno od nultog meridijana

public:
    GeoPoint(double lat, double lon, char ns, char ew)
        : latitude(lat), longitude(lon), latHem(ns), lonHem(ew) {
        // neispravna oznaka je greska u podacima -> iznimka
        if ((ns != 'N' && ns != 'S') || (ew != 'E' && ew != 'W'))
            throw std::invalid_argument("Neispravna oznaka polutke (N/S, E/W)");
    }

    // Predznacene vrijednosti: N/E pozitivno, S/W negativno.
    // Tako sve tocke usporedjujemo na istoj brojevnoj osi:
    // 16.44 E -> +16.44, 74.01 W -> -74.01, pa je Split istocnije od NY.
    double signedLatitude() const { return latHem == 'N' ? latitude : -latitude; }
    double signedLongitude() const { return lonHem == 'E' ? longitude : -longitude; }

    // jednake su tocke s istom (predznacenom) geografskom duzinom
    // (usporedba double-ova s == ovdje je u redu jer vrijednosti dolaze
    //  izravno iz konstruktora, a ne iz racunanja; inace bi trebao epsilon)
    bool operator==(const GeoPoint& other) const {
        return signedLongitude() == other.signedLongitude();
    }

    // "manja je ona koja je istocnije": a < b ako je a istocnije od b,
    // tj. ako a ima VECU predznacenu duzinu (obrnuto od intuicije!)
    bool operator<(const GeoPoint& other) const {
        return signedLongitude() > other.signedLongitude();
    }

    // > izvodimo iz < zamjenom operanada - pravilo je zapisano na jednom mjestu
    bool operator>(const GeoPoint& other) const { return other < *this; }

    // razlika u geografskim duzinama (stupnjevi); vraca double, ne GeoPoint,
    // jer razlika dviju tocaka nije tocka. Moze biti i negativna.
    double operator-(const GeoPoint& other) const {
        return signedLongitude() - other.signedLongitude();
    }
};

// Ocekivani ispis i zasto:
//   Ne                              (16.4402 E != 74.0060 W)
//   Ne                              (BA je -58.38, NY je -74.01 -> BA je
//                                    istocnije, pa je BA < NY, a ne NY < BA)
//   Ne                              (Split +16.44 je istocnije od NY -74.01,
//                                    pa je split < newYork, dakle nije >)
//   Split - New York: 90.4462       (16.4402 - (-74.0060))
//   Buenos Airesa - New York: 15.6244   (-58.3816 - (-74.0060))
int main() {
    GeoPoint split(43.5081, 16.4402, 'N', 'E');
    GeoPoint newYork(40.7128, 74.0060, 'N', 'W');
    GeoPoint buenosAires(34.6037, 58.3816, 'S', 'W');

    // Usporedba tocaka
    std::cout << (split == newYork ? "Da" : "Ne") << std::endl;
    std::cout << (newYork < buenosAires ? "Da" : "Ne") << std::endl;
    std::cout << (split > newYork ? "Da" : "Ne") << std::endl;

    // Razlika u geografskim duzinama
    std::cout << "Split - New York: " << split - newYork << std::endl;
    std::cout << "Buenos Airesa - New York: " << buenosAires - newYork << std::endl;

    return 0;
}
