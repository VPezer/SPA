# Objektno orijentirano programiranje – 2. kolokvij
## Riješeni zadaci sa starih kolokvija, označeni po težini

Skripta sadrži **92 riješena zadatka** iz vježbi za 2. kolokvij (klase, apstraktne klase i sučelja, predlošci, iznimke, STL, datoteke, pametni pokazivači). Svaki zadatak ima: izvorni tekst, ocjenu težine, ključne pojmove, ideju rješenja, potpuni C++ kod koji se kompajlira i pokreće, stvarni ispis programa i popis čestih grešaka.

### Legenda težine

| Oznaka | Težina | Što znači | Broj zadataka |
|---|---|---|---|
| ★☆☆ | **lako** | jedna klasa ili funkcija, 1–2 koncepta, bez rubnih slučajeva; ~10–15 min na kolokviju | 32 |
| ★★☆ | **srednje** | više klasa ili operatora, nasljeđivanje s virtualnim funkcijama, template s iznimkama, kombinacija više STL algoritama, datoteke uz iznimke; ~20–30 min | 54 |
| ★★★ | **teško** | zahtjevna semantika ili više povezanih zahtjeva: parsiranje i validacija, normalizacija, dijamantno nasljeđivanje, kružni buffer, zadani `main` koji mora raditi bez izmjena, sortiranje po više kriterija, specijalizacija predloška; 30+ min | 6 |

### Kako koristiti

- Sva rješenja su samostalne `.cpp` datoteke (C++17) u mapama po cjelinama; svaka ima `main()` koji demonstrira sve zahtjeve iz zadatka, uključujući iznimke.
- Kompajliranje (Linux/macOS/MinGW): `g++ -std=c++17 -Wall -Wextra -pedantic 01_Klase/K01_razlomak.cpp -o k01 && ./k01`. Programi koji čitaju datoteke pokreću se iz mape svoje cjeline (tamo su probne datoteke).
- Visual Studio: napravi prazan *Console App* projekt, dodaj `.cpp` datoteku i (za zadatke s datotekama) kopiraj `.txt` datoteke u mapu projekta. Kod ne koristi ništa izvan standardne biblioteke.
- Preporučeni redoslijed učenja: najprije riješi ★☆☆ zadatke cjeline, zatim usporedi svoje rješenje s ovim, pa prijeđi na ★★☆ i ★★★.

## Pregled zadataka

### Klase

| ID | Zadatak | Težina | Ključni pojmovi |
|---|---|---|---|
| [K01](#k01) | Razlomak (operator+, operator<<) | ★★☆ | preopterećenje operatora, operator+ kao funkcija član, operator<< kao friend funkcija, Euklidov algoritam (NZD) |
| [K02](#k02) | Fraction | ★★☆ | preopterećenje operatora, operator<< kao friend funkcija, javna metoda reduce(), std::gcd (C++17, <numeric>) |
| [K03](#k03) | ComplexNumber | ★☆☆ | preopterećenje operatora, friend funkcija, konstruktor s default argumentima, const metode |
| [K04](#k04) | Rational | ★★☆ | preopterećenje operatora + - /, simplify() i toDouble() const, std::gcd (C++17), static_cast<double> (cjelobrojno dijeljenje) |
| [K05](#k05) | Currency | ★☆☆ | preopterecenje operatora (clanske funkcije), iznimke std::invalid_argument, const metode, friend operator<< |
| [K06](#k06) | Osoba / Zaposlenik / Student (višestruko nasljeđivanje) | ★★☆ | nasljeđivanje, virtualne funkcije + override, virtualni destruktor, virtualno nasljeđivanje (priprema za dijamant) |
| [K07](#k07) | ZaposleniStudent (ukupni sati, vektor pokazivača na baznu klasu) | ★★★ | višestruko nasljeđivanje, dijamantno / virtualno nasljeđivanje, konstruktor virtualne bazne klase, obavezno nadjačavanje (no unique final overrider) |
| [K08](#k08) | TimeSpan | ★★★ | parsiranje i validacija stringa, normalizacija (ukupne sekunde), preopterećenje operatora + - < ==, friend operator<< |
| [K09](#k09) | StatisticsInt | ★★☆ | const metode, std::logic_error, std::min_element / std::max_element, std::accumulate |
| [K10](#k10) | Date | ★★★ | validacija u konstruktoru, std::invalid_argument, prijestupna godina, static članske funkcije |
| [K11](#k11) | Domino | ★★★ | preopterećenje operatora, asimetrični operator==, unarni operator-, friend operator>> i operator<< |
| [K12](#k12) | Dog i Owner (statička varijabla) | ★☆☆ | statički član klase, definicija statičkog člana izvan klase, defaultni argument konstruktora, referenca kao parametar |
| [K13](#k13) | GeoPoint | ★★☆ | predznačena geografska dužina (E+/W-), operator==, operator<, operator>, operator- koji vraća double, const metode |
| [K14](#k14) | Pet / Dog / Cat / Owner | ★★☆ | nasljeđivanje, apstraktna klasa (čisto virtualna funkcija), polimorfizam preko pokazivača na bazu, virtualni destruktor |
| [K15](#k15) | Vozilo (usporedba po registraciji) | ★★☆ | operatori usporedbe kao friend funkcije, parsiranje stringa (find, substr, stoi), validacija u konstruktoru + invalid_argument (out_of_range iz stoi pretvoren u invalid_argument), std::min_element / std::max_element |
| [K16](#k16) | Flight / InternationalFlight / DomesticFlight / Airport | ★★☆ | nasljeđivanje, apstraktna bazna klasa (pure virtual), virtualni destruktor, polimorfizam preko vector<Flight*> |
| [K17](#k17) | StudentManager | ★☆☆ | klasa koja upravlja std::vector, struct kao zapis (ID, ime, vector<double>), std::find_if + lambda, erase preko iteratora |
| [K18](#k18) | Employee / FullTimeEmployee / PartTimeEmployee | ★★☆ | nasljeđivanje, apstraktna klasa (čisto virtualna funkcija), polimorfizam preko vector<Employee*>, virtualni destruktor |
| [K19](#k19) | ResourceManager (RAII, unique_ptr) | ★☆☆ | RAII, std::unique_ptr<int[]>, zabranjeno kopiranje (= delete), move semantika |
| [K20](#k20) | ArrayManager (RAII, int*) | ★★☆ | RAII, new[] / delete[], pravilo tri, duboka kopija |
| [K21](#k21) | Rectangle / Manager (statička metoda) | ★☆☆ | statička metoda, vector pokazivača (bez vlasništva), const referenca kao parametar, delegiranje |

### Apstraktne klase i interface

| ID | Zadatak | Težina | Ključni pojmovi |
|---|---|---|---|
| [A01](#a01) | Animal / Dog / Cat | ★★☆ | apstraktna klasa, čisto virtualna funkcija, polimorfizam (kasno vezivanje), vector pokazivača na baznu klasu |
| [A02](#a02) | Vehicle / Car / Truck (potrošnja goriva) | ★★☆ | apstraktna klasa, čisto virtualna metoda, polimorfizam, vector pokazivača na baznu klasu |
| [A03](#a03) | Appliance / WashingMachine / Refrigerator | ★★☆ | apstraktna klasa, čisto virtualne metode, polimorfizam, vektor pokazivača na baznu klasu |
| [A04a](#a04a) | Measurement / Temperature / Distance | ★★☆ | apstraktna klasa, čisto virtualne metode, friend operator<< preko virtualnog print(), konverzija jedinica |
| [A04b](#a04b) | BankAccount / SavingsAccount / CheckingAccount | ★★☆ | apstraktna klasa, čisto virtualne metode, polimorfizam preko pokazivača na baznu klasu, virtualni destruktor |
| [A05](#a05) | Storage / CloudStorage / LocalStorage | ★★☆ | apstraktna klasa, virtualna metoda s podrazumijevanom implementacijom (override), std::map, iznimke (runtime_error, out_of_range, invalid_argument) |
| [A06a](#a06a) | Employee / Engineer / Manager (for_each) | ★★☆ | apstraktna klasa, čisto virtualna metoda, upcasting, std::for_each + lambda |
| [A06b](#a06b) | Animal / Dog / Cat (ime i glas) | ★★☆ | apstraktna klasa, čisto virtualna funkcija, polimorfizam, pokazivač na baznu klasu |
| [A07](#a07) | Vehicle / Car (range, refuel, consume) | ★★☆ | apstraktna klasa (interface), čisto virtualne metode + override, friend operator<<, iznimke (invalid_argument, runtime_error) |
| [A08](#a08) | Device / Laptop / Desktop | ★★☆ | apstraktna klasa, operator<< preko virtualne print(ostream&), polimorfizam, std::invalid_argument |
| [A09](#a09) | Measurement (unique_ptr, sort) | ★★☆ | apstraktna klasa (sučelje), friend operator<< preko virtualnog print(), unique_ptr i make_unique, std::sort s lambdom |
| [A10](#a10) | Vehicle / Car / Bicycle / Truck (getMaxSpeed) | ★★☆ | apstraktna klasa, čisto virtualne metode, polimorfizam, std::unique_ptr + make_unique |
| [A11](#a11) | ElectronicDevice / Laptop / Smartphone / Tablet | ★★☆ | apstraktna klasa, čisto virtualne metode, stanje objekta (uključen/isključen), privatni atribut u izvedenoj klasi |
| [A12](#a12) | Vehicle / Car / Bike (interface) | ★★☆ | interface (cisto apstraktna klasa), cisto virtualne metode, polimorfizam, niz pokazivaca na baznu klasu |
| [A13](#a13) | Pet / Dog / Cat (interface) | ★★☆ | interface (sučelje), čisto virtualne funkcije, polimorfizam, niz pokazivača na baznu klasu |
| [A14](#a14) | Vehicle / Car / Bike (displayInfo, operator<<) | ★★☆ | interface (čisto apstraktna klasa), čisto virtualna metoda, polimorfizam, vector pokazivača na baznu klasu |

### Template

| ID | Zadatak | Težina | Ključni pojmovi |
|---|---|---|---|
| [T01](#t01) | Vektor (2D, skalarni produkt) | ★☆☆ | template klasa, preopterećenje operatora, višestruko preopterećenje operatora *, friend funkcija u template klasi |
| [T02](#t02) | Calculator (množenje, dijeljenje) | ★★☆ | template klasa s dva tipa, std::common_type_t, iznimke (std::invalid_argument), try/catch po const referenci |
| [T03](#t03) | Calculator (+, -, *, /) | ★★☆ | template klasa, generičke metode, iznimke (std::invalid_argument), try/catch |
| [T04](#t04) | Stack | ★★☆ | template klasa, std::vector kao spremnik, iznimke (std::out_of_range), const/ne-const preopterećenje metode |
| [T05](#t05) | VectorOperations | ★★☆ | template klasa, statičke metode, std::vector, iznimke (std::invalid_argument) |
| [T06a](#t06a) | MatLista | ★☆☆ | template klasa, std::vector kao spremnik, prosjek kao double, std::count_if + lambda |
| [T06b](#t06b) | SafeArray<T, N> | ★★☆ | template s non-type parametrom (size_t N), iznimke (std::out_of_range), operator[] const i non-const, begin()/end() za range-based for |
| [T07](#t07) | Matrix (unos, ispis, operator+) | ★★☆ | template klasa, vector<vector<T>> kao spremnik, unos iz istream& (cin i ifstream), preopterećenje operator+ |
| [T08](#t08) | Matrix<T> (at, transpose, operator<<) | ★★☆ | template klasa, std::vector<T> (row-major, indeks i*c+j), at() s provjerom granica + std::out_of_range, operator+ + std::invalid_argument |
| [T09](#t09) | Matrix (+, -, *) | ★★☆ | template klasa, preopterećenje operatora +, -, *, friend operator<< unutar predloška, iznimke (invalid_argument, out_of_range) |
| [T10](#t10) | Queue | ★★☆ | template klasa, jednostruko vezana lista (head/tail), pravilo trojke, iznimke (std::out_of_range) |
| [T11](#t11) | BoundedQueue<T, N> (kružni red) | ★★★ | template s ne-tipskim parametrom (size_t N), kružni buffer / modulo indeksiranje, std::overflow_error i std::underflow_error, front() vraća referencu (T&) |
| [T12](#t12) | Red s ograničenom veličinom | ★★☆ | template klasa, kružni buffer (modulo indeksiranje), vlastite klase iznimaka (nasljeđivanje std::runtime_error), friend operator<< |
| [T13](#t13) | point i tangens | ★☆☆ | template struktura, instanciranje predloška (point<double>), bacanje iznimke, std::domain_error |
| [T14](#t14) | double_gt_k (specijalizacija za char) | ★★☆ | template funkcija, eksplicitna specijalizacija templata (template<>), std::find, std::for_each + lambda |
| [T15](#t15) | maxElement (iteratori) | ★☆☆ | template funkcija nad iteratorima, std::max_element, std::iterator_traits, genericnost prema spremniku (vector, list, polje) |
| [T16](#t16) | Box | ★☆☆ | template klasa, set/get metode, const metoda, prijenos po const referenci |
| [T17](#t17) | Pair (usporedba) | ★☆☆ | template klasa s dva parametra tipa, zadani template argument, funkcija za usporedbu / operator==, const get metode |
| [T18](#t18) | Pair (getFirst, getSecond) | ★☆☆ | template klasa s dva parametra tipa, const get metode, lista inicijalizacije, template funkcija nad template klasom |
| [T19](#t19) | Point (udaljenost od ishodišta) | ★☆☆ | template klasa, const metoda, sqrt iz <cmath>, std::runtime_error s porukom |
| [T20](#t20) | vektor (operator<<, operator*) | ★☆☆ | template klasa, friend operator<< u template klasi, operator* kao skalarni produkt, zadani main |

### Iznimke

| ID | Zadatak | Težina | Ključni pojmovi |
|---|---|---|---|
| [I01](#i01) | Unos pozitivnih brojeva uz iznimke | ★☆☆ | iznimke (throw / try / catch), std::invalid_argument, validacija stringa (isdigit), std::stoi i std::out_of_range |

### STL

| ID | Zadatak | Težina | Ključni pojmovi |
|---|---|---|---|
| [S01](#s01) | remove_if, transform, copy | ★☆☆ | erase-remove idiom (std::remove_if + erase), std::transform na mjestu, std::copy_if + std::back_inserter, std::copy + ostream_iterator |
| [S02](#s02) | Riječi iz datoteke (copy, remove_if, transform) | ★★☆ | istream_iterator + std::copy, erase-remove idiom (std::remove_if), std::transform (ugniježđeni), ostream_iterator |
| [S03](#s03) | replace_if, count_if, for_each | ★☆☆ | std::replace_if, std::count_if, std::for_each, lambda s hvatanjem varijable [granica] |
| [S04](#s04) | Riječi iz datoteke u novu datoteku | ★★☆ | istream_iterator + std::copy, erase-remove idiom (std::remove_if), std::transform (ugniježđeni), ostream_iterator nad ofstream |
| [S05](#s05) | fill, count_if, sort, replace_if | ★☆☆ | std::fill, std::count_if, std::sort s komparatorom (std::greater<int>), std::replace_if |
| [S06a](#s06a) | Proizvodi iz datoteke (filtriranje po cijeni) | ★★☆ | struct s operator>> i operator<<, istream_iterator + std::copy, std::copy_if s lambdom, ostream_iterator |
| [S06b](#s06b) | Imena studenata (replace, find_if, transform) | ★☆☆ | std::replace, std::find_if + provjera end(), std::transform (ugniježđeni), toupper i unsigned char |
| [S07](#s07) | Lista brojeva (remove_if, sort, count) | ★☆☆ | erase-remove idiom (std::remove_if + erase), std::sort, std::count, lambda predikat |
| [S08](#s08) | Zbroj neparnih, zbroj različitih, množenje | ★☆☆ | std::accumulate s vlastitom binarnom operacijom, std::transform na mjestu, lambda s hvatanjem varijable, const referenca |
| [S09a](#s09a) | Brojevi iz datoteke (istream_iterator, ostream_iterator) | ★★☆ | istream_iterator + std::copy + back_inserter, ostream_iterator, std::remove_if + erase (erase-remove idiom), std::transform |
| [S09b](#s09b) | Riječi iz datoteke (interpunkcija, duplikati, sortiranje po duljini) | ★★★ | istream_iterator / ostream_iterator, std::transform (normalizacija riječi), erase-remove idiom (std::remove_if), std::sort + std::unique (duplikati) |
| [S10](#s10) | FillAscending (generate, funkcijski objekt) | ★☆☆ | std::generate, funkcijski objekt sa stanjem, predložak funkcije nad iteratorima, defaultni argumenti |
| [S11](#s11) | Lista sa standardnog ulaza (replace_if, transform) | ★☆☆ | std::list, čitanje sa stdin do neispravnog unosa, std::replace_if s lambdom, std::transform na mjestu |
| [S12](#s12) | BiasedSort (sort, funkcijski objekt) | ★☆☆ | std::sort s komparatorom, funkcijski objekt sa stanjem, strogo slabo uređenje, ostream_iterator |
| [S13](#s13) | Zamjena * i + | ★☆☆ | std::transform s lambdom, std::replace, istovremena zamjena dvaju znakova, iteratori stringa |
| [S14](#s14) | Riječi (sortiranje po duljini, funkcijski objekti) | ★★☆ | funkcijski objekt (operator()), funkcijski objekt sa stanjem, std::stable_sort s komparatorom, erase-remove idiom (std::remove_if) |
| [S15](#s15) | Zamjena brojeva manjih od m (iznimka) | ★☆☆ | std::find, std::replace_if s lambdom koja hvata m, vlastita klasa iznimke (runtime_error), try/catch u main-u |
| [S16](#s16) | Izbacivanje prostih, kopiranje parnih | ★★☆ | std::copy + istream_iterator/ostream_iterator, back_inserter, erase-remove idiom (remove_if), std::copy_if |
| [S17](#s17) | Prvi negativni (find_if, replace_if, iznimke) | ★★☆ | std::find_if, std::replace_if, vlastita iznimka (nasljeđuje runtime_error), ugniježđeni try/catch |
| [S18](#s18) | sort, transform, accumulate | ★☆☆ | std::sort, std::transform na mjestu, std::accumulate, lambda koja hvata k |
| [S19](#s19) | Uklanjanje negativnih (remove_if) | ★☆☆ | std::remove_if + erase (erase-remove idiom), lambda predikat, ne-const referenca, ostream_iterator |
| [S20](#s20) | transform_to_abs | ★☆☆ | std::transform na mjestu, lambda umjesto preopterećene funkcije abs, parametar po referenci, zadani main |
| [S21](#s21) | Okretanje znakova svake riječi | ★☆☆ | std::reverse, istringstream, std::find / std::find_if na stringu, getline |
| [S22](#s22) | Zadaci s <algorithm> (a–e) | ★★☆ | std::transform, std::copy_if + back_inserter, std::find_if, erase-remove idiom (remove_if) |

### Datoteke

| ID | Zadatak | Težina | Ključni pojmovi |
|---|---|---|---|
| [D01](#d01) | dat.txt: učitavanje, umetanje u sredinu, spremanje | ★★☆ | ifstream/ofstream, iznimke (runtime_error), vector::insert, iteratorska aritmetika |
| [D02](#d02) | names.txt: Person, sortiranje po prezimenu | ★★☆ | klasa Person, operator>> i operator<< (friend), std::copy + istream_iterator, std::sort s lambdom |
| [D03](#d03) | Book (operator<<, čitanje iz datoteke) | ★★☆ | preopterećenje operator<<, friend funkcija, ifstream + getline, string::find / substr |
| [D04](#d04) | Complex (operatori, čitanje iz datoteke) | ★★☆ | preopterećenje operatora +, -, *, operator<< i operator>>, friend funkcija, ifstream + iznimke (runtime_error) |
| [D05](#d05) | dat.txt: umetanje riječi koju unosi korisnik | ★★☆ | ifstream/ofstream, iznimke (runtime_error), vector::insert, unos s cin i provjera uspjeha |
| [D06](#d06) | Brojevi iz datoteke (validacija, find_if) | ★★☆ | ifstream + iznimke, validacija ulaza (string token), std::find_if + lambda, stoi + out_of_range |
| [D07](#d07) | Brojanje riječi u tekstu (posebna riječ) | ★★☆ | ifstream + iznimke, vlastita klasa iznimke (nasljeđuje runtime_error), normalizacija riječi (tolower, isalnum), čitanje riječi s >> |

### Ostale teme

| ID | Zadatak | Težina | Ključni pojmovi |
|---|---|---|---|
| [O01](#o01) | Document (unique_ptr) | ★☆☆ | std::unique_ptr, std::make_unique, vektor pametnih pokazivača, std::move (zabrana kopiranja) |
| [O02](#o02) | Cijene proizvoda (copy_if, max_element) | ★★☆ | std::copy + istream_iterator, std::copy_if + back_inserter, std::max_element, ostream_iterator za zapis u datoteku |

## Zadaci po težini

### ★☆☆ Lako (32)

- [K03](#k03) ComplexNumber — *Klase*
- [K05](#k05) Currency — *Klase*
- [K12](#k12) Dog i Owner (statička varijabla) — *Klase*
- [K17](#k17) StudentManager — *Klase*
- [K19](#k19) ResourceManager (RAII, unique_ptr) — *Klase*
- [K21](#k21) Rectangle / Manager (statička metoda) — *Klase*
- [T01](#t01) Vektor (2D, skalarni produkt) — *Template*
- [T06a](#t06a) MatLista — *Template*
- [T13](#t13) point i tangens — *Template*
- [T15](#t15) maxElement (iteratori) — *Template*
- [T16](#t16) Box — *Template*
- [T17](#t17) Pair (usporedba) — *Template*
- [T18](#t18) Pair (getFirst, getSecond) — *Template*
- [T19](#t19) Point (udaljenost od ishodišta) — *Template*
- [T20](#t20) vektor (operator<<, operator*) — *Template*
- [I01](#i01) Unos pozitivnih brojeva uz iznimke — *Iznimke*
- [S01](#s01) remove_if, transform, copy — *STL*
- [S03](#s03) replace_if, count_if, for_each — *STL*
- [S05](#s05) fill, count_if, sort, replace_if — *STL*
- [S06b](#s06b) Imena studenata (replace, find_if, transform) — *STL*
- [S07](#s07) Lista brojeva (remove_if, sort, count) — *STL*
- [S08](#s08) Zbroj neparnih, zbroj različitih, množenje — *STL*
- [S10](#s10) FillAscending (generate, funkcijski objekt) — *STL*
- [S11](#s11) Lista sa standardnog ulaza (replace_if, transform) — *STL*
- [S12](#s12) BiasedSort (sort, funkcijski objekt) — *STL*
- [S13](#s13) Zamjena * i + — *STL*
- [S15](#s15) Zamjena brojeva manjih od m (iznimka) — *STL*
- [S18](#s18) sort, transform, accumulate — *STL*
- [S19](#s19) Uklanjanje negativnih (remove_if) — *STL*
- [S20](#s20) transform_to_abs — *STL*
- [S21](#s21) Okretanje znakova svake riječi — *STL*
- [O01](#o01) Document (unique_ptr) — *Ostale teme*

### ★★☆ Srednje (54)

- [K01](#k01) Razlomak (operator+, operator<<) — *Klase*
- [K02](#k02) Fraction — *Klase*
- [K04](#k04) Rational — *Klase*
- [K06](#k06) Osoba / Zaposlenik / Student (višestruko nasljeđivanje) — *Klase*
- [K09](#k09) StatisticsInt — *Klase*
- [K13](#k13) GeoPoint — *Klase*
- [K14](#k14) Pet / Dog / Cat / Owner — *Klase*
- [K15](#k15) Vozilo (usporedba po registraciji) — *Klase*
- [K16](#k16) Flight / InternationalFlight / DomesticFlight / Airport — *Klase*
- [K18](#k18) Employee / FullTimeEmployee / PartTimeEmployee — *Klase*
- [K20](#k20) ArrayManager (RAII, int*) — *Klase*
- [A01](#a01) Animal / Dog / Cat — *Apstraktne klase i interface*
- [A02](#a02) Vehicle / Car / Truck (potrošnja goriva) — *Apstraktne klase i interface*
- [A03](#a03) Appliance / WashingMachine / Refrigerator — *Apstraktne klase i interface*
- [A04a](#a04a) Measurement / Temperature / Distance — *Apstraktne klase i interface*
- [A04b](#a04b) BankAccount / SavingsAccount / CheckingAccount — *Apstraktne klase i interface*
- [A05](#a05) Storage / CloudStorage / LocalStorage — *Apstraktne klase i interface*
- [A06a](#a06a) Employee / Engineer / Manager (for_each) — *Apstraktne klase i interface*
- [A06b](#a06b) Animal / Dog / Cat (ime i glas) — *Apstraktne klase i interface*
- [A07](#a07) Vehicle / Car (range, refuel, consume) — *Apstraktne klase i interface*
- [A08](#a08) Device / Laptop / Desktop — *Apstraktne klase i interface*
- [A09](#a09) Measurement (unique_ptr, sort) — *Apstraktne klase i interface*
- [A10](#a10) Vehicle / Car / Bicycle / Truck (getMaxSpeed) — *Apstraktne klase i interface*
- [A11](#a11) ElectronicDevice / Laptop / Smartphone / Tablet — *Apstraktne klase i interface*
- [A12](#a12) Vehicle / Car / Bike (interface) — *Apstraktne klase i interface*
- [A13](#a13) Pet / Dog / Cat (interface) — *Apstraktne klase i interface*
- [A14](#a14) Vehicle / Car / Bike (displayInfo, operator<<) — *Apstraktne klase i interface*
- [T02](#t02) Calculator (množenje, dijeljenje) — *Template*
- [T03](#t03) Calculator (+, -, *, /) — *Template*
- [T04](#t04) Stack — *Template*
- [T05](#t05) VectorOperations — *Template*
- [T06b](#t06b) SafeArray<T, N> — *Template*
- [T07](#t07) Matrix (unos, ispis, operator+) — *Template*
- [T08](#t08) Matrix<T> (at, transpose, operator<<) — *Template*
- [T09](#t09) Matrix (+, -, *) — *Template*
- [T10](#t10) Queue — *Template*
- [T12](#t12) Red s ograničenom veličinom — *Template*
- [T14](#t14) double_gt_k (specijalizacija za char) — *Template*
- [S02](#s02) Riječi iz datoteke (copy, remove_if, transform) — *STL*
- [S04](#s04) Riječi iz datoteke u novu datoteku — *STL*
- [S06a](#s06a) Proizvodi iz datoteke (filtriranje po cijeni) — *STL*
- [S09a](#s09a) Brojevi iz datoteke (istream_iterator, ostream_iterator) — *STL*
- [S14](#s14) Riječi (sortiranje po duljini, funkcijski objekti) — *STL*
- [S16](#s16) Izbacivanje prostih, kopiranje parnih — *STL*
- [S17](#s17) Prvi negativni (find_if, replace_if, iznimke) — *STL*
- [S22](#s22) Zadaci s <algorithm> (a–e) — *STL*
- [D01](#d01) dat.txt: učitavanje, umetanje u sredinu, spremanje — *Datoteke*
- [D02](#d02) names.txt: Person, sortiranje po prezimenu — *Datoteke*
- [D03](#d03) Book (operator<<, čitanje iz datoteke) — *Datoteke*
- [D04](#d04) Complex (operatori, čitanje iz datoteke) — *Datoteke*
- [D05](#d05) dat.txt: umetanje riječi koju unosi korisnik — *Datoteke*
- [D06](#d06) Brojevi iz datoteke (validacija, find_if) — *Datoteke*
- [D07](#d07) Brojanje riječi u tekstu (posebna riječ) — *Datoteke*
- [O02](#o02) Cijene proizvoda (copy_if, max_element) — *Ostale teme*

### ★★★ Teško (6)

- [K07](#k07) ZaposleniStudent (ukupni sati, vektor pokazivača na baznu klasu) — *Klase*
- [K08](#k08) TimeSpan — *Klase*
- [K10](#k10) Date — *Klase*
- [K11](#k11) Domino — *Klase*
- [T11](#t11) BoundedQueue<T, N> (kružni red) — *Template*
- [S09b](#s09b) Riječi iz datoteke (interpunkcija, duplikati, sortiranje po duljini) — *STL*

## 1. Klase

Konstruktori, enkapsulacija, preopterećenje operatora (član vs. globalna/`friend` funkcija), statički članovi, nasljeđivanje (uključujući višestruko), RAII.

<a id="k01"></a>

### K01 · Razlomak (operator+, operator<<)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 1.) · **Težina:** ★★☆ srednje
 — Jedna klasa, ali kombinira tri stvari: operator+ kao član, operator<< kao globalnu friend funkciju i skraćivanje Euklidovim algoritmom uz normalizaciju predznaka i provjeru nazivnika 0. Po rubrici je to tipičan ** zadatak (Fraction sa skraćivanjem).

<blockquote markdown="1">

Napišite klasu razlomak s konstruktorom s parametrima te napišite operator+ kao funkciju član i operator<< kao globalnu funkciju koja ispisuje razlomak u obliku brojnik/nazivnik. Razlomak je potrebno skratiti.

</blockquote>

**Ključni pojmovi:** preopterećenje operatora, operator+ kao funkcija član, operator<< kao friend funkcija, Euklidov algoritam (NZD), invarijanta klase, iznimka invalid_argument

**Ideja rješenja**

Klasa `Razlomak` čuva `brojnik` i `nazivnik` kao privatne članove. Ključna odluka: skraćivanje se radi **u konstruktoru** (privatna metoda `skrati()`), pa je svaki objekt uvijek u skraćenom obliku (invarijanta klase) — zato `operator+` samo izračuna `(a*d + c*b) / (b*d)` i vrati `Razlomak(...)` po vrijednosti, a konstruktor rezultat automatski skrati. Konstruktor također baca `invalid_argument` za nazivnik 0 i normalizira predznak tako da je nazivnik uvijek pozitivan (`3/-9` postaje `-1/3`). NZD računa privatna `static` funkcija `nzd()` Euklidovim algoritmom nad apsolutnim vrijednostima (u komentaru je napomena da C++17 ima i `std::gcd`). `operator+` je `const` član koji prima `const Razlomak&`. `operator<<` mora biti globalna funkcija jer je lijevi operand `ostream`, a deklariran je kao `friend` da smije čitati privatne članove; vraća `ostream&` radi ulančavanja. `main()` demonstrira skraćivanje, negativan nazivnik, zbroj `1/2 + 1/2 = 1/1`, ulančano zbrajanje i uhvaćenu iznimku.

**Rješenje** — datoteka `01_Klase/K01_razlomak.cpp`

```cpp
// ============================================================
// Zadatak K01 - Razlomak (operator+, operator<<)   (Klase, zadatak 1)
// Tezina: ** (srednje)
// Pojmovi: klasa, konstruktor s parametrima, operator+ (funkcija clan),
//          operator<< (globalna friend funkcija), skracivanje razlomka
//          (Euklidov algoritam), iznimka
// ------------------------------------------------------------
// Klasa Razlomak s konstruktorom (brojnik, nazivnik). operator+ je
// funkcija clan, operator<< je globalna funkcija koja ispisuje razlomak
// u obliku brojnik/nazivnik. Razlomak se uvijek skracuje.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <cstdlib>   // abs
using namespace std;

class Razlomak {
    int brojnik;
    int nazivnik;   // uvijek > 0, predznak drzimo u brojniku

    // Euklidov algoritam: najveci zajednicki djelitelj (uvijek >= 0).
    // static jer ne ovisi o objektu. (U C++17 postoji i std::gcd u <numeric>.)
    static int nzd(int a, int b) {
        a = abs(a);
        b = abs(b);
        while (b != 0) {
            int r = a % b;
            a = b;
            b = r;
        }
        return a;
    }

    // skracivanje: brojnik i nazivnik podijelimo njihovim NZD-om
    void skrati() {
        int d = nzd(brojnik, nazivnik);   // nazivnik != 0 pa je d > 0
        brojnik /= d;
        nazivnik /= d;
    }

public:
    Razlomak(int b, int n) : brojnik(b), nazivnik(n) {
        if (nazivnik == 0)
            throw invalid_argument("Nazivnik ne smije biti 0!");
        if (nazivnik < 0) {        // 3/-9  ->  -3/9
            brojnik = -brojnik;
            nazivnik = -nazivnik;
        }
        skrati();   // invarijanta: svaki objekt je uvijek skracen
    }

    // a/b + c/d = (a*d + c*b) / (b*d)
    // const: ne mijenja lijevi operand; rezultat je NOVI objekt (po vrijednosti)
    // koji konstruktor automatski skrati
    Razlomak operator+(const Razlomak& d) const {
        return Razlomak(brojnik * d.nazivnik + d.brojnik * nazivnik,
                        nazivnik * d.nazivnik);
    }

    // friend: globalna (ne-clan) funkcija koja smije citati privatne clanove.
    // Mora biti globalna jer je lijevi operand ostream, a ne Razlomak.
    friend ostream& operator<<(ostream& os, const Razlomak& r);
};

ostream& operator<<(ostream& os, const Razlomak& r) {
    os << r.brojnik << "/" << r.nazivnik;
    return os;   // vracamo tok da bi se ispis mogao ulancavati
}

int main() {
    Razlomak a(1, 2), b(1, 3);
    cout << a << " + " << b << " = " << a + b << endl;     // 5/6

    Razlomak c(6, 8);      // skracuje se na 3/4
    Razlomak d(3, -9);     // predznak ide u brojnik: -1/3
    cout << c << " + " << d << " = " << c + d << endl;     // 5/12

    Razlomak e(1, 2);
    cout << a << " + " << e << " = " << a + e << endl;     // 1/1

    Razlomak z = a + b + c;   // ulancavanje zbrajanja
    cout << a << " + " << b << " + " << c << " = " << z << endl;   // 19/12

    // nazivnik 0 nije dozvoljen - konstruktor baca iznimku
    try {
        Razlomak lose(5, 0);
        cout << lose << endl;
    } catch (const invalid_argument& ex) {
        cout << "Greska: " << ex.what() << endl;
    }
    return 0;
}
```

**Ispis programa**

```text
1/2 + 1/3 = 5/6
3/4 + -1/3 = 5/12
1/2 + 1/2 = 1/1
1/2 + 1/3 + 3/4 = 19/12
Greska: Nazivnik ne smije biti 0!
```

**Na što paziti (česte greške na kolokviju)**

- `operator<<` napisan kao član klase — nemoguće, jer je lijevi operand `cout`; mora biti globalna (friend) funkcija s potpisom `ostream& operator<<(ostream&, const Razlomak&)`.
- Zaboraviti vratiti `os` iz `operator<<` — onda `cout << a << b` ne radi.
- NZD s negativnim brojevima: `a % b` s negativnim `a` daje negativan ostatak; rješenje uzima `abs()` prije Euklida i drži predznak isključivo u brojniku.
- Nazivnik 0 nije provjeren — rješenje baca `invalid_argument` u konstruktoru (i zbog toga je `nzd` uvijek > 0, nema dijeljenja nulom u `skrati()`).
- `operator+` koji mijenja `this` ili prima parametar po vrijednosti — rješenje je `const` član koji prima `const&` i vraća novi objekt po vrijednosti.

**Napomene uz tekst zadatka**

Zadatak ne kaže kada skratiti (samo rezultat ili uvijek) — odabrano je skraćivanje u konstruktoru, pa su svi objekti uvijek skraćeni. Ispis je uvijek u obliku `brojnik/nazivnik`, pa se `1/2 + 1/2` ispisuje kao `1/1` (ne kao `1`), jer zadatak izričito traži taj oblik. Nema zadanog `main()`; napisan je vlastiti. Datoteka `brojevi.txt` nije potrebna za ovaj zadatak.

---

<a id="k02"></a>

### K02 · Fraction  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 2.) · **Težina:** ★★☆ srednje
 — Ista razina kao K01: klasa s više operatora (član + globalni friend), javna metoda za skraćivanje, normalizacija predznaka i iznimka za nazivnik 0. Rubrika ovakav Fraction sa skraćivanjem svrstava u **.

<blockquote markdown="1">

Napišite klasu Fraction koja predstavlja razlomak. Klasa treba sadržavati:

- Konstruktor s parametrima.
- operator+ kao funkciju član.
- operator<< kao globalnu funkciju za ispis razlomka u obliku brojnik/nazivnik.
- Metodu za skraćivanje razlomka.

</blockquote>

**Ključni pojmovi:** preopterećenje operatora, operator<< kao friend funkcija, javna metoda reduce(), std::gcd (C++17, <numeric>), const-correctness, iznimka invalid_argument

**Ideja rješenja**

Klasa `Fraction` ima privatne `numerator` i `denominator`. Za razliku od K01, zadatak traži **javnu metodu za skraćivanje**, pa konstruktor namjerno NE skraćuje: samo provjerava nazivnik (baca `invalid_argument` za 0) i normalizira predznak da nazivnik bude pozitivan. Metoda `reduce()` dijeli brojnik i nazivnik s `std::gcd` iz `<numeric>` (C++17); nije `const` jer mijenja objekt. `std::gcd(0, d)` vraća `d`, pa `0/5` postaje `0/1`. `operator+` je `const` član: izračuna `(a*d + c*b)/(b*d)`, na rezultatu pozove `reduce()` i vrati ga po vrijednosti — tako zbroj nikad nije npr. `8/12`. `operator<<` je globalna friend funkcija koja vraća `ostream&` radi ulančavanja. `main()` pokazuje `6/8` prije i `3/4` nakon `reduce()`, negativan nazivnik, zbroj, rubni slučaj `0/5` i uhvaćenu iznimku.

**Rješenje** — datoteka `01_Klase/K02_fraction.cpp`

```cpp
// ============================================================
// Zadatak K02 - Fraction   (Klase, zadatak 2)
// Tezina: ** (srednje)
// Pojmovi: klasa, konstruktor s parametrima, operator+ (funkcija clan),
//          operator<< (globalna friend funkcija), metoda reduce(),
//          std::gcd (C++17), iznimka
// ------------------------------------------------------------
// Klasa Fraction predstavlja razlomak: konstruktor s parametrima,
// operator+ kao funkcija clan, operator<< kao globalna funkcija za ispis
// u obliku brojnik/nazivnik i javna metoda reduce() za skracivanje.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <numeric>   // std::gcd (C++17)
using namespace std;

class Fraction {
    int numerator;
    int denominator;   // uvijek > 0, predznak drzimo u brojniku

public:
    Fraction(int num, int den) : numerator(num), denominator(den) {
        if (denominator == 0)
            throw invalid_argument("Nazivnik ne smije biti 0!");
        if (denominator < 0) {     // 3/-9  ->  -3/9
            numerator = -numerator;
            denominator = -denominator;
        }
    }

    // metoda za skracivanje: dijeli brojnik i nazivnik njihovim NZD-om.
    // Mijenja objekt, zato NIJE const.
    void reduce() {
        int g = gcd(numerator, denominator);   // gcd(0, d) = d, pa 0/d -> 0/1
        numerator /= g;
        denominator /= g;
    }

    // a/b + c/d = (a*d + c*b) / (b*d)
    // const: lijevi operand se ne mijenja; rezultat vracamo po vrijednosti
    // i odmah ga skratimo da zbroj ne bude npr. 8/12
    Fraction operator+(const Fraction& other) const {
        Fraction result(numerator * other.denominator + other.numerator * denominator,
                        denominator * other.denominator);
        result.reduce();
        return result;
    }

    // friend: globalna funkcija (lijevi operand je ostream) koja smije
    // citati privatne clanove
    friend ostream& operator<<(ostream& os, const Fraction& f);
};

ostream& operator<<(ostream& os, const Fraction& f) {
    os << f.numerator << "/" << f.denominator;
    return os;   // omogucuje ulancavanje: cout << a << " + " << b
}

int main() {
    Fraction a(1, 2), b(1, 6);
    cout << a << " + " << b << " = " << a + b << endl;   // 2/3

    Fraction c(6, 8);
    cout << "Prije skracivanja: " << c << endl;          // 6/8
    c.reduce();
    cout << "Nakon skracivanja: " << c << endl;          // 3/4

    Fraction d(3, -9);       // -3/9
    d.reduce();              // -1/3
    cout << "d = " << d << endl;
    cout << c << " + " << d << " = " << c + d << endl;   // 5/12

    Fraction e(0, 5);
    e.reduce();
    cout << "0/5 skraceno: " << e << endl;               // 0/1

    // nazivnik 0 nije dozvoljen - konstruktor baca iznimku
    try {
        Fraction bad(1, 0);
        cout << bad << endl;
    } catch (const invalid_argument& ex) {
        cout << "Greska: " << ex.what() << endl;
    }
    return 0;
}
```

**Ispis programa**

```text
1/2 + 1/6 = 2/3
Prije skracivanja: 6/8
Nakon skracivanja: 3/4
d = -1/3
3/4 + -1/3 = 5/12
0/5 skraceno: 0/1
Greska: Nazivnik ne smije biti 0!
```

**Na što paziti (česte greške na kolokviju)**

- `reduce()` deklarirana kao `const` — ne može se prevesti jer mijenja članove.
- Skraćivanje pisano kao petlja koja dijeli od 2 naviše — sporo i lako pogrešno; `std::gcd` (ili Euklid) je ispravan i kratak.
- Zaboraviti `#include <numeric>` za `std::gcd`.
- `operator+` vraća neskraćeni razlomak (npr. `8/12`) — rješenje na rezultatu pozove `reduce()` prije `return`.
- `operator<<` kao član ili bez `friend` — onda nema pristup privatnim članovima; mora biti globalna funkcija koja prima `const Fraction&`.

**Napomene uz tekst zadatka**

Zadatak ne kaže skraćuje li se razlomak automatski ili na poziv. Odabrano: konstruktor ne skraćuje (da se metoda `reduce()` može demonstrirati), a `operator+` vraća već skraćen rezultat. Ispis je uvijek `brojnik/nazivnik`. Nema zadanog `main()`; `brojevi.txt` nije potreban.

---

<a id="k03"></a>

### K03 · ComplexNumber  <span class="badge d1">★ lako</span>

**Zadatak** (Klase, 3.) · **Težina:** ★☆☆ lako
 — Jedna mala klasa s dva atributa, tri aritmetička operatora i jednom const metodom; nema rubnih slučajeva ni iznimaka, samo formula za množenje i modul.

<blockquote markdown="1">

Napišite klasu ComplexNumber koja predstavlja kompleksne brojeve. Klasa treba sadržavati:

- Konstruktor s realnim i imaginarnim dijelom.
- Preopterećene operatore +, - i *.
- Metodu modulus() koja vraća apsolutnu vrijednost kompleksnog broja.

</blockquote>

**Ključni pojmovi:** preopterećenje operatora, friend funkcija, konstruktor s default argumentima, const metode, implicitna konverzija preko konstruktora

**Ideja rješenja**

Klasa `ComplexNumber` čuva realni (`re`) i imaginarni (`im`) dio kao `double`. Konstruktor ima podrazumijevane vrijednosti `(0.0, 0.0)` pa radi i kao default konstruktor i kao konverzija iz realnog broja. Operatori `+`, `-` i `*` napisani su kao **friend** funkcije koje primaju oba operanda po `const&` i vraćaju novi objekt po vrijednosti – time su oba operanda ravnopravna pa radi i izraz `2 + z1` (2 se implicitno pretvara u `ComplexNumber(2, 0)`), što s članskim operatorom ne bi bilo moguće. Množenje slijedi formulu (a+bi)(c+di) = (ac−bd) + (ad+bc)i. Metoda `modulus()` je `const` i vraća `sqrt(re*re + im*im)`. Dodan je i `friend operator<<` koji ispisuje broj u obliku `3 + 4i` odnosno `1 - 2i` (predznak se određuje iz `im`, a ispisuje se `fabs(im)`). U `main()` se demonstrira svaki operator, modul oba broja te provjera |z1·z2| = |z1|·|z2|.

**Rješenje** — datoteka `01_Klase/K03_complex_number.cpp`

```cpp
// ============================================================
// Zadatak K03 - ComplexNumber   (Klase, zadatak 3)
// Tezina: * (lako)
// Pojmovi: klasa, konstruktor s podrazumijevanim vrijednostima,
//          preopterecenje operatora, friend funkcija, const metode
// ------------------------------------------------------------
// Klasa ComplexNumber predstavlja kompleksni broj z = re + im*i.
// Ima konstruktor s realnim i imaginarnim dijelom, preopterecene
// operatore +, - i * te metodu modulus() koja vraca apsolutnu
// vrijednost |z| = sqrt(re^2 + im^2).
// ============================================================
#include <iostream>
#include <cmath>

using namespace std;

class ComplexNumber {
private:
    double re;   // realni dio
    double im;   // imaginarni dio

public:
    // podrazumijevane vrijednosti: radi i ComplexNumber() i ComplexNumber(3)
    ComplexNumber(double re = 0.0, double im = 0.0) : re(re), im(im) {}

    double getRe() const { return re; }
    double getIm() const { return im; }

    // apsolutna vrijednost (modul): |z| = sqrt(re^2 + im^2)
    // const jer ne mijenja objekt
    double modulus() const { return sqrt(re * re + im * im); }

    // Binarni operatori kao friend funkcije: oba operanda se tretiraju
    // jednako (radi i 2 + z zahvaljujuci implicitnoj konverziji preko
    // konstruktora), primaju const referencu i vracaju NOVI objekt po
    // vrijednosti - operande ne mijenjaju.
    friend ComplexNumber operator+(const ComplexNumber& a, const ComplexNumber& b) {
        return ComplexNumber(a.re + b.re, a.im + b.im);
    }

    friend ComplexNumber operator-(const ComplexNumber& a, const ComplexNumber& b) {
        return ComplexNumber(a.re - b.re, a.im - b.im);
    }

    // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    friend ComplexNumber operator*(const ComplexNumber& a, const ComplexNumber& b) {
        return ComplexNumber(a.re * b.re - a.im * b.im,
                             a.re * b.im + a.im * b.re);
    }

    // ispis u obliku "3 + 4i" odnosno "1 - 2i"
    // friend (a ne clan) jer je lijevi operand ostream, a ne ComplexNumber
    friend ostream& operator<<(ostream& os, const ComplexNumber& z) {
        os << z.re << (z.im < 0 ? " - " : " + ") << fabs(z.im) << "i";
        return os;
    }
};

int main() {
    ComplexNumber z1(3, 4);
    ComplexNumber z2(1, -2);

    cout << "z1 = " << z1 << endl;
    cout << "z2 = " << z2 << endl;

    cout << "z1 + z2 = " << z1 + z2 << endl;
    cout << "z1 - z2 = " << z1 - z2 << endl;
    cout << "z1 * z2 = " << z1 * z2 << endl;

    cout << "|z1| = " << z1.modulus() << endl;
    cout << "|z2| = " << z2.modulus() << endl;

    // realni broj se implicitno pretvara u ComplexNumber(2, 0)
    cout << "2 + z1 = " << 2 + z1 << endl;
    cout << "|z1 * z2| = |z1| * |z2| = " << (z1 * z2).modulus() << endl;

    return 0;
}
```

**Ispis programa**

```text
z1 = 3 + 4i
z2 = 1 - 2i
z1 + z2 = 4 + 2i
z1 - z2 = 2 + 6i
z1 * z2 = 11 - 2i
|z1| = 5
|z2| = 2.23607
2 + z1 = 5 + 4i
|z1 * z2| = |z1| * |z2| = 11.1803
```

**Na što paziti (česte greške na kolokviju)**

- Operator koji mijenja lijevi operand (`re += b.re; return *this;`) umjesto da vrati novi objekt – ovdje svi operatori primaju `const&` i vraćaju vrijednost.
- Kriva formula množenja (množenje po komponentama `re*re`, `im*im`) – riješeno formulom (ac−bd) + (ad+bc)i, provjereno na (3+4i)(1−2i) = 11−2i.
- `modulus()` bez `const` pa se ne može pozvati na `const ComplexNumber` ili na privremenom objektu; ovdje je `const`.
- `operator<<` kao članska funkcija (tada bi lijevi operand morao biti `ComplexNumber`) – zato je friend s potpisom `ostream& operator<<(ostream&, const ComplexNumber&)`.
- Ispis `3 + -2i` umjesto `3 - 2i` – predznak se bira ternarnim operatorom, a modul imaginarnog dijela ispisuje s `fabs`.

**Napomene uz tekst zadatka**

Zadatak ne daje main() ni format ispisa; napisan je vlastiti main koji demonstrira sve tražene metode, a operator<< je dodan radi čitljivog ispisa (nije eksplicitno tražen). Operatori su namjerno friend (a ne članovi) da bi radio i izraz `2 + z1`.

---

<a id="k04"></a>

### K04 · Rational  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 4.) · **Težina:** ★★☆ srednje
 — Tri binarna operatora (+, -, /) plus dvije metode, uz dva rubna slučaja (nazivnik 0 i dijeljenje razlomkom vrijednosti 0) i cast u `toDouble()`. Više zahtjeva nego K01/K02, ali bez zahtjevne semantike, pa ostaje **.

<blockquote markdown="1">

Napišite klasu Rational koja predstavlja racionalni broj. Klasa treba sadržavati:

- Konstruktor koji prima brojnik i nazivnik.
- Preopterećene operatore +, - i /.
- Metodu simplify() koja skraćuje razlomak.
- Metodu toDouble() koja vraća decimalnu vrijednost razlomka.

</blockquote>

**Ključni pojmovi:** preopterećenje operatora + - /, simplify() i toDouble() const, std::gcd (C++17), static_cast<double> (cjelobrojno dijeljenje), iznimka pri dijeljenju s nulom, normalizacija predznaka

**Ideja rješenja**

Klasa `Rational` čuva `num` i `den` (nazivnik uvijek pozitivan). Konstruktor baca `invalid_argument` za nazivnik 0 i prebacuje predznak u brojnik (`2/-6` → `-2/6`). `simplify()` dijeli oba člana sa `std::gcd`; `toDouble()` je `const` i vraća `static_cast<double>(num) / den` — bez casta bi `1/2` dalo `0`. Operatori `+`, `-` i `/` su `const` funkcije članovi koje primaju `const Rational&` i vraćaju **novi** objekt po vrijednosti: `+` i `-` koriste formulu `(a*d ± c*b)/(b*d)`, a `/` računa `(a*d)/(b*c)` i prethodno provjerava `o.num == 0` (dijeljenje s nulom → iznimka). Svaki operator na rezultatu pozove `simplify()`, a konstruktor rezultata sam sredi predznak ako je `c` negativan (npr. `3/4 / -2/6 = -9/4`). Radi demonstracije dodan je i friend `operator<<` (nije tražen). `main()` pokazuje sva tri operatora, `simplify()` na `12/18`, `toDouble()`, ulančavanje `(a + b) / d` i obje iznimke.

**Rješenje** — datoteka `01_Klase/K04_rational.cpp`

```cpp
// ============================================================
// Zadatak K04 - Rational   (Klase, zadatak 4)
// Tezina: ** (srednje)
// Pojmovi: klasa, konstruktor, operatori + - / (funkcije clanovi),
//          simplify(), toDouble() const, std::gcd (C++17),
//          iznimka (nazivnik 0, dijeljenje s nulom)
// ------------------------------------------------------------
// Klasa Rational predstavlja racionalni broj: konstruktor (brojnik,
// nazivnik), preopterecni operatori +, - i /, metoda simplify() koja
// skracuje razlomak i metoda toDouble() koja vraca decimalnu vrijednost.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <numeric>   // std::gcd (C++17)
using namespace std;

class Rational {
    int num;   // brojnik
    int den;   // nazivnik, uvijek > 0 (predznak drzimo u brojniku)

public:
    Rational(int n, int d) : num(n), den(d) {
        if (den == 0)
            throw invalid_argument("Nazivnik ne smije biti 0!");
        if (den < 0) {     // 2/-6  ->  -2/6
            num = -num;
            den = -den;
        }
    }

    // skracivanje razlomka (mijenja objekt, zato nije const)
    void simplify() {
        int g = gcd(num, den);   // den > 0 pa je g > 0
        num /= g;
        den /= g;
    }

    // decimalna vrijednost: OBAVEZAN cast, inace je num / den cjelobrojno dijeljenje
    double toDouble() const {
        return static_cast<double>(num) / den;
    }

    // a/b + c/d = (a*d + c*b) / (b*d); rezultat je novi, skraceni objekt
    Rational operator+(const Rational& o) const {
        Rational r(num * o.den + o.num * den, den * o.den);
        r.simplify();
        return r;
    }

    // a/b - c/d = (a*d - c*b) / (b*d)
    Rational operator-(const Rational& o) const {
        Rational r(num * o.den - o.num * den, den * o.den);
        r.simplify();
        return r;
    }

    // a/b : c/d = (a*d) / (b*c); ako je c == 0 dijelimo s nulom -> iznimka
    Rational operator/(const Rational& o) const {
        if (o.num == 0)
            throw invalid_argument("Dijeljenje s nulom!");
        Rational r(num * o.den, den * o.num);   // konstruktor sredi predznak
        r.simplify();
        return r;
    }

    // ispis nije trazen zadatkom, ali je potreban za demonstraciju u main-u
    friend ostream& operator<<(ostream& os, const Rational& r);
};

ostream& operator<<(ostream& os, const Rational& r) {
    os << r.num << "/" << r.den;
    return os;
}

int main() {
    Rational a(1, 2), b(3, 4);
    cout << a << " + " << b << " = " << a + b << endl;   // 5/4
    cout << a << " - " << b << " = " << a - b << endl;   // -1/4
    cout << a << " / " << b << " = " << a / b << endl;   // 2/3

    Rational c(12, 18);
    cout << "c = " << c;
    c.simplify();
    cout << "  ->  simplify()  ->  " << c << endl;       // 2/3
    cout << "c.toDouble() = " << c.toDouble() << endl;   // 0.666667

    Rational d(2, -6);   // -2/6
    cout << "d = " << d << ", d.toDouble() = " << d.toDouble() << endl;
    cout << b << " / " << d << " = " << b / d << endl;   // -9/4

    // ulancavanje operatora: (a + b) / d
    cout << "(a + b) / d = " << (a + b) / d << endl;     // -15/4

    // dijeljenje s razlomkom cija je vrijednost 0 baca iznimku
    try {
        Rational zero(0, 7);
        Rational q = a / zero;
        cout << q << endl;
    } catch (const invalid_argument& ex) {
        cout << "Greska: " << ex.what() << endl;
    }

    // nazivnik 0 nije dozvoljen - konstruktor baca iznimku
    try {
        Rational bad(3, 0);
        cout << bad << endl;
    } catch (const invalid_argument& ex) {
        cout << "Greska: " << ex.what() << endl;
    }
    return 0;
}
```

**Ispis programa**

```text
1/2 + 3/4 = 5/4
1/2 - 3/4 = -1/4
1/2 / 3/4 = 2/3
c = 12/18  ->  simplify()  ->  2/3
c.toDouble() = 0.666667
d = -2/6, d.toDouble() = -0.333333
3/4 / -2/6 = -9/4
(a + b) / d = -15/4
Greska: Dijeljenje s nulom!
Greska: Nazivnik ne smije biti 0!
```

**Na što paziti (česte greške na kolokviju)**

- `toDouble()` napisan kao `return num / den;` — cjelobrojno dijeljenje, `1/2` vrati `0.0`; nužan je `static_cast<double>`.
- `operator/` bez provjere `o.num == 0` — nastaje razlomak s nazivnikom 0 (ili rušenje); rješenje baca `invalid_argument` prije računanja.
- Negativan djelitelj daje negativan nazivnik (`18/-8`) — rješenje normalizira predznak u konstruktoru, pa rezultat ispadne `-9/4`.
- `toDouble()` ili operatori bez `const` — ne mogu se pozvati nad `const` objektima ni nad privremenim rezultatom `(a + b)`.
- Operatori koji mijenjaju lijevi operand umjesto da vrate novi objekt — `a + b` ne smije promijeniti `a`.

**Napomene uz tekst zadatka**

Zadatak ne traži ispis, ali je friend `operator<<` dodan da bi se rezultati mogli pokazati u `main()` (označeno komentarom). Odabrano: konstruktor ne skraćuje automatski (da se `simplify()` može demonstrirati), dok operatori vraćaju skraćen rezultat. Dijeljenje razlomkom vrijednosti 0 tretira se kao greška i baca `invalid_argument`. Nema zadanog `main()`; `brojevi.txt` nije potreban.

---

<a id="k05"></a>

### K05 · Currency  <span class="badge d1">★ lako</span>

**Zadatak** (Klase, 5.) · **Težina:** ★☆☆ lako
 — Jedna klasa s dva operatora i jednom metodom; jedini dodatni zahtjev je provjera da su valute iste (iznimka), sto je malo iznad ComplexNumber-a, ali jos uvijek bez slozene semantike.

<blockquote markdown="1">

Napišite klasu Currency koja predstavlja valutu. Klasa treba sadržavati:

- Konstruktor koji prima iznos i oznaku valute.
- Preopterećene operatore + i - za rad s valutama.
- Metodu convert() koja konvertira valutu u drugu valutu koristeći tečaj.

</blockquote>

**Ključni pojmovi:** preopterecenje operatora (clanske funkcije), iznimke std::invalid_argument, const metode, friend operator<<, std::fixed / setprecision uz spremanje i vracanje stanja streama (ios::fmtflags, precision)

**Ideja rješenja**

Klasa `Currency` cuva iznos (`double amount`) i oznaku valute (`string code`). Konstruktor prima iznos i oznaku, pri cemu se string prima po `const&`. Operatori `+` i `-` su const clanske funkcije: lijevi operand je `*this`, desni se prima po `const&`, a rezultat je novi objekt - operandi se ne mijenjaju. Prije racunanja privatna pomocna metoda `provjeriIstuValutu()` baca `invalid_argument` ako oznake nisu jednake, jer zbrajanje 100 EUR + 100 USD nema smisla bez tecaja; bolje je baciti iznimku nego tiho vratiti krivi rezultat. Metoda `convert(novaOznaka, tecaj)` je `const`, provjerava da je tecaj pozitivan i vraca novi objekt `Currency(amount * tecaj, novaOznaka)` (tecaj = koliko jedinica nove valute vrijedi 1 jedinica stare). `friend operator<<` ispisuje iznos s dvije decimale (`fixed << setprecision(2)`) i oznaku, ali prije toga spremi `os.flags()` i `os.precision()` te ih nakon ispisa vrati, jer su ti manipulatori 'ljepljivi' i inace bi promijenili format svih kasnijih double-ova na istom streamu. U `main()` se demonstriraju zbrajanje, oduzimanje, konverzija EUR->USD, zbrajanje nakon konverzije, oba puta iznimke (razlicite valute, negativan tecaj) uhvacene u `try/catch`, te na kraju ispis obicnog `double` (`placa.getAmount()`) koji se ispisuje kao `1500`, a ne `1500.00` - dokaz da operator<< ne ostavlja trag na cout-u.

**Rješenje** — datoteka `01_Klase/K05_currency.cpp`

```cpp
// ============================================================
// Zadatak K05 - Currency   (Klase, zadatak 5)
// Tezina: * (lako)
// Pojmovi: klasa, preopterecenje operatora (clanske funkcije),
//          iznimke (invalid_argument), const metode, friend operator<<
// ------------------------------------------------------------
// Klasa Currency predstavlja novcani iznos u nekoj valuti (npr. 100 EUR).
// Ima konstruktor (iznos, oznaka valute), operatore + i - koji rade
// samo nad istom valutom (inace bacaju iznimku) te metodu convert()
// koja uz zadani tecaj vraca isti iznos izrazen u drugoj valuti.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>

using namespace std;

class Currency {
private:
    double amount;   // iznos
    string code;     // oznaka valute, npr. "EUR", "USD"

    // Pomocna provjera: zbrajati i oduzimati smiju se samo iste valute.
    // Umjesto tihog krivog rezultata bacamo iznimku.
    void provjeriIstuValutu(const Currency& other) const {
        if (code != other.code)
            throw invalid_argument("Razlicite valute: " + code + " i " + other.code);
    }

public:
    // string primamo po const referenci (bez nepotrebnog kopiranja)
    Currency(double amount, const string& code) : amount(amount), code(code) {}

    double getAmount() const { return amount; }
    const string& getCode() const { return code; }

    // Operatori kao const clanske funkcije: lijevi operand je *this,
    // rezultat je novi objekt (operandi se ne mijenjaju).
    Currency operator+(const Currency& other) const {
        provjeriIstuValutu(other);
        return Currency(amount + other.amount, code);
    }

    Currency operator-(const Currency& other) const {
        provjeriIstuValutu(other);
        return Currency(amount - other.amount, code);
    }

    // Konverzija u drugu valutu. tecaj = koliko jedinica nove valute
    // vrijedi 1 jedinica ove valute (npr. 1 EUR = 1.08 USD -> tecaj 1.08).
    // Vraca novi objekt, izvorni ostaje nepromijenjen (zato const).
    Currency convert(const string& novaOznaka, double tecaj) const {
        if (tecaj <= 0)
            throw invalid_argument("Tecaj mora biti pozitivan");
        return Currency(amount * tecaj, novaOznaka);
    }

    // ispis npr. "1500.00 EUR"; friend jer je lijevi operand ostream.
    // fixed/setprecision su "ljepljivi" (ostaju na streamu), pa stanje
    // spremimo i vratimo da ispis ne mijenja format kasnijih double-ova.
    friend ostream& operator<<(ostream& os, const Currency& c) {
        ios::fmtflags stareZastavice = os.flags();
        streamsize staraPreciznost = os.precision();
        os << fixed << setprecision(2) << c.amount << " " << c.code;
        os.flags(stareZastavice);
        os.precision(staraPreciznost);
        return os;
    }
};

int main() {
    Currency placa(1500.0, "EUR");
    Currency bonus(250.50, "EUR");
    Currency dug(100.0, "USD");

    cout << "placa = " << placa << endl;
    cout << "bonus = " << bonus << endl;
    cout << "dug   = " << dug << endl;

    Currency ukupno = placa + bonus;
    cout << "placa + bonus = " << ukupno << endl;
    cout << "placa - bonus = " << placa - bonus << endl;

    // konverzija po tecaju 1 EUR = 1.08 USD
    Currency ukupnoUsd = ukupno.convert("USD", 1.08);
    cout << ukupno << " = " << ukupnoUsd << endl;

    // nakon konverzije obje su u USD pa se smiju zbrojiti
    cout << ukupnoUsd << " + " << dug << " = " << ukupnoUsd + dug << endl;

    // zbrajanje razlicitih valuta -> iznimka
    try {
        Currency krivo = placa + dug;
        cout << krivo << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // neispravan tecaj -> iznimka
    try {
        Currency krivo = placa.convert("USD", -1.0);
        cout << krivo << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // operator<< ne smije promijeniti format cout-a: obican double se
    // i dalje ispisuje kao 1500, a ne 1500.00
    cout << "Iznos place kao broj: " << placa.getAmount() << endl;

    return 0;
}
```

**Ispis programa**

```text
placa = 1500.00 EUR
bonus = 250.50 EUR
dug   = 100.00 USD
placa + bonus = 1750.50 EUR
placa - bonus = 1249.50 EUR
1750.50 EUR = 1890.54 USD
1890.54 USD + 100.00 USD = 1990.54 USD
Greska: Razlicite valute: EUR i USD
Greska: Tecaj mora biti pozitivan
Iznos place kao broj: 1500
```

**Na što paziti (česte greške na kolokviju)**

- Zbrajanje iznosa bez provjere valute (100 EUR + 100 USD = 200 ???) - rjesenje baca `invalid_argument` ako se oznake razlikuju.
- `convert()` koji mijenja postojeci objekt (`amount *= tecaj; code = nova;`) umjesto da vrati novi - ovdje je metoda `const` i vraca novi `Currency`.
- Hvatanje iznimke po vrijednosti ili bez `const&` (`catch (invalid_argument e)`) - u mainu je `catch (const invalid_argument& e)`.
- Ispis novcanog iznosa bez `fixed`/`setprecision(2)` pa se 1750.5 ispisuje kao `1750.5`, a veliki iznosi u znanstvenom zapisu - rijeseno u `operator<<`.
- `fixed`/`setprecision` postavljeni u `operator<<` bez vracanja starog stanja 'cure' na cijeli stream: svaki kasniji `cout << nekiDouble` bi se ispisivao s tocno dvije decimale (npr. `0.00` umjesto `0`). Rjesenje: spremiti `os.flags()` i `os.precision()` prije ispisa i vratiti ih poslije (alternativa je formatiranje u lokalni `ostringstream`).
- Zaboravljen `const` na operatorima/getterima pa se ne mogu pozvati na privremenom rezultatu poput `(a + b) - c`.

**Napomene uz tekst zadatka**

Zadatak ne definira potpis convert() ni odakle dolazi tecaj; odabrano je `Currency convert(const string& novaOznaka, double tecaj) const` gdje je tecaj parametar (1 stara = tecaj novih). Nije zadan main ni ispis, pa je napisan vlastiti main. Negativni iznosi se ne zabranjuju (rezultat oduzimanja moze biti negativan, npr. dug), samo negativan/nula tecaj i razlicite valute bacaju iznimku. Recenzentova primjedba o 'ljepljivom' formatu u operator<< bila je tocna i ispravljena je spremanjem/vracanjem flags i precision; u main je dodan jedan ispis obicnog double-a na kraju kao demonstracija da format vise ne curi.

---

<a id="k06"></a>

### K06 · Osoba / Zaposlenik / Student (višestruko nasljeđivanje)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 6.) · **Težina:** ★★☆ srednje
 — Tri klase s nasljeđivanjem, virtualnim funkcijama, virtualnim destruktorom i polimorfnim ispisom (razina Animal/Dog/Cat). Jedina nova stvar je `virtual public` nasljeđivanje kao priprema za dijamant u K07.

<blockquote markdown="1">

Implementirajte višestruko nasljeđivanje pomoću klasa Osoba, Zaposlenik i Student. Svaka osoba ima ime i prezime i oib. Zaposlenik ima broj tjednih radnih sati, a student tjedni broj sati u nastavi.

</blockquote>

**Ključni pojmovi:** nasljeđivanje, virtualne funkcije + override, virtualni destruktor, virtualno nasljeđivanje (priprema za dijamant), polimorfizam preko Osoba&/Osoba*, friend operator<< + virtualni ispis()

**Ideja rješenja**

Bazna klasa `Osoba` drži `ime`, `prezime` i `oib` (privatno, s getterima) te dvije virtualne funkcije: `tjedniSati()` (obična osoba vraća 0) i `ispis(ostream&)`. Operator `<<` je `friend` globalna funkcija koja samo poziva virtualni `ispis()` – tako jedan `operator<<` ispravno ispisuje i sve izvedene klase (sam operator ne može biti virtualan jer nije član). `Zaposlenik` dodaje `radniSati`, `Student` dodaje `satiNastave`; obje nadjačavaju `tjedniSati()` i `ispis()` (s `override`), pri čemu `ispis()` prvo zove `Osoba::ispis(os)` za zajednički dio pa dopisuje svoje. Obje klase nasljeđuju `virtual public Osoba`: za njih same to ništa ne mijenja, ali klasa koja u K07 naslijedi obje imat će samo JEDNU `Osobu` (jedno ime, prezime, oib). Destruktor `Osobe` je virtualan jer se objekti brišu preko `Osoba*`. Konstruktori bacaju `invalid_argument` za negativan broj sati. `main` demonstrira polimorfizam kroz funkciju `prikazi(const Osoba&)`, polje `Osoba*` s `delete` i iznimku.

**Rješenje** — datoteka `01_Klase/K06_osoba_visestruko_nasljedjivanje.cpp`

```cpp
// ============================================================
// Zadatak K06 - Osoba / Zaposlenik / Student (visestruko nasljedjivanje)   (Klase, zadatak 6)
// Tezina: ** (srednje)
// Pojmovi: nasljedjivanje, virtualne funkcije + override, virtualni destruktor,
//          virtualno nasljedjivanje (priprema za dijamant), polimorfizam
//          preko reference/pokazivaca na baznu klasu, friend operator<<
// ------------------------------------------------------------
// Bazna klasa Osoba (ime, prezime, oib). Zaposlenik dodaje broj tjednih
// radnih sati, Student tjedni broj sati u nastavi. Obje nasljedjuju Osoba
// VIRTUALNO, da bi klasa koja ce (u zadatku K07) naslijediti oboje imala
// samo jednu Osobu - to je temelj visestrukog (dijamantnog) nasljedjivanja.
// ============================================================
#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

class Osoba {
private:
    string ime;
    string prezime;
    string oib;

public:
    // stringove primamo po const referenci (bez nepotrebnog kopiranja)
    Osoba(const string& ime, const string& prezime, const string& oib)
        : ime(ime), prezime(prezime), oib(oib) {}

    // Virtualni destruktor: objekti izvedenih klasa brisat ce se preko
    // Osoba*, pa se mora pozvati destruktor prave (izvedene) klase.
    virtual ~Osoba() {}

    const string& getIme() const { return ime; }
    const string& getPrezime() const { return prezime; }
    const string& getOib() const { return oib; }

    // Tjedni broj sati obveza. Obicna osoba ih nema (0), izvedene klase
    // nadjacavaju. Virtualna da se preko Osoba& / Osoba* zove prava verzija.
    virtual int tjedniSati() const { return 0; }

    // Ispis je virtualan da bi operator<< (koji ne moze biti virtualan jer
    // nije clanska funkcija) ispisao i podatke izvedene klase.
    virtual void ispis(ostream& os) const {
        os << ime << " " << prezime << " (OIB: " << oib << ")";
    }

    // friend: lijevi operand je ostream, a treba pristup privatnim clanovima
    friend ostream& operator<<(ostream& os, const Osoba& o) {
        o.ispis(os);   // dinamicki se bira Osoba::ispis / Zaposlenik::ispis / ...
        return os;
    }
};

// "virtual public Osoba": Osoba je VIRTUALNA bazna klasa. Klasa koja
// naslijedi i Zaposlenika i Studenta tada sadrzi samo JEDAN primjerak Osobe
// (jedno ime, prezime, oib), a ne dva - bez toga bi npr. getIme() na takvom
// objektu bio visesmislen. Za sam Zaposlenik/Student to nista ne mijenja.
class Zaposlenik : virtual public Osoba {
private:
    int radniSati;   // tjedni broj radnih sati

public:
    Zaposlenik(const string& ime, const string& prezime, const string& oib, int radniSati)
        : Osoba(ime, prezime, oib), radniSati(radniSati) {
        if (radniSati < 0)
            throw invalid_argument("Broj radnih sati ne moze biti negativan");
    }

    int getRadniSati() const { return radniSati; }

    // override: prevoditelj provjerava da doista nadjacavamo virtualnu funkciju baze
    int tjedniSati() const override { return radniSati; }

    void ispis(ostream& os) const override {
        Osoba::ispis(os);                     // zajednicki dio (ime, prezime, oib)
        os << ", radni sati: " << radniSati;  // pa vlastiti podaci
    }
};

class Student : virtual public Osoba {
private:
    int satiNastave;   // tjedni broj sati u nastavi

public:
    Student(const string& ime, const string& prezime, const string& oib, int satiNastave)
        : Osoba(ime, prezime, oib), satiNastave(satiNastave) {
        if (satiNastave < 0)
            throw invalid_argument("Broj sati nastave ne moze biti negativan");
    }

    int getSatiNastave() const { return satiNastave; }

    int tjedniSati() const override { return satiNastave; }

    void ispis(ostream& os) const override {
        Osoba::ispis(os);
        os << ", sati nastave: " << satiNastave;
    }
};

// Prima Osoba po const referenci -> radi za sve izvedene klase (polimorfizam):
// koja ce se verzija tjedniSati() i ispis() pozvati odlucuje se u vrijeme izvodjenja.
void prikazi(const Osoba& o) {
    cout << o << " -> " << o.tjedniSati() << " sati tjedno" << endl;
}

int main() {
    Osoba o("Ana", "Anic", "12345678901");
    Zaposlenik z("Marko", "Markovic", "23456789012", 40);
    Student s("Iva", "Ivic", "34567890123", 22);

    // ista funkcija, razlicito ponasanje - virtualne funkcije preko Osoba&
    prikazi(o);
    prikazi(z);
    prikazi(s);

    // pristup podacima izvedenih klasa preko getter-a
    cout << endl;
    cout << z.getIme() << " " << z.getPrezime() << " radi "
         << z.getRadniSati() << " h tjedno" << endl;
    cout << s.getIme() << " " << s.getPrezime() << " ima "
         << s.getSatiNastave() << " h nastave tjedno" << endl;

    // Polje pokazivaca na baznu klasu: objekti razlicitog tipa na jednom mjestu.
    // Brisanje preko Osoba* je ispravno jer je destruktor virtualan.
    Osoba* osobe[] = { new Zaposlenik("Petar", "Peric", "45678901234", 20),
                       new Student("Lucija", "Lucic", "56789012345", 18),
                       new Osoba("Josip", "Josipovic", "67890123456") };
    cout << endl;
    for (Osoba* p : osobe) {
        cout << *p << " -> " << p->tjedniSati() << " sati tjedno" << endl;
        delete p;
    }

    // negativan broj sati -> iznimka iz konstruktora
    cout << endl;
    try {
        Zaposlenik krivo("Ivo", "Ivic", "78901234567", -5);
        cout << krivo << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
Ana Anic (OIB: 12345678901) -> 0 sati tjedno
Marko Markovic (OIB: 23456789012), radni sati: 40 -> 40 sati tjedno
Iva Ivic (OIB: 34567890123), sati nastave: 22 -> 22 sati tjedno

Marko Markovic radi 40 h tjedno
Iva Ivic ima 22 h nastave tjedno

Petar Peric (OIB: 45678901234), radni sati: 20 -> 20 sati tjedno
Lucija Lucic (OIB: 56789012345), sati nastave: 18 -> 18 sati tjedno
Josip Josipovic (OIB: 67890123456) -> 0 sati tjedno

Greska: Broj radnih sati ne moze biti negativan
```

**Na što paziti (česte greške na kolokviju)**

- Nevirtualni destruktor u `Osoba` → `delete p` preko `Osoba*` ne poziva destruktor izvedene klase; rješenje: `virtual ~Osoba() {}`.
- Pokušaj da `operator<<` bude virtualan (ne može, nije član) ili pisanje zasebnog `operator<<` za svaku klasu; rješenje: jedan `friend operator<<` koji poziva virtualni `ispis()`.
- Zaboravljen `virtual` kod `tjedniSati()` → preko `Osoba&` uvijek se zove bazna verzija (vraća 0). Rješenje: `virtual` u bazi, `override` u izvedenima (prevoditelj tada provjerava potpis).
- Obično `public Osoba` umjesto `virtual public Osoba` → u K07 bi `ZaposleniStudent` imao dvije `Osobe` i višesmislen pristup imenu/OIB-u.
- Primanje `Osoba` po vrijednosti u `prikazi()` → "slicing" (gubi se izvedeni dio); rješenje: `const Osoba&`.

**Napomene uz tekst zadatka**

Tekst kaže "implementirajte višestruko nasljeđivanje pomoću klasa Osoba, Zaposlenik i Student", ali s te tri klase nema klase s dvije baze; prema uputi voditelja K06 gradi hijerarhiju s virtualnim nasljeđivanjem, a sam dijamant (ZaposleniStudent) je u K07. Zadatak ne zadaje main pa je napisan vlastiti. Provjera negativnih sati (iznimka) je dodana kao razumna validacija, nije tražena.

---

<a id="k07"></a>

### K07 · ZaposleniStudent (ukupni sati, vektor pokazivača na baznu klasu)  <span class="badge d3">★★★ teško</span>

**Zadatak** (Klase, 7.) · **Težina:** ★★★ teško
 — Dijamantno (virtualno) nasljeđivanje s više netrivijalnih pravila: najizvedenija klasa mora sama konstruirati virtualnu bazu, nadjačavanje `tjedniSati()`/`ispis()` je obavezno zbog višesmislenosti, plus vektor pokazivača na baznu klasu s ispravnim brisanjem.

<blockquote markdown="1">

Napišite klasu za osobe koji su zaposlenici i radnici koja ima funkciju koja računa koliko ukupno sati tjedno takva osoba provodi na poslu i fakultetu. U main funkciji napravite vektor pokazivača na baznu klasu u koji ćete dodati nekoliko osoba različitog tipa i ispisati njihove sate.

</blockquote>

**Ključni pojmovi:** višestruko nasljeđivanje, dijamantno / virtualno nasljeđivanje, konstruktor virtualne bazne klase, obavezno nadjačavanje (no unique final overrider), vector<Osoba*> + polimorfizam, virtualni destruktor i delete

**Ideja rješenja**

Ponavljaju se klase iz K06 (`Osoba`, `Zaposlenik : virtual public Osoba`, `Student : virtual public Osoba`) i dodaje `ZaposleniStudent : public Zaposlenik, public Student`. Zbog virtualnog nasljeđivanja objekt sadrži samo jednu `Osobu`, pa su `zs.getOib()` i pretvorba `ZaposleniStudent*` → `Osoba*` jednoznačne (bez `virtual` prevoditelj javlja "ambiguous base"). Virtualnu bazu konstruira NAJIZVEDENIJA klasa, zato `ZaposleniStudent` u inicijalizacijskoj listi eksplicitno zove `Osoba(ime, prezime, oib)`, a pozivi `Osoba(...)` unutar konstruktora `Zaposlenika` i `Studenta` se tada ignoriraju. Tražena funkcija je `ukupniSati()` = `getRadniSati() + getSatiNastave()`. `ZaposleniStudent` MORA nadjačati `tjedniSati()` i `ispis()`: obje srednje klase ih nadjačavaju pa bi bez vlastite verzije prevoditelj javio "no unique final overrider"; `tjedniSati()` vraća `ukupniSati()`, a `ispis()` zove `Osoba::ispis()` samo jednom pa dopisuje oba broja sati. U `main`-u je `vector<Osoba*>` s objektima svih četiriju tipova; petljom se preko `Osoba*` ispisuju objekt i `tjedniSati()` (za ZaposleniStudenta ukupni sati), a na kraju se sve briše s `delete` (ispravno zbog virtualnog destruktora).

**Rješenje** — datoteka `01_Klase/K07_zaposleni_student.cpp`

```cpp
// ============================================================
// Zadatak K07 - ZaposleniStudent (ukupni sati, vektor pokazivaca na baznu klasu)   (Klase, zadatak 7)
// Tezina: *** (tesko)
// Pojmovi: visestruko nasljedjivanje, dijamantno (virtualno) nasljedjivanje,
//          konstruktor virtualne bazne klase, obavezno nadjacavanje kod
//          visesmislenosti, vector<Osoba*> + polimorfizam, virtualni destruktor
// ------------------------------------------------------------
// Na hijerarhiju Osoba <- Zaposlenik, Osoba <- Student (zadatak K06) dodaje
// se klasa ZaposleniStudent koja nasljedjuje OBJE i ima funkciju koja racuna
// koliko ukupno sati tjedno provodi na poslu i fakultetu. U main-u je
// vector<Osoba*> s osobama razlicitog tipa; sati se ispisuju preko
// virtualne funkcije, a svi objekti se na kraju brisu.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

// ---------- bazna klasa (ista kao u K06) ----------
class Osoba {
private:
    string ime;
    string prezime;
    string oib;

public:
    Osoba(const string& ime, const string& prezime, const string& oib)
        : ime(ime), prezime(prezime), oib(oib) {}

    // virtualni destruktor: brisemo preko Osoba*, pa se mora pozvati destruktor izvedene klase
    virtual ~Osoba() {}

    const string& getIme() const { return ime; }
    const string& getPrezime() const { return prezime; }
    const string& getOib() const { return oib; }

    // tjedni broj sati obveza; obicna osoba ih nema, izvedene klase nadjacavaju
    virtual int tjedniSati() const { return 0; }

    // virtualni ispis da operator<< (nije clan, ne moze biti virtualan) ispise i izvedene klase
    virtual void ispis(ostream& os) const {
        os << ime << " " << prezime << " (OIB: " << oib << ")";
    }

    friend ostream& operator<<(ostream& os, const Osoba& o) {
        o.ispis(os);
        return os;
    }
};

// ---------- dijamant ----------
//              Osoba
//             /     \     (obje grane: virtual public Osoba)
//     Zaposlenik   Student
//             \     /
//         ZaposleniStudent
//
// "virtual public Osoba" u OBJE srednje klase: ZaposleniStudent tada sadrzi
// samo JEDNU Osobu (jedno ime, prezime, oib). Bez virtual bi imao dvije,
// pa bi zs.getIme() ili pretvorba ZaposleniStudent* -> Osoba* bila visesmislena.
class Zaposlenik : virtual public Osoba {
private:
    int radniSati;   // tjedni broj radnih sati

public:
    Zaposlenik(const string& ime, const string& prezime, const string& oib, int radniSati)
        : Osoba(ime, prezime, oib), radniSati(radniSati) {
        if (radniSati < 0)
            throw invalid_argument("Broj radnih sati ne moze biti negativan");
    }

    int getRadniSati() const { return radniSati; }

    int tjedniSati() const override { return radniSati; }

    void ispis(ostream& os) const override {
        Osoba::ispis(os);
        os << ", radni sati: " << radniSati;
    }
};

class Student : virtual public Osoba {
private:
    int satiNastave;   // tjedni broj sati u nastavi

public:
    Student(const string& ime, const string& prezime, const string& oib, int satiNastave)
        : Osoba(ime, prezime, oib), satiNastave(satiNastave) {
        if (satiNastave < 0)
            throw invalid_argument("Broj sati nastave ne moze biti negativan");
    }

    int getSatiNastave() const { return satiNastave; }

    int tjedniSati() const override { return satiNastave; }

    void ispis(ostream& os) const override {
        Osoba::ispis(os);
        os << ", sati nastave: " << satiNastave;
    }
};

// Visestruko nasljedjivanje: osoba koja je i zaposlenik i student.
class ZaposleniStudent : public Zaposlenik, public Student {
public:
    // Virtualnu baznu klasu konstruira NAJIZVEDENIJA klasa - zato ovdje sami
    // zovemo Osoba(...). Pozivi Osoba(...) unutar konstruktora Zaposlenika i
    // Studenta se u tom slucaju ignoriraju (inace bi se Osoba gradila dvaput).
    ZaposleniStudent(const string& ime, const string& prezime, const string& oib,
                     int radniSati, int satiNastave)
        : Osoba(ime, prezime, oib),
          Zaposlenik(ime, prezime, oib, radniSati),
          Student(ime, prezime, oib, satiNastave) {}

    // Trazena funkcija: ukupno sati tjedno na poslu i na fakultetu
    int ukupniSati() const { return getRadniSati() + getSatiNastave(); }

    // Override je OBAVEZAN: i Zaposlenik i Student nadjacavaju tjedniSati(),
    // pa bi klasa bez vlastite verzije imala dva "konacna" nadjacavanja
    // -> greska prevodenja. Preko Osoba* se tako dobiju ukupni sati.
    int tjedniSati() const override { return ukupniSati(); }

    // Isti razlog za ispis(). Zovemo Osoba::ispis samo JEDNOM (a ne
    // Zaposlenik::ispis + Student::ispis, jer bi se ime ispisalo dvaput).
    void ispis(ostream& os) const override {
        Osoba::ispis(os);
        os << ", radni sati: " << getRadniSati()
           << ", sati nastave: " << getSatiNastave();
    }
};

int main() {
    // Vektor pokazivaca na BAZNU klasu: u njega stanu objekti svih izvedenih
    // klasa. Pretvorba ZaposleniStudent* -> Osoba* je jednoznacna samo zato
    // sto je Osoba virtualna baza (postoji jedna Osoba u objektu).
    vector<Osoba*> osobe;
    osobe.push_back(new Osoba("Ana", "Anic", "12345678901"));
    osobe.push_back(new Zaposlenik("Marko", "Markovic", "23456789012", 40));
    osobe.push_back(new Student("Iva", "Ivic", "34567890123", 22));
    osobe.push_back(new ZaposleniStudent("Petar", "Peric", "45678901234", 20, 18));
    osobe.push_back(new ZaposleniStudent("Lucija", "Lucic", "56789012345", 8, 25));

    // Preko Osoba* se zove prava (virtualna) verzija ispis() i tjedniSati():
    // za ZaposleniStudenta to su ukupni sati (posao + fakultet).
    cout << "Tjedni sati:" << endl;
    for (const Osoba* p : osobe)
        cout << "  " << *p << " -> " << p->tjedniSati() << " sati tjedno" << endl;

    // Izravno preko objekta: dostupne su funkcije OBIJU baznih klasa,
    // a getOib() nije visesmislen jer je Osoba samo jedna.
    ZaposleniStudent zs("Josip", "Josipovic", "67890123456", 30, 12);
    cout << endl << zs.getIme() << " " << zs.getPrezime() << " (OIB " << zs.getOib() << "): "
         << "posao " << zs.getRadniSati() << " h + fakultet " << zs.getSatiNastave()
         << " h = ukupno " << zs.ukupniSati() << " h tjedno" << endl;

    // negativan broj sati -> iznimka iz konstruktora bazne klase
    cout << endl;
    try {
        ZaposleniStudent krivo("Ivo", "Ivic", "78901234567", 10, -3);
        cout << krivo << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // sve sto smo stvorili s new brisemo; delete preko Osoba* je ispravan
    // jer je destruktor virtualan
    for (Osoba* p : osobe)
        delete p;
    osobe.clear();

    return 0;
}
```

**Ispis programa**

```text
Tjedni sati:
  Ana Anic (OIB: 12345678901) -> 0 sati tjedno
  Marko Markovic (OIB: 23456789012), radni sati: 40 -> 40 sati tjedno
  Iva Ivic (OIB: 34567890123), sati nastave: 22 -> 22 sati tjedno
  Petar Peric (OIB: 45678901234), radni sati: 20, sati nastave: 18 -> 38 sati tjedno
  Lucija Lucic (OIB: 56789012345), radni sati: 8, sati nastave: 25 -> 33 sati tjedno

Josip Josipovic (OIB 67890123456): posao 30 h + fakultet 12 h = ukupno 42 h tjedno

Greska: Broj sati nastave ne moze biti negativan
```

**Na što paziti (česte greške na kolokviju)**

- Nasljeđivanje bez `virtual` → dvije kopije `Osobe` u `ZaposleniStudentu`, `getIme()`/`getOib()` i `push_back` u `vector<Osoba*>` su višesmisleni (greška prevođenja).
- Nepozivanje `Osoba(...)` iz konstruktora `ZaposleniStudent` → prevoditelj traži zadani konstruktor `Osobe` kojeg nema; virtualnu bazu uvijek inicijalizira najizvedenija klasa.
- Zaboravljeno nadjačavanje `tjedniSati()`/`ispis()` u `ZaposleniStudent` → "no unique final overrider" (obje baze nude svoju verziju).
- `ispis()` koji zove `Zaposlenik::ispis` pa `Student::ispis` → ime i OIB ispisani dvaput; rješenje: `Osoba::ispis()` jednom, pa oba broja sati.
- Zaborav `delete` za sve elemente vektora ili nevirtualni destruktor `Osobe` → curenje memorije / nepotpuno uništavanje.

**Napomene uz tekst zadatka**

U tekstu piše "zaposlenici i radnici", prema uputi misli se na zaposlenike i studente (klasa `ZaposleniStudent`). Nije zadan main pa je napisan vlastiti; u vektor su dodane i obična `Osoba`, `Zaposlenik`, `Student` i dva `ZaposleniStudenta` da se vidi različito ponašanje. Provjera negativnih sati (iznimka) je dodana kao validacija, nije tražena.

---

<a id="k08"></a>

### K08 · TimeSpan  <span class="badge d3">★★★ teško</span>

**Zadatak** (Klase, 8.) · **Težina:** ★★★ teško
 — Parsiranje i validacija formata H+:MM:SS uz iznimke, normalizacija komponenti izvan raspona, pet operatora te rubni slučajevi (višeznamenkasti sati, negativna razlika) – više međusobno povezanih zahtjeva koji svi moraju biti konzistentni.

<blockquote markdown="1">

Napišite klasu TimeSpan koja predstavlja vremenski interval (sati, minute, sekunde). Klasa treba sadržavati:

- Konstruktore:
  - TimeSpan(int h, int m, int s).
  - TimeSpan(const std::string& hhmmss) koji parsira oblik "HH:MM:SS". Dozvoliti vodeće nule ("03:07:05"); u slučaju neispravnog formata baciti std::invalid_argument.
- Aritmetičke operatore: operator+, operator-
- Operatore usporedbe: operator<, operator==
- Ispis: operator<< kao globalna funkcija koja ispisuje HH:MM:SS uz vodeće nule.

Primjer:

```
TimeSpan a("01:20:50"), b(0, 45, 30); ⇒ a - b == "00:35:20"
TimeSpan(1, 70, 125) ⇒ 02:12:05
```

Rubni slučajevi: dopustiti HH s više znamenaka ("123:04:59"), baciti std::invalid_argument ako MM/SS nisu u [0,59] ili format nije "H+:MM:SS", sve operacije moraju završiti u obliku s minutama i sekundama u rasponu [0,59].

Napomena: Za pretvaranje dijelova stringa u brojeve možete koristiti std::stoi.

</blockquote>

**Ključni pojmovi:** parsiranje i validacija stringa, normalizacija (ukupne sekunde), preopterećenje operatora + - < ==, friend operator<<, std::invalid_argument, setw/setfill s vodećim nulama

**Ideja rješenja**

Klasa interno čuva **samo ukupan broj sekundi** (`long long ukupnoSekundi`), pa je normalizacija besplatna: `TimeSpan(1, 70, 125)` je jednostavno `3600*1 + 60*70 + 125` sekundi, a sati/minute/sekunde se računaju tek pri ispisu (`/3600`, `%3600/60`, `%60`). Zbrajanje, oduzimanje i usporedbe rade nad tim jednim brojem; `operator+` i `operator-` su `const` članske funkcije koje vraćaju novi objekt preko privatnog konstruktora iz sekundi. Konstruktor iz stringa parsira oblik `H+:MM:SS` tako da se *sidri na kraj*: zadnjih 6 znakova mora biti `:MM:SS` (provjera `s[n-6]==':'` i `s[n-3]==':'`), a sve ispred toga su sati – time sati smiju imati proizvoljno mnogo znamenki (`"123:04:59"`), a `MM` i `SS` imaju točno dvije. Prije poziva `stoi`/`stoll` pomoćna funkcija `sveZnamenke` provjerava da su svi dijelovi neprazni i sastoje se samo od znamenki, pa `stoi` nikad ne dobije `"0a"` ili `"-1"`; zatim se provjerava `MM, SS <= 59`, a svaka greška baca `std::invalid_argument` s porukom. Konstruktor iz stringa je `explicit` jer može baciti iznimku pa je bolje da pretvorba bude vidljiva u kodu. `operator<<` je `friend` globalna funkcija (lijevi operand je `ostream`) koja ispisuje `setw(2)` uz `setfill('0')`, pri čemu se stari znak popune sprema i vraća jer je `setfill` ljepljiv. Negativna razlika (`b - a` kad je `b < a`) čuva se kao negativan broj sekundi i ispisuje s vodećim `-` ispred apsolutne vrijednosti (`-00:35:20`), čime minute i sekunde uvijek ostaju u `[0,59]`.

**Rješenje** — datoteka `01_Klase/K08_timespan.cpp`

```cpp
// ============================================================
// Zadatak K08 - TimeSpan   (Klase, zadatak 8)
// Tezina: *** (tesko)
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
```

**Ispis programa**

```text
a = 01:20:50, b = 00:45:30
a - b = 00:35:20
a + b = 02:06:20
a - b == 00:35:20 ? da
TimeSpan(1, 70, 125) = 02:12:05
velik = 123:04:59, velik + 00:00:01 = 123:05:00
b - a = -00:35:20
a < b: false, b < a: true
a == TimeSpan(1, 20, 50): true
"03:07:05" -> 03:07:05
"1:02:03" -> 01:02:03
"0:00:00" -> 00:00:00
Greska: Neispravan format (ocekujem H+:MM:SS): "1:2:03"
Greska: Minute i sekunde moraju biti u [0,59]: "01:60:00"
Greska: Minute i sekunde moraju biti u [0,59]: "01:00:75"
Greska: Neispravan format (ocekujem H+:MM:SS): "01:00"
Greska: Neispravan format (ocekujem H+:MM:SS): "abc"
Greska: Neispravan format (ocekujem H+:MM:SS): "-01:00:00"
Greska: Neispravan format (ocekujem H+:MM:SS): "01:0a:00"
Greska: Neispravan format (ocekujem H+:MM:SS): "01:00:00:00"
Greska: Neispravan format (ocekujem H+:MM:SS): "01:00:00 "
```

**Na što paziti (česte greške na kolokviju)**

- Čuvanje tri odvojena polja (h, m, s) i ručno prenošenje viška u svakom operatoru – lako se zaboravi normalizirati rezultat (posebno oduzimanja); rješenje sve svodi na ukupne sekunde pa je normalizacija automatska.
- Parsiranje s `substr(0,2)`, `substr(3,2)`, `substr(6,2)` prihvaća samo dvoznamenkaste sate i ne otkriva višak znakova (`"01:00:00:00"`, `"01:00:00 "`); sidrenje na zadnjih 6 znakova rješava oba problema.
- Oslanjanje samo na `stoi` za validaciju: `stoi("0a")` vraća 0 bez iznimke, a `stoi("-1")` vraća -1 – zato se prije toga provjerava da su svi dijelovi isključivo znamenke.
- `setfill('0')` ostaje aktivan na `cout` i nakon ispisa (ljepljiv manipulator) pa kvari kasnije `setw` ispise; rješenje sprema i vraća stari fill (`os.fill(stari)`).
- Zaboravljene zagrade u `cout << (a < b)` – `<<` ima veći prioritet od `<` i `==`; također `3600 * h` u `int` može preljeti za velike sate, zato `3600LL`.

**Napomene uz tekst zadatka**

Zadatak ne definira što vrijedi za negativan rezultat oduzimanja (a − b kad je a < b); prema uputi odabrano je pravilo da se negativan interval dopušta i ispisuje s vodećim znakom '-' (npr. `b - a = -00:35:20`), a minute i sekunde ostaju u [0,59]. Primjer iz zadatka `a - b == "00:35:20"` shvaćen je kao pseudo-zapis: konstruktor iz stringa je `explicit`, pa se u `main` uspoređuje s `TimeSpan("00:35:20")`. Format `H+:MM:SS` tumačen je tako da sati smiju imati jednu ili više znamenki (`"1:02:03"` je ispravno), a `MM` i `SS` točno dvije. Za sate se koristi `stoll` (umjesto predloženog `stoi`) da bi vrlo velik broj sati stao u `long long`; apsurdno dugačak niz znamenki (> 18) bacio bi `std::out_of_range` iz `stoll`, ne `invalid_argument`. Zadatak ne daje `main`, pa je napisan vlastiti koji pokriva sve zahtjeve i putanje s iznimkama.

---

<a id="k09"></a>

### K09 · StatisticsInt  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 9.) · **Težina:** ★★☆ srednje
 — Jedna klasa bez operatora, ali spaja citanje iz datoteke, iznimke i cetiri STL algoritma; medijan ima rubni slucaj parnog broja elemenata (uz opasnost od preljeva pri zbrajanju dvaju int-ova) i trazi sortiranje kopije unutar const metode.

<blockquote markdown="1">

Napravite klasu StatisticsInt koja prima `std::vector<int>` i omogućuje izračun osnovnih statistika.

- Implementirajte metode int min() const, int max() const, double mean() const i double median() const.
- Ako je skup prazan, sve metode trebaju baciti std::logic_error.

U main funkciji učitajte brojeve iz datoteke u `std::vector<int>`, stvorite objekt StatisticsInt i ispišite izračunate vrijednosti.

</blockquote>

**Ključni pojmovi:** const metode, std::logic_error, std::min_element / std::max_element, std::accumulate, medijan (sortirana kopija), citanje iz datoteke (ifstream), pretvorba u double prije zbrajanja (bez preljeva int-a)

**Ideja rješenja**

Klasa `StatisticsInt` prima `std::vector<int>` po const referenci i sprema vlastitu kopiju u privatni clan `podaci`, pa objekt ne ovisi o zivotnom vijeku izvornog vektora; konstruktor je `explicit` da se vektor ne pretvara tiho u `StatisticsInt`. Sve cetiri metode su `const` jer samo citaju podatke, a svaka prvo poziva privatni pomocnik `provjeriPrazan()` koji za prazan skup baca `std::logic_error` - provjera je na jednom mjestu umjesto kopirana u svaku metodu. `min()` i `max()` su jednolinijski pozivi `std::min_element` / `std::max_element` (dereferenciramo vraceni iterator). `mean()` zbraja pomocu `std::accumulate` s pocetnom vrijednoscu `0.0` - tip pocetne vrijednosti odredjuje tip zbroja, pa se sve racuna u `double` i nema cjelobrojnog dijeljenja ni preljeva. `median()` mora sortirati, a metoda je `const`, pa sortira kopiju vektora; za neparan `n` vraca srednji element `kopija[n/2]`, za paran prosjek dvaju srednjih, pri cemu se prvi element pretvara u `double` PRIJE zbrajanja (`(static_cast<double>(kopija[n/2-1]) + kopija[n/2]) / 2.0`) da zbroj dvaju velikih int-ova ne prelije. U `main()` se brojevi citaju petljom `while (ulaz >> x)` iz `brojevi.txt`; rezultati sve cetiri metode prvo se spremaju u varijable (unutar `try`), a tek onda ispisuju (3, 21, 9.6, 8.5), pa se kod prazne datoteke ispise samo cista poruka greske. Zatim se za prazan vektor svaka metoda poziva u vlastitom `try` bloku, opet preko varijable, i hvata se `logic_error`.

**Rješenje** — datoteka `01_Klase/K09_statistics_int.cpp`

```cpp
// ============================================================
// Zadatak K09 - StatisticsInt   (Klase, zadatak 9)
// Tezina: ** (srednje)
// Pojmovi: klasa, const metode, iznimke (logic_error), std::vector,
//          std::min_element / std::max_element, std::accumulate, std::sort,
//          medijan (paran/neparan broj elemenata), citanje iz datoteke (ifstream)
// ------------------------------------------------------------
// Klasa StatisticsInt prima std::vector<int> i racuna min, max, aritmeticku
// sredinu (mean) i medijan. Ako je skup prazan, sve metode bacaju
// std::logic_error. U main-u se brojevi ucitavaju iz datoteke brojevi.txt,
// ispisuju se statistike, a zatim se demonstrira i prazan skup.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // min_element, max_element, sort
#include <numeric>     // accumulate
#include <stdexcept>   // logic_error

using namespace std;

class StatisticsInt {
private:
    vector<int> podaci;

    // Zajednicka provjera koju svaka metoda poziva prije racunanja.
    // Prazan skup nema min/max/mean/median -> logicka greska, ne greska unosa.
    void provjeriPrazan() const {
        if (podaci.empty())
            throw logic_error("Skup podataka je prazan");
    }

public:
    // explicit: sprjecava tihu pretvorbu vector<int> -> StatisticsInt.
    // Vektor primamo po const referenci (bez nepotrebnog kopiranja) i
    // spremamo vlastitu kopiju, pa objekt ne ovisi o originalnom vektoru.
    explicit StatisticsInt(const vector<int>& v) : podaci(v) {}

    // Sve metode su const: samo citaju podatke, ne mijenjaju objekt.
    int min() const {
        provjeriPrazan();
        return *min_element(podaci.begin(), podaci.end());   // iterator -> vrijednost
    }

    int max() const {
        provjeriPrazan();
        return *max_element(podaci.begin(), podaci.end());
    }

    double mean() const {
        provjeriPrazan();
        // Pocetna vrijednost 0.0 (a ne 0!) -> zbroj se racuna u double,
        // pa nema cjelobrojnog dijeljenja ni preljeva int-a.
        const double zbroj = accumulate(podaci.begin(), podaci.end(), 0.0);
        return zbroj / static_cast<double>(podaci.size());
    }

    double median() const {
        provjeriPrazan();
        // sort mijenja redoslijed, a metoda je const -> sortiramo kopiju
        vector<int> kopija = podaci;
        sort(kopija.begin(), kopija.end());
        const size_t n = kopija.size();
        if (n % 2 == 1)
            return kopija[n / 2];                          // neparan broj: srednji element
        // Paran broj: prosjek dva srednja. Prvi element pretvaramo u double PRIJE
        // zbrajanja, inace se dva int-a zbroje kao int i mogu prelijati.
        return (static_cast<double>(kopija[n / 2 - 1]) + kopija[n / 2]) / 2.0;
    }
};

int main() {
    // Ucitavanje brojeva iz datoteke u vector<int>
    const string imeDatoteke = "brojevi.txt";
    ifstream ulaz(imeDatoteke);
    if (!ulaz) {
        cerr << "Ne mogu otvoriti datoteku " << imeDatoteke << endl;
        return 1;
    }

    vector<int> brojevi;
    int x;
    while (ulaz >> x)          // cita dok ima brojeva (staje na kraju datoteke)
        brojevi.push_back(x);

    cout << "Ucitano " << brojevi.size() << " brojeva:";
    for (int b : brojevi) cout << ' ' << b;
    cout << endl;

    // Statistike ucitanog skupa (try za slucaj da je datoteka prazna).
    // Rezultate prvo spremamo u varijable, a tek onda ispisujemo: kod
    // cout << "min = " << s.min() tekst "min = " bi se ispisao PRIJE nego
    // metoda stigne baciti iznimku, pa bi ispis bio pokvaren.
    try {
        StatisticsInt s(brojevi);
        const int    najmanji = s.min();
        const int    najveci  = s.max();
        const double sredina  = s.mean();
        const double medijan  = s.median();
        cout << "min    = " << najmanji << endl;   // 3
        cout << "max    = " << najveci  << endl;   // 21
        cout << "mean   = " << sredina  << endl;   // 9.6
        cout << "median = " << medijan  << endl;   // 8.5
    } catch (const logic_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // Prazan skup: svaka od metoda mora baciti logic_error.
    // Rezultat prvo spremamo u varijablu, a tek onda ispisujemo, da se
    // "min = " ne ispise prije nego metoda baci iznimku.
    cout << "\nPrazan skup:" << endl;
    vector<int> prazniVektor;
    StatisticsInt prazan(prazniVektor);
    try {
        const int m = prazan.min();
        cout << "min = " << m << endl;
    } catch (const logic_error& e) {
        cout << "min():    greska - " << e.what() << endl;
    }
    try {
        const int m = prazan.max();
        cout << "max = " << m << endl;
    } catch (const logic_error& e) {
        cout << "max():    greska - " << e.what() << endl;
    }
    try {
        const double m = prazan.mean();
        cout << "mean = " << m << endl;
    } catch (const logic_error& e) {
        cout << "mean():   greska - " << e.what() << endl;
    }
    try {
        const double m = prazan.median();
        cout << "median = " << m << endl;
    } catch (const logic_error& e) {
        cout << "median(): greska - " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano 10 brojeva: 12 7 3 9 15 7 21 4 8 10
min    = 3
max    = 21
mean   = 9.6
median = 8.5

Prazan skup:
min():    greska - Skup podataka je prazan
max():    greska - Skup podataka je prazan
mean():   greska - Skup podataka je prazan
median(): greska - Skup podataka je prazan
```

**Na što paziti (česte greške na kolokviju)**

- `accumulate(..., 0)` s cjelobrojnom nulom zbraja u `int`, a dijeljenje sa `size()` daje cjelobrojni rezultat (9 umjesto 9.6); rjesenje koristi `0.0` i `static_cast<double>`.
- Kod parnog broja elemenata `(a + b) / 2.0` prvo zbroji dva `int`-a kao `int` (npr. 2000000000 + 2000000000 -> preljev, UB, rezultat -1.47e8), a tek onda dijeli u double; rjesenje pretvara prvi element u `double` prije zbrajanja pa je zbroj vec `double`.
- Sortiranje originalnog vektora unutar `median() const` se ne kompajlira (a bez `const` bi mijenjalo podatke) - rjesenje sortira kopiju.
- Zaboravljen slucaj parnog broja elemenata kod medijana ili dijeljenje s `2` umjesto `2.0` (8 umjesto 8.5).
- `*min_element` na praznom vektoru je nedefinirano ponasanje - zato provjera praznog skupa ide PRIJE algoritma, u svakoj metodi.
- Pisati `cout << "min = " << s.min()` - tekst `min = ` se ispise prije nego sto iznimka bude bacena, pa je ispis pokvaren (`min    = Greska: ...`); rjesenje u OBA dijela main-a (ucitani skup i prazan skup) rezultat prvo sprema u varijablu, a tek onda ispisuje.

**Napomene uz tekst zadatka**

Zadatak ne imenuje datoteku - prema uputi voditelja koristi se `brojevi.txt` iz mape cjeline, koja se otvara relativno, pa program treba pokrenuti iz te mape. Zadatak kaze da metode bacaju iznimku za prazan skup, pa konstruktor namjerno prihvaca prazan vektor (ne baca), a iznimka nastaje tek pri pozivu metode. Datoteka sadrzi broj 7 dvaput, sto ne utjece na rezultate. Oba prigovora recenzenta bila su tocna i oba su ispravljena: preljev kod medijana provjeren je pod UBSan-om s {2000000000, 2000000000} (sada cisto, medijan 2e+09), a prazna datoteka testirana je na kopiji u scratch mapi (ispis: `Ucitano 0 brojeva:` pa `Greska: Skup podataka je prazan`, bez visece oznake `min    = `). Datoteka brojevi.txt u repozitoriju nije mijenjana (git status potvrdjuje). git status prikazuje i izmijenjen K15_vozilo_registracija.cpp - to nije iz ovog zadatka i nisam ga dirao.

---

<a id="k10"></a>

### K10 · Date  <span class="badge d3">★★★ teško</span>

**Zadatak** (Klase, 10.) · **Težina:** ★★★ teško
 — Više međusobno povezanih zahtjeva: validacija s pravilom prijestupne godine i bitnim redoslijedom provjera, dva operatora usporedbe i prefiksni `++` s prijelazom mjeseca i godine; rubrika ovakav Date s `++` izričito svrstava u ***.

<blockquote markdown="1">

Implementirajte klasu Date:

- Napišite konstruktor Date(int y,int m,int d).
- Validirajte datum: pravilo prijestupne godine (djeljivo s 4 i ne s 100, osim ako je djeljivo s 400). Provjerite raspon mjeseca (1–12) i dana (1–days_in_month).
- Napišite operator< i operator== (kronološka usporedba).
- Implementirajte prefiksni operator++() — prijelaz na sljedeći dan.

U main testirajte: 29.2. u prijestupnoj/neprijestupnoj godini.

</blockquote>

**Ključni pojmovi:** validacija u konstruktoru, std::invalid_argument, prijestupna godina, static članske funkcije, operator< i operator==, prefiksni operator++

**Ideja rješenja**

Klasa `Date` čuva `godina`, `mjesec`, `dan`, a cijelo znanje o kalendaru drži u tri `static` funkcije: `is_leap(y)` (djeljivo s 4 i ne sa 100, ili djeljivo s 400), `days_in_month(y, m)` (tablica od 12 brojeva, veljača 29 u prijestupnoj godini) i `is_valid(y, m, d)`. Funkcije su statičke jer ovise samo o argumentima, pa ih konstruktor može pozvati prije nego što objekt postoji, a `main` ih može zvati kao `Date::is_leap(2024)`. Konstruktor validira ulaz i za neispravan datum baca `std::invalid_argument` — tako nikad ne postoji `Date` s nemogućim vrijednostima, pa ostale metode ništa ne moraju provjeravati. U `is_valid` redoslijed uvjeta je bitan: raspon mjeseca provjerava se prije poziva `days_in_month`, jer bi `dani[m-1]` za `m = 13` čitao izvan niza (kratki spoj `&&`). `operator<` uspoređuje leksikografski — prvo godinu, pa mjesec, pa dan — a `operator==` traži jednakost sva tri polja; oba su `const` članovi. Prefiksni `operator++()` nema parametar i vraća `Date&`: ako dan nije zadnji u mjesecu samo ga poveća, inače postavlja dan na 1 i prelazi na sljedeći mjesec, a s 12. mjeseca na 1. mjesec sljedeće godine. Za ispis je dodan `friend operator<<` (lijevi operand je `ostream`, pa ne može biti član), a radi usporedbe s prefiksnim dodan je i postfiksni `operator++(int)` koji vraća staru kopiju po vrijednosti.

**Rješenje** — datoteka `01_Klase/K10_date.cpp`

```cpp
// ============================================================
// Zadatak K10 - Date   (Klase, zadatak 10)
// Tezina: *** (tesko)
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
```

**Ispis programa**

```text
Prijestupne godine: 2024 -> true, 2023 -> false, 1900 -> false, 2000 -> true

Validacija datuma:
29.2.2024. je ispravan datum
Greska: Neispravan datum: 29.2.2023.
29.2.2000. je ispravan datum
Greska: Neispravan datum: 29.2.1900.
Greska: Neispravan datum: 31.4.2024.
Greska: Neispravan datum: 1.13.2024.
Greska: Neispravan datum: 0.1.2024.

Prefiksni ++ (sljedeci dan):
28.2.2024. -> 29.2.2024.
29.2.2024. -> 1.3.2024.
28.2.2023. -> 1.3.2023.
30.4.2024. -> 1.5.2024.
31.12.2023. -> 1.1.2024.

Usporedbe:
29.2.2024. < 1.3.2024. : true
1.3.2024. < 29.2.2024. : false
29.2.2024. == 29.2.2024. : true
29.2.2024. == 1.3.2024. : false
31.12.2023. < 1.1.2024. : true
31.12.2023. + 1 dan = 1.1.2024., == 1.1.2024. : true
p++ vraca 31.12.2024., p je sada 1.1.2025.
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti iznimku za stoljeća: 1900 nije prijestupna (djeljiva sa 100), a 2000 jest (djeljiva s 400); rješenje testira obje.
- Pozvati `days_in_month(y, m)` prije provjere `1 <= m <= 12` — indeks `dani[m-1]` izlazi izvan niza; u `is_valid` provjera mjeseca ide prva.
- Prefiksni `++` koji vraća `void` ili kopiju umjesto `Date&`, ili zamjena s postfiksnim `operator++(int)`; rješenje ima signaturu `Date& operator++()`.
- `operator<` koji uspoređuje samo dan ili računa `y*365 + m*31 + d` — usporedba mora ići godina, pa mjesec, pa dan.
- Prijelaz 31.12. -> 1.1. bez povećanja godine, ili 28.2. -> 1.3. u prijestupnoj godini jer se broj dana računa bez godine.

**Napomene uz tekst zadatka**

Zadatak ne kaže koju iznimku baciti za neispravan datum — prema uputi koristi se `std::invalid_argument` iz konstruktora. Nije zadan ni format ispisa, pa je dodan `friend operator<<` u obliku `d.m.gggg.`. Postfiksni `operator++(int)` nije tražen; dodan je kao dopuna uz komentar. Nema zadanog `main`-a; vlastiti pokriva 29.2.2024/2023, 1900/2000, 31.4., mjesec 13, dan 0, prijelaze mjeseca i godine te usporedbe. Jedina izmjena u odnosu na postojeću datoteku: `p++` i `p` bili su u istom `cout` izrazu, što je razdvojeno u dvije naredbe jer je redoslijed evaluacije operanada `<<` propisan tek od C++17.

---

<a id="k11"></a>

### K11 · Domino  <span class="badge d3">★★★ teško</span>

**Zadatak** (Klase, 11.) · **Težina:** ★★★ teško
 — Zadani main mora raditi bez izmjena, a traži tri konstruktora, unarni operator-, operatore >> i << te operator== koji NIJE simetrična relacija ("d1 se nastavlja na d2"). Uz to treba uočiti tipfeler `d1 = d2` u zadatku.

<blockquote markdown="1">

Proširite klasu Domino kako bi sljedeći program ispravno radio. Pretpostavka je da se pločica stavlja samo na kraj reda domina. Nije potrebno provjeravati duplikate.

```cpp
class Domino {int left, right;}
int main(){
    vector<Domino> v {{0, 1}, {1, 3}, {3, 4}};
    Domino d1, d2(v.back());
    while(1){
        cin >> d1;
        if (d1 = d2 || -d1 == d2){ // -d1 je flipana domina
            cout << d1;
            break;
        }
    }
}
```

</blockquote>

**Ključni pojmovi:** preopterećenje operatora, asimetrični operator==, unarni operator-, friend operator>> i operator<<, kopirajući konstruktor, zadani main bez izmjena

**Ideja rješenja**

Klasa `Domino` ima privatne `int left, right` (u `class`-u su članovi privatni po defaultu). Iz zadanog `main`-a čitamo što sve treba: `Domino d1` traži **defaultni konstruktor**, `vector<Domino> v{{0,1},...}` traži **konstruktor s dva parametra** (ne-`explicit`, da radi vitičasta inicijalizacija), a `Domino d2(v.back())` **kopirajući konstruktor**; uz njega je `= default` naveden i `operator=` da klasa bude usklađena (pravilo tri). Unarni `operator-()` je `const` metoda koja vraća **novu** okrenutu pločicu `Domino(right, left)`, a ne mijenja ovu. Ključ zadatka je semantika `d1 == d2`: istina je ako se `d1` može staviti na kraj reda iza `d2`, tj. `d1.left == d2.right` — relacija je **asimetrična**, zato se u `main`-u posebno provjerava i `-d1 == d2` (okrenuta pločica). `operator==`, `operator>>` i `operator<<` su `friend` funkcije: lijevi operand kod `>>`/`<<` je tok pa ne mogu biti članovi, a svi trebaju pristup privatnim članovima. Operandi se primaju kao `const Domino&` pa se `-d1` (privremeni objekt) može uspoređivati. Program u petlji čita pločice dok ne nađe onu koja se (izravno ili okrenuta) nastavlja na `[3|4]` i ispiše ju u obliku `[7|4]`.

**Rješenje** — datoteka `01_Klase/K11_domino.cpp`

```cpp
// ============================================================
// Zadatak K11 - Domino   (Klase, zadatak 11)
// Tezina: *** (tesko)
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
```

**Ispis programa** (ulaz: `5 6\n7 4\n`)

```text
[7|4]
```

**Na što paziti (česte greške na kolokviju)**

- Napisati simetričan `operator==` (`a.left==b.left && a.right==b.right`): tada `d1 == d2` nikad ne znači "nastavlja se"; rješenje uspoređuje `a.left == b.right`.
- Prepisati tipfeler `if (d1 = d2 || ...)`: `=` je pridruživanje i uopće se ne prevodi (nema `operator=` s `bool`); ispravljeno na `==` i označeno komentarom NAPOMENA.
- `operator-()` koji mijenja pločicu (`swap(left,right)`) umjesto da vraća novu: tada `-d1 == d2` ima nuspojavu i `cout << d1` ispisuje krivu pločicu; rješenje je `const` metoda koja vraća novi objekt.
- Zaboraviti defaultni konstruktor: `Domino d1;` se ne prevodi čim postoji bilo koji drugi konstruktor.
- `operator>>`/`operator<<` kao članovi klase: lijevi operand je `istream`/`ostream`, pa moraju biti globalne (friend) funkcije koje vraćaju referencu na tok radi ulančavanja.

**Napomene uz tekst zadatka**

U zadatku piše `if (d1 = d2 || -d1 == d2)` — očiti tipfeler, ispravljeno na `d1 == d2` i označeno komentarom `// NAPOMENA`. Zadani `main` s `while(1)` vrti se beskonačno ako ulaz završi bez pogotka; ostavljeno doslovno, samo napomenuto u komentaru. `cout << d1` ispisuje pločicu kako je učitana (`[7|4]`), ne okrenutu — tako je u zadanom main-u.

---

<a id="k12"></a>

### K12 · Dog i Owner (statička varijabla)  <span class="badge d1">★ lako</span>

**Zadatak** (Klase, 12.) · **Težina:** ★☆☆ lako
 — Dvije jednostavne klase bez nasljeđivanja i operatora; jedini novi pojam je statički član klase i njegova definicija izvan klase, uz defaultni argument konstruktora.

<blockquote markdown="1">

Napisati klase koja predstavljaju pse i vlasnike. Zajedničko svojstvo svih pasa da laju ”vau-vau” modelirajte statičkom varijablom. Napisati klase Dog i Owner tako da sljedeći kod ispravno radi i ispisuje

```
Kira:vau-vau
Remi:vau-vau
Lea:vau-vau
```

```cpp
int main()
{
    vector<Dog*> v = {new Dog("Kira", "Wheaten Terrier"),
                      new Dog("Remi", "Russian Terrier", 14),
                      new Dog("Lea", "Mixed breed", 13)};
    Owner o1("Mate");
    for(auto dog : v) o1.add(*dog);
    o1.barking();
    for(auto dog : v) delete dog;
}
```

</blockquote>

**Ključni pojmovi:** statički član klase, definicija statičkog člana izvan klase, defaultni argument konstruktora, referenca kao parametar, vector pokazivača bez vlasništva, zadani main

**Ideja rješenja**

Klasa `Dog` ima privatne članove `ime`, `pasmina` i `godine` te javni `static const string zvuk`. Statički član pripada klasi, a ne objektu: svi psi dijele jednu vrijednost `"vau-vau"`, koja se definira točno jednom izvan klase (`const string Dog::zvuk = "vau-vau";`) - sama deklaracija u klasi ne zauzima memoriju. Konstruktor ima defaultni argument `int godine = 0` jer ga zadani `main` poziva i s dva i s tri argumenta. Metoda `bark() const` ispisuje `ime:zvuk`; statički član se slobodno koristi i u nestatičkoj metodi. `Owner` pamti `vector<Dog*>`: `add(Dog& d)` sprema adresu psa (main zove `o1.add(*dog)`), a `barking() const` za svakog psa poziva `bark()`. `Owner` nije vlasnik memorije - pse stvara i briše `main` - pa nema destruktora s `delete` niti treba pravilo tri; kopija vlasnika smije dijeliti iste pokazivače.

**Rješenje** — datoteka `01_Klase/K12_dog_owner_static.cpp`

```cpp
// ============================================================
// Zadatak K12 - Dog i Owner (staticka varijabla)   (Klase, zadatak 12)
// Tezina: * (lako)
// Pojmovi: staticki clan klase, definicija statickog clana izvan klase,
//          defaultni argument konstruktora, referenca kao parametar,
//          vector pokazivaca (bez vlasnistva), zadani main bez izmjena
// ------------------------------------------------------------
// Klase Dog (ime, pasmina, godine) i Owner (ime + popis pasa). Zvuk
// "vau-vau" zajednicki je svim psima pa je staticki clan klase Dog
// (jedna kopija za cijelu klasu, a ne po objektu). Owner::add prima
// psa po referenci, a barking() ispisuje "Ime:vau-vau" za svakog psa.
// ============================================================
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Dog {
    string ime;
    string pasmina;
    int godine;

public:
    // static: svojstvo KLASE, a ne pojedinog objekta - svi psi dijele
    // jednu te istu vrijednost, pa se ne sprema u svaki objekt posebno.
    // const: zvuk se ne mijenja.
    static const string zvuk;

    // Defaultni argument za godine: main poziva konstruktor i s 2 i s 3
    // argumenta (Dog("Kira", "Wheaten Terrier") i Dog("Remi", ..., 14)).
    // 0 znaci "nepoznato".
    Dog(const string& ime, const string& pasmina, int godine = 0)
        : ime(ime), pasmina(pasmina), godine(godine) {}

    const string& getIme() const { return ime; }
    const string& getPasmina() const { return pasmina; }
    int getGodine() const { return godine; }

    // Pas laje: "Ime:vau-vau". const jer ne mijenja psa.
    // Staticki clan smije se koristiti i u obicnoj (nestatickoj) metodi.
    void bark() const { cout << ime << ":" << zvuk << endl; }
};

// Definicija statickog clana - tocno jednom, izvan klase (u .cpp datoteci).
// Sama deklaracija u klasi ne zauzima memoriju.
const string Dog::zvuk = "vau-vau";

class Owner {
    string ime;
    vector<Dog*> psi;   // pokazivaci na pse; Owner NIJE vlasnik memorije

public:
    explicit Owner(const string& ime) : ime(ime) {}

    const string& getIme() const { return ime; }

    // Prima psa po referenci (main zove o1.add(*dog)) i pamti njegovu
    // adresu. Ne kopiramo psa i ne brisemo ga - pse je stvorio i brise
    // main (for(auto dog : v) delete dog;), pa je Owner samo "korisnik".
    // Zato klasa nema destruktor s delete niti treba pravilo tri:
    // kopija vlasnika smije dijeliti iste pokazivace.
    void add(Dog& d) { psi.push_back(&d); }

    // Svi psi vlasnika laju, redom kojim su dodani.
    void barking() const {
        for (const Dog* d : psi) d->bark();
    }
};

int main()
{
vector<Dog*> v = {new Dog("Kira", "Wheaten Terrier"),
new Dog("Remi", "Russian Terrier", 14),
new Dog("Lea", "Mixed breed", 13)};
Owner o1("Mate");
for(auto dog : v) o1.add(*dog);
o1.barking();
for(auto dog : v) delete dog;
}
```

**Ispis programa**

```text
Kira:vau-vau
Remi:vau-vau
Lea:vau-vau
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti definiciju statičkog člana izvan klase (`const string Dog::zvuk = ...`) - program se prevodi, ali linker javi "undefined reference". U rješenju je definicija odmah ispod klase.
- Konstruktor bez defaultnog argumenta za godine: `new Dog("Kira", "Wheaten Terrier")` se ne bi preveo. Rješenje ima `int godine = 0`.
- `add` koji prima `Dog` po vrijednosti ili `Dog*` - zadani main šalje `*dog`, dakle referencu; rješenje ima `add(Dog& d)` i sprema `&d`.
- Pisati `delete` u destruktoru klase `Owner` - pse već briše main, pa bi to bilo dvostruko brisanje. Owner samo koristi pse i ne posjeduje ih.
- Izostavljanje `const` na `bark()` i `barking()` iako ne mijenjaju objekt.

**Napomene uz tekst zadatka**

Zadatak ne kaže koja je defaultna vrijednost godina - uzeto 0 ("nepoznato"). Owner sprema pokazivače (a ne kopije) na pse, što znači da barking() treba pozvati dok psi postoje - u zadanom mainu je to zadovoljeno. Zadani main korišten doslovno.

---

<a id="k13"></a>

### K13 · GeoPoint  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 13.) · **Težina:** ★★☆ srednje
 — Jedna klasa s nekoliko operatora usporedbe i binarnim operatorom- koji vraća double; glavna zamka je pretvoriti (dužina, 'E'/'W') u predznačeni broj i pravilno protumačiti "manja je ona koja je istočnije".

<blockquote markdown="1">

Napišite klasu GeoPoint koja predstavlja geografsku točku na Zemlji. Svaka geografska točka definirana je svojom geografskom širinom i dužinom, te oznakom polutke (’N’ za sjevernu, ’S’ za južnu) i oznakom za istočno ili zapadno od nultog meridijana (’E’ za istočno, ’W’ za zapadno). Točke su jednake ako imaju istu geografsku dužinu, a manja je ona koja je istočnije.

```cpp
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
```

</blockquote>

**Ključni pojmovi:** predznačena geografska dužina (E+/W-), operator==, operator<, operator>, operator- koji vraća double, const metode, iznimka u konstruktoru (invalid_argument)

**Ideja rješenja**

`GeoPoint` čuva širinu, dužinu i dvije oznake (`'N'/'S'`, `'E'/'W'`); konstruktor baca `std::invalid_argument` za neispravnu oznaku. Ključna odluka: pomoćne `const` metode `signedLatitude()` i `signedLongitude()` pretvaraju par (vrijednost, oznaka) u **predznačeni broj** — `E` pozitivno, `W` negativno (isto `N`/`S`). Tako sve točke leže na istoj brojevnoj osi i usporedbe su jednostavne: `16.44 E -> +16.44`, `74.01 W -> -74.01`. `operator==` uspoređuje predznačene dužine (točke su jednake ako imaju istu dužinu; širina se ne gleda). Tekst kaže "manja je ona koja je istočnije", pa je `a < b` istina kad `a` ima **veću** predznačenu dužinu — obrnuto od intuicije, ali doslovno po zadatku. `operator>` se izvodi iz `<` zamjenom operanada (`other < *this`), tako da je pravilo zapisano na jednom mjestu. `operator-` vraća `double` (razliku predznačenih dužina u stupnjevima), jer razlika dviju točaka nije točka; može biti i negativna. Iznad `main`-a je u komentaru objašnjen očekivani ispis: `Ne`, `Ne`, `Ne`, `90.4462`, `15.6244`.

**Rješenje** — datoteka `01_Klase/K13_geopoint.cpp`

```cpp
// ============================================================
// Zadatak K13 - GeoPoint   (Klase, zadatak 13)
// Tezina: ** (srednje)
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
```

**Ispis programa**

```text
Ne
Ne
Ne
Split - New York: 90.4462
Buenos Airesa - New York: 15.6244
```

**Na što paziti (česte greške na kolokviju)**

- Uspoređivati samo brojčanu dužinu bez oznake polutke: 16.44 E i 74.01 W tada se gledaju kao 16.44 < 74.01, što nema geografskog smisla; rješenje sve svodi na predznačene vrijednosti.
- Napisati `operator<` "intuitivno" (manja = manja predznačena dužina, tj. zapadnija): zadatak izričito kaže da je manja ona koja je istočnije, pa je usporedba obrnuta (`>` na predznačenim dužinama).
- `operator-` koji vraća `GeoPoint` umjesto `double`: `cout << split - newYork` onda traži `operator<<` za točku, a rezultat nije smislena točka.
- Zaboraviti `const` na operatorima usporedbe i `operator-`: metode ne mijenjaju objekt, a bez `const` ne rade nad `const` objektima.
- Izvoditi `operator>` neovisno o `<` (dupla logika, lako se razjedini); rješenje ga svodi na `other < *this`.

**Napomene uz tekst zadatka**

"Manja je ona koja je istočnije" protumačeno doslovno (i prema uputi voditelja): `a < b` ako je `a` istočnije. Zato sva tri pitanja u zadanom main-u daju `Ne`; s intuitivnim poretkom (zapadnije = manje) ispis bi bio `Ne, Da, Da`. Predznak: E/N pozitivno, W/S negativno. Zadani main je doslovan, pa iznimka iz konstruktora (neispravna oznaka) nije demonstrirana; tipfeler "Buenos Airesa" u ispisu ostavljen kako piše u zadatku.

---

<a id="k14"></a>

### K14 · Pet / Dog / Cat / Owner  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 14.) · **Težina:** ★★☆ srednje
 — Hijerarhija klasa s apstraktnom bazom, čisto virtualnom funkcijom, virtualnim destruktorom i polimorfnim pozivom preko Pet*; klasičan Animal/Dog/Cat obrazac srednje težine.

<blockquote markdown="1">

Napisati klase koja predstavljaju vlasnike i kućne ljubimce tako da sljedeći kod ispravno radi i ispisuje

```
Kira:vau
Kiki:mjau
Lea:vau-vau
```

```cpp
int main()
{
    vector<Pet*> v = {new Dog("Kira", "Wheaten Terrier", "vau"),
                      new Cat("Kiki", "House Cat", "mjau"),
                      new Dog("Leas", "Mixed breed", "vau-vau")};
    Owner o1("Mate");
    for(auto pet : v) o1.add(*pet);
    o1.sounds();
    for(auto pet : v) delete pet;
}
```

</blockquote>

**Ključni pojmovi:** nasljeđivanje, apstraktna klasa (čisto virtualna funkcija), polimorfizam preko pokazivača na bazu, virtualni destruktor, override, poziv konstruktora bazne klase

**Ideja rješenja**

Bazna klasa `Pet` sadrži ono što je zajedničko svim ljubimcima: `ime` i `pasminu` (protected) te getter `getIme()`. Funkcija `virtual string sound() const = 0;` je čisto virtualna - "općeniti ljubimac" ne zna kako se glasa - pa je `Pet` apstraktna klasa i ne može se instancirati. `Dog` i `Cat` izvode se iz `Pet`, zajednički dio predaju konstruktoru bazne klase u listi inicijalizacije (`: Pet(ime, pasmina)`), a svaka čuva svoj zvuk (`lavez` / `mijauk`) i vraća ga u `sound() const override`. `Pet` ima `virtual ~Pet() = default;` jer main briše objekte kroz `Pet*` (`delete pet`) - bez virtualnog destruktora ponašanje je nedefinirano i destruktor izvedene klase se ne bi pozvao. `Owner` pamti `vector<Pet*>`; `add(Pet& p)` prima referencu na baznu klasu pa radi za svaku izvedenu, a `sounds() const` za svakog ljubimca ispisuje `ime:zvuk`, pri čemu je `p->sound()` virtualni poziv koji izvršava verziju iz Dog-a ili Cat-a. Owner nije vlasnik memorije, pa nema destruktora s `delete`.

**Rješenje** — datoteka `01_Klase/K14_pet_owner.cpp`

```cpp
// ============================================================
// Zadatak K14 - Pet / Dog / Cat / Owner   (Klase, zadatak 14)
// Tezina: ** (srednje)
// Pojmovi: nasljedjivanje, apstraktna klasa (cisto virtualna funkcija),
//          polimorfizam preko Pet*, virtualni destruktor, override,
//          pozivanje konstruktora bazne klase, vector pokazivaca,
//          zadani main bez izmjena
// ------------------------------------------------------------
// Apstraktna klasa Pet (ime, pasmina) s cisto virtualnom funkcijom
// sound(); Dog i Cat je nasljedjuju i svaki zna kako se glasa.
// Owner::add(Pet&) pamti ljubimce, a sounds() za svakog ispisuje
// "Ime:zvuk" - preko zajednickog sucelja Pet, bez provjere vrste.
// ============================================================
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Bazna klasa: ono sto je zajednicko svim ljubimcima.
class Pet {
protected:              // izvedene klase smiju citati ime i pasminu
    string ime;
    string pasmina;

public:
    Pet(const string& ime, const string& pasmina) : ime(ime), pasmina(pasmina) {}

    // Virtualni destruktor: main brise objekte kroz Pet* (delete pet),
    // pa se mora pozvati destruktor STVARNE klase (Dog/Cat), a ne samo Pet.
    virtual ~Pet() = default;

    const string& getIme() const { return ime; }
    const string& getPasmina() const { return pasmina; }

    // Cisto virtualna (= 0): "opceniti ljubimac" ne zna kako se glasa,
    // to zna tek konkretna vrsta. Time Pet postaje apstraktna klasa
    // (ne moze se stvoriti objekt tipa Pet), a Owner poziva sound()
    // kroz Pet* i dobiva verziju iz Dog-a ili Cat-a (polimorfizam).
    virtual string sound() const = 0;
};

class Dog : public Pet {
    string lavez;   // kako ovaj pas laje ("vau", "vau-vau", ...)

public:
    // Zajednicki dio (ime, pasmina) predajemo konstruktoru bazne klase.
    Dog(const string& ime, const string& pasmina, const string& lavez)
        : Pet(ime, pasmina), lavez(lavez) {}

    // override: prevodilac provjerava da stvarno nadjacavamo virtualnu
    // funkciju iz Pet (isti potpis, ukljucivo const).
    string sound() const override { return lavez; }
};

class Cat : public Pet {
    string mijauk;

public:
    Cat(const string& ime, const string& pasmina, const string& mijauk)
        : Pet(ime, pasmina), mijauk(mijauk) {}

    string sound() const override { return mijauk; }
};

class Owner {
    string ime;
    vector<Pet*> ljubimci;   // pokazivaci na bazu: moze pokazivati na Dog ili Cat

public:
    explicit Owner(const string& ime) : ime(ime) {}

    const string& getIme() const { return ime; }

    // Prima referencu na BAZNU klasu pa radi za svaku izvedenu (Dog, Cat).
    // Spremamo adresu, ne kopiju: kopija u vector<Pet> nije ni moguca
    // (Pet je apstraktna), a i "odrezala" bi izvedeni dio (slicing).
    // Owner nije vlasnik memorije - ljubimce stvara i brise main.
    void add(Pet& p) { ljubimci.push_back(&p); }

    // Za svakog ljubimca "Ime:zvuk". Poziv p->sound() je virtualan:
    // za psa se izvrsava Dog::sound, za macku Cat::sound.
    void sounds() const {
        for (const Pet* p : ljubimci)
            cout << p->getIme() << ":" << p->sound() << endl;
    }
};

// NAPOMENA: u zadatku pise "Leas", a ocekivani ispis kaze "Lea:vau-vau".
// main je zadrzan doslovno (ispisuje se "Leas:vau-vau").
int main()
{
vector<Pet*> v = {new Dog("Kira", "Wheaten Terrier", "vau"),
new Cat("Kiki", "House Cat", "mjau"),
new Dog("Leas", "Mixed breed", "vau-vau")};
Owner o1("Mate");
for(auto pet : v) o1.add(*pet);
o1.sounds();
for(auto pet : v) delete pet;
}
```

**Ispis programa**

```text
Kira:vau
Kiki:mjau
Leas:vau-vau
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti virtualni destruktor u `Pet` - `delete pet` kroz `Pet*` je tada nedefinirano ponašanje; rješenje ima `virtual ~Pet() = default;`.
- Spremati ljubimce u `vector<Pet>` (kopije) - ne prevodi se jer je `Pet` apstraktna, a i kad bi se moglo, došlo bi do slicinga; rješenje sprema `Pet*`.
- `sound()` deklarirati bez `virtual` (ili s drugačijim potpisom u izvedenoj klasi, npr. bez `const`) - poziv kroz `Pet*` tada ne bi bio polimorfan; `override` u rješenju tjera prevodioca da to provjeri.
- Ne proslijediti ime i pasminu konstruktoru bazne klase u listi inicijalizacije - `Pet` nema defaultni konstruktor pa se to ne bi prevelo.
- Brisati ljubimce u destruktoru klase `Owner` - main ih već briše, pa bi to bilo dvostruko brisanje.

**Napomene uz tekst zadatka**

U zadanom kodu piše `new Dog("Leas", ...)`, a očekivani ispis kaže `Lea:vau-vau`. Prema uputi main je zadržan doslovno (ispisuje `Leas:vau-vau`) i označen komentarom NAPOMENA. Zvuk je spremljen u izvedenim klasama (`lavez` u Dog, `mijauk` u Cat), a ne u bazi, kako bi čisto virtualna `sound()` bila zaista potrebna; jednako je ispravno spremiti zvuk kao protected član u `Pet` i u Dog/Cat samo ga vraćati.

---

<a id="k15"></a>

### K15 · Vozilo (usporedba po registraciji)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 15.) · **Težina:** ★★☆ srednje
 — Vise operatora usporedbe s dvorazinskim kriterijem (znak pa broj) i parsiranje registracije iz stringa uz validaciju i iznimku; sama klasa je jednostavna.

<blockquote markdown="1">

Napišite klasu Vozilo koja predstavlja vozilo s atributima za marku, model, registraciju oblika ”ST-broj-znak”. Implementirajte operatore usporedbe za usporedbu vozila na temelju registracije. Vozilo se smatra ”starijim” ako je znak u registraciji leksikografski ispred znaka drugog vozila, a ako su znakovi jednaki, stariji je što je broj manji. U main funkciji, stvorite instance nekoliko vozila i ispišite najstarije i najnovije vozilo.

</blockquote>

**Ključni pojmovi:** operatori usporedbe kao friend funkcije, parsiranje stringa (find, substr, stoi), validacija u konstruktoru + invalid_argument (out_of_range iz stoi pretvoren u invalid_argument), std::min_element / std::max_element, operator<<

**Ideja rješenja**

Klasa `Vozilo` cuva marku, model i cijelu registraciju, ali u konstruktoru odmah rastavi zapis `ST-broj-znak` na privatne clanove `broj` (int) i `znak` (string) pomocu staticke pomocne funkcije `rastavi` (`find` dviju crtica, `substr`, provjera da su izmedju znamenke, `stoi`). Neispravan oblik baca `invalid_argument`, pa objekt s losom registracijom uopce ne moze nastati. Poziv `stoi` je omotan u try/catch: ako broj ne stane u `int`, `stoi` baca `out_of_range`, a mi ga pretvaramo u `invalid_argument` s porukom "prevelik broj" da konstruktor UVIJEK baca istu vrstu iznimke i da je pozivatelj moze uhvatiti jednim catch-om. Parsiranje se radi jednom, a ne pri svakoj usporedbi.

`operator<` znaci "lijevo vozilo je starije": prvo usporedjuje `znak` leksikografski (`string::operator<`), a kod jednakih znakova usporedjuje `broj`. `operator==` je isti znak i isti broj. Svi ostali operatori (`!=`, `>`, `<=`, `>=`) izvedeni su iz `<` i `==` (`a > b` je `b < a`, `a <= b` je `!(b < a)` ...), pa je logika na jednom mjestu. Operatori su `friend` funkcije s `const Vozilo&` parametrima jer su simetricni i trebaju privatne clanove.

U `main`-u se vektor vozila ispisuje, a najstarije/najnovije nalazi `std::min_element` / `std::max_element` koji koriste nas `operator<`. Demonstriraju se i ostali operatori te oba puta iznimke: krivi prefiks (`ZG-123-A`) i prevelik broj (`ST-99999999999-A`), oba uhvacena kao `invalid_argument`.

**Rješenje** — datoteka `01_Klase/K15_vozilo_registracija.cpp`

```cpp
// ============================================================
// Zadatak K15 - Vozilo (usporedba po registraciji)   (Klase, zadatak 15)
// Tezina: ** (srednje)
// Pojmovi: operatori usporedbe (<, >, <=, >=, ==, !=) kao friend funkcije,
//          parsiranje stringa (find, substr, stoi), validacija u konstruktoru
//          + iznimka (i out_of_range iz stoi -> invalid_argument),
//          std::min_element / std::max_element, operator<<
// ------------------------------------------------------------
// Klasa Vozilo ima marku, model i registraciju oblika "ST-broj-znak".
// Vozilo je "starije" ako mu je znak leksikografski ispred znaka drugog
// vozila, a kod jednakih znakova starije je ono s manjim brojem.
// U main-u se stvori nekoliko vozila te ispisu najstarije i najnovije.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cctype>

using namespace std;

class Vozilo {
private:
    string marka;
    string model;
    string registracija;    // cijeli zapis, npr. "ST-1234-A"
    int broj;               // izdvojeni broj iz registracije (1234)
    string znak;            // izdvojeni znak iz registracije ("A")

    // Rastavlja "ST-broj-znak" na broj i znak; neispravan oblik -> iznimka.
    // Radimo to JEDNOM u konstruktoru, pa su usporedbe kasnije jeftine
    // i ne moraju svaki put parsirati string.
    static void rastavi(const string& reg, int& broj, string& znak) {
        size_t p1 = reg.find('-');                                   // prva crtica
        size_t p2 = (p1 == string::npos) ? string::npos : reg.find('-', p1 + 1);
        if (reg.compare(0, 3, "ST-") != 0 || p2 == string::npos
            || p2 == p1 + 1 || p2 + 1 >= reg.size())
            throw invalid_argument("Neispravna registracija: " + reg);

        string brojStr = reg.substr(p1 + 1, p2 - p1 - 1);
        for (char c : brojStr)
            if (!isdigit(static_cast<unsigned char>(c)))
                throw invalid_argument("Neispravna registracija: " + reg);

        // stoi baca out_of_range ako broj ne stane u int (npr. "99999999999");
        // pretvaramo ga u invalid_argument da konstruktor UVIJEK baca istu
        // vrstu iznimke i da je pozivatelj moze uhvatiti jednim catch-om.
        try {
            broj = stoi(brojStr);
        } catch (const out_of_range&) {
            throw invalid_argument("Neispravna registracija (prevelik broj): " + reg);
        }
        znak = reg.substr(p2 + 1);
    }

public:
    Vozilo(const string& marka, const string& model, const string& registracija)
        : marka(marka), model(model), registracija(registracija), broj(0) {
        rastavi(registracija, broj, znak);
    }

    const string& getMarka() const { return marka; }
    const string& getModel() const { return model; }
    const string& getRegistracija() const { return registracija; }

    // "a < b" znaci "a je STARIJE od b": prvo se usporedjuje znak
    // (leksikografski, string::operator<), a kod jednakih znakova broj.
    // friend: nije clan pa oba operanda tretira jednako, a smije citati privatne clanove.
    friend bool operator<(const Vozilo& a, const Vozilo& b) {
        if (a.znak != b.znak)
            return a.znak < b.znak;
        return a.broj < b.broj;
    }

    // jednako stara = isti znak i isti broj
    friend bool operator==(const Vozilo& a, const Vozilo& b) {
        return a.znak == b.znak && a.broj == b.broj;
    }

    // ostale usporedbe izvodimo iz < i == da se logika ne ponavlja (i ne razilazi)
    friend bool operator!=(const Vozilo& a, const Vozilo& b) { return !(a == b); }
    friend bool operator> (const Vozilo& a, const Vozilo& b) { return b < a; }
    friend bool operator<=(const Vozilo& a, const Vozilo& b) { return !(b < a); }
    friend bool operator>=(const Vozilo& a, const Vozilo& b) { return !(a < b); }

    friend ostream& operator<<(ostream& os, const Vozilo& v) {
        os << v.marka << " " << v.model << " (" << v.registracija << ")";
        return os;
    }
};

int main() {
    vector<Vozilo> vozila = {
        Vozilo("Opel",       "Astra",   "ST-1234-A"),
        Vozilo("Volkswagen", "Golf",    "ST-987-B"),
        Vozilo("Renault",    "Clio",    "ST-5555-A"),
        Vozilo("Skoda",      "Octavia", "ST-12-C"),
        Vozilo("Toyota",     "Yaris",   "ST-4321-B")
    };

    cout << "Vozila:" << endl;
    for (const Vozilo& v : vozila)
        cout << "  " << v << endl;

    // min_element/max_element koriste nas operator< : najmanje = najstarije
    auto najstarije = min_element(vozila.begin(), vozila.end());
    auto najnovije  = max_element(vozila.begin(), vozila.end());
    cout << "Najstarije vozilo: " << *najstarije << endl;
    cout << "Najnovije vozilo:  " << *najnovije << endl;

    // demonstracija ostalih operatora
    cout << boolalpha;
    cout << vozila[0].getRegistracija() << " < "  << vozila[2].getRegistracija()
         << " : " << (vozila[0] <  vozila[2]) << endl;       // isti znak, 1234 < 5555
    cout << vozila[1].getRegistracija() << " > "  << vozila[0].getRegistracija()
         << " : " << (vozila[1] >  vozila[0]) << endl;       // B je iza A
    cout << vozila[3].getRegistracija() << " >= " << vozila[4].getRegistracija()
         << " : " << (vozila[3] >= vozila[4]) << endl;       // C je iza B
    cout << vozila[0].getRegistracija() << " == " << vozila[0].getRegistracija()
         << " : " << (vozila[0] == vozila[0]) << endl;

    // neispravna registracija -> konstruktor baca iznimku
    try {
        Vozilo lose("Fiat", "Punto", "ZG-123-A");
        cout << "Stvoreno: " << lose << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // broj koji ne stane u int -> takodjer invalid_argument (a ne out_of_range)
    try {
        Vozilo prevelik("Fiat", "Tipo", "ST-99999999999-A");
        cout << "Stvoreno: " << prevelik << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
Vozila:
  Opel Astra (ST-1234-A)
  Volkswagen Golf (ST-987-B)
  Renault Clio (ST-5555-A)
  Skoda Octavia (ST-12-C)
  Toyota Yaris (ST-4321-B)
Najstarije vozilo: Opel Astra (ST-1234-A)
Najnovije vozilo:  Skoda Octavia (ST-12-C)
ST-1234-A < ST-5555-A : true
ST-987-B > ST-1234-A : true
ST-12-C >= ST-4321-B : true
ST-1234-A == ST-1234-A : true
Greska: Neispravna registracija: ZG-123-A
Greska: Neispravna registracija (prevelik broj): ST-99999999999-A
```

**Na što paziti (česte greške na kolokviju)**

- Usporedjivati cijeli string registracije (`"ST-987-B" < "ST-1234-A"` leksikografski daje krivi rezultat jer se brojevi usporedjuju kao tekst) - rjesenje izdvaja broj kao `int` i znak posebno.
- Zaboraviti drugi kriterij (broj) kad su znakovi jednaki, ili ga primijeniti u krivom redoslijedu - prvo znak, tek onda broj.
- Pisati svaki operator zasebno s vlastitom logikom pa se oni razilaze - ovdje se `>`, `<=`, `>=`, `!=` izvode iz `<` i `==`.
- Ne validirati oblik registracije: `stoi` na necemu sto nije broj baca iznimku s nerazumljivom porukom - konstruktor provjerava prefiks `ST-`, dvije crtice i znamenke te baca `invalid_argument` s jasnom porukom.
- Zaboraviti da `stoi` na prevelikom broju (npr. `99999999999`) baca `out_of_range`, a ne `invalid_argument`: `catch (const invalid_argument&)` ga ne bi uhvatio i program bi se srusio - rjesenje hvata `out_of_range` i ponovno baca `invalid_argument`.
- Operatori kao ne-const clanovi ili parametri po vrijednosti - koristiti `const Vozilo&`.

**Napomene uz tekst zadatka**

Zadatak ne kaze je li 'znak' jedno slovo ili vise; rjesenje uzima sve iza druge crtice kao string i usporedjuje ga leksikografski, sto pokriva oba slucaja. Odabrano je da se `operator<` cita kao 'starije od' (pa `min_element` daje najstarije). Jednakost (`==`) definirana je kao isti znak i isti broj (jednako stara vozila), a ne kao jednakost marke/modela. Prefiks 'ST-' se strogo provjerava (druge oznake grada bacaju iznimku). Reviewerova primjedba o `out_of_range` iz `stoi` bila je tocna i ispravljena je: konstruktor sada za svaki neispravan unos (ukljucujuci broj koji ne stane u int) baca iskljucivo `invalid_argument`.

---

<a id="k16"></a>

### K16 · Flight / InternationalFlight / DomesticFlight / Airport  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 16.) · **Težina:** ★★☆ srednje
 — Hijerarhija s virtualnom funkcijom i klasa koja posjeduje dinamički alocirane objekte (destruktor, zabrana kopiranja); zadani main mora raditi bez izmjena, ali je sama logika (zbroj putnici × minute) jednostavna.

<blockquote markdown="1">

Definirajte klasu Flight, te iz njih izvedite InternationalFlight i DomesticFlight. Svi letovi oznaku leta, broj putnika, trajanje leta, terminal, a međunarodni let ima još i procjenjeno vrijeme potrebno da jedan putnih prođe carinsku kontrolu. Definirajte klasu Airport tako da sljedeći program ispravno radi.

```cpp
int main() {
    vector<Flight*> flights = {
        new DomesticFlight("DF101", 150, 2.5, "A"),
        new InternationalFlight("IF201", 200, 8, "B", 5),
        new InternationalFlight("IF301", 250, 12, "C", 6)
    };
    Airport airport("2024-02-14");
    for (Flight* flight : flights) {
        airport.addFlight(flight);
    }
    cout << "Date " << airport.getDate() << ": "
         << airport.calculateCustomsProcessingTime() << " minutes." << endl;
    // Airport class is responsible for deleting the flights
    return 0;
}
```

</blockquote>

**Ključni pojmovi:** nasljeđivanje, apstraktna bazna klasa (pure virtual), virtualni destruktor, polimorfizam preko vector<Flight*>, vlasništvo nad memorijom: destruktor + deleted copy (rule of three)

**Ideja rješenja**

Bazna klasa `Flight` čuva oznaku, broj putnika, trajanje (`double`, jer main daje 2.5) i terminal, ima gettere, **virtualni destruktor** (jer se letovi brišu preko `Flight*`) i čistu virtualnu funkciju `customsProcessingTime()` koja vraća ukupne minute carinske kontrole za sve putnike tog leta. `DomesticFlight` samo prosljeđuje parametre baznom konstruktoru i vraća 0 (nema carine). `InternationalFlight` dodaje `customsMinutesPerPassenger` i vraća `getPassengers() * customsMinutesPerPassenger`.

`Airport` čuva datum i `vector<Flight*>`; `addFlight` sprema pokazivač, a `calculateCustomsProcessingTime()` prolazi vektorom i zbraja virtualne pozive — domaći let doprinosi 0, međunarodni putnici × minute, što za zadani main daje 200·5 + 250·6 = 2500. Budući da je Airport *vlasnik* letova (komentar u main-u), destruktor ih briše, a kopirajući konstruktor i pridruživanje su `= delete` da plitka kopija ne bi dovela do dvostrukog `delete`-a. Zadani `main` je preuzet doslovno: on stvara letove s `new`, predaje ih luci i nikada ih sam ne briše.

**Rješenje** — datoteka `01_Klase/K16_flight_airport.cpp`

```cpp
// ============================================================
// Zadatak K16 - Flight / InternationalFlight / DomesticFlight / Airport   (Klase, zadatak 16)
// Tezina: ** (srednje)
// Pojmovi: nasljedjivanje, apstraktna bazna klasa (pure virtual), virtualni
//          destruktor, polimorfizam preko vector<Flight*>, klasa koja
//          posjeduje dinamicke objekte (destruktor + zabranjeno kopiranje)
// ------------------------------------------------------------
// Svaki let ima oznaku, broj putnika, trajanje i terminal; medjunarodni let
// jos i procijenjeno vrijeme (min) da jedan putnik prodje carinu.
// Airport prima letove (preuzima vlasnistvo i brise ih u destruktoru) i
// racuna ukupno vrijeme carinske obrade svih putnika. Zadani main bez izmjena.
// ============================================================
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ---------- bazna klasa ----------
class Flight {
private:
    string code;        // oznaka leta, npr. "DF101"
    int passengers;     // broj putnika
    double duration;    // trajanje leta u satima
    string terminal;

public:
    Flight(const string& code, int passengers, double duration, const string& terminal)
        : code(code), passengers(passengers), duration(duration), terminal(terminal) {}

    // virtualni destruktor: Airport brise letove preko Flight*, pa se mora
    // pozvati destruktor stvarne (izvedene) klase
    virtual ~Flight() {}

    const string& getCode() const { return code; }
    int getPassengers() const { return passengers; }
    double getDuration() const { return duration; }
    const string& getTerminal() const { return terminal; }

    // ukupno vrijeme carinske kontrole za SVE putnike ovog leta (minute);
    // pure virtual: svaki konkretni let mora reci koliko mu treba, a sam
    // "Flight" se ne moze instancirati (let je ili domaci ili medjunarodni)
    virtual int customsProcessingTime() const = 0;
};

// ---------- domaci let ----------
class DomesticFlight : public Flight {
public:
    DomesticFlight(const string& code, int passengers, double duration, const string& terminal)
        : Flight(code, passengers, duration, terminal) {}

    // domaci let nema carinsku kontrolu
    int customsProcessingTime() const override { return 0; }
};

// ---------- medjunarodni let ----------
class InternationalFlight : public Flight {
private:
    int customsMinutesPerPassenger;   // procijenjeno vrijeme po putniku (min)

public:
    InternationalFlight(const string& code, int passengers, double duration,
                        const string& terminal, int customsMinutesPerPassenger)
        : Flight(code, passengers, duration, terminal),
          customsMinutesPerPassenger(customsMinutesPerPassenger) {}

    int getCustomsMinutesPerPassenger() const { return customsMinutesPerPassenger; }

    // svaki putnik prolazi carinu -> putnici * minute po putniku
    int customsProcessingTime() const override {
        return getPassengers() * customsMinutesPerPassenger;
    }
};

// ---------- zracna luka ----------
class Airport {
private:
    string date;
    vector<Flight*> flights;    // Airport je VLASNIK letova (brise ih)

public:
    explicit Airport(const string& date) : date(date) {}

    // pravilo tri: klasa posjeduje sirove pokazivace, pa kopiranje zabranjujemo
    // (plitka kopija bi dovela do dvostrukog delete-a)
    Airport(const Airport&) = delete;
    Airport& operator=(const Airport&) = delete;

    // "Airport class is responsible for deleting the flights"
    ~Airport() {
        for (Flight* f : flights)
            delete f;
    }

    void addFlight(Flight* flight) {
        if (flight != nullptr)
            flights.push_back(flight);
    }

    const string& getDate() const { return date; }

    // zbroj carinske obrade svih letova; virtualni poziv bira pravu verziju
    // (domaci let doprinosi 0, medjunarodni putnici * minute)
    int calculateCustomsProcessingTime() const {
        int total = 0;
        for (const Flight* f : flights)
            total += f->customsProcessingTime();
        return total;
    }
};

int main() {
    vector<Flight*> flights = {
        new DomesticFlight("DF101", 150, 2.5, "A"),
        new InternationalFlight("IF201", 200, 8, "B", 5),
        new InternationalFlight("IF301", 250, 12, "C", 6)
    };
    Airport airport("2024-02-14");
    for (Flight* flight : flights) {
        airport.addFlight(flight);
    }
    cout << "Date " << airport.getDate() << ": "
         << airport.calculateCustomsProcessingTime() << " minutes." << endl;
    // Airport class is responsible for deleting the flights
    return 0;
}
```

**Ispis programa**

```text
Date 2024-02-14: 2500 minutes.
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti `virtual ~Flight()` — brisanje `InternationalFlight` objekta preko `Flight*` bilo bi nedefinirano ponašanje (destruktor izvedene klase se ne bi pozvao).
- Ne obrisati letove nigdje (curenje memorije) ili ih brisati i u main-u i u Airportu (dvostruki delete) — vlasništvo je jasno na Airportu, main to eksplicitno kaže.
- Ostaviti generirano kopiranje klase `Airport` koja drži sirove pokazivače — kopija bi dijelila iste letove; rješenje briše kopirajući konstruktor i `operator=`.
- Računati carinu bez virtualne funkcije (npr. `dynamic_cast` u petlji ili zastavica 'isInternational') — polimorfizam s `customsProcessingTime()` je čišći i proširiv.
- Deklarirati `getDate()`/`calculateCustomsProcessingTime()` kao ne-const metode ili vraćati `string` po vrijednosti bez potrebe — ovdje su `const` i vraćaju `const string&`.

**Napomene uz tekst zadatka**

Zadatak ima gramatičkih pogrešaka ('Svi letovi oznaku leta', 'putnih', 'iz njih izvedite'), ali je smisao jasan. Nije rečeno je li `Flight` apstraktna — odabrana je čista virtualna `customsProcessingTime()` (let je uvijek ili domaći ili međunarodni), pa `DomesticFlight` eksplicitno vraća 0. Vrijeme po putniku i rezultat su cijeli brojevi minuta (u main-u su 5 i 6), trajanje leta je `double` zbog 2.5. Zadani main je preuzet doslovno, bez izmjena.

---

<a id="k17"></a>

### K17 · StudentManager  <span class="badge d1">★ lako</span>

**Zadatak** (Klase, 17.) · **Težina:** ★☆☆ lako
 — Jedna klasa koja upravlja vectorom jednostavnih zapisa: dodavanje, brisanje po ID-u (find_if + erase) i prosjek. Nema složene semantike ni zadanog main-a; jedini rubni slučajevi su duplikat ID-a, nepostojeći ID i student bez ocjena.

<blockquote markdown="1">

Napišite C++ klasu nazvanu StudentManager koja koristi std::vector za pohranu podataka o studentima. Svaki zapis o studentu treba sadržavati ID studenta, ime i ocjene (koristite `std::vector<double>`). Implementirajte funkcije za dodavanje studenta, uklanjanje studenta prema ID-u i izračunavanje prosječne ocjene za svakog studenta.

</blockquote>

**Ključni pojmovi:** klasa koja upravlja std::vector, struct kao zapis (ID, ime, vector<double>), std::find_if + lambda, erase preko iteratora, iznimke (invalid_argument), const metode i const_iterator

**Ideja rješenja**

Zapis o studentu je običan `struct Student { int id; string ime; vector<double> ocjene; }` s metodom `prosjek()` koja vraća 0.0 ako nema ocjena (inače bi dijelili s nulom). Klasa `StudentManager` drži `vector<Student>` i privatnu pomoćnu funkciju `nadji(int id)` koja preko `find_if` s lambdom vraća iterator na studenta (ili `end()`); postoji const i ne-const verzija jer je trebaju i const metode (`averageGrade`) i metode koje brišu (`removeStudent`). `addStudent(id, ime, ocjene = {})` prvo provjerava da ID nije zauzet pa radi `push_back(Student{...})`; ocjene su opcionalne preko default argumenta. `removeStudent(id)` briše zapis s `studenti.erase(it)`, a nepostojeći ID javlja iznimkom `invalid_argument`. `averageGrade(id)` vraća prosjek jednog studenta, a `printAverages()` ispisuje prosjek za SVAKOG studenta (ili tekst "nema ocjena"). Formatiranje `fixed << setprecision(2)` postavlja se jednom u `main`, a ne unutar metode, da metoda ne mijenja stanje `cout`-a kao nuspojavu. `main` demonstrira sve: dodavanje, ispis prosjeka, uklanjanje, te tri greške uhvaćene s `try/catch`.

**Rješenje** — datoteka `01_Klase/K17_student_manager.cpp`

```cpp
// ============================================================
// Zadatak K17 - StudentManager   (Klase, zadatak 17)
// Tezina: * (lako)
// Pojmovi: klasa koja upravlja vectorom zapisa, struct kao zapis,
//          vector<double> u zapisu, find_if + lambda, erase preko
//          iteratora, iznimke (invalid_argument), const metode
// ------------------------------------------------------------
// Klasa StudentManager cuva studente u std::vector<Student>. Svaki
// student ima ID, ime i ocjene (vector<double>). Trazene funkcije:
// dodavanje studenta, uklanjanje studenta po ID-u i izracun prosjecne
// ocjene za svakog studenta.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>

using namespace std;

// Zapis o jednom studentu. Obican struct: nema nikakvih pravila koje
// bi trebalo cuvati (invarijanti), pa nema potrebe za private + getteri.
struct Student {
    int id;
    string ime;
    vector<double> ocjene;

    // Prosjek ovog studenta; 0.0 ako jos nema nijednu ocjenu
    // (inace bi bilo dijeljenje s nulom).
    double prosjek() const {
        if (ocjene.empty()) return 0.0;
        double zbroj = 0.0;
        for (double o : ocjene) zbroj += o;
        return zbroj / ocjene.size();
    }
};

class StudentManager {
    vector<Student> studenti;

    // Pomocna funkcija: trazi studenta po ID-u. Vraca iterator (end()
    // ako ga nema) da ga pozivatelj moze i obrisati, ne samo procitati.
    // Dvije verzije (const i ne-const) jer je treba i u const metodama.
    vector<Student>::iterator nadji(int id) {
        return find_if(studenti.begin(), studenti.end(),
                       [id](const Student& s) { return s.id == id; });
    }
    vector<Student>::const_iterator nadji(int id) const {
        return find_if(studenti.begin(), studenti.end(),
                       [id](const Student& s) { return s.id == id; });
    }

public:
    // Dodavanje studenta. ID mora biti jedinstven - duplikat je greska
    // koju javljamo iznimkom, a ne tihim preskakanjem.
    // Ocjene su neobavezne (defaultno prazan vector).
    void addStudent(int id, const string& ime,
                    const vector<double>& ocjene = vector<double>()) {
        if (nadji(id) != studenti.end())
            throw invalid_argument("student s ID-om " + to_string(id) + " vec postoji");
        studenti.push_back(Student{id, ime, ocjene});
    }

    // Uklanjanje po ID-u: find_if pronalazi zapis, erase ga brise.
    // Ako studenta nema, bacamo iznimku.
    void removeStudent(int id) {
        auto it = nadji(id);
        if (it == studenti.end())
            throw invalid_argument("student s ID-om " + to_string(id) + " ne postoji");
        studenti.erase(it);
    }

    // Prosjecna ocjena jednog studenta (po ID-u).
    double averageGrade(int id) const {
        auto it = nadji(id);
        if (it == studenti.end())
            throw invalid_argument("student s ID-om " + to_string(id) + " ne postoji");
        return it->prosjek();
    }

    // Prosjecna ocjena za SVAKOG studenta - ispis u obliku tablice.
    void printAverages() const {
        for (const Student& s : studenti) {
            cout << "  ID " << s.id << " - " << left << setw(8) << s.ime << right;
            if (s.ocjene.empty())
                cout << " prosjek: nema ocjena" << endl;
            else
                cout << " prosjek: " << s.prosjek() << endl;
        }
    }

    size_t size() const { return studenti.size(); }
};

int main()
{
    cout << fixed << setprecision(2);   // svi prosjeci na 2 decimale

    StudentManager sm;

    // dodavanje studenata
    sm.addStudent(1, "Ana",  {5.0, 4.0, 5.0});
    sm.addStudent(2, "Marko", {3.0, 2.0, 4.0, 3.0});
    sm.addStudent(3, "Ivana", {4.0, 4.0});
    sm.addStudent(4, "Petar");            // jos nema ocjena

    cout << "Studenti (" << sm.size() << ") i prosjeci:" << endl;
    sm.printAverages();

    // prosjek jednog studenta
    cout << "Prosjek studenta 2: " << sm.averageGrade(2) << endl;

    // uklanjanje po ID-u
    sm.removeStudent(2);
    cout << "\nNakon uklanjanja studenta 2 (" << sm.size() << " studenata):" << endl;
    sm.printAverages();

    // rubni slucajevi - greske se javljaju iznimkama
    try {
        sm.removeStudent(2);              // vise ne postoji
    } catch (const invalid_argument& e) {
        cout << "\nGreska: " << e.what() << endl;
    }
    try {
        sm.addStudent(1, "Ana2");         // ID 1 vec zauzet
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }
    try {
        cout << sm.averageGrade(99) << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
Studenti (4) i prosjeci:
  ID 1 - Ana      prosjek: 4.67
  ID 2 - Marko    prosjek: 3.00
  ID 3 - Ivana    prosjek: 4.00
  ID 4 - Petar    prosjek: nema ocjena
Prosjek studenta 2: 3.00

Nakon uklanjanja studenta 2 (3 studenata):
  ID 1 - Ana      prosjek: 4.67
  ID 3 - Ivana    prosjek: 4.00
  ID 4 - Petar    prosjek: nema ocjena

Greska: student s ID-om 2 ne postoji
Greska: student s ID-om 1 vec postoji
Greska: student s ID-om 99 ne postoji
```

**Na što paziti (česte greške na kolokviju)**

- Dijeljenje s nulom za studenta bez ocjena: `prosjek()` prvo provjerava `ocjene.empty()`.
- Brisanje iz vectora unutar range-for petlje (poništeni iteratori): rješenje traži iterator s `find_if` pa ga briše s `erase(it)` izvan petlje.
- Tiho ignoriranje grešaka (nepostojeći ID, duplikat ID): rješenje baca `invalid_argument` s porukom, a `main` ih hvata.
- Zaboravljeni `const` na metodama koje ne mijenjaju objekt (`averageGrade`, `printAverages`, `size`) — zato i const verzija pomoćne `nadji`.
- Kopiranje vectora ocjena po vrijednosti u parametru: koristi se `const vector<double>&`.

**Napomene uz tekst zadatka**

Zadatak ne daje main ni točna imena metoda; izabrana su engleska imena u skladu s engleskim imenom klase (`addStudent`, `removeStudent`, `averageGrade`, `printAverages`). Za studenta bez ocjena prosjek se ne računa (ispis "nema ocjena", `prosjek()` vraća 0.0). Duplikat ID-a i nepostojeći ID tretiraju se kao greške (iznimke), što zadatak ne propisuje izričito. Napomena: WIP commit 9699bd8 (napravio ga je orkestrator, ne ja) uhvatio je prvi nacrt; konačna verzija na disku razlikuje se samo po tome da se `fixed/setprecision` postavlja u `main` umjesto u `printAverages`.

---

<a id="k18"></a>

### K18 · Employee / FullTimeEmployee / PartTimeEmployee  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 18.) · **Težina:** ★★☆ srednje
 — Hijerarhija s apstraktnom baznom klasom, dvije izvedene klase s različitim formulama za plaću i polimorfni prolazak kroz vector<Employee*> uz virtualni destruktor i ručno brisanje — tipičan Animal/Dog/Cat obrazac srednje težine.

<blockquote markdown="1">

Kreirajte hijerarhiju klasa za različite tipove zaposlenika u poduzeću. Počnite s baznom klasom Employee koja može izračunati plaću i prikazati informacije o zaposleniku. Izvedite dvije klase: FullTimeEmployee i PartTimeEmployee. Implementirajte ove klase tako da ispravno izračunavaju plaće na temelju radnih sati i satnice ili fiksne plaće. U funkciji main, napravite std::vector pokazivača na baznu klasu Employee. Napunite vektor pokazivačima na objekte izvedenih klasa (FullTimeEmployee i PartTimeEmployee), te prolaskom kroz vektor ispišite informacije o svakom zaposleniku i izračunajte njegovu plaću.

</blockquote>

**Ključni pojmovi:** nasljeđivanje, apstraktna klasa (čisto virtualna funkcija), polimorfizam preko vector<Employee*>, virtualni destruktor, override i poziv Employee::displayInfo() iz izvedene, iznimke u konstruktoru

**Ideja rješenja**

Bazna klasa `Employee` čuva `ime` i `id` (protected, da ih izvedene klase mogu čitati) i deklarira `virtual double calculateSalary() const = 0` — čisto virtualnu, jer "opći zaposlenik" nema formulu za plaću; time je `Employee` apstraktna i ne može se stvoriti sam. `displayInfo()` je virtualna i ispisuje zajednički dio (ID, ime), a izvedene je klase nadjačavaju, pozivaju `Employee::displayInfo()` i dodaju svoje podatke. Destruktor je `virtual ~Employee() = default` jer se objekti brišu kroz `Employee*`, pa se mora pozvati destruktor stvarne klase. `FullTimeEmployee` ima fiksnu mjesečnu plaću (`calculateSalary()` je vraća), a `PartTimeEmployee` ima radne sate i satnicu (`calculateSalary()` vraća `radniSati * satnica`); oba konstruktora bacaju `invalid_argument` za negativne vrijednosti. U `main`-u se `vector<Employee*>` puni s `new FullTimeEmployee(...)` i `new PartTimeEmployee(...)`, a u petlji `e->displayInfo()` i `e->calculateSalary()` polimorfno biraju verziju prave klase — bez ikakve provjere tipa; usput se zbraja ukupni trošak. Na kraju se svaki objekt briše s `delete` (rubni slučaj s negativnim satima uhvaćen je u `try/catch`).

**Rješenje** — datoteka `01_Klase/K18_employee_hierarchy.cpp`

```cpp
// ============================================================
// Zadatak K18 - Employee / FullTimeEmployee / PartTimeEmployee   (Klase, zadatak 18)
// Tezina: ** (srednje)
// Pojmovi: nasljedjivanje, apstraktna klasa (cisto virtualna funkcija),
//          polimorfizam preko vector<Employee*>, virtualni destruktor,
//          override, poziv metode bazne klase iz izvedene, iznimke
// ------------------------------------------------------------
// Bazna klasa Employee (ime, ID) zna prikazati podatke i ima virtualnu
// funkciju za izracun place. FullTimeEmployee ima fiksnu mjesecnu placu,
// PartTimeEmployee placu racuna kao radni sati * satnica. U main-u se
// vector<Employee*> puni objektima izvedenih klasa i za svakog se
// polimorfno ispisuju podaci i placa.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

// Bazna klasa: ono sto je zajednicko svim zaposlenicima.
class Employee {
protected:              // izvedene klase smiju citati ime i id
    string ime;
    int id;

public:
    Employee(const string& ime, int id) : ime(ime), id(id) {}

    // Virtualni destruktor: objekte brisemo kroz Employee* (delete e),
    // pa se mora pozvati destruktor STVARNE (izvedene) klase.
    virtual ~Employee() = default;

    // Cisto virtualna: "opceniti zaposlenik" ne zna kako se racuna
    // njegova placa - to zna tek konkretna vrsta. Employee je time
    // apstraktna klasa (ne moze se stvoriti "obican" Employee).
    virtual double calculateSalary() const = 0;

    // Virtualna: bazni dio ispisa je zajednicki, a izvedene klase ga
    // prosiruju svojim podacima (i pozivaju Employee::displayInfo()).
    virtual void displayInfo() const {
        cout << "ID: " << id << ", ime: " << ime;
    }

    const string& getIme() const { return ime; }
    int getId() const { return id; }
};

// Zaposlenik s fiksnom mjesecnom placom.
class FullTimeEmployee : public Employee {
    double fiksnaPlaca;

public:
    // Zajednicki dio (ime, id) predajemo konstruktoru bazne klase.
    FullTimeEmployee(const string& ime, int id, double fiksnaPlaca)
        : Employee(ime, id), fiksnaPlaca(fiksnaPlaca) {
        if (fiksnaPlaca < 0)
            throw invalid_argument("fiksna placa ne moze biti negativna");
    }

    // override: prevodilac provjerava da stvarno nadjacavamo virtualnu
    // funkciju iz Employee (isti potpis, ukljucivo const).
    double calculateSalary() const override { return fiksnaPlaca; }

    void displayInfo() const override {
        cout << "[Stalni]    ";
        Employee::displayInfo();          // zajednicki dio ispisa
        cout << ", fiksna placa: " << fiksnaPlaca << endl;
    }
};

// Honorarni zaposlenik: placa = radni sati * satnica.
class PartTimeEmployee : public Employee {
    double radniSati;
    double satnica;

public:
    PartTimeEmployee(const string& ime, int id, double radniSati, double satnica)
        : Employee(ime, id), radniSati(radniSati), satnica(satnica) {
        if (radniSati < 0 || satnica < 0)
            throw invalid_argument("radni sati i satnica ne mogu biti negativni");
    }

    double calculateSalary() const override { return radniSati * satnica; }

    void displayInfo() const override {
        cout << "[Honorarni] ";
        Employee::displayInfo();
        cout << ", sati: " << radniSati << ", satnica: " << satnica << endl;
    }
};

int main()
{
    cout << fixed << setprecision(2);

    // Vector pokazivaca na BAZNU klasu: u njega stanu objekti svih
    // izvedenih klasa (ne bi bilo moguce s vector<Employee> - Employee
    // je apstraktna, a kopiranje bi "odrezalo" izvedeni dio - slicing).
    vector<Employee*> zaposlenici;
    zaposlenici.push_back(new FullTimeEmployee("Ana Anic", 1, 1500.0));
    zaposlenici.push_back(new PartTimeEmployee("Marko Maric", 2, 80, 12.5));
    zaposlenici.push_back(new FullTimeEmployee("Ivana Ivic", 3, 2100.0));
    zaposlenici.push_back(new PartTimeEmployee("Petar Peric", 4, 40, 15.0));

    // Prolazak kroz vector: pozivi displayInfo() i calculateSalary()
    // su virtualni, pa se za svaki objekt izvrsava verzija iz njegove
    // STVARNE klase, bez ikakve provjere tipa u main-u.
    double ukupno = 0.0;
    for (const Employee* e : zaposlenici) {
        e->displayInfo();
        double placa = e->calculateSalary();
        cout << "            Placa: " << placa << " EUR" << endl;
        ukupno += placa;
    }
    cout << "Ukupni trosak placa: " << ukupno << " EUR" << endl;

    // Rubni slucaj: neispravni podaci -> iznimka iz konstruktora
    try {
        Employee* e = new PartTimeEmployee("Greska", 5, -10, 20.0);
        zaposlenici.push_back(e);
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // Sve sto smo stvorili s new moramo i obrisati (virtualni destruktor
    // osigurava da se brise cijeli izvedeni objekt).
    for (Employee* e : zaposlenici) delete e;
    zaposlenici.clear();

    return 0;
}
```

**Ispis programa**

```text
[Stalni]    ID: 1, ime: Ana Anic, fiksna placa: 1500.00
            Placa: 1500.00 EUR
[Honorarni] ID: 2, ime: Marko Maric, sati: 80.00, satnica: 12.50
            Placa: 1000.00 EUR
[Stalni]    ID: 3, ime: Ivana Ivic, fiksna placa: 2100.00
            Placa: 2100.00 EUR
[Honorarni] ID: 4, ime: Petar Peric, sati: 40.00, satnica: 15.00
            Placa: 600.00 EUR
Ukupni trosak placa: 5200.00 EUR
Greska: radni sati i satnica ne mogu biti negativni
```

**Na što paziti (česte greške na kolokviju)**

- Zaboravljen `virtual` destruktor u baznoj klasi → `delete e` kroz `Employee*` ne bi pozvao destruktor izvedene klase (nedefinirano ponašanje); rješenje ima `virtual ~Employee() = default`.
- `vector<Employee>` umjesto `vector<Employee*>`: ne prevodi se (apstraktna klasa), a i kopiranje bi "odrezalo" izvedeni dio (slicing).
- Ispuštanje `const` u `calculateSalary() const override` u izvedenoj klasi → to nije nadjačavanje nego nova funkcija; `override` to odmah otkrije kao grešku.
- Ponavljanje ispisa ID-a i imena u svakoj izvedenoj klasi umjesto poziva `Employee::displayInfo()`.
- Zaboravljeni `delete` za svaki `new` (curenje memorije); provjereno s AddressSanitizerom.

**Napomene uz tekst zadatka**

Zadatak ne daje main ni sučelje. "Bazna klasa koja može izračunati plaću" protumačeno je kao virtualno sučelje `calculateSalary()` koje je u bazi čisto virtualno (baza nema smislenu formulu), a `displayInfo()` je virtualna s baznom implementacijom koju izvedene klase proširuju. Korišteni su sirovi pokazivači s ručnim `delete` jer zadatak izričito traži "vector pokazivača na baznu klasu" (u praksi bi se koristio `unique_ptr`). Validacija negativnih sati/satnice/plaće dodana je kao rubni slučaj koji zadatak ne spominje.

---

<a id="k19"></a>

### K19 · ResourceManager (RAII, unique_ptr)  <span class="badge d1">★ lako</span>

**Zadatak** (Klase, 19.) · **Težina:** ★☆☆ lako
 — Jedna klasa s jednim članom `unique_ptr<int[]>` koji sam oslobađa memoriju; jedini dodatak su move konstruktor/operator= i razlika oblih i vitičastih zagrada kod konstruktora.

<blockquote markdown="1">

Kreirajte C++ klasu nazvanu ResourceManager koja upravlja dinamičkom memorijom koristeći načelo RAII (Resource Acquisition Is Initialization). RAII je tehnika u kojoj se resursi (npr. memorija, datoteke, mrežni resursi) pridružuju objektima, tako da se ti resursi automatski oslobađaju kada objekt izađe iz dosega (scope). Klasa bi trebala upravljati dinamičkim nizom cijelih brojeva koristeći std::unique_ptr. Implementirajte konstruktore, destruktore i funkciju za prikaz sadržaja niza.

</blockquote>

**Ključni pojmovi:** RAII, std::unique_ptr<int[]>, zabranjeno kopiranje (= delete), move semantika, initializer_list, doseg (scope) i destruktor

**Ideja rješenja**

Klasa `ResourceManager` drži niz kao `unique_ptr<int[]> podaci` i `size_t n`. Konstruktor zauzima memoriju (`new int[velicina]`) i puni je početnom vrijednošću — to je RAII: resurs se zauzima u trenutku stvaranja objekta. Drugi konstruktor prima `initializer_list<int>` pa se objekt može stvoriti kao `ResourceManager b{3, 1, 4, 1, 5}`. Destruktor **ne zove** `delete[]` — `unique_ptr<int[]>` to napravi sam kad se uništi kao član (i zna da mora zvati `delete[]`, a ne `delete`); tijelo destruktora samo ispisuje poruku da se u izlazu vidi trenutak oslobađanja pri izlasku iz bloka. Kopiranje je eksplicitno izbrisano (`= delete`) jer dva objekta ne smiju biti vlasnici istog niza, a napisani su ručni move konstruktor i move `operator=` (`noexcept`) koji prenose vlasništvo i postave `n = 0` u premještenom objektu. `print()` je `const`, a `set()` baca `out_of_range` za loš indeks; `main` demonstrira blok-doseg, listu, move i uhvaćenu iznimku.

**Rješenje** — datoteka `01_Klase/K19_resource_manager_unique_ptr.cpp`

```cpp
// ============================================================
// Zadatak K19 - ResourceManager (RAII, unique_ptr)   (Klase, zadatak 19)
// Tezina: * (lako)
// Pojmovi: RAII, std::unique_ptr<int[]>, zabranjeno kopiranje (= delete),
//          move konstruktor i move operator=, initializer_list, doseg (scope)
// ------------------------------------------------------------
// Klasa ResourceManager upravlja dinamickim nizom cijelih brojeva preko
// std::unique_ptr<int[]>. Memorija se zauzima u konstruktoru i sama se
// oslobadja kad objekt izadje iz dosega (RAII) - destruktor ne mora
// zvati delete[]. Kopiranje je zabranjeno (unique_ptr ima jednog
// vlasnika), a vlasnistvo se moze prenijeti move semantikom.
// ============================================================
#include <iostream>
#include <memory>
#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <cstddef>

using namespace std;

class ResourceManager {
    unique_ptr<int[]> podaci;   // unique_ptr<int[]> pri unistenju zove delete[], ne delete
    size_t n;

public:
    // Konstruktor: zauzimanje resursa = inicijalizacija objekta (RAII).
    // Svi elementi dobiju pocetnu vrijednost (default 0).
    explicit ResourceManager(size_t velicina, int pocetna = 0)
        : podaci(new int[velicina]), n(velicina) {
        for (size_t i = 0; i < n; ++i) podaci[i] = pocetna;
        cout << "Konstruktor: zauzet niz od " << n << " elemenata" << endl;
    }

    // Konstruktor iz liste vrijednosti: ResourceManager r{3, 1, 4};
    ResourceManager(initializer_list<int> lista)
        : podaci(new int[lista.size()]), n(lista.size()) {
        size_t i = 0;
        for (int v : lista) podaci[i++] = v;
        cout << "Konstruktor: zauzet niz od " << n << " elemenata (iz liste)" << endl;
    }

    // Destruktor: NE zove delete[] - unique_ptr to napravi sam kad se
    // unisti kao clan. Tijelo sluzi samo da u ispisu vidimo TRENUTAK
    // oslobadjanja (izlazak iz dosega).
    ~ResourceManager() {
        if (podaci)
            cout << "Destruktor: unique_ptr oslobadja niz od " << n << " elemenata" << endl;
        else
            cout << "Destruktor: objekt je prazan (premjesten), nema sto osloboditi" << endl;
    }

    // Kopiranje je zabranjeno: dva objekta ne smiju biti vlasnici istog
    // niza (dvostruki delete[]). unique_ptr bi to ionako zabranio, ali
    // = delete daje jasnu poruku prevoditelja ako netko pokusa kopirati.
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // Premjestanje (move): vlasnistvo prelazi na novi objekt, stari ostaje
    // prazan (nullptr, n = 0). Pisemo ga rucno jer bi = default kopirao n,
    // pa bi premjesteni objekt "mislio" da jos ima elemente.
    // noexcept: premjestanje ne moze baciti iznimku (samo se prepisu pokazivaci).
    ResourceManager(ResourceManager&& drugi) noexcept
        : podaci(std::move(drugi.podaci)), n(drugi.n) {
        drugi.n = 0;
    }
    ResourceManager& operator=(ResourceManager&& drugi) noexcept {
        if (this != &drugi) {
            podaci = std::move(drugi.podaci);   // stari niz ovog objekta ovdje se sam oslobadja
            n = drugi.n;
            drugi.n = 0;
        }
        return *this;
    }

    size_t size() const { return n; }

    // Postavljanje elementa uz provjeru granica.
    void set(size_t i, int vrijednost) {
        if (i >= n) throw out_of_range("Indeks izvan granica niza");
        podaci[i] = vrijednost;
    }

    // Prikaz sadrzaja niza; const jer ne mijenja objekt.
    void print() const {
        cout << "[";
        for (size_t i = 0; i < n; ++i) cout << (i ? ", " : "") << podaci[i];
        cout << "]" << endl;
    }
};

int main() {
    cout << "--- blok: objekt zivi samo unutar bloka ---" << endl;
    {
        ResourceManager a(5, 7);   // OBLE zagrade: 5 elemenata, svi 7
        a.set(0, 1);
        a.set(4, 9);
        cout << "a = "; a.print();
    }   // a izlazi iz dosega -> destruktor -> unique_ptr zove delete[]
    cout << "--- blok gotov, memorija je vec oslobodjena ---" << endl;

    cout << "--- initializer_list i move ---" << endl;
    ResourceManager b{3, 1, 4, 1, 5};   // VITICASTE zagrade: lista vrijednosti
    cout << "b = "; b.print();

    // ResourceManager c = b;           // GRESKA prevodjenja: kopiranje je izbrisano
    ResourceManager c = std::move(b);   // vlasnistvo niza prelazi s b na c
    cout << "c = "; c.print();
    cout << "b nakon move: velicina " << b.size() << endl;

    ResourceManager d(2);
    d = std::move(c);   // d-ov stari niz od 2 elementa se oslobadja, d preuzima c-ov niz
    cout << "d = "; d.print();

    cout << "--- iznimka ---" << endl;
    try {
        d.set(10, 1);
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << endl;
    }

    cout << "--- kraj main: d, c, b se unistavaju obrnutim redom ---" << endl;
    return 0;
}
```

**Ispis programa**

```text
--- blok: objekt zivi samo unutar bloka ---
Konstruktor: zauzet niz od 5 elemenata
a = [1, 7, 7, 7, 9]
Destruktor: unique_ptr oslobadja niz od 5 elemenata
--- blok gotov, memorija je vec oslobodjena ---
--- initializer_list i move ---
Konstruktor: zauzet niz od 5 elemenata (iz liste)
b = [3, 1, 4, 1, 5]
c = [3, 1, 4, 1, 5]
b nakon move: velicina 0
Konstruktor: zauzet niz od 2 elemenata
d = [3, 1, 4, 1, 5]
--- iznimka ---
Greska: Indeks izvan granica niza
--- kraj main: d, c, b se unistavaju obrnutim redom ---
Destruktor: unique_ptr oslobadja niz od 5 elemenata
Destruktor: objekt je prazan (premjesten), nema sto osloboditi
Destruktor: objekt je prazan (premjesten), nema sto osloboditi
```

**Na što paziti (česte greške na kolokviju)**

- Pisanje `delete[] podaci.get()` ili `delete podaci` u destruktoru uz `unique_ptr` → dvostruko oslobađanje; rješenje: destruktor ne dira memoriju, pametni pokazivač to radi sam.
- `unique_ptr<int>` umjesto `unique_ptr<int[]>` za niz → zvao bi se `delete` umjesto `delete[]` (nedefinirano ponašanje); u rješenju je `unique_ptr<int[]>`.
- Čim se napiše vlastiti destruktor, prevoditelj više ne generira implicitni move → `std::move(b)` bi pokušao kopirati i pao; rješenje eksplicitno definira move konstruktor i move `operator=`.
- `ResourceManager a{5, 7}` s vitičastim zagradama poziva `initializer_list` konstruktor (niz {5, 7}), a ne konstruktor (veličina 5, vrijednost 7); u rješenju se za veličinu koriste oble zagrade uz komentar.
- Move `= default` bi kopirao `n`, pa bi premješteni objekt "mislio" da još ima elemente; rješenje ručno postavlja `n = 0`.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main ni točan skup metoda; prema uputi voditelja dodani su konstruktor (veličina, početna vrijednost), konstruktor iz `initializer_list`, `set()` s provjerom granica, `size()` i `print()`, te je kopiranje izbrisano i implementiran move. Datoteka `brojevi.txt` u mapi nije potrebna za ovaj zadatak i ne koristi se.

---

<a id="k20"></a>

### K20 · ArrayManager (RAII, int*)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Klase, 20.) · **Težina:** ★★☆ srednje
 — Jedna klasa, ali sa sirovim `int*` mora ispravno implementirati cijelo pravilo tri (destruktor, kopirajući konstruktor, `operator=` s dubokom kopijom i zaštitom od samododjele), što je klasično mjesto grešaka na ispitu.

<blockquote markdown="1">

Kreirajte C++ klasu ArrayManager koja upravlja dinamičkim nizom cijelih brojeva (int*) koristeći načelo RAII (Resource Acquisition Is Initialization). RAII je tehnika u kojoj se resursi (npr. memorija) pridružuju objektima, tako da se resursi automatski oslobađaju kada objekt izađe iz dometa. Implementirajte konstruktor, destruktor, funkciju za popunjavanje niza vrijednošću i funkciju za ispis niza. Demonstrirajte rad klase u glavnoj funkciji.

</blockquote>

**Ključni pojmovi:** RAII, new[] / delete[], pravilo tri, duboka kopija, zaštita od samododjele, doseg (scope) i destruktor

**Ideja rješenja**

Klasa `ArrayManager` drži sirovi pokazivač `int* podaci` i veličinu `size_t n`. Konstruktor zauzima memoriju s `new int[velicina]` i odmah je puni početnom vrijednošću (poziv `fill`), a destruktor je oslobađa s `delete[]` — korisnik nikad ne zove `delete[]`, jer se destruktor automatski poziva na izlasku iz dosega (RAII). Budući da klasa sama oslobađa memoriju, po **pravilu tri** mora imati i vlastiti kopirajući konstruktor i `operator=` koji rade **duboku kopiju**: zauzmu novi niz i prepišu elemente. `operator=` prvo provjerava samododjelu (`this != &drugi`), zatim zauzima novi niz, kopira, i tek onda briše stari (ako `new` baci iznimku, objekt ostaje ispravan) te vraća `*this` radi ulančavanja. `fill(v)` puni cijeli niz, `set(i, v)` postavlja element uz `out_of_range`, `print()` je `const`. `main` pokazuje blok-doseg (destruktor se vidi na kraju bloka), neovisnost kopija (`c = b` pa `c.fill(9)` ne mijenja `b`), dodjelu i uhvaćenu iznimku.

**Rješenje** — datoteka `01_Klase/K20_array_manager_raii.cpp`

```cpp
// ============================================================
// Zadatak K20 - ArrayManager (RAII, int*)   (Klase, zadatak 20)
// Tezina: ** (srednje)
// Pojmovi: RAII, new[]/delete[], pravilo tri (destruktor, kopirajuci
//          konstruktor, operator=), duboka kopija, samododjela, doseg (scope)
// ------------------------------------------------------------
// Klasa ArrayManager sama zauzima (new[]) i oslobadja (delete[]) niz
// cijelih brojeva: konstruktor zauzima, destruktor oslobadja, pa
// korisnik nikad ne zove delete[]. Jer klasa drzi sirovi pokazivac,
// mora imati i kopirajuci konstruktor i operator= koji rade DUBOKU
// kopiju (pravilo tri). fill() puni niz vrijednoscu, print() ispisuje.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <cstddef>

using namespace std;

class ArrayManager {
    int* podaci;   // sirovi pokazivac -> klasa je VLASNIK memorije
    size_t n;

public:
    // Konstruktor: zauzimanje resursa (RAII). Niz se odmah puni pocetnom
    // vrijednoscu da nikad ne sadrzi smece.
    explicit ArrayManager(size_t velicina, int pocetna = 0)
        : podaci(new int[velicina]), n(velicina) {
        fill(pocetna);
        cout << "Konstruktor: zauzet niz od " << n << " elemenata" << endl;
    }

    // Destruktor: oslobadjanje resursa. Poziva se automatski kad objekt
    // izadje iz dosega - nema curenja memorije cak i ako korisnik zaboravi.
    ~ArrayManager() {
        cout << "Destruktor: delete[] niza od " << n << " elemenata" << endl;
        delete[] podaci;   // delete[] jer je zauzeto s new[]
    }

    // PRAVILO TRI: cim imamo destruktor s delete[], trebamo i vlastito
    // kopiranje. Defaultna kopija bi kopirala samo POKAZIVAC -> dva
    // objekta dijele isti niz -> dvostruki delete[] i rusenje programa.
    ArrayManager(const ArrayManager& drugi)
        : podaci(new int[drugi.n]), n(drugi.n) {
        for (size_t i = 0; i < n; ++i) podaci[i] = drugi.podaci[i];
        cout << "Kopirajuci konstruktor: duboka kopija " << n << " elemenata" << endl;
    }

    ArrayManager& operator=(const ArrayManager& drugi) {
        if (this != &drugi) {              // zastita od samododjele (a = a)
            int* novi = new int[drugi.n];  // PRVO zauzmi novo (ako new baci iznimku, stari niz je netaknut)
            for (size_t i = 0; i < drugi.n; ++i) novi[i] = drugi.podaci[i];
            delete[] podaci;               // PA oslobodi staro
            podaci = novi;
            n = drugi.n;
            cout << "operator=: duboka kopija " << n << " elemenata" << endl;
        }
        return *this;   // omogucuje ulancavanje a = b = c
    }

    size_t size() const { return n; }

    // Popunjavanje cijelog niza jednom vrijednoscu.
    void fill(int vrijednost) {
        for (size_t i = 0; i < n; ++i) podaci[i] = vrijednost;
    }

    // Postavljanje jednog elementa uz provjeru granica.
    void set(size_t i, int vrijednost) {
        if (i >= n) throw out_of_range("Indeks izvan granica niza");
        podaci[i] = vrijednost;
    }

    // Ispis niza; const jer ne mijenja objekt.
    void print() const {
        cout << "[";
        for (size_t i = 0; i < n; ++i) cout << (i ? ", " : "") << podaci[i];
        cout << "]" << endl;
    }
};

int main() {
    cout << "--- blok: objekt zivi samo unutar bloka ---" << endl;
    {
        ArrayManager a(5);
        a.fill(7);
        cout << "a nakon fill(7): "; a.print();
        a.set(2, 42);
        cout << "a nakon set(2, 42): "; a.print();
    }   // a izlazi iz dosega -> destruktor -> delete[] (bez rucnog poziva)
    cout << "--- blok gotov, memorija je vec oslobodjena ---" << endl;

    cout << "--- kopiranje (pravilo tri) ---" << endl;
    ArrayManager b(3, 1);
    ArrayManager c = b;   // kopirajuci konstruktor - duboka kopija
    c.fill(9);            // mijenja samo c, b ostaje netaknut
    cout << "b = "; b.print();
    cout << "c = "; c.print();

    ArrayManager d(2);
    d = b;                // operator= - d-ov stari niz se oslobadja, d dobiva kopiju b
    d.set(0, 100);        // mijenja samo d
    cout << "b = "; b.print();
    cout << "d = "; d.print();

    cout << "--- iznimka ---" << endl;
    try {
        d.set(5, 1);
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << endl;
    }

    cout << "--- kraj main: d, c, b se unistavaju obrnutim redom ---" << endl;
    return 0;
}
```

**Ispis programa**

```text
--- blok: objekt zivi samo unutar bloka ---
Konstruktor: zauzet niz od 5 elemenata
a nakon fill(7): [7, 7, 7, 7, 7]
a nakon set(2, 42): [7, 7, 42, 7, 7]
Destruktor: delete[] niza od 5 elemenata
--- blok gotov, memorija je vec oslobodjena ---
--- kopiranje (pravilo tri) ---
Konstruktor: zauzet niz od 3 elemenata
Kopirajuci konstruktor: duboka kopija 3 elemenata
b = [1, 1, 1]
c = [9, 9, 9]
Konstruktor: zauzet niz od 2 elemenata
operator=: duboka kopija 3 elemenata
b = [1, 1, 1]
d = [100, 1, 1]
--- iznimka ---
Greska: Indeks izvan granica niza
--- kraj main: d, c, b se unistavaju obrnutim redom ---
Destruktor: delete[] niza od 3 elemenata
Destruktor: delete[] niza od 3 elemenata
Destruktor: delete[] niza od 3 elemenata
```

**Na što paziti (česte greške na kolokviju)**

- Zaboravljeno pravilo tri: defaultna kopija kopira samo pokazivač, pa dva objekta dijele isti niz i na kraju dolazi do dvostrukog `delete[]`; rješenje ima kopirajući konstruktor i `operator=` s dubokom kopijom.
- `delete` umjesto `delete[]` za niz zauzet s `new[]` → nedefinirano ponašanje; rješenje dosljedno koristi `delete[]`.
- `operator=` bez provjere `this != &drugi`: kod `a = a` prvo bi se obrisao vlastiti niz pa čitalo iz oslobođene memorije; rješenje ima zaštitu i uz to zauzima novo prije brisanja starog.
- `operator=` koji vraća `void` ili ne vraća `*this` → ne radi ulančavanje `a = b = c`.
- Kopiranje u konstruktoru koje kopira i `n` ali ne zauzme novi niz (`podaci = drugi.podaci`) — plitka kopija skrivena u inicijalizacijskoj listi.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main; napisan je vlastiti koji demonstrira sve tražene funkcije. Uz tražene `fill()` i `print()` dodani su `set()` s provjerom granica i `size()` da bi se moglo pokazati da su kopije neovisne. Veličina je `size_t` pa negativna veličina nije moguća. Datoteka `brojevi.txt` se ne koristi.

---

<a id="k21"></a>

### K21 · Rectangle / Manager (statička metoda)  <span class="badge d1">★ lako</span>

**Zadatak** (Klase, 21.) · **Težina:** ★☆☆ lako
 — Dvije male klase i jedan koncept (statička metoda koja zbraja površine iz vektora pokazivača); zadani main je jednostavan i bez rubnih slučajeva.

<blockquote markdown="1">

Napišite klase koje predstavljaju pravokutnike. Svaki pravokutnik ima svojstva visine i širine. Implementirajte klasu Rectangle sa statičkom metodom koja računa ukupnu površinu svih pravokutnika iz vektora pravokutnika. Napisati klase Rectangle i Manager tako da sljedeći kod ispravno radi:

```cpp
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
```

</blockquote>

**Ključni pojmovi:** statička metoda, vector pokazivača (bez vlasništva), const referenca kao parametar, delegiranje, zadani main bez izmjena

**Ideja rješenja**

Klasa `Rectangle` ima privatne članove `visina` i `sirina` (redoslijed konstruktora prema tekstu: visina pa širina, tj. `Rectangle(3, 4)`), gettere i `const` metodu `area()` koja vraća `visina * sirina`. Ključni dio je **statička** metoda `static double total_area(const vector<Rectangle*>&)`: pripada klasi, a ne objektu, nema `this` i poziva se kao `Rectangle::total_area(v)`; ona prolazi vektorom pokazivača i zbraja `r->area()`. Vektor se prima po `const` referenci da se ne kopira, a elementi se čitaju kao `const Rectangle*`. Klasa `Manager` ima običnu (nestatičku, `const`) metodu `total_area` koja samo delegira posao statičkoj metodi — nestatička je zato što je zadani main zove preko objekta (`manager.total_area(rectangles)`). Pravokutnike stvara i briše main (`new` / `delete rect`), pa `Rectangle` i `Manager` nisu vlasnici i ne trebaju destruktor. Ispis je `Total area: 56` (12 + 30 + 14).

**Rješenje** — datoteka `01_Klase/K21_rectangle_static.cpp`

```cpp
// ============================================================
// Zadatak K21 - Rectangle / Manager (staticka metoda)   (Klase, zadatak 21)
// Tezina: * (lako)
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
```

**Ispis programa**

```text
Total area: 56
```

**Na što paziti (česte greške na kolokviju)**

- Statička metoda ne smije pristupati nestatičkim članovima preko `this` — u rješenju ona radi isključivo preko elemenata primljenog vektora (`r->area()`).
- Primanje vektora po vrijednosti (`vector<Rectangle*> v`) nepotrebno kopira cijeli vektor; rješenje koristi `const vector<Rectangle*>&`.
- Pisanje destruktora s `delete` u `Manager` ili `Rectangle` dovelo bi do dvostrukog brisanja jer main već radi `delete rect`.
- Zamjena redoslijeda argumenata (širina, visina) ne mijenja površinu, ali odstupa od teksta zadatka; getteri bi vraćali pogrešne vrijednosti.
- Zaboraviti `const` na `area()` i na `Manager::total_area` — metode koje ništa ne mijenjaju trebaju biti `const`.

**Napomene uz tekst zadatka**

Zadani main preuzet doslovno. Tekst ne kaže što `Manager` točno treba raditi osim da `manager.total_area(rectangles)` mora raditi, pa prema uputi voditelja delegira na statičku `Rectangle::total_area`. Dimenzije su `double` (površina je općenito realan broj); za cjelobrojne ulaze ispis je isti (`56`).

---

## 2. Apstraktne klase i interface

Čisto virtualne metode (`= 0`), virtualni destruktor, polimorfizam kroz `vector<Base*>` ili `vector<unique_ptr<Base>>`, upcasting.

<a id="a01"></a>

### A01 · Animal / Dog / Cat  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 1.) · **Težina:** ★★☆ srednje
 — Hijerarhija od tri klase s dvije čisto virtualne funkcije, polimorfizam kroz vektor pokazivača te ručno upravljanje memorijom (new/delete) uz virtualni destruktor. Standardni primjer nasljeđivanja s virtualnim funkcijama.

<blockquote markdown="1">

Napišite program koji koristi apstraktnu klasu Animal s barem dvije izvedene klase Dog i Cat. Klasa Animal treba sadržavati:

- Čisto virtualnu metodu std::string sound() koja vraća zvuk koji životinja proizvodi.
- Čisto virtualnu metodu void print() koja ispisuje informacije o životinji.

U funkciji main:

- Kreirajte vektor pokazivača na Animal i dodajte u njega nekoliko objekata Dog i Cat.
- Iterirajte kroz vektor i ispišite zvukove i informacije o svakoj životinji koristeći print metodu.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualna funkcija, polimorfizam (kasno vezivanje), vector pokazivača na baznu klasu, virtualni destruktor, override

**Ideja rješenja**

Klasa `Animal` je **apstraktna** jer sadrži čisto virtualne funkcije `string sound() const = 0` i `void print() const = 0` – objekt tipa `Animal` ne može se stvoriti, ali se može imati pokazivač na njega. Zajednički podaci (`ime`, `godine`) su `protected` da im izvedene klase mogu pristupiti u `print()`. `Dog` dodaje `pasmina`, `Cat` dodaje `kucna`; obje klase nadjačavaju obje čisto virtualne funkcije s ključnom riječi `override`, pa kompajler provjerava da potpis točno odgovara baznoj funkciji. U `main`-u se puni `vector<Animal*>` objektima stvorenima s `new`, a u petlji se preko pokazivača na baznu klasu pozivaju `sound()` i `print()` – budući da su virtualne, poziva se verzija stvarnog tipa (kasno vezivanje). Bazna klasa ima **virtualni destruktor** kako bi `delete a` preko `Animal*` obrisao cijeli objekt `Dog`/`Cat`, a ne samo bazni dio. Na kraju se svi objekti brišu u petlji.

**Rješenje** — datoteka `02_Apstraktne_klase/A01_animal.cpp`

```cpp
// ============================================================
// Zadatak A01 - Animal / Dog / Cat   (Apstraktne klase i interface, zadatak 1)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualna funkcija, polimorfizam, vektor pokazivaca, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Animal ima cisto virtualne metode sound() i print().
// Iz nje su izvedene klase Dog i Cat. U main-u se puni vektor pokazivaca
// na Animal objektima Dog i Cat te se polimorfno ispisuju zvuk i podaci.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Animal {
protected:                 // izvedene klase smiju pristupati imenu i godinama
    string ime;
    int godine;
public:
    Animal(const string& ime, int godine) : ime(ime), godine(godine) {}

    // virtualni destruktor: kad se objekt brise preko Animal*, mora se
    // pozvati i destruktor izvedene klase (inace bi bilo nedefinirano ponasanje)
    virtual ~Animal() {}

    // cisto virtualne funkcije (= 0) cine klasu APSTRAKTNOM:
    // objekt tipa Animal se ne moze stvoriti, samo objekti izvedenih klasa
    virtual string sound() const = 0;
    virtual void print() const = 0;
};

class Dog : public Animal {
    string pasmina;
public:
    Dog(const string& ime, int godine, const string& pasmina)
        : Animal(ime, godine), pasmina(pasmina) {}

    // override: kompajler provjerava da doista nadjacavamo virtualnu funkciju iz baze
    string sound() const override { return "Vau!"; }
    void print() const override {
        cout << "Pas " << ime << ", " << godine << " god., pasmina: " << pasmina << endl;
    }
};

class Cat : public Animal {
    bool kucna;            // zivi li macka u kuci ili vani
public:
    Cat(const string& ime, int godine, bool kucna)
        : Animal(ime, godine), kucna(kucna) {}

    string sound() const override { return "Mijau!"; }
    void print() const override {
        cout << "Macka " << ime << ", " << godine << " god., "
             << (kucna ? "kucna" : "vanjska") << endl;
    }
};

int main() {
    // Animal a("X", 1);   // GRESKA: apstraktna klasa se ne moze instancirati

    vector<Animal*> zivotinje;
    zivotinje.push_back(new Dog("Rex", 3, "labrador"));
    zivotinje.push_back(new Cat("Tom", 5, true));
    zivotinje.push_back(new Dog("Floki", 1, "haski"));
    zivotinje.push_back(new Cat("Garfield", 7, false));

    // polimorfizam: preko pokazivaca na baznu klasu poziva se
    // metoda STVARNOG tipa objekta (Dog ili Cat) - kasno vezivanje
    for (const Animal* a : zivotinje) {
        cout << "Zvuk: " << a->sound() << endl;
        a->print();
        cout << "-----" << endl;
    }

    // sve sto je stvoreno s new mora se obrisati; zbog virtualnog
    // destruktora brise se cijeli Dog/Cat, a ne samo Animal dio
    for (Animal* a : zivotinje) delete a;
    zivotinje.clear();

    return 0;
}
```

**Ispis programa**

```text
Zvuk: Vau!
Pas Rex, 3 god., pasmina: labrador
-----
Zvuk: Mijau!
Macka Tom, 5 god., kucna
-----
Zvuk: Vau!
Pas Floki, 1 god., pasmina: haski
-----
Zvuk: Mijau!
Macka Garfield, 7 god., vanjska
-----
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti `virtual ~Animal()` – brisanje preko `Animal*` bez virtualnog destruktora je nedefinirano ponašanje; rješenje ga ima.
- Ne obrisati objekte stvorene s `new` (curenje memorije); rješenje ima petlju s `delete` (provjereno AddressSanitizerom).
- Pokušati stvoriti objekt `Animal` – apstraktna klasa se ne može instancirati (u kodu ostavljeno kao komentar).
- Izostaviti `const` na `sound()`/`print()` pa ih nije moguće zvati preko `const Animal*`; rješenje ih deklarira kao `const`.
- Zaboraviti `override` ili promijeniti potpis (npr. bez `const`) – tada nastaje nova funkcija umjesto nadjačavanja i polimorfizam ne radi.

**Napomene uz tekst zadatka**

Zadatak ne propisuje koje podatke životinja ima ni format ispisa; odabrani su `ime` i `godine` u bazi, `pasmina` za psa i oznaka kućna/vanjska za mačku. `main` nije zadan, pa je napisan tako da pokazuje sve tražene korake.

---

<a id="a02"></a>

### A02 · Vehicle / Car / Truck (potrošnja goriva)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 2.) · **Težina:** ★★☆ srednje
 — Hijerarhija od tri klase s dvije čisto virtualne metode, polimorfno pozivanje preko vektora pokazivača i ručno upravljanje memorijom (new/delete uz virtualni destruktor). Nema rubnih slučajeva, ali traži razumijevanje apstraktnih klasa.

<blockquote markdown="1">

Napišite program koji koristi apstraktnu klasu Vehicle s barem dvije izvedene klase Car i Truck. Klasa Vehicle treba sadržavati:

- Čisto virtualnu metodu double fuel_consumption() koja vraća potrošnju goriva.
- Čisto virtualnu metodu void print() koja ispisuje informacije o vozilu.

U funkciji main:

- Kreirajte vektor pokazivača na Vehicle i dodajte u njega nekoliko objekata Car i Truck.
- Iterirajte kroz vektor i ispišite ukupnu potrošnju goriva i informacije o svakom vozilu koristeći print metodu.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualna metoda, polimorfizam, vector pokazivača na baznu klasu, virtualni destruktor, override

**Ideja rješenja**

Klasa `Vehicle` je apstraktna jer ima čisto virtualne metode `fuel_consumption()` i `print()` (`= 0`), pa se objekt tipa `Vehicle` ne može stvoriti, nego samo objekti izvedenih klasa. Zajednički podatak (marka) čuva se u bazi s getterom `getBrand()`, a ono što se razlikuje ostavlja se izvedenim klasama: `Car` računa potrošnju iz obujma motora (`4.0 + 1.5 * engineLiters`), a `Truck` iz tereta (`20.0 + 2.0 * loadTons`). Obje metode su `const` jer ne mijenjaju objekt, a označene su s `override` da kompajler provjeri da stvarno nadjačavaju bazne metode. U `main`-u se stvara `vector<Vehicle*>` u koji se s `new` dodaju automobili i kamioni; u jednoj petlji se za svaki element poziva `print()` i zbraja `fuel_consumption()` - virtualni poziv preko pokazivača na bazu razrješava se u vrijeme izvođenja (polimorfizam). Na kraju se ispiše ukupna potrošnja i svaki objekt se obriše s `delete`; jer je destruktor u `Vehicle` virtualan, poziva se ispravan destruktor izvedene klase.

**Rješenje** — datoteka `02_Apstraktne_klase/A02_vehicle_fuel.cpp`

```cpp
// ============================================================
// Zadatak A02 - Vehicle / Car / Truck (potrosnja goriva)   (Apstraktne klase i interface, zadatak 2)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualna metoda, polimorfizam, vector pokazivaca, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Vehicle ima cisto virtualne metode fuel_consumption() i
// print(). Iz nje su izvedene klase Car i Truck. U main-u se u vektor
// pokazivaca na Vehicle dodaje nekoliko vozila, ispisu se informacije o
// svakom vozilu te ukupna potrosnja goriva svih vozila.
// ============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

// Apstraktna klasa: ima barem jednu cisto virtualnu metodu (= 0),
// pa se objekt tipa Vehicle ne moze stvoriti - samo objekti izvedenih klasa.
class Vehicle {
    string brand;
public:
    explicit Vehicle(const string& b) : brand(b) {}

    // Virtualni destruktor je OBAVEZAN kad se objekti izvedenih klasa
    // brisu preko pokazivaca na baznu klasu (delete Vehicle*).
    virtual ~Vehicle() {}

    // Cisto virtualne metode - izvedene klase ih MORAJU implementirati.
    virtual double fuel_consumption() const = 0;   // potrosnja u L/100 km
    virtual void print() const = 0;

    const string& getBrand() const { return brand; }
};

// Automobil: potrosnja ovisi o obujmu motora.
class Car : public Vehicle {
    double engineLiters;   // obujam motora u litrama
public:
    Car(const string& b, double engine) : Vehicle(b), engineLiters(engine) {}

    // override: kompajler provjerava da metoda stvarno nadjacava baznu
    double fuel_consumption() const override {
        return 4.0 + 1.5 * engineLiters;   // npr. 1.6 L motor -> 6.4 L/100 km
    }
    void print() const override {
        cout << "Automobil " << getBrand() << ", motor " << engineLiters
             << " L, potrosnja " << fuel_consumption() << " L/100 km" << endl;
    }
};

// Kamion: potrosnja ovisi o teretu koji prevozi.
class Truck : public Vehicle {
    double loadTons;   // teret u tonama
public:
    Truck(const string& b, double load) : Vehicle(b), loadTons(load) {}

    double fuel_consumption() const override {
        return 20.0 + 2.0 * loadTons;   // prazan kamion 20 L/100 km + 2 L po toni
    }
    void print() const override {
        cout << "Kamion " << getBrand() << ", teret " << loadTons
             << " t, potrosnja " << fuel_consumption() << " L/100 km" << endl;
    }
};

int main() {
    cout << fixed << setprecision(1);

    // Vektor pokazivaca na baznu klasu - u njega stanu SVE vrste vozila.
    vector<Vehicle*> vozila;
    vozila.push_back(new Car("Skoda", 1.6));
    vozila.push_back(new Truck("MAN", 12.0));
    vozila.push_back(new Car("BMW", 3.0));
    vozila.push_back(new Truck("Volvo", 24.5));

    // Polimorfizam: preko Vehicle* poziva se print()/fuel_consumption()
    // izvedene klase (virtualne funkcije se razrjesavaju u vrijeme izvodjenja).
    double ukupno = 0.0;
    for (const Vehicle* v : vozila) {
        v->print();
        ukupno += v->fuel_consumption();
    }
    cout << "Ukupna potrosnja goriva svih vozila: " << ukupno << " L/100 km" << endl;

    // Sve sto je stvoreno s new mora se obrisati - zahvaljujuci virtualnom
    // destruktoru poziva se ispravan destruktor izvedene klase.
    for (Vehicle* v : vozila)
        delete v;
    vozila.clear();

    return 0;
}
```

**Ispis programa**

```text
Automobil Skoda, motor 1.6 L, potrosnja 6.4 L/100 km
Kamion MAN, teret 12.0 t, potrosnja 44.0 L/100 km
Automobil BMW, motor 3.0 L, potrosnja 8.5 L/100 km
Kamion Volvo, teret 24.5 t, potrosnja 69.0 L/100 km
Ukupna potrosnja goriva svih vozila: 127.9 L/100 km
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti virtualni destruktor u baznoj klasi - `delete v` preko `Vehicle*` tada je nedefinirano ponašanje; rješenje ima `virtual ~Vehicle() {}`.
- Ne obrisati objekte stvorene s `new` (curenje memorije) - rješenje na kraju prolazi kroz vektor i briše svaki element (provjereno ASan-om).
- Pokušati stvoriti objekt apstraktne klase (`Vehicle v;` ili `vector<Vehicle>`) - ne može se kompajlirati; zato se koristi vektor POKAZIVAČA.
- Izostaviti `virtual` u bazi pa metode nisu polimorfne - preko `Vehicle*` bi se uvijek zvala bazna verzija; rješenje koristi `virtual ... = 0` i `override` u izvedenima.
- Krivi potpis u izvedenoj klasi (npr. bez `const`) stvara novu metodu umjesto nadjačavanja i klasa ostaje apstraktna - `override` odmah javlja grešku.

**Napomene uz tekst zadatka**

Zadatak navodi potpise `double fuel_consumption()` i `void print()` bez `const`; u rješenju su obje metode `const` jer ne mijenjaju objekt (bolja praksa, ne mijenja smisao zadatka). Formule potrošnje su proizvoljne jer ih zadatak ne propisuje; potrošnja se interpretira kao L/100 km, a 'ukupna potrošnja' kao zbroj potrošnji svih vozila u vektoru.

---

<a id="a03"></a>

### A03 · Appliance / WashingMachine / Refrigerator  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 3.) · **Težina:** ★★☆ srednje
 — Klasična apstraktna hijerarhija: bazna klasa s dvije čisto virtualne metode, dvije izvedene klase i polimorfni vektor pokazivača. Nema rubnih slučajeva, ali traži razumijevanje virtualnih funkcija, kasnog vezivanja i virtualnog destruktora.

<blockquote markdown="1">

Napišite program koji koristi apstraktnu klasu Appliance s barem dvije izvedene klase WashingMachine i Refrigerator. Klasa Appliance treba sadržavati:

- Čisto virtualnu metodu double powerUsage() koja vraća potrošnju energije uređaja.
- Čisto virtualnu metodu void print() koja ispisuje informacije o uređaju.

U funkciji main:

- Kreirajte vektor pokazivača na Appliance i dodajte u njega objekte WashingMachine i Refrigerator
- Iterirajte kroz vektor i ispišite informacije o svakom uređaju i njegovu potrošnju energije koristeći print metodu.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualne metode, polimorfizam, vektor pokazivača na baznu klasu, virtualni destruktor

**Ideja rješenja**

Klasa `Appliance` ima zaštićeni član `marka` i dvije čisto virtualne metode `powerUsage()` i `print()` (`= 0`), pa je apstraktna i ne može se instancirati. `WashingMachine` računa potrošnju iz kWh po ciklusu i broja ciklusa tjedno (podijeljeno sa 7 daje prosjek po danu), a `Refrigerator` iz prosječne snage u vatima (`W * 24 / 1000` = kWh/dan). Obje klase u `print()` ispisuju svoje podatke i pozivaju vlastiti `powerUsage()`, pa je zadovoljen zahtjev da se potrošnja ispiše kroz `print`. U `main` se puni `vector<Appliance*>` objektima stvorenima s `new`, prolazi se kroz vektor i za svaki element poziva `print()` - zbog kasnog vezivanja izvršava se verzija stvarne klase. Usput se zbraja ukupna potrošnja, a na kraju se svi objekti brišu s `delete`; virtualni destruktor u bazi osigurava da se poziva i destruktor izvedene klase.

**Rješenje** — datoteka `02_Apstraktne_klase/A03_appliance.cpp`

```cpp
// ============================================================
// Zadatak A03 - Appliance / WashingMachine / Refrigerator   (Apstraktne klase i interface, zadatak 3)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, polimorfizam, vektor pokazivaca, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Appliance ima cisto virtualne metode powerUsage() i
// print(). Izvedene klase WashingMachine i Refrigerator ih implementiraju
// svaka na svoj nacin. U main-u se puni vektor pokazivaca na Appliance i
// polimorfno se ispisuju podaci i potrosnja svakog uredjaja.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

class Appliance {
protected:                     // izvedene klase smiju citati marku
    string marka;
public:
    Appliance(const string& marka) : marka(marka) {}

    // virtualni destruktor: objekti se brisu preko Appliance*, pa se mora
    // pozvati i destruktor izvedene klase
    virtual ~Appliance() {}

    // cisto virtualne metode (= 0) cine klasu apstraktnom -
    // Appliance se ne moze instancirati, samo izvedene klase
    virtual double powerUsage() const = 0;   // potrosnja u kWh po danu
    virtual void print() const = 0;
};

// Perilica rublja: trosi energiju samo dok radi ciklus pranja
class WashingMachine : public Appliance {
    double kapacitet;          // kg rublja
    double kwhPoCiklusu;       // potrosnja jednog ciklusa pranja
    int ciklusaTjedno;         // koliko puta tjedno se pere
public:
    WashingMachine(const string& marka, double kapacitet, double kwhPoCiklusu, int ciklusaTjedno)
        : Appliance(marka), kapacitet(kapacitet), kwhPoCiklusu(kwhPoCiklusu), ciklusaTjedno(ciklusaTjedno) {}

    // prosjecna dnevna potrosnja = tjedna potrosnja / 7
    double powerUsage() const override { return kwhPoCiklusu * ciklusaTjedno / 7.0; }

    void print() const override {
        cout << "Perilica rublja " << marka << ", " << kapacitet << " kg, "
             << kwhPoCiklusu << " kWh/ciklus, " << ciklusaTjedno << "x tjedno"
             << " -> potrosnja: " << powerUsage() << " kWh/dan" << endl;
    }
};

// Hladnjak: radi neprekidno, pa mu potrosnja ovisi o prosjecnoj snazi
class Refrigerator : public Appliance {
    int volumen;               // litre
    double snagaW;             // prosjecna snaga u vatima
public:
    Refrigerator(const string& marka, int volumen, double snagaW)
        : Appliance(marka), volumen(volumen), snagaW(snagaW) {}

    // W * 24 h / 1000 = kWh po danu
    double powerUsage() const override { return snagaW * 24.0 / 1000.0; }

    void print() const override {
        cout << "Hladnjak " << marka << ", " << volumen << " L, "
             << snagaW << " W prosjecno"
             << " -> potrosnja: " << powerUsage() << " kWh/dan" << endl;
    }
};

int main() {
    // Appliance a("X");   // GRESKA: apstraktna klasa se ne moze instancirati

    // vektor pokazivaca na BAZNU klasu - u njega stanu objekti svih izvedenih klasa
    vector<Appliance*> uredjaji;
    uredjaji.push_back(new WashingMachine("Gorenje", 7.0, 1.2, 4));
    uredjaji.push_back(new Refrigerator("Bosch", 320, 45.0));
    uredjaji.push_back(new WashingMachine("Samsung", 9.0, 0.9, 6));
    uredjaji.push_back(new Refrigerator("LG", 250, 38.0));

    cout << fixed << setprecision(2);

    // polimorfizam: print() se razrjesava u vrijeme izvodjenja prema
    // STVARNOM tipu objekta (kasno vezivanje)
    double ukupno = 0.0;
    for (const Appliance* a : uredjaji) {
        a->print();
        ukupno += a->powerUsage();
    }
    cout << "Ukupna dnevna potrosnja: " << ukupno << " kWh" << endl;

    // sve sto je stvoreno s new mora se obrisati; virtualni destruktor
    // osigurava da se obrise cijeli objekt, a ne samo Appliance dio
    for (Appliance* a : uredjaji) delete a;
    uredjaji.clear();

    return 0;
}
```

**Ispis programa**

```text
Perilica rublja Gorenje, 7.00 kg, 1.20 kWh/ciklus, 4x tjedno -> potrosnja: 0.69 kWh/dan
Hladnjak Bosch, 320 L, 45.00 W prosjecno -> potrosnja: 1.08 kWh/dan
Perilica rublja Samsung, 9.00 kg, 0.90 kWh/ciklus, 6x tjedno -> potrosnja: 0.77 kWh/dan
Hladnjak LG, 250 L, 38.00 W prosjecno -> potrosnja: 0.91 kWh/dan
Ukupna dnevna potrosnja: 3.45 kWh
```

**Na što paziti (česte greške na kolokviju)**

- Zaboravljen virtualni destruktor u `Appliance`: `delete` preko `Appliance*` tada ne bi pozvao destruktor izvedene klase (nedefinirano ponašanje). Rješenje ima `virtual ~Appliance() {}`.
- Pokušaj instanciranja apstraktne klase (`Appliance a(...)`) ili spremanje objekata po vrijednosti (`vector<Appliance>`) - ne kompajlira se; moraju biti pokazivači.
- Izostavljen `const` na `powerUsage()`/`print()` pa se ne mogu pozvati preko `const Appliance*`; rješenje ih deklarira `const` i koristi `override`.
- Zaboravljen `delete` za sve `new` objekte - curenje memorije; rješenje briše u petlji na kraju.

**Napomene uz tekst zadatka**

Zadatak ne definira jedinicu potrošnje ni atribute uređaja; odabrano je kWh po danu i realistični atributi (kapacitet, kWh/ciklus, broj ciklusa tjedno; volumen, prosječna snaga). Ispis ukupne potrošnje je dodatak koji zadatak ne traži.

---

<a id="a04a"></a>

### A04a · Measurement / Temperature / Distance  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 4a.) · **Težina:** ★★☆ srednje
 — Tri klase s nasljeđivanjem, dvije čisto virtualne metode, operator<< preko virtualnog print() i konverzije koje vraćaju nove objekte; nema zahtjevne semantike, ali ima više međusobno povezanih dijelova.

<blockquote markdown="1">

Napišite apstraktnu klasu Measurement koja predstavlja mjerenje. Izvedite dvije klase Temperature i Distance koje omogućuju:

- Konverziju između različitih jedinica (npr. Celzijus-Fahrenheit, kilometar-metar).
- Ispis mjerenja pomoću operator<<.
- Virtualnu metodu convertToBaseUnit() koja vraća vrijednost u osnovnoj jedinici.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualne metode, friend operator<< preko virtualnog print(), konverzija jedinica, unique_ptr, iznimka invalid_argument

**Ideja rješenja**

Apstraktna klasa `Measurement` čuva ono što je zajedničko svim mjerenjima – brojčanu vrijednost `value` (protected, da je izvedene klase mogu čitati) – i propisuje dvije čisto virtualne metode: `convertToBaseUnit()` (vrijednost u osnovnoj jedinici) i `print(ostream&)`. `operator<<` ne može biti virtualan jer nije član klase, pa je `friend` koji samo delegira na virtualni `print()`; tako jedan operator radi za sve izvedene klase. `Temperature` pamti jedinicu kao `char` ('C'/'F') s osnovnom jedinicom Celzij, a `Distance` kao `string` ("m"/"km") s osnovnom jedinicom metar. Konverzijske metode (`toCelsius`, `toFahrenheit`, `toMeters`, `toKilometers`) su `const` i vraćaju **novi objekt** u traženoj jedinici umjesto da mijenjaju original, pa se rezultat odmah može ispisati s `operator<<`. Sve pretvorbe idu preko `convertToBaseUnit()` (npr. F -> C pa C -> F), tako da je formula napisana samo na jednom mjestu. Konstruktori provjeravaju jedinicu i bacaju `invalid_argument`. U `main`-u se prvo demonstriraju konverzije, zatim polimorfni ispis kroz `vector<unique_ptr<Measurement>>` i na kraju uhvaćene iznimke za neispravne jedinice.

**Rješenje** — datoteka `02_Apstraktne_klase/A04a_measurement.cpp`

```cpp
// ============================================================
// Zadatak A04a - Measurement / Temperature / Distance   (Apstraktne klase i interface, zadatak 4a)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, operator<< preko virtualnog print(), konverzija jedinica, unique_ptr, iznimke
// ------------------------------------------------------------
// Apstraktna klasa Measurement cuva vrijednost mjerenja i propisuje
// convertToBaseUnit() i print(). Izvedene klase Temperature (C/F) i
// Distance (m/km) znaju pretvarati izmedju svojih jedinica, a ispis ide
// preko operator<< koji polimorfno zove print().
// ============================================================

#include <iostream>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Apstraktna bazna klasa: zajednicko svim mjerenjima je brojcana vrijednost,
// a sto je "osnovna jedinica" i kako se ispisuje odlucuje izvedena klasa.
class Measurement {
protected:
    double value;   // protected: izvedene klase ga citaju u svojim pretvorbama
public:
    explicit Measurement(double v) : value(v) {}
    virtual ~Measurement() {}   // virtualni destruktor: brisanje preko Measurement*

    virtual double convertToBaseUnit() const = 0;   // vrijednost u osnovnoj jedinici
    virtual void print(ostream& os) const = 0;      // ispis u proizvoljni stream

    double getValue() const { return value; }

    // operator<< ne moze biti virtualan (nije clanska funkcija), pa je friend
    // koji samo delegira na virtualni print() - tako radi za sve izvedene klase.
    friend ostream& operator<<(ostream& os, const Measurement& m) {
        m.print(os);
        return os;
    }
};

// Temperatura u Celzijima ('C') ili Fahrenheitima ('F'); osnovna jedinica je C.
class Temperature : public Measurement {
    char unit;
public:
    Temperature(double v, char u) : Measurement(v), unit(u) {
        if (unit != 'C' && unit != 'F')
            throw invalid_argument("nepoznata jedinica temperature (dozvoljeno: C, F)");
    }

    double convertToBaseUnit() const override {
        // C = (F - 32) * 5 / 9
        return unit == 'C' ? value : (value - 32.0) * 5.0 / 9.0;
    }

    // Konverzije vracaju NOVI objekt u trazenoj jedinici (original se ne mijenja),
    // pa se rezultat moze odmah ispisati s operator<<.
    Temperature toCelsius() const { return Temperature(convertToBaseUnit(), 'C'); }
    Temperature toFahrenheit() const { return Temperature(convertToBaseUnit() * 9.0 / 5.0 + 32.0, 'F'); }

    void print(ostream& os) const override {
        os << "Temperatura: " << value << " " << unit;
    }
};

// Udaljenost u metrima ("m") ili kilometrima ("km"); osnovna jedinica je m.
class Distance : public Measurement {
    string unit;
public:
    Distance(double v, const string& u) : Measurement(v), unit(u) {
        if (unit != "m" && unit != "km")
            throw invalid_argument("nepoznata jedinica udaljenosti (dozvoljeno: m, km)");
    }

    double convertToBaseUnit() const override {
        return unit == "m" ? value : value * 1000.0;
    }

    Distance toMeters() const { return Distance(convertToBaseUnit(), "m"); }
    Distance toKilometers() const { return Distance(convertToBaseUnit() / 1000.0, "km"); }

    void print(ostream& os) const override {
        os << "Udaljenost: " << value << " " << unit;
    }
};

int main() {
    cout << fixed << setprecision(2);

    // 1) Konverzija izmedju jedinica - svaka klasa zna svoje pretvorbe.
    Temperature t1(25.0, 'C');
    Temperature t2(98.6, 'F');
    cout << t1 << "  ->  " << t1.toFahrenheit() << endl;
    cout << t2 << "  ->  " << t2.toCelsius() << endl;

    Distance d1(2.5, "km");
    Distance d2(750.0, "m");
    cout << d1 << "  ->  " << d1.toMeters() << endl;
    cout << d2 << "  ->  " << d2.toKilometers() << endl;

    // 2) Polimorfizam: preko pokazivaca na baznu klasu ispis i osnovna jedinica.
    //    unique_ptr je vlasnik objekta - nema rucnog delete.
    vector<unique_ptr<Measurement>> mjerenja;
    mjerenja.push_back(make_unique<Temperature>(-40.0, 'F'));
    mjerenja.push_back(make_unique<Distance>(0.42, "km"));
    mjerenja.push_back(make_unique<Temperature>(36.6, 'C'));
    mjerenja.push_back(make_unique<Distance>(1500.0, "m"));

    cout << "\nSva mjerenja u osnovnoj jedinici:" << endl;
    for (const auto& m : mjerenja)   // const auto&: unique_ptr se ne kopira
        cout << "  " << *m << "  =>  osnovna jedinica: " << m->convertToBaseUnit() << endl;

    // 3) Neispravna jedinica - konstruktor baca iznimku.
    try {
        Temperature t3(300.0, 'K');
        cout << t3 << endl;
    } catch (const invalid_argument& e) {
        cout << "\nGreska: " << e.what() << endl;
    }
    try {
        Distance d3(5.0, "mi");
        cout << d3 << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;   // unique_ptr-ovi automatski oslobadjaju memoriju
}
```

**Ispis programa**

```text
Temperatura: 25.00 C  ->  Temperatura: 77.00 F
Temperatura: 98.60 F  ->  Temperatura: 37.00 C
Udaljenost: 2.50 km  ->  Udaljenost: 2500.00 m
Udaljenost: 750.00 m  ->  Udaljenost: 0.75 km

Sva mjerenja u osnovnoj jedinici:
  Temperatura: -40.00 F  =>  osnovna jedinica: -40.00
  Udaljenost: 0.42 km  =>  osnovna jedinica: 420.00
  Temperatura: 36.60 C  =>  osnovna jedinica: 36.60
  Udaljenost: 1500.00 m  =>  osnovna jedinica: 1500.00

Greska: nepoznata jedinica temperature (dozvoljeno: C, F)
Greska: nepoznata jedinica udaljenosti (dozvoljeno: m, km)
```

**Na što paziti (česte greške na kolokviju)**

- Pokušaj da se `operator<<` proglasi virtualnim članom – ne može, jer je lijevi operand `ostream`; rješenje je friend operator koji zove virtualni `print()`.
- Zaboravljen virtualni destruktor u `Measurement` – brisanje preko pokazivača na baznu klasu (unique_ptr<Measurement>) bilo bi nedefinirano ponašanje.
- Cjelobrojno dijeljenje u formuli `(F - 32) * 5 / 9` ako su konstante `int`; ovdje se koriste `5.0 / 9.0`.
- Kopiranje `unique_ptr` u range-for petlji (`for (auto m : v)`) ne prevodi se – koristi se `const auto& m`.
- Konverzijske metode koje mijenjaju objekt umjesto da vrate novi; ovdje su `const` i vraćaju novi `Temperature`/`Distance`.

**Napomene uz tekst zadatka**

Zadatak ne propisuje tip jedinice ni sučelje konverzija; odabrano je `char` za temperaturu ('C'/'F') i `string` za udaljenost ("m"/"km"), usklađeno s zadatkom A09, te konverzijske metode koje vraćaju novi objekt u drugoj jedinici. Provjera jedinice s `invalid_argument` je dodana kao dobra praksa (nije tražena). Nema zadanog main-a.

---

<a id="a04b"></a>

### A04b · BankAccount / SavingsAccount / CheckingAccount  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 4b.) · **Težina:** ★★☆ srednje
 — Apstraktna klasa s dvije izvedene klase, čisto virtualne metode, različita poslovna pravila (dozvoljeni minus vs. kamata) i iznimke; sve se koristi polimorfno preko pokazivača na baznu klasu, ali nema zahtjevne semantike.

<blockquote markdown="1">

Napišite program koji koristi apstraktnu klasu BankAccount s barem dvije izvedene klase SavingsAccount (štednja) i CheckingAccount (tekući račun). Klasa BankAccount treba sadržavati:

- Čisto virtualnu metodu void deposit(double amount).
- Čisto virtualnu metodu void withdraw(double amount).

Tekući račun ima dozvoljeni minus, a štednja ima kamatu čije se vrijednosti postavljaju u konstruktoru. Osim toga, oba računa imaju inicijalno stanje.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualne metode, polimorfizam preko pokazivača na baznu klasu, virtualni destruktor, iznimke (runtime_error, invalid_argument), operator<< preko virtualnog print()

**Ideja rješenja**

Apstraktna klasa `BankAccount` čuva vlasnika i stanje (inicijalno stanje se zadaje u konstruktoru) te propisuje čisto virtualne metode `deposit()` i `withdraw()` – pravila uplate/isplate ovise o vrsti računa pa ih baza samo deklarira. Zajednička provjera da iznos mora biti pozitivan izdvojena je u zaštićenu statičku funkciju `provjeriIznos()` koja baca `invalid_argument`. `SavingsAccount` ima kamatnu stopu (u postocima) i metodu `addInterest()`; njegov `withdraw()` ne dopušta odlazak u minus i baca `runtime_error`. `CheckingAccount` ima `overdraftLimit`: isplata je dopuštena dok stanje ne padne ispod `-overdraftLimit`, inače iznimka. Ispis ide preko `friend operator<<` koji delegira na virtualni `print(ostream&)` – tako se ispis bira prema stvarnom tipu objekta iako `operator<<` sam ne može biti virtualan. U `main()` se oba računa drže u `vector<BankAccount*>` i polimorfno se rade uplate i isplate; pokazivač na `SavingsAccount` čuva se i zasebno jer `addInterest()` postoji samo na štednji. Svi objekti stvoreni s `new` se brišu preko `BankAccount*`, što radi ispravno zahvaljujući virtualnom destruktoru.

**Rješenje** — datoteka `02_Apstraktne_klase/A04b_bank_account.cpp`

```cpp
// ============================================================
// Zadatak A04b - BankAccount / SavingsAccount / CheckingAccount   (Apstraktne klase i interface, zadatak 4b)
// Tezina: ** (srednje)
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
```

**Ispis programa**

```text
Pocetno stanje:
  [Stednja] Ana Anic: stanje = 500.00 EUR, kamata 2.50 %
  [Tekuci]  Ivo Ivic: stanje = 200.00 EUR, dozvoljeni minus 500.00 EUR

Nakon uplate 300 i isplate 150:
  [Stednja] Ana Anic: stanje = 650.00 EUR, kamata 2.50 %
  [Tekuci]  Ivo Ivic: stanje = 350.00 EUR, dozvoljeni minus 500.00 EUR

Isplata 700 sa svakog racuna:
  Greska -> nedovoljno sredstava na stednji (Ana Anic)
  OK     -> [Tekuci]  Ivo Ivic: stanje = -350.00 EUR, dozvoljeni minus 500.00 EUR

Jos 200 s tekuceg racuna:
  Greska -> prekoracen dozvoljeni minus (Ivo Ivic)

Pripis kamate na stednju:
  [Stednja] Ana Anic: stanje = 666.25 EUR, kamata 2.50 %

Uplata negativnog iznosa:
  Greska -> iznos mora biti pozitivan

Zavrsno stanje:
  [Stednja] Ana Anic: stanje = 666.25 EUR, kamata 2.50 %
  [Tekuci]  Ivo Ivic: stanje = -350.00 EUR, dozvoljeni minus 500.00 EUR
```

**Na što paziti (česte greške na kolokviju)**

- Zaboravljen virtualni destruktor u `BankAccount` – brisanje preko `BankAccount*` bilo bi nedefinirano ponašanje; rješenje ima `virtual ~BankAccount() {}`.
- Pokušaj da se `operator<<` proglasi virtualnim – nije moguće jer nije član; rješenje koristi friend `operator<<` koji poziva virtualni `print()`.
- Kriva provjera dozvoljenog minusa (npr. `amount > balance` i za tekući račun) – rješenje provjerava `balance - amount < -overdraftLimit`.
- Pozivanje `addInterest()` preko `BankAccount*` (ne postoji u bazi, greška pri prevođenju) – rješenje zato zasebno čuva `SavingsAccount*`.
- Hvatanje iznimke po vrijednosti ili zaboravljen `delete` za svaki `new` – rješenje hvata `const runtime_error&` i briše sve pokazivače u petlji.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main() ni što se događa kod nedozvoljene isplate; odabrano je bacanje iznimke `runtime_error` (uz poruku) umjesto tihog odbijanja, u skladu s uputom voditelja. Kamata se zadaje u postocima i pripisuje eksplicitnom metodom `addInterest()`; dozvoljeni minus zadaje se kao pozitivan limit (500 znači stanje do -500). Nema odstupanja od zadanog teksta.

---

<a id="a05"></a>

### A05 · Storage / CloudStorage / LocalStorage  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 5.) · **Težina:** ★★☆ srednje
 — Apstraktna klasa s dvije izvedene, virtualna metoda `capacity()` koju jedna izvedena klasa nadjačava, pohrana u `std::map`, iznimke za tri vrste grešaka i ispis preko `operator<<`; više povezanih zahtjeva, ali bez zahtjevne semantike.

<blockquote markdown="1">

Napišite apstraktnu klasu Storage koja predstavlja spremnik podataka. Izvedite dvije klase CloudStorage i LocalStorage koje omogućuju:

- Pohranu i dohvat podataka.
- Ispis podataka pomoću operator<<.
- Virtualnu metodu capacity() koja vraća preostali prostor za pohranu.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, virtualna metoda s podrazumijevanom implementacijom (override), std::map, iznimke (runtime_error, out_of_range, invalid_argument), operator<< preko virtualnog print(), virtualni destruktor

**Ideja rješenja**

Apstraktna klasa `Storage` predstavlja spremnik ograničenog kapaciteta u bajtovima; podatke čuva u `map<string, string>` (ključ -> sadržaj), a pomoćna `used()` zbraja veličine svih sadržaja. Pohrana `store()` je čisto virtualna jer pravilo "ima li mjesta" ovisi o vrsti spremnika, dok je dohvat `retrieve()` isti za sve pa ga implementira baza (nepostojeći ključ baca `out_of_range`). `capacity()` je virtualna s podrazumijevanom implementacijom `maxSize - used()`. `LocalStorage` je običan disk: podatak zauzima točno svoju veličinu. `CloudStorage` svaki podatak čuva u `replicas` kopija, pa nadjačava `capacity()` (`maxSize - used() * replicas`) i u `store()` provjerava `value.size() * replicas`. Time nadjačavanje `capacity()` ima stvarni smisao: isti podaci daju različit preostali prostor. Ispis ide preko `friend operator<<` koji delegira na virtualni `print(ostream&)`; izvedene klase dodaju svoje zaglavlje i pozivaju `Storage::print()` za zajednički dio. `main()` oba spremnika drži u `vector<Storage*>` i demonstrira pohranu, dohvat, preostali prostor, te sve tri iznimke (nema prostora, nepostojeći ključ, duplikat ključa).

**Rješenje** — datoteka `02_Apstraktne_klase/A05_storage.cpp`

```cpp
// ============================================================
// Zadatak A05 - Storage / CloudStorage / LocalStorage   (Apstraktne klase i interface, zadatak 5)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, virtualne metode s podrazumijevanom implementacijom, std::map, iznimke, operator<< preko virtualnog print()
// ------------------------------------------------------------
// Apstraktna klasa Storage predstavlja spremnik podataka (kljuc -> sadrzaj)
// ogranicenog kapaciteta u bajtovima. LocalStorage je obican disk, a
// CloudStorage svaki podatak cuva u vise kopija (replika) pa mu podatak
// zauzima vise prostora. Pohrana je store(), dohvat retrieve(), ispis ide
// preko operator<<, a capacity() vraca preostali prostor.
// ============================================================
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class Storage {
protected:
    string name;
    size_t maxSize;                 // ukupni kapacitet u bajtovima
    map<string, string> items;      // kljuc (ime podatka) -> sadrzaj

    // koliko bajtova sadrzaja je pohranjeno (bez obzira na replike)
    size_t used() const {
        size_t sum = 0;
        for (const auto& p : items) sum += p.second.size();
        return sum;
    }
public:
    Storage(const string& name, size_t maxSize) : name(name), maxSize(maxSize) {}
    virtual ~Storage() {}           // brisanje preko Storage* -> virtualni destruktor

    // cisto virtualna: pravilo "ima li mjesta" ovisi o vrsti spremnika,
    // pa svaka izvedena klasa mora sama implementirati pohranu
    virtual void store(const string& key, const string& value) = 0;

    // dohvat je jednak za sve spremnike, pa ga implementira bazna klasa
    string retrieve(const string& key) const {
        auto it = items.find(key);
        if (it == items.end())
            throw out_of_range("nema podatka s kljucem '" + key + "' u spremniku " + name);
        return it->second;
    }

    // preostali prostor; virtualna jer CloudStorage racuna zauzece drukcije
    virtual size_t capacity() const { return maxSize - used(); }

    const string& getName() const { return name; }

    // zajednicki dio ispisa; izvedene klase dodaju svoje zaglavlje
    virtual void print(ostream& os) const {
        os << name << " (" << maxSize << " B, preostalo " << capacity() << " B)";
        for (const auto& p : items)
            os << "\n    " << p.first << " [" << p.second.size() << " B]";
    }

    // operator<< nije clanska funkcija pa ne moze biti virtualan;
    // kao friend samo delegira na virtualni print()
    friend ostream& operator<<(ostream& os, const Storage& s) {
        s.print(os);
        return os;
    }
};

// Lokalni disk: podatak zauzima tocno onoliko koliko je velik
class LocalStorage : public Storage {
    string path;
public:
    LocalStorage(const string& path, size_t maxSize)
        : Storage("Lokalni disk " + path, maxSize), path(path) {}

    void store(const string& key, const string& value) override {
        if (items.count(key))
            throw invalid_argument("podatak '" + key + "' vec postoji u spremniku " + name);
        if (value.size() > capacity())
            throw runtime_error("nema dovoljno prostora na " + name + " za '" + key + "'");
        items[key] = value;
    }

    void print(ostream& os) const override {
        os << "[Local] ";
        Storage::print(os);
    }
};

// Oblak: radi sigurnosti svaki podatak cuva u 'replicas' kopija,
// pa mu stvarno zauzece iznosi replicas puta velicina sadrzaja
class CloudStorage : public Storage {
    string provider;
    size_t replicas;
public:
    CloudStorage(const string& provider, size_t maxSize, size_t replicas)
        : Storage("Oblak " + provider, maxSize), provider(provider), replicas(replicas) {}

    // nadjacana verzija: zauzece se mnozi brojem replika
    size_t capacity() const override { return maxSize - used() * replicas; }

    void store(const string& key, const string& value) override {
        if (items.count(key))
            throw invalid_argument("podatak '" + key + "' vec postoji u spremniku " + name);
        if (value.size() * replicas > capacity())
            throw runtime_error("nema dovoljno prostora u " + name + " za '" + key + "'");
        items[key] = value;
    }

    void print(ostream& os) const override {
        os << "[Cloud] ";
        Storage::print(os);
        os << "\n    (svaki podatak u " << replicas << " kopije)";
    }
};

int main() {
    // Storage s("x", 10);   // GRESKA: apstraktna klasa se ne moze instancirati

    LocalStorage disk("D:/podaci", 64);      // 64 bajta
    CloudStorage oblak("Dropbox", 100, 2);   // 100 bajtova, svaki podatak u 2 kopije

    // pokazivaci na baznu klasu: iste operacije za obje vrste spremnika
    vector<Storage*> spremnici;
    spremnici.push_back(&disk);
    spremnici.push_back(&oblak);

    // 1) pohrana - polimorfno, prema stvarnom tipu spremnika
    for (Storage* s : spremnici) {
        s->store("biljeska.txt", "Kupiti mlijeko i kruh.");   // 22 B
        s->store("pin", "1234");                               //  4 B
    }
    cout << "Stanje nakon pohrane:" << endl;
    for (const Storage* s : spremnici) cout << "  " << *s << endl;

    // 2) dohvat podataka
    cout << "\nDohvat:" << endl;
    cout << "  disk  / biljeska.txt -> " << disk.retrieve("biljeska.txt") << endl;
    cout << "  oblak / pin          -> " << oblak.retrieve("pin") << endl;

    // 3) preostali prostor: isti podaci, razlicito zauzece
    cout << "\nPreostali prostor:" << endl;
    for (const Storage* s : spremnici)
        cout << "  " << s->getName() << ": " << s->capacity() << " B" << endl;

    // 4) podatak od 30 B stane na disk (38 B slobodno), ali ne u oblak (2 x 30 > 48)
    cout << "\nPohrana podatka od 30 B:" << endl;
    for (Storage* s : spremnici) {
        try {
            s->store("slika.jpg", string(30, '#'));
            cout << "  OK     -> " << s->getName() << ", preostalo " << s->capacity() << " B" << endl;
        } catch (const runtime_error& e) {
            cout << "  Greska -> " << e.what() << endl;
        }
    }

    // 5) ostale greske: nepostojeci kljuc i duplikat kljuca
    cout << "\nDohvat nepostojeceg kljuca:" << endl;
    try {
        cout << disk.retrieve("tajna.txt") << endl;
    } catch (const out_of_range& e) {
        cout << "  Greska -> " << e.what() << endl;
    }
    cout << "\nPohrana pod postojecim kljucem:" << endl;
    try {
        oblak.store("pin", "0000");
    } catch (const invalid_argument& e) {
        cout << "  Greska -> " << e.what() << endl;
    }

    cout << "\nZavrsno stanje:" << endl;
    for (const Storage* s : spremnici) cout << "  " << *s << endl;

    return 0;   // objekti su na stogu, nema rucnog brisanja
}
```

**Ispis programa**

```text
Stanje nakon pohrane:
  [Local] Lokalni disk D:/podaci (64 B, preostalo 38 B)
    biljeska.txt [22 B]
    pin [4 B]
  [Cloud] Oblak Dropbox (100 B, preostalo 48 B)
    biljeska.txt [22 B]
    pin [4 B]
    (svaki podatak u 2 kopije)

Dohvat:
  disk  / biljeska.txt -> Kupiti mlijeko i kruh.
  oblak / pin          -> 1234

Preostali prostor:
  Lokalni disk D:/podaci: 38 B
  Oblak Dropbox: 48 B

Pohrana podatka od 30 B:
  OK     -> Lokalni disk D:/podaci, preostalo 8 B
  Greska -> nema dovoljno prostora u Oblak Dropbox za 'slika.jpg'

Dohvat nepostojeceg kljuca:
  Greska -> nema podatka s kljucem 'tajna.txt' u spremniku Lokalni disk D:/podaci

Pohrana pod postojecim kljucem:
  Greska -> podatak 'pin' vec postoji u spremniku Oblak Dropbox

Zavrsno stanje:
  [Local] Lokalni disk D:/podaci (64 B, preostalo 8 B)
    biljeska.txt [22 B]
    pin [4 B]
    slika.jpg [30 B]
  [Cloud] Oblak Dropbox (100 B, preostalo 48 B)
    biljeska.txt [22 B]
    pin [4 B]
    (svaki podatak u 2 kopije)
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti `override` u `CloudStorage::capacity()` ili promijeniti potpis (npr. ne-const) – tada se ne nadjačava nego skriva i preko `Storage*` bi se zvala bazna verzija; rješenje koristi `size_t capacity() const override`.
- Kod `size_t` nenadziran underflow (`maxSize - used()` kad je zauzeće veće od kapaciteta) – rješenje u `store()` prvo provjerava stane li podatak pa invarijanta `used() <= maxSize` uvijek vrijedi.
- Pokušaj da `operator<<` bude virtualan/članski – rješenje ima friend `operator<<` koji poziva virtualni `print()`.
- Vraćanje `items[key]` u dohvatu – `operator[]` bi tiho stvorio prazan zapis za nepostojeći ključ; rješenje koristi `find()` i baca `out_of_range`.
- Zaboravljen virtualni destruktor u baznoj klasi iako se objekti koriste preko `Storage*`.

**Napomene uz tekst zadatka**

Zadatak ne definira što su "podaci" ni kako se mjeri prostor; odabran je model ključ -> tekstualni sadržaj s kapacitetom u bajtovima. Da bi nadjačavanje `capacity()` bilo smisleno, CloudStorage podatke replicira (svaki zauzima `replicas` puta više). Dohvat nepostojećeg ključa i pohrana pod postojećim ključem tretiraju se kao iznimke (`out_of_range`, `invalid_argument`). Zadatak ne zadaje main(), pa je napisan demonstracijski main sa svim putovima.

---

<a id="a06a"></a>

### A06a · Employee / Engineer / Manager (for_each)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 6a.) · **Težina:** ★★☆ srednje
 — Hijerarhija s apstraktnom klasom i dvije izvedene klase, virtualne metode koje se pozivaju polimorfno, plus `std::for_each` s lambdom koja hvata prag po vrijednosti i ručno upravljanje memorijom preko `Employee*`.

<blockquote markdown="1">

Napišite program koji koristi apstraktnu klasu Employee s barem dvije izvedene klase Engineer i Manager. Klasa Employee treba sadržavati:

- Čisto virtualnu metodu double getSalary() koja vraća plaću zaposlenika.
- Metodu void print() koja ispisuje informacije o zaposleniku.
- Engineer ima fiksnu plaću, dok Manager dobiva bonus na osnovnu plaću (postotak).

U main funkciji napravite vektor zaposlenika Employee, pa koristeći upcasting i for_each ispišite sve zaposlenike koji imaju plaću veću od nekog iznosa.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualna metoda, upcasting, std::for_each + lambda, virtualni destruktor, polimorfizam

**Ideja rješenja**

Apstraktna klasa `Employee` čuva ime i osnovnu plaću (`protected`, da im izvedene klase mogu pristupiti) i deklarira čisto virtualnu `getSalary() const = 0`, čime postaje apstraktna. Metoda `print()` je virtualna s gotovom implementacijom: ispisuje ime i poziva `getSalary()`, koja se razrješava u vrijeme izvođenja, pa uvijek ispisuje ispravnu plaću za stvarni tip objekta. `Engineer` vraća fiksnu (osnovnu) plaću, a `Manager` čuva `bonusPercent` i vraća `baseSalary * (1 + bonus/100)`; obje klase nadjačavaju i `print()` tako da dodaju naziv radnog mjesta pa pozivaju `Employee::print()` za zajednički dio. U `main`-u se objekti stvaraju s `new` i spremaju u `vector<Employee*>` — to je **upcasting** (pokazivač na izvedenu klasu implicitno se pretvara u pokazivač na baznu). Prvi `for_each` ispisuje sve, drugi hvata granicu `[granica]` i poziva `print()` samo ako je `getSalary() > granica` (strogo veće, pa se zaposlenik s točno 3000 ne ispisuje). Na kraju se svi objekti brišu u petlji; virtualni destruktor jamči da se poziva destruktor izvedene klase.

**Rješenje** — datoteka `02_Apstraktne_klase/A06a_employee_for_each.cpp`

```cpp
// ============================================================
// Zadatak A06a - Employee / Engineer / Manager (for_each)   (Apstraktne klase i interface, zadatak 6a)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualna metoda, upcasting, std::for_each, lambda s capture, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Employee ima cisto virtualnu metodu getSalary() i metodu
// print(). Engineer ima fiksnu placu, Manager na osnovnu placu dobiva bonus u
// postocima. U main-u se zaposlenici spremaju u vector<Employee*> (upcasting)
// i pomocu std::for_each i lambde ispisuju oni s placom vecom od zadanog iznosa.
// ============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Apstraktna klasa: ima cisto virtualnu metodu getSalary(), pa se objekt
// tipa Employee ne moze stvoriti - samo objekti izvedenih klasa.
class Employee {
protected:
    string name;
    double baseSalary;   // osnovna placa
public:
    Employee(const string& n, double base) : name(n), baseSalary(base) {}

    // Virtualni destruktor - objekti se brisu preko pokazivaca Employee*.
    virtual ~Employee() {}

    // Cisto virtualna: svaka izvedena klasa racuna placu na svoj nacin.
    virtual double getSalary() const = 0;

    // Virtualna s gotovom implementacijom: poziva getSalary() koja se
    // razrjesava u vrijeme izvodjenja, pa uvijek ispisuje ispravnu placu.
    virtual void print() const {
        cout << name << ", placa: " << getSalary() << " EUR" << endl;
    }
};

// Inzenjer: placa je fiksna (jednaka osnovnoj).
class Engineer : public Employee {
public:
    Engineer(const string& n, double salary) : Employee(n, salary) {}

    double getSalary() const override { return baseSalary; }

    void print() const override {
        cout << "Inzenjer ";
        Employee::print();   // zajednicki dio ispisa iz bazne klase
    }
};

// Menadzer: osnovna placa + bonus zadan u postocima.
class Manager : public Employee {
    double bonusPercent;
public:
    Manager(const string& n, double base, double bonus)
        : Employee(n, base), bonusPercent(bonus) {}

    double getSalary() const override {
        return baseSalary * (1.0 + bonusPercent / 100.0);
    }

    void print() const override {
        cout << "Menadzer ";
        Employee::print();
        cout << "   (osnovica " << baseSalary << " EUR + bonus "
             << bonusPercent << " %)" << endl;
    }
};

int main() {
    cout << fixed << setprecision(2);

    // Upcasting: pokazivac na izvedenu klasu (Engineer*, Manager*) implicitno
    // se pretvara u pokazivac na baznu klasu (Employee*).
    vector<Employee*> zaposlenici;
    zaposlenici.push_back(new Engineer("Ana Anic", 2500.0));
    zaposlenici.push_back(new Manager("Marko Markic", 3000.0, 20.0));   // 3600.00
    zaposlenici.push_back(new Engineer("Ivan Ivic", 3200.0));
    zaposlenici.push_back(new Manager("Petra Peric", 2400.0, 10.0));    // 2640.00
    zaposlenici.push_back(new Engineer("Luka Lukic", 3000.0));           // tocno na granici

    cout << "Svi zaposlenici:" << endl;
    for_each(zaposlenici.begin(), zaposlenici.end(),
             [](const Employee* e) { e->print(); });

    const double granica = 3000.0;
    cout << "\nZaposlenici s placom vecom od " << granica << " EUR:" << endl;
    // Lambda hvata granicu po vrijednosti [granica]; poziv getSalary() preko
    // Employee* je polimorfan - za Managera se uracunava i bonus.
    for_each(zaposlenici.begin(), zaposlenici.end(),
             [granica](const Employee* e) {
                 if (e->getSalary() > granica)   // strogo vece: 3000.00 se ne ispisuje
                     e->print();
             });

    // Sve sto je stvoreno s new treba obrisati (virtualni destruktor
    // osigurava poziv destruktora izvedene klase).
    for (Employee* e : zaposlenici)
        delete e;

    return 0;
}
```

**Ispis programa**

```text
Svi zaposlenici:
Inzenjer Ana Anic, placa: 2500.00 EUR
Menadzer Marko Markic, placa: 3600.00 EUR
   (osnovica 3000.00 EUR + bonus 20.00 %)
Inzenjer Ivan Ivic, placa: 3200.00 EUR
Menadzer Petra Peric, placa: 2640.00 EUR
   (osnovica 2400.00 EUR + bonus 10.00 %)
Inzenjer Luka Lukic, placa: 3000.00 EUR

Zaposlenici s placom vecom od 3000.00 EUR:
Menadzer Marko Markic, placa: 3600.00 EUR
   (osnovica 3000.00 EUR + bonus 20.00 %)
Inzenjer Ivan Ivic, placa: 3200.00 EUR
```

**Na što paziti (česte greške na kolokviju)**

- Zaboravljen `virtual ~Employee()` — brisanje preko `Employee*` bilo bi nedefinirano ponašanje; rješenje ga deklarira u bazi.
- Pokušaj stvaranja `vector<Employee>` (objekata, ne pokazivača) — apstraktna klasa se ne može instancirati, a i da može, došlo bi do *slicinga*; zato `vector<Employee*>`.
- Lambda bez capture-a koja koristi `granica` ne kompilira; rješenje hvata prag po vrijednosti `[granica]`.
- Računanje plaće menadžera kao `baseSalary + bonusPercent` umjesto postotka; rješenje množi s `(1 + bonus/100)`.
- Zaboraviti `delete` za svaki `new` — curenje memorije; rješenje briše sve u petlji na kraju.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main niti konkretne podatke; odabrani su podaci s jednim zaposlenikom točno na granici (3000) da se pokaže strogo `>`. `print()` je deklarirana kao `virtual ... const` (u zadatku samo `void print()`), što je ispravnija i općenitija varijanta.

---

<a id="a06b"></a>

### A06b · Animal / Dog / Cat (ime i glas)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 6b.) · **Težina:** ★★☆ srednje
 — Isti obrazac kao A12/A13 (apstraktna baza s čisto virtualnom funkcijom, dvije izvedene klase i polimorfni poziv preko pokazivača na bazu), a rubrika nasljeđivanje s virtualnim funkcijama tipa Animal/Dog/Cat izričito svrstava u **; radi konzistentnosti sa svim ostalim Animal-varijantama ostaje 2.

<blockquote markdown="1">

Definirajte apstraktnu baznu klasu Animal koja funkciju ime i glas(). Izvedite klase Dog i Cat koje implementiraju ovu funkciju tako da:

- Dog ispisuje ”Vau!” na konzolu,
- Cat ispisuje ”Mijau!” na konzolu.

Demonstrirajte polimorfizam kroz funkciju koja prima pokazivač na baznu klasu i poziva funkcije ime i glas().

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualna funkcija, polimorfizam, pokazivač na baznu klasu, override

**Ideja rješenja**

`Animal` ima privatni član `ime` s getterom `getIme()` i čisto virtualnu funkciju `void glas() const = 0`, čime postaje apstraktna. `Dog::glas()` ispisuje `Vau!`, a `Cat::glas()` ispisuje `Mijau!` – funkcija **ispisuje** na konzolu (tako traži zadatak), pa vraća `void`. Polimorfizam se demonstrira slobodnom funkcijom `predstavi(const Animal* a)` koja ispiše ime i pozove `a->glas()`: iako je parametar pokazivač na baznu klasu, poziva se verzija stvarnog tipa jer je `glas()` virtualna. Adresa objekta `Dog`/`Cat` implicitno se pretvara u `Animal*`, pa se funkcija zove s `&rex`, `&tom`. Dodatno se isti princip pokazuje kroz polje `const Animal*` koje sadrži i pse i mačke. Objekti su na stogu, pa nema `new`/`delete`; bazna klasa svejedno ima virtualni destruktor jer je polimorfna.

**Rješenje** — datoteka `02_Apstraktne_klase/A06b_animal_glas.cpp`

```cpp
// ============================================================
// Zadatak A06b - Animal / Dog / Cat (ime i glas)   (Apstraktne klase i interface, zadatak 6b)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualna funkcija, polimorfizam, pokazivac na baznu klasu, override
// ------------------------------------------------------------
// Apstraktna klasa Animal ima ime i cisto virtualnu funkciju glas().
// Dog::glas() ispisuje "Vau!", Cat::glas() ispisuje "Mijau!".
// Slobodna funkcija predstavi(const Animal*) prima pokazivac na baznu
// klasu, ispise ime i polimorfno pozove glas().
// ============================================================
#include <iostream>
#include <string>
using namespace std;

class Animal {
    string ime;
public:
    explicit Animal(const string& ime) : ime(ime) {}
    virtual ~Animal() {}                 // virtualni destruktor u polimorfnoj baznoj klasi

    const string& getIme() const { return ime; }

    // cisto virtualna funkcija -> Animal je apstraktna klasa;
    // svaka izvedena klasa MORA je implementirati da bi se mogla instancirati
    virtual void glas() const = 0;
};

class Dog : public Animal {
public:
    explicit Dog(const string& ime) : Animal(ime) {}
    void glas() const override { cout << "Vau!" << endl; }
};

class Cat : public Animal {
public:
    explicit Cat(const string& ime) : Animal(ime) {}
    void glas() const override { cout << "Mijau!" << endl; }
};

// Funkcija prima pokazivac na BAZNU klasu: ista funkcija radi za sve
// izvedene klase, a glas() se odabire tek u izvodjenju (kasno vezivanje)
// prema stvarnom tipu objekta na koji pokazivac pokazuje.
void predstavi(const Animal* a) {
    cout << a->getIme() << " kaze: ";
    a->glas();
}

int main() {
    Dog rex("Rex");
    Cat tom("Tom");
    Dog floki("Floki");

    // Animal a("X");   // GRESKA: apstraktnu klasu nije moguce instancirati

    // pokazivac na Dog/Cat implicitno se pretvara u pokazivac na Animal
    predstavi(&rex);
    predstavi(&tom);

    cout << "--- polje pokazivaca na baznu klasu ---" << endl;
    const Animal* zivotinje[] = { &rex, &tom, &floki };
    for (const Animal* a : zivotinje)
        predstavi(a);

    return 0;
}
```

**Ispis programa**

```text
Rex kaze: Vau!
Tom kaze: Mijau!
--- polje pokazivaca na baznu klasu ---
Rex kaze: Vau!
Tom kaze: Mijau!
Floki kaze: Vau!
```

**Na što paziti (česte greške na kolokviju)**

- Napisati `glas()` kao običnu (ne-virtualnu) funkciju u bazi – tada bi se preko `Animal*` uvijek zvala bazna verzija; rješenje koristi `virtual ... = 0`.
- Funkcija koja prima `Dog*` ili `Cat*` umjesto `Animal*` ne demonstrira polimorfizam; rješenje prima `const Animal*`.
- Izostaviti virtualni destruktor u polimorfnoj baznoj klasi – loša navika koja postaje greška čim se objekti brišu preko pokazivača na bazu.
- Zaboraviti `const` na `glas()` pa se ne može pozvati preko `const Animal*`.

**Napomene uz tekst zadatka**

Tekst zadatka je oštećen: "klasu Animal koja funkciju ime i glas()" – prema uputi voditelja protumačeno kao: Animal ima član `ime` (s getterom `getIme()`) i čisto virtualnu `glas()`. Funkcija koja prima pokazivač na baznu klasu nazvana je `predstavi(const Animal*)`; `main` nije zadan.

---

<a id="a07"></a>

### A07 · Vehicle / Car (range, refuel, consume)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 7.) · **Težina:** ★★☆ srednje
 — Apstraktno sučelje s tri čisto virtualne metode, konkretna klasa s netrivijalnom semantikom (domet, ograničenje kapaciteta, provjera dovoljnog goriva), iznimke i `friend operator<<`.

<blockquote markdown="1">

Definirajte apstraktnu klasu Vehicle s metodama double range() const, void refuel(double), void consume(double). Izvedite klasu Car koja ima kapacitet spremnika, trenutno stanje i potrošnju (te implementira metode). Preopterećujte operator<< za ispis stanja.

</blockquote>

**Ključni pojmovi:** apstraktna klasa (interface), čisto virtualne metode + override, friend operator<<, iznimke (invalid_argument, runtime_error), virtualni destruktor, referenca na baznu klasu

**Ideja rješenja**

`Vehicle` je čisto sučelje: nema podataka, samo virtualni destruktor i tri čisto virtualne metode točno prema zadatku — `double range() const`, `void refuel(double)`, `void consume(double)`. Klasa `Car` čuva kapacitet spremnika, trenutnu količinu goriva i potrošnju u L/100 km te ih implementira: `range()` vraća `fuel / consumption * 100`, `refuel(l)` dodaje gorivo ali ga s `min(capacity, fuel + l)` ograničava na vrh spremnika (što ne stane, ne toči se), a `consume(km)` izračuna potrebne litre za zadani put i **prvo provjeri** ima li dovoljno goriva — tek onda mijenja stanje, pa neuspjela vožnja ostavlja auto nepromijenjenim. Negativne količine i neispravni podaci u konstruktoru bacaju `invalid_argument`, a put dulji od dometa `runtime_error`. `operator<<` je `friend` jer mu je lijevi operand `ostream`, a treba pristup privatnim članovima; vraća `ostream&` radi ulančavanja. U `main`-u se s objektom radi preko `Vehicle& v = golf` da se pokaže da su pozivi polimorfni i da je dovoljno poznavati sučelje, a svaki put iznimke je uhvaćen i ispisan.

**Rješenje** — datoteka `02_Apstraktne_klase/A07_vehicle_range.cpp`

```cpp
// ============================================================
// Zadatak A07 - Vehicle / Car (range, refuel, consume)   (Apstraktne klase i interface, zadatak 7)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, override, friend operator<<, iznimke, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Vehicle propisuje metode range(), refuel(double) i
// consume(double). Klasa Car ih implementira pomocu kapaciteta spremnika,
// trenutne kolicine goriva i potrosnje (L/100 km). Neispravne kolicine i
// voznja dulja od dometa bacaju iznimku. operator<< ispisuje stanje auta.
// ============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <algorithm>

using namespace std;

// Apstraktna klasa (interface): samo cisto virtualne metode, bez podataka.
class Vehicle {
public:
    virtual ~Vehicle() {}                     // virtualni destruktor - koristenje preko Vehicle*/Vehicle&
    virtual double range() const = 0;         // domet (km) s trenutnom kolicinom goriva
    virtual void refuel(double liters) = 0;   // natoci zadanu kolicinu goriva (L)
    virtual void consume(double km) = 0;      // prijedji zadani put (km) i potrosi gorivo
};

class Car : public Vehicle {
    string name;
    double capacity;      // kapacitet spremnika (L)
    double fuel;          // trenutno stanje goriva (L)
    double consumption;   // potrosnja (L/100 km)
public:
    Car(const string& n, double cap, double cons, double initialFuel = 0.0)
        : name(n), capacity(cap), fuel(initialFuel), consumption(cons)
    {
        if (cap <= 0 || cons <= 0 || initialFuel < 0 || initialFuel > cap)
            throw invalid_argument("Neispravni podaci o vozilu " + n);
    }

    // Domet: s 'fuel' litara i potrosnjom 'consumption' L na 100 km.
    double range() const override { return fuel / consumption * 100.0; }

    void refuel(double liters) override {
        if (liters < 0)
            throw invalid_argument("Kolicina goriva ne moze biti negativna");
        // Sto ne stane u spremnik ne toci se (pumpa stane kad je spremnik pun).
        fuel = min(capacity, fuel + liters);
    }

    void consume(double km) override {
        if (km < 0)
            throw invalid_argument("Prijedjeni put ne moze biti negativan");
        double potrebno = km / 100.0 * consumption;   // litre potrebne za km
        if (potrebno > fuel)
            throw runtime_error("Nema dovoljno goriva za zadani put");
        fuel -= potrebno;   // stanje se mijenja tek kad znamo da je voznja moguca
    }

    // friend: operator<< nije clan klase (lijevi operand je ostream), a treba
    // pristup privatnim clanovima. Vraca os da se pozivi mogu ulancavati.
    friend ostream& operator<<(ostream& os, const Car& c) {
        os << c.name << ": gorivo " << c.fuel << "/" << c.capacity
           << " L, potrosnja " << c.consumption << " L/100 km, domet "
           << c.range() << " km";
        return os;
    }
};

int main() {
    cout << fixed << setprecision(1);

    Car golf("VW Golf", 50.0, 6.5);   // spremnik 50 L, potrosnja 6.5 L/100 km, prazan
    cout << "Pocetno stanje:        " << golf << endl;

    // Rad preko reference na apstraktnu klasu - koristi se samo sucelje Vehicle,
    // a pozivi se polimorfno razrjesavaju na metode klase Car.
    Vehicle& v = golf;

    v.refuel(30.0);
    cout << "Nakon tocenja 30 L:    " << golf << endl;

    v.consume(200.0);
    cout << "Nakon 200 km voznje:   " << golf << endl;

    v.refuel(40.0);   // stane samo do vrha spremnika
    cout << "Nakon tocenja 40 L:    " << golf << endl;

    // Voznja dulja od dometa - baca iznimku, stanje auta se ne mijenja.
    try {
        v.consume(1000.0);
    } catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }
    cout << "Stanje nepromijenjeno: " << golf << endl;

    // Negativna kolicina goriva.
    try {
        v.refuel(-5.0);
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // Neispravni podaci u konstruktoru (kapacitet 0).
    try {
        Car los("Pokvareni", 0.0, 5.0);
        cout << los << endl;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
Pocetno stanje:        VW Golf: gorivo 0.0/50.0 L, potrosnja 6.5 L/100 km, domet 0.0 km
Nakon tocenja 30 L:    VW Golf: gorivo 30.0/50.0 L, potrosnja 6.5 L/100 km, domet 461.5 km
Nakon 200 km voznje:   VW Golf: gorivo 17.0/50.0 L, potrosnja 6.5 L/100 km, domet 261.5 km
Nakon tocenja 40 L:    VW Golf: gorivo 50.0/50.0 L, potrosnja 6.5 L/100 km, domet 769.2 km
Greska: Nema dovoljno goriva za zadani put
Stanje nepromijenjeno: VW Golf: gorivo 50.0/50.0 L, potrosnja 6.5 L/100 km, domet 769.2 km
Greska: Kolicina goriva ne moze biti negativna
Greska: Neispravni podaci o vozilu Pokvareni
```

**Na što paziti (česte greške na kolokviju)**

- `refuel` koji dopusti da gorivo premaši kapacitet; rješenje ograničava s `min(capacity, fuel + liters)`.
- `consume` koji prvo oduzme gorivo pa tek onda provjeri je li stanje negativno — objekt ostaje u neispravnom stanju; rješenje provjerava prije promjene.
- Zaboravljen `const` na `range()` u izvedenoj klasi — tada to nije override nego nova funkcija i klasa ostaje apstraktna; `override` to odmah otkriva.
- Nedostaje virtualni destruktor u `Vehicle` iako se objekt koristi preko `Vehicle&`/`Vehicle*`.
- Krivo miješanje jedinica: potrošnja je po 100 km, pa je `km / 100 * consumption` litara, a domet `fuel / consumption * 100` km.

**Napomene uz tekst zadatka**

Zadatak ne kaže što je argument metode `consume(double)`; odabrano je da je to prijeđeni put u km (tako se koristi potrošnja L/100 km i dobiva smislena simulacija), a ne litre. Zadatak ne traži iznimke; dodane su za negativne količine, neispravne podatke u konstruktoru i nedovoljno goriva, jer je to prirodan način signaliziranja greške. Ponašanje kad natočena količina ne stane u spremnik (odbaci višak umjesto bacanja iznimke) također je dizajnerski izbor.

---

<a id="a08"></a>

### A08 · Device / Laptop / Desktop  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 8.) · **Težina:** ★★☆ srednje
 — Uz apstraktnu klasu i polimorfizam traži se i `operator<<` koji radi polimorfno preko virtualne `print(ostream&)`, logika potrošnje ovisna o modu/GPU-u te zbrajanje ukupne potrošnje; dodana je i validacija moda iznimkom.

<blockquote markdown="1">

Definirajte klasu Device kao apstraktnu bazu sa metodama power (vraća potrošnju u vatima), print (ispisuje podatke o uređaju).

- Izvedite klasu Laptop koja ima član std::string mode koji može biti "eco", "normal" ili "performance". Metoda power() vraća različite vrijednosti ovisno o modu (npr. 25W, 45W, 65W).
- Izvedite klasu Desktop koja nasljeđuje Device i ima članove double base i bool gpu. Metoda power() vraća base + 75W ako gpu ima vrijednost true.
- Definirajte operator<< koji koristi metodu print za ispis uređaja.

U main funkciji napravite vektor pointera na Device i u njega dodajte više Laptop i Desktop objekata. Izračunajte i ispišite ukupnu potrošnju svih uređaja.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, operator<< preko virtualne print(ostream&), polimorfizam, std::invalid_argument, vektor pokazivača, virtualni destruktor

**Ideja rješenja**

`Device` je apstraktna klasa s čisto virtualnim `power()` i `print(ostream&)`. Ključna odluka je da `print` prima `ostream&` umjesto da piše izravno na `cout`: tada globalni `operator<<(ostream&, const Device&)` samo pozove `d.print(os)` i vrati `os`. Operator je jedan i nije virtualan (slobodne funkcije to ne mogu biti), ali poziva virtualnu metodu pa se za svaki uređaj ispisuje verzija njegove stvarne klase. Ne treba biti `friend` jer koristi samo javnu metodu. `Laptop` čuva `string mode` i u `power()` vraća 25/45/65 W ovisno o modu; konstruktor baca `invalid_argument` ako mod nije jedan od tri dopuštena, jer je neispravan mod greška u podacima koju treba uhvatiti odmah. `Desktop` ima `double base` i `bool gpu`, a `power()` vraća `base + 75` kad je `gpu` true. U `main` se puni `vector<Device*>`, pokušaj s modom "turbo" se hvata u `try/catch`, zatim se svaki uređaj ispiše s `cout << *d` (dereferenciranje jer operator prima referencu, ne pokazivač), zbroji se `power()` i ispiše ukupna potrošnja, pa se svi objekti obrišu.

**Rješenje** — datoteka `02_Apstraktne_klase/A08_device_laptop_desktop.cpp`

```cpp
// ============================================================
// Zadatak A08 - Device / Laptop / Desktop   (Apstraktne klase i interface, zadatak 8)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, operator<< preko virtualne print(ostream&), polimorfizam, iznimke, virtualni destruktor
// ------------------------------------------------------------
// Apstraktna klasa Device ima metode power() (potrosnja u W) i print().
// Laptop ima mod rada ("eco"/"normal"/"performance") koji odredjuje potrosnju
// (25/45/65 W), Desktop ima osnovnu potrosnju base i dodatnih 75 W ako ima
// GPU. operator<< ispisuje uredjaj pozivom virtualne print(). U main-u se
// zbroji ukupna potrosnja svih uredjaja iz vektora pokazivaca na Device.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class Device {
protected:
    string naziv;
public:
    Device(const string& naziv) : naziv(naziv) {}
    virtual ~Device() {}                       // brisanje preko Device*

    virtual double power() const = 0;          // potrosnja u vatima

    // print prima ostream& da bi operator<< mogao ispisivati na bilo koji
    // tok (cout, datoteka, stringstream), a ne samo na cout
    virtual void print(ostream& os) const = 0;
};

// operator<< je jedan, NEvirtualan, ali poziva virtualnu print() - tako se za
// svaki uredjaj ispisuje verzija njegove stvarne klase. Ne treba biti friend
// jer koristi samo javnu metodu.
ostream& operator<<(ostream& os, const Device& d) {
    d.print(os);
    return os;
}

class Laptop : public Device {
    string mode;   // "eco", "normal" ili "performance"
public:
    Laptop(const string& naziv, const string& mode) : Device(naziv), mode(mode) {
        // neispravan mod je greska u podacima, a ne u logici - bacamo iznimku
        if (mode != "eco" && mode != "normal" && mode != "performance")
            throw invalid_argument("Nepoznat mod rada: " + mode);
    }

    double power() const override {
        if (mode == "eco") return 25.0;
        if (mode == "normal") return 45.0;
        return 65.0;                            // performance
    }

    void print(ostream& os) const override {
        os << "Laptop " << naziv << " (mod: " << mode << "), " << power() << " W";
    }
};

class Desktop : public Device {
    double base;   // osnovna potrosnja bez graficke kartice
    bool gpu;      // ima li zasebnu graficku karticu
public:
    Desktop(const string& naziv, double base, bool gpu) : Device(naziv), base(base), gpu(gpu) {}

    // graficka kartica dodaje 75 W
    double power() const override { return gpu ? base + 75.0 : base; }

    void print(ostream& os) const override {
        os << "Desktop " << naziv << " (base " << base << " W, "
           << (gpu ? "s GPU" : "bez GPU") << "), " << power() << " W";
    }
};

int main() {
    vector<Device*> uredjaji;
    uredjaji.push_back(new Laptop("ThinkPad", "eco"));
    uredjaji.push_back(new Laptop("MacBook", "normal"));
    uredjaji.push_back(new Laptop("Legion", "performance"));
    uredjaji.push_back(new Desktop("Ured", 120.0, false));
    uredjaji.push_back(new Desktop("Gaming", 150.5, true));

    // pokusaj stvaranja laptopa s neispravnim modom - iznimka se hvata
    try {
        uredjaji.push_back(new Laptop("Krivi", "turbo"));
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // operator<< prima Device&, pa dereferenciramo pokazivac: *d
    double ukupno = 0.0;
    for (const Device* d : uredjaji) {
        cout << *d << endl;
        ukupno += d->power();
    }
    cout << "Ukupna potrosnja: " << ukupno << " W" << endl;

    // oslobadjanje memorije - virtualni destruktor brise cijeli objekt
    for (Device* d : uredjaji) delete d;
    uredjaji.clear();

    return 0;
}
```

**Ispis programa**

```text
Greska: Nepoznat mod rada: turbo
Laptop ThinkPad (mod: eco), 25 W
Laptop MacBook (mod: normal), 45 W
Laptop Legion (mod: performance), 65 W
Desktop Ured (base 120 W, bez GPU), 120 W
Desktop Gaming (base 150.5 W, s GPU), 225.5 W
Ukupna potrosnja: 480.5 W
```

**Na što paziti (česte greške na kolokviju)**

- `operator<<` koji piše `os << d.print()` gdje `print` vraća `void` - ne kompajlira se; ispravno je `d.print(os); return os;`.
- `print()` bez parametra `ostream&` koji piše izravno na `cout`: operator<< tada ne radi za datoteke/stringstream i ne može vratiti pravi tok.
- Pisanje `cout << d` gdje je `d` tipa `Device*` - ispisuje adresu, a ne uređaj; treba `cout << *d`.
- `power()` u Desktopu napisan kao `base + 75` bez provjere `gpu`, ili u Laptopu usporedba stringova s `==` nad C-stringovima; rješenje koristi `std::string` pa `==` radi ispravno.
- Nema virtualnog destruktora ili se zaboravi `delete`.

**Napomene uz tekst zadatka**

Zadatak ne kaže što s nepoznatim modom laptopa - odabrano je bacanje `std::invalid_argument` iz konstruktora i demonstracija u `main`. Zadatak kaže "npr. 25W, 45W, 65W" pa su te vrijednosti i upotrijebljene. Redoslijed "Definirajte operator<<" je izveden preko `print(ostream&)`, što je jedini način da operator<< bude polimorfan.

---

<a id="a09"></a>

### A09 · Measurement (unique_ptr, sort)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 9.) · **Težina:** ★★☆ srednje
 — Hijerarhija s čisto virtualnim metodama, friend operator<< preko print(), vektor `unique_ptr`-ova i `std::sort` s lambdom nad pametnim pokazivačima – više koncepata, ali svaki je standardan.

<blockquote markdown="1">

Definirajte klasu Measurement kao apstraktnu bazu s metodama convertToBaseUnit (vrijednost u osnovnoj jedinici) i print (ispis u stream).

- Definirajte friend std::ostream& operator<<(... ) koji zove print.
- Izvedite klasu Temperature sa članovima: double value i char unit ('C' ili 'F'). Napišite konstruktor Temperature(double v, char u). Funkcija convertToBaseUnit() vraća vrijednost u °C.
- Izvedite klasu Distance sa članovima: double value i std::string unit ("m" ili "km"). Napišite konstruktor Distance(double v, std::string u). Funkcija convertToBaseUnit() vraća duljinu u metrima.

U main funkciji napravite `std::vector<std::unique_ptr<Measurement>>`, dodajte više Temperature i Distance objekata, sortirajte silazno po convertToBaseUnit() (std::sort) i sve ispišite pomoću operator<<.

Napomena: Pretvorba iz °F u °C: C = (F − 32) · 5/9.

</blockquote>

**Ključni pojmovi:** apstraktna klasa (sučelje), friend operator<< preko virtualnog print(), unique_ptr i make_unique, std::sort s lambdom, polimorfizam, virtualni destruktor

**Ideja rješenja**

`Measurement` je čisto sučelje bez podataka: prema tekstu zadatka `value` i `unit` su članovi izvedenih klasa (u `Temperature` jedinica je `char`, u `Distance` je `string`, pa ih ni ne možemo dići u bazu). Baza ima virtualni destruktor, čisto virtualne `convertToBaseUnit()` i `print(ostream&)` te `friend ostream& operator<<` koji samo pozove `m.print(os)` – tako se jedan operator polimorfno ponaša za sve izvedene klase. `Temperature::convertToBaseUnit()` vraća vrijednost u C po formuli iz napomene `C = (F - 32) * 5 / 9` (s `double` konstantama), a `Distance::convertToBaseUnit()` vraća metre (`km * 1000`). `print()` uz izvornu vrijednost ispisuje i vrijednost u osnovnoj jedinici da se sortirani redoslijed lako provjeri. U `main`-u se `vector<unique_ptr<Measurement>>` puni s `make_unique`, ispiše, pa sortira sa `std::sort` i lambdom koja prima `const unique_ptr<Measurement>&` i uspoređuje s `>` (silazno). `std::sort` smije premještati `unique_ptr`-ove jer su move-abilni, a u petljama se koristi `const auto&` jer se `unique_ptr` ne smije kopirati. Konstruktori provjeravaju jedinicu i bacaju `invalid_argument`, što main na kraju demonstrira.

**Rješenje** — datoteka `02_Apstraktne_klase/A09_measurement_unique_ptr.cpp`

```cpp
// ============================================================
// Zadatak A09 - Measurement (unique_ptr, sort)   (Apstraktne klase i interface, zadatak 9)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa (sucelje), friend operator<< preko virtualnog print(), unique_ptr, std::sort s lambdom, polimorfizam
// ------------------------------------------------------------
// Measurement je apstraktna baza s convertToBaseUnit() i print(ostream&).
// Temperature (double value, char unit 'C'/'F') vraca vrijednost u C,
// Distance (double value, string unit "m"/"km") vraca duljinu u metrima.
// U main-u se vector<unique_ptr<Measurement>> sortira silazno po
// convertToBaseUnit() i ispise pomocu operator<<.
// ============================================================

#include <algorithm>
#include <iostream>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// Apstraktna baza bez podataka (cisto sucelje): svaka izvedena klasa ima
// svoj value i svoj tip jedinice (char odnosno string), pa ih ne dizemo u bazu.
class Measurement {
public:
    virtual ~Measurement() {}   // virtualni destruktor: unique_ptr<Measurement> brise izvedeni objekt

    virtual double convertToBaseUnit() const = 0;   // vrijednost u osnovnoj jedinici
    virtual void print(ostream& os) const = 0;      // ispis u stream

    // friend jer je lijevi operand ostream, a ne Measurement; poziva virtualni
    // print() pa se za svaki objekt ispisuje njegov stvarni (izvedeni) tip.
    friend ostream& operator<<(ostream& os, const Measurement& m) {
        m.print(os);
        return os;
    }
};

// Temperatura: osnovna jedinica je Celzijev stupanj.
class Temperature : public Measurement {
    double value;
    char unit;   // 'C' ili 'F'
public:
    Temperature(double v, char u) : value(v), unit(u) {
        if (unit != 'C' && unit != 'F')
            throw invalid_argument("jedinica temperature mora biti 'C' ili 'F'");
    }

    double convertToBaseUnit() const override {
        // Napomena iz zadatka: C = (F - 32) * 5 / 9
        return unit == 'C' ? value : (value - 32.0) * 5.0 / 9.0;
    }

    void print(ostream& os) const override {
        os << "Temperatura: " << value << " " << unit
           << " (= " << convertToBaseUnit() << " C)";
    }
};

// Udaljenost: osnovna jedinica je metar.
class Distance : public Measurement {
    double value;
    string unit;   // "m" ili "km"
public:
    // string se prima po vrijednosti (kako pise u zadatku) i premjesta u clan
    Distance(double v, string u) : value(v), unit(std::move(u)) {
        if (unit != "m" && unit != "km")
            throw invalid_argument("jedinica udaljenosti mora biti \"m\" ili \"km\"");
    }

    double convertToBaseUnit() const override {
        return unit == "km" ? value * 1000.0 : value;
    }

    void print(ostream& os) const override {
        os << "Udaljenost: " << value << " " << unit
           << " (= " << convertToBaseUnit() << " m)";
    }
};

int main() {
    cout << fixed << setprecision(2);

    // unique_ptr: vektor je vlasnik objekata, nema rucnog delete.
    vector<unique_ptr<Measurement>> mjerenja;
    mjerenja.push_back(make_unique<Temperature>(25.0, 'C'));
    mjerenja.push_back(make_unique<Distance>(2.5, "km"));
    mjerenja.push_back(make_unique<Temperature>(98.6, 'F'));
    mjerenja.push_back(make_unique<Distance>(120.0, "m"));
    mjerenja.push_back(make_unique<Temperature>(-40.0, 'F'));
    mjerenja.push_back(make_unique<Distance>(0.03, "km"));
    mjerenja.push_back(make_unique<Temperature>(212.0, 'F'));

    cout << "Mjerenja u izvornom redoslijedu:" << endl;
    for (const auto& m : mjerenja)   // const auto&: unique_ptr se ne smije kopirati
        cout << "  " << *m << endl;

    // Silazno po vrijednosti u osnovnoj jedinici. Lambda prima REFERENCE na
    // unique_ptr (kopiranje nije dozvoljeno); std::sort premjesta elemente
    // move-om, sto unique_ptr podrzava.
    sort(mjerenja.begin(), mjerenja.end(),
         [](const unique_ptr<Measurement>& a, const unique_ptr<Measurement>& b) {
             return a->convertToBaseUnit() > b->convertToBaseUnit();   // '>' za silazno
         });

    cout << "\nSortirano silazno po convertToBaseUnit():" << endl;
    for (const auto& m : mjerenja)
        cout << "  " << *m << endl;

    // Neispravna jedinica - konstruktor baca iznimku, objekt se ne stvara.
    try {
        mjerenja.push_back(make_unique<Temperature>(300.0, 'K'));
    } catch (const invalid_argument& e) {
        cout << "\nGreska: " << e.what() << endl;
    }

    return 0;   // unique_ptr-ovi automatski oslobadjaju memoriju
}
```

**Ispis programa**

```text
Mjerenja u izvornom redoslijedu:
  Temperatura: 25.00 C (= 25.00 C)
  Udaljenost: 2.50 km (= 2500.00 m)
  Temperatura: 98.60 F (= 37.00 C)
  Udaljenost: 120.00 m (= 120.00 m)
  Temperatura: -40.00 F (= -40.00 C)
  Udaljenost: 0.03 km (= 30.00 m)
  Temperatura: 212.00 F (= 100.00 C)

Sortirano silazno po convertToBaseUnit():
  Udaljenost: 2.50 km (= 2500.00 m)
  Udaljenost: 120.00 m (= 120.00 m)
  Temperatura: 212.00 F (= 100.00 C)
  Temperatura: 98.60 F (= 37.00 C)
  Udaljenost: 0.03 km (= 30.00 m)
  Temperatura: 25.00 C (= 25.00 C)
  Temperatura: -40.00 F (= -40.00 C)

Greska: jedinica temperature mora biti 'C' ili 'F'
```

**Na što paziti (česte greške na kolokviju)**

- Lambda za sort koja prima `unique_ptr<Measurement>` po vrijednosti – ne prevodi se jer bi kopirala; mora primati `const unique_ptr<Measurement>&`.
- `for (auto m : mjerenja)` kopira `unique_ptr` – koristi se `for (const auto& m : mjerenja)`.
- Zaboravljen `>` (napisano `<`) daje uzlazni umjesto silaznog redoslijeda.
- Formula `(F - 32) * 5 / 9` s cjelobrojnim konstantama daje krivi rezultat za `int`; ovdje su `5.0 / 9.0`.
- Nedostatak virtualnog destruktora u bazi – `unique_ptr<Measurement>` bi pozvao krivi destruktor.

**Napomene uz tekst zadatka**

Zadatak daje potpis `Distance(double v, std::string u)` (string po vrijednosti) – zadržan je doslovno, uz `std::move` u inicijalizaciju člana. Sortiranje miješa temperature (C) i udaljenosti (m) po čistom broju, kako zadatak traži. Provjera jedinice s `invalid_argument` je dodana kao dobra praksa (nije tražena). Nema zadanog main-a, pa je napisan po opisu (vector<unique_ptr>, sort silazno, ispis operator<<).

---

<a id="a10"></a>

### A10 · Vehicle / Car / Bicycle / Truck (getMaxSpeed)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 10.) · **Težina:** ★★☆ srednje
 — Apstraktna baza i tri izvedene klase s vlastitom implementacijom dviju virtualnih metoda, polimorfno korištenje kroz kolekciju pametnih pokazivača. Konceptualno jednako A02, ali s tri izvedene klase i `unique_ptr`.

<blockquote markdown="1">

Kreirajte hijerarhiju klasa za različite vrste vozila. Počnite s apstraktnom osnovnom klasom Vehicle koja ima funkcije double getMaxSpeed() i void printInfo(). Izvedite klase Car, Bicycle i Truck iz klase Vehicle. Implementirajte odgovarajuće funkcije u izvedenim klasama. Upotrijebite polimorfizam kako biste stvorili listu različitih vozila i ispisali informacije o svakom vozilu te njegovu maksimalnu brzinu.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualne metode, polimorfizam, std::unique_ptr + make_unique, vector pametnih pokazivača, override

**Ideja rješenja**

`Vehicle` je apstraktna bazna klasa: čuva marku vozila i deklarira čisto virtualne metode `getMaxSpeed()` i `printInfo()` te ima virtualni destruktor. Tri izvedene klase implementiraju brzinu svaka po svojoj logici: `Car` iz snage motora (`120 + 0.6 * kW`), `Bicycle` iz broja brzina (`20 + 1.5 * gears`), a `Truck` iz tereta (`110 - 2 * tone`, ali ne manje od 60 km/h). Svaka `printInfo()` ispisuje svoje podatke i poziva vlastiti `getMaxSpeed()`. U `main`-u se lista vozila gradi kao `vector<unique_ptr<Vehicle>>` s `make_unique<Car>(...)` itd. - pametni pokazivač sam poziva `delete` kad vektor izađe iz dosega, pa nema ručnog brisanja ni curenja memorije. Petlja `for (const auto& v : vozila) v->printInfo();` pokazuje polimorfizam: isti poziv, različito ponašanje ovisno o stvarnom tipu objekta. Kao dodatak, druga petlja pronalazi najbrže vozilo uspoređujući `getMaxSpeed()` preko baznog pokazivača.

**Rješenje** — datoteka `02_Apstraktne_klase/A10_vehicle_maxspeed.cpp`

```cpp
// ============================================================
// Zadatak A10 - Vehicle / Car / Bicycle / Truck (getMaxSpeed)   (Apstraktne klase i interface, zadatak 10)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, polimorfizam, unique_ptr, vector, override
// ------------------------------------------------------------
// Apstraktna bazna klasa Vehicle deklarira getMaxSpeed() i printInfo().
// Izvedene klase Car, Bicycle i Truck ih implementiraju svaka na svoj nacin.
// U main-u se polimorfno stvori lista razlicitih vozila i za svako se
// ispisu informacije i maksimalna brzina.
// ============================================================

#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>

using namespace std;

// Apstraktna bazna klasa - cuva ono sto je zajednicko svim vozilima (marku),
// a ono sto se razlikuje (brzina, ispis) ostavlja izvedenim klasama.
class Vehicle {
    string brand;
public:
    explicit Vehicle(const string& b) : brand(b) {}
    virtual ~Vehicle() {}   // virtualni destruktor: brisanje preko Vehicle*

    virtual double getMaxSpeed() const = 0;   // km/h
    virtual void printInfo() const = 0;

    const string& getBrand() const { return brand; }
};

// Automobil: maksimalna brzina ovisi o snazi motora.
class Car : public Vehicle {
    int powerKW;
public:
    Car(const string& b, int kw) : Vehicle(b), powerKW(kw) {}

    double getMaxSpeed() const override {
        return 120.0 + 0.6 * powerKW;   // npr. 100 kW -> 180 km/h
    }
    void printInfo() const override {
        cout << "Automobil " << getBrand() << " (" << powerKW << " kW)"
             << " - max. brzina: " << getMaxSpeed() << " km/h" << endl;
    }
};

// Bicikl: brzina ovisi o broju brzina (prijenosa).
class Bicycle : public Vehicle {
    int gears;
public:
    Bicycle(const string& b, int g) : Vehicle(b), gears(g) {}

    double getMaxSpeed() const override {
        return 20.0 + 1.5 * gears;   // npr. 21 brzina -> 51.5 km/h
    }
    void printInfo() const override {
        cout << "Bicikl " << getBrand() << " (" << gears << " brzina)"
             << " - max. brzina: " << getMaxSpeed() << " km/h" << endl;
    }
};

// Kamion: sto je vise tereta, to je manja maksimalna brzina.
class Truck : public Vehicle {
    double loadTons;
public:
    Truck(const string& b, double load) : Vehicle(b), loadTons(load) {}

    double getMaxSpeed() const override {
        double v = 110.0 - 2.0 * loadTons;
        return v < 60.0 ? 60.0 : v;   // ni pun kamion ne ide sporije od 60 km/h
    }
    void printInfo() const override {
        cout << "Kamion " << getBrand() << " (" << loadTons << " t tereta)"
             << " - max. brzina: " << getMaxSpeed() << " km/h" << endl;
    }
};

int main() {
    cout << fixed << setprecision(1);

    // Lista vozila: pametni pokazivaci na baznu klasu - unique_ptr sam
    // poziva delete, pa nema curenja memorije ni rucnog brisanja.
    vector<unique_ptr<Vehicle>> vozila;
    vozila.push_back(make_unique<Car>("Audi", 150));
    vozila.push_back(make_unique<Bicycle>("Trek", 21));
    vozila.push_back(make_unique<Truck>("Scania", 18.0));
    vozila.push_back(make_unique<Car>("Fiat", 55));
    vozila.push_back(make_unique<Truck>("MAN", 30.0));

    // Polimorfizam: isti poziv, razlicito ponasanje ovisno o stvarnom tipu.
    cout << "Popis vozila:" << endl;
    for (const auto& v : vozila)
        v->printInfo();

    // Dodatno: najbrze vozilo u listi (isto preko virtualne getMaxSpeed).
    const Vehicle* najbrze = vozila.front().get();
    for (const auto& v : vozila)
        if (v->getMaxSpeed() > najbrze->getMaxSpeed())
            najbrze = v.get();
    cout << "Najbrze vozilo: " << najbrze->getBrand()
         << " (" << najbrze->getMaxSpeed() << " km/h)" << endl;

    return 0;   // unique_ptr-ovi automatski brisu vozila
}
```

**Ispis programa**

```text
Popis vozila:
Automobil Audi (150 kW) - max. brzina: 210.0 km/h
Bicikl Trek (21 brzina) - max. brzina: 51.5 km/h
Kamion Scania (18.0 t tereta) - max. brzina: 74.0 km/h
Automobil Fiat (55 kW) - max. brzina: 153.0 km/h
Kamion MAN (30.0 t tereta) - max. brzina: 60.0 km/h
Najbrze vozilo: Audi (210.0 km/h)
```

**Na što paziti (česte greške na kolokviju)**

- Kopirati `unique_ptr` (npr. `for (auto v : vozila)`) - ne kompajlira se jer je `unique_ptr` samo premjestiv; rješenje iterira s `const auto&`.
- Zaboraviti virtualni destruktor - i s `unique_ptr<Vehicle>` brisanje ide preko baznog pokazivača pa je virtualni destruktor nužan.
- Zaboraviti implementirati JEDNU od čisto virtualnih metoda u nekoj izvedenoj klasi - ta klasa ostaje apstraktna i `make_unique<Truck>` javlja grešku.
- Bez `<memory>` nema `unique_ptr`/`make_unique`; bez `<iomanip>` nema `setprecision`.
- Pisati `Vehicle v = Car(...)` (slicing) umjesto pokazivača - gubi se polimorfizam, a ovdje se ne može ni kompajlirati jer je `Vehicle` apstraktna.

**Napomene uz tekst zadatka**

Zadatak kaže 'lista različitih vozila' - interpretirano kao `std::vector` pametnih pokazivača (ne `std::list`); isto bi radilo i s `vector<Vehicle*>` uz ručni `delete`. Formule za maksimalne brzine su proizvoljne jer ih zadatak ne propisuje. Ispis najbržeg vozila je dodatak koji zadatak ne traži. Metode su `const` iako zadatak to ne navodi.

---

<a id="a11"></a>

### A11 · ElectronicDevice / Laptop / Smartphone / Tablet  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 11.) · **Težina:** ★★☆ srednje
 — Tri izvedene klase s privatnim atributom koji baza ne smije dirati, stanje uključen/isključen u bazi i granice 0-100 traže promišljenu podjelu odgovornosti između bazne i izvedenih klasa, ali nema složenih operatora ni parsiranja.

<blockquote markdown="1">

Kreirajte hijerarhiju klasa za elektroničke uređaje. Apstraktna klasa ElectronicDevice treba imati funkcije za uključivanje, isključivanje, pojačavanje i stišavanje zvuka. Izvedite klase Laptop, Smartphone i Tablet koje imaju privatni atribut int volume, čija je defaultna vrijednost različita za različite uređaje, a pojačavanjem i stišavanjem se mijenja za 10db. Simulirajte rad uređaja na način da u vektor pointera na baznu klasu ubacite različite uređaje, sve ih pojačate i ispišite trenutnu razinu zvuka za svaki uređaj.

</blockquote>

**Ključni pojmovi:** apstraktna klasa, čisto virtualne metode, stanje objekta (uključen/isključen), privatni atribut u izvedenoj klasi, polimorfizam, vektor pokazivača

**Ideja rješenja**

Bazna klasa `ElectronicDevice` čuva stanje `bool ukljucen` jer je zajedničko svim uređajima, pa su `turnOn()`/`turnOff()`/`isOn()` obične (nevirtualne) metode. Zadatak izričito traži da je `int volume` PRIVATNI atribut izvedenih klasa - baza mu zato ne može pristupiti i metode `volumeUp()`, `volumeDown()` i `getVolume()` moraju biti čisto virtualne; upravo one čine klasu apstraktnom. Svaka od klasa `Laptop`, `Smartphone` i `Tablet` ima vlastiti `volume` s drugačijom početnom vrijednošću (50, 30, 40) i mijenja ga za 10 dB samo ako je uređaj uključen (`isOn()`) i ako se ostaje u granicama 0-100. Dodana je i virtualna `name()` te nevirtualna `print()` u bazi koja preko virtualnih metoda ispisuje naziv, stanje i glasnoću (uzorak "template method"). U `main` se u `vector<ElectronicDevice*>` ubace tri uređaja, ispiše početno stanje, svi se uključe i pojačaju te ispiše trenutna glasnoća; zatim se smartphone isključi i svi stišaju kako bi se vidjelo da isključeni uređaj ne reagira. Na kraju `delete` svakog objekta.

**Rješenje** — datoteka `02_Apstraktne_klase/A11_electronic_device.cpp`

```cpp
// ============================================================
// Zadatak A11 - ElectronicDevice / Laptop / Smartphone / Tablet   (Apstraktne klase i interface, zadatak 11)
// Tezina: ** (srednje)
// Pojmovi: apstraktna klasa, cisto virtualne metode, stanje objekta, privatni atribut u izvedenoj klasi, polimorfizam, vektor pokazivaca
// ------------------------------------------------------------
// Apstraktna klasa ElectronicDevice pamti je li uredjaj ukljucen i deklarira
// metode za ukljucivanje, iskljucivanje te pojacavanje i stisavanje zvuka.
// Laptop, Smartphone i Tablet imaju privatni int volume s razlicitom pocetnom
// vrijednoscu koji se mijenja za 10 dB (u granicama 0-100). U main-u se svi
// uredjaji iz vektora pokazivaca ukljuce, pojacaju i ispise im se glasnoca.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class ElectronicDevice {
    bool ukljucen;   // stanje uredjaja - zajednicko svim uredjajima, pa je u bazi
public:
    ElectronicDevice() : ukljucen(false) {}
    virtual ~ElectronicDevice() {}            // brisanje preko pokazivaca na bazu

    // ukljucivanje/iskljucivanje je isto za sve uredjaje - obicne metode
    void turnOn()  { ukljucen = true; }
    void turnOff() { ukljucen = false; }
    bool isOn() const { return ukljucen; }

    // volume je PRIVATNI atribut izvedenih klasa, pa baza ne moze mijenjati
    // glasnocu - te metode su cisto virtualne i klasa je time apstraktna
    virtual void volumeUp() = 0;
    virtual void volumeDown() = 0;
    virtual int getVolume() const = 0;
    virtual string name() const = 0;

    // ispis je isti za sve: koristi virtualne metode pa ispisuje pravi tip
    void print() const {
        cout << name() << " (" << (isOn() ? "ukljucen" : "iskljucen")
             << "): " << getVolume() << " dB" << endl;
    }
};

// Svaki uredjaj ima vlastiti privatni volume s razlicitom pocetnom vrijednoscu.
// Glasnoca se mijenja samo dok je uredjaj ukljucen i ostaje u granicama 0-100.
class Laptop : public ElectronicDevice {
    int volume;
public:
    Laptop() : volume(50) {}
    void volumeUp() override   { if (isOn() && volume < 100) volume += 10; }
    void volumeDown() override { if (isOn() && volume > 0)   volume -= 10; }
    int getVolume() const override { return volume; }
    string name() const override { return "Laptop"; }
};

class Smartphone : public ElectronicDevice {
    int volume;
public:
    Smartphone() : volume(30) {}
    void volumeUp() override   { if (isOn() && volume < 100) volume += 10; }
    void volumeDown() override { if (isOn() && volume > 0)   volume -= 10; }
    int getVolume() const override { return volume; }
    string name() const override { return "Smartphone"; }
};

class Tablet : public ElectronicDevice {
    int volume;
public:
    Tablet() : volume(40) {}
    void volumeUp() override   { if (isOn() && volume < 100) volume += 10; }
    void volumeDown() override { if (isOn() && volume > 0)   volume -= 10; }
    int getVolume() const override { return volume; }
    string name() const override { return "Tablet"; }
};

int main() {
    vector<ElectronicDevice*> uredjaji;
    uredjaji.push_back(new Laptop());
    uredjaji.push_back(new Smartphone());
    uredjaji.push_back(new Tablet());

    cout << "Pocetno stanje:" << endl;
    for (const ElectronicDevice* d : uredjaji) d->print();

    // ukljucimo sve uredjaje i svakome pojacamo zvuk (+10 dB)
    for (ElectronicDevice* d : uredjaji) {
        d->turnOn();
        d->volumeUp();
    }
    cout << "\nNakon ukljucivanja i pojacavanja:" << endl;
    for (const ElectronicDevice* d : uredjaji) d->print();

    // iskljucen uredjaj ne reagira na tipke za zvuk
    uredjaji[1]->turnOff();
    for (ElectronicDevice* d : uredjaji) d->volumeDown();
    cout << "\nNakon iskljucivanja smartphona i stisavanja svih:" << endl;
    for (const ElectronicDevice* d : uredjaji) d->print();

    // oslobadjanje memorije (virtualni destruktor u bazi)
    for (ElectronicDevice* d : uredjaji) delete d;
    uredjaji.clear();

    return 0;
}
```

**Ispis programa**

```text
Pocetno stanje:
Laptop (iskljucen): 50 dB
Smartphone (iskljucen): 30 dB
Tablet (iskljucen): 40 dB

Nakon ukljucivanja i pojacavanja:
Laptop (ukljucen): 60 dB
Smartphone (ukljucen): 40 dB
Tablet (ukljucen): 50 dB

Nakon iskljucivanja smartphona i stisavanja svih:
Laptop (ukljucen): 50 dB
Smartphone (iskljucen): 40 dB
Tablet (ukljucen): 40 dB
```

**Na što paziti (česte greške na kolokviju)**

- Stavljanje `volume` kao `protected` u baznu klasu - suprotno zadatku koji traži privatni atribut u izvedenim klasama; rješenje ga drži u svakoj izvedenoj klasi.
- Klasa koja nije apstraktna jer su sve metode implementirane u bazi; barem jedna metoda mora biti `= 0`.
- Ista početna glasnoća za sve uređaje ili promjena za 1 umjesto 10 dB; rješenje ima 50/30/40 i korak 10.
- Pojačavanje bez granica (glasnoća iznad 100 ili ispod 0) i mijenjanje glasnoće isključenog uređaja; rješenje provjerava `isOn()` i granice.
- Zaboravljen virtualni destruktor i `delete` objekata iz vektora.

**Napomene uz tekst zadatka**

Zadatak ne navodi konkretne defaultne glasnoće (odabrano 50/30/40) ni granice (uzeto 0-100 prema uputi voditelja). Odlučeno je da pojačavanje/stišavanje radi samo dok je uređaj uključen, što je iskorišteno u simulaciji; dodatni korak s isključivanjem smartphona i stišavanjem je demonstracija izvan minimalnog zahtjeva.

---

<a id="a12"></a>

### A12 · Vehicle / Car / Bike (interface)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 12.) · **Težina:** ★★☆ srednje
 — Nasljedjivanje s virtualnim funkcijama (interface Vehicle + Car/Bike, isti oblik kao Animal/Dog/Cat iz rubrike) i polimorfni niz pokazivaca s new/delete - prema rubrici ** srednje, iako nema rubnih slucajeva.

<blockquote markdown="1">

Kreirajte hijerarhiju klasa za različite tipove vozila. Počnite s baznom klasom - interfaceom Vehicle, koja ima funkcije getMaxSpeed() i printInfo(). Izvedite dvije klase: Car i Bike. Implementirajte ove klase tako da imaju različite maksimalne brzine. U main() funkciji, stvorite niz pokazivača na Vehicle koji sadrži nekoliko automobila i bicikala i ispišite njihove informacije koristeći petlju.

</blockquote>

**Ključni pojmovi:** interface (cisto apstraktna klasa), cisto virtualne metode, polimorfizam, niz pokazivaca na baznu klasu, virtualni destruktor, new/delete

**Ideja rješenja**

`Vehicle` je napisan kao pravi *interface*: nema clanova-podataka, samo cisto virtualne metode `getMaxSpeed()` i `printInfo()` i virtualni destruktor. To je razlika prema 'obicnoj' apstraktnoj klasi koja moze imati i podatke i implementirane metode. `Car` cuva marku i maksimalnu brzinu zadanu u konstruktoru, a `Bike` cuva marku i vrstu (cestovni/brdski) i vraca 45 odnosno 30 km/h - time klase imaju razlicite maksimalne brzine. Obje implementiraju obje metode s `override`. U `main`-u se stvara C-niz `Vehicle* vozila[] = { new Car(...), new Bike(...), ... }` - u niz pokazivaca na interface stanu objekti bilo koje klase koja ga implementira. Broj elemenata racuna se s `sizeof(vozila)/sizeof(vozila[0])`, u petlji se poziva `printInfo()` (virtualni poziv bira verziju stvarne klase), a na kraju se svaki objekt obrise s `delete`.

**Rješenje** — datoteka `02_Apstraktne_klase/A12_vehicle_car_bike.cpp`

```cpp
// ============================================================
// Zadatak A12 - Vehicle / Car / Bike (interface)   (Apstraktne klase i interface, zadatak 12)
// Tezina: ** (srednje)
// Pojmovi: interface (cisto apstraktna klasa), cisto virtualne metode, polimorfizam, niz pokazivaca, virtualni destruktor
// ------------------------------------------------------------
// Bazna klasa Vehicle je interface: nema podataka, samo cisto virtualne
// metode getMaxSpeed() i printInfo(). Klase Car i Bike ih implementiraju s
// razlicitim maksimalnim brzinama. U main-u se stvori niz pokazivaca na
// Vehicle s nekoliko automobila i bicikala te se u petlji ispisu podaci.
// ============================================================

#include <iostream>
#include <string>

using namespace std;

// Interface: klasa BEZ clanova-podataka koja ima SAMO cisto virtualne metode.
// Sluzi kao "ugovor" - svaka klasa koja ga implementira mora imati ove metode.
class Vehicle {
public:
    virtual ~Vehicle() {}   // virtualni destruktor - brisanje preko Vehicle*
    virtual double getMaxSpeed() const = 0;   // km/h
    virtual void printInfo() const = 0;
};

// Automobil: maksimalna brzina zadaje se pri stvaranju.
class Car : public Vehicle {
    string brand;
    double maxSpeed;
public:
    Car(const string& b, double speed) : brand(b), maxSpeed(speed) {}

    double getMaxSpeed() const override { return maxSpeed; }
    void printInfo() const override {
        cout << "Automobil " << brand << ", max. brzina " << getMaxSpeed() << " km/h" << endl;
    }
};

// Bicikl: brzina ovisi o vrsti (cestovni je brzi od brdskog).
class Bike : public Vehicle {
    string brand;
    bool roadBike;   // true = cestovni, false = brdski
public:
    Bike(const string& b, bool road) : brand(b), roadBike(road) {}

    double getMaxSpeed() const override { return roadBike ? 45.0 : 30.0; }
    void printInfo() const override {
        cout << (roadBike ? "Cestovni" : "Brdski") << " bicikl " << brand
             << ", max. brzina " << getMaxSpeed() << " km/h" << endl;
    }
};

int main() {
    // Niz pokazivaca na interface Vehicle - u njega stanu i Car i Bike objekti.
    Vehicle* vozila[] = {
        new Car("Golf", 210.0),
        new Bike("Trek", true),
        new Car("Ferrari", 320.0),
        new Bike("Scott", false),
        new Car("Fiat 500", 160.0)
    };
    const int n = sizeof(vozila) / sizeof(vozila[0]);   // broj elemenata niza

    // Polimorfizam: poziv printInfo() preko Vehicle* razrjesava se u vrijeme
    // izvodjenja, pa se za svaki element poziva verzija njegove stvarne klase.
    for (int i = 0; i < n; ++i)
        vozila[i]->printInfo();

    // Sve sto je stvoreno s new treba obrisati (virtualni destruktor osigurava
    // da se pozove destruktor izvedene klase).
    for (int i = 0; i < n; ++i)
        delete vozila[i];

    return 0;
}
```

**Ispis programa**

```text
Automobil Golf, max. brzina 210 km/h
Cestovni bicikl Trek, max. brzina 45 km/h
Automobil Ferrari, max. brzina 320 km/h
Brdski bicikl Scott, max. brzina 30 km/h
Automobil Fiat 500, max. brzina 160 km/h
```

**Na što paziti (česte greške na kolokviju)**

- Pokusati napraviti niz OBJEKATA `Vehicle vozila[5]` - ne moze, jer je klasa apstraktna; zato niz POKAZIVACA `Vehicle*`.
- Zaboraviti virtualni destruktor u interfaceu pa `delete vozila[i]` preko `Vehicle*` ne poziva destruktor izvedene klase.
- Zaboraviti `delete` za svaki `new` (curenje memorije) - rjesenje ima drugu petlju s `delete`.
- Krivo napisati potpis u izvedenoj klasi (npr. `int getMaxSpeed()` ili bez `const`) pa se metoda ne nadjacava - `override` to odmah otkrije.
- Rucno upisati broj elemenata niza (npr. 5) pa zaboraviti azurirati - `sizeof` izraz uvijek daje tocan broj.

**Napomene uz tekst zadatka**

Zadatak ne navodi povratne tipove metoda; uzeto je `double getMaxSpeed() const` i `void printInfo() const` kao u srodnom zadatku A10. 'Niz pokazivaca' interpretiran je doslovno kao C-niz `Vehicle*[]` (moglo bi biti i `vector<Vehicle*>`). Konkretne brzine i nacin na koji se razlikuju (Car iz konstruktora, Bike prema vrsti) su proizvoljan izbor. Nakon recenzije tezina je podignuta s * na ** jer rubrika nasljedjivanje s virtualnim funkcijama svrstava u srednje; kod je nepromijenjen.

---

<a id="a13"></a>

### A13 · Pet / Dog / Cat (interface)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 13.) · **Težina:** ★★☆ srednje
 — Tri klase, sučelje s dvije čisto virtualne funkcije, polimorfizam kroz niz pokazivača i ručno upravljanje memorijom (new/delete) uz virtualni destruktor. Tipičan primjer nasljeđivanja s virtualnim funkcijama.

<blockquote markdown="1">

Kreirajte hijerarhiju klasa za kućne ljubimce. Počnite s baznom klasom - interfaceom Pet, koja ima funkcije makeSound() i printInfo(). Izvedite dvije klase: Dog i Cat. U glavnom programu stvorite niz pokazivača na Pet koji sadrži nekoliko pasa i mačaka i pozovite njihove funkcije.

</blockquote>

**Ključni pojmovi:** interface (sučelje), čisto virtualne funkcije, polimorfizam, niz pokazivača na baznu klasu, virtualni destruktor, new/delete

**Ideja rješenja**

U C++-u se **interface** modelira klasom koja nema podatkovnih članova i u kojoj su sve funkcije čisto virtualne – ona je samo "ugovor" koji izvedene klase moraju ispuniti. Tako je `Pet` definiran s `virtual void makeSound() const = 0` i `virtual void printInfo() const = 0` te virtualnim destruktorom. Za razliku od zadatka A01, svi podaci (`ime`, `pasmina`, `zivoti`) žive u izvedenim klasama `Dog` i `Cat`, koje obje funkcije nadjačavaju uz `override`. U `main`-u se stvara obični niz `Pet* ljubimci[]` inicijaliziran objektima `new Dog(...)` i `new Cat(...)`; range-for petlja preko `const Pet*` poziva `printInfo()` i `makeSound()`, a zbog virtualnosti izvršava se verzija stvarnog tipa. Na kraju se svaki element briše s `delete` – to je sigurno samo zato što `Pet` ima virtualni destruktor.

**Rješenje** — datoteka `02_Apstraktne_klase/A13_pet_interface.cpp`

```cpp
// ============================================================
// Zadatak A13 - Pet / Dog / Cat (interface)   (Apstraktne klase i interface, zadatak 13)
// Tezina: ** (srednje)
// Pojmovi: interface (sucelje), cisto virtualne funkcije, polimorfizam, niz pokazivaca na baznu klasu, virtualni destruktor
// ------------------------------------------------------------
// Interface Pet sadrzi samo cisto virtualne funkcije makeSound() i printInfo()
// i nema podatkovnih clanova. Klase Dog i Cat implementiraju sucelje i imaju
// vlastite podatke. U main-u niz pokazivaca na Pet sadrzi pse i macke te se
// polimorfno pozivaju njihove funkcije.
// ============================================================
#include <iostream>
#include <string>
using namespace std;

// Interface u C++-u: klasa BEZ podatkovnih clanova u kojoj su sve funkcije
// cisto virtualne. Sluzi samo kao "ugovor" koji izvedene klase moraju ispuniti.
class Pet {
public:
    virtual ~Pet() {}                     // virtualni destruktor: brisanje preko Pet* je sigurno
    virtual void makeSound() const = 0;
    virtual void printInfo() const = 0;
};

class Dog : public Pet {
    string ime;                           // podaci zive u izvedenim klasama, ne u sucelju
    string pasmina;
public:
    Dog(const string& ime, const string& pasmina) : ime(ime), pasmina(pasmina) {}

    void makeSound() const override { cout << "Vau! Vau!" << endl; }
    void printInfo() const override {
        cout << "Pas " << ime << " (pasmina: " << pasmina << ")" << endl;
    }
};

class Cat : public Pet {
    string ime;
    int zivoti;
public:
    Cat(const string& ime, int zivoti) : ime(ime), zivoti(zivoti) {}

    void makeSound() const override { cout << "Mijau!" << endl; }
    void printInfo() const override {
        cout << "Macka " << ime << " (preostalo zivota: " << zivoti << ")" << endl;
    }
};

int main() {
    // niz pokazivaca na sucelje Pet - stvarni objekti su Dog i Cat
    Pet* ljubimci[] = {
        new Dog("Rex", "labrador"),
        new Cat("Tom", 9),
        new Dog("Bela", "pudl"),
        new Cat("Cica", 7)
    };

    // polimorfni poziv: kroz Pet* se za svaki element poziva
    // funkcija STVARNOG tipa (Dog::printInfo, Cat::makeSound, ...)
    for (const Pet* p : ljubimci) {
        p->printInfo();
        p->makeSound();
        cout << "---" << endl;
    }

    // sve sto je stvoreno s new mora se obrisati (virtualni destruktor!)
    for (Pet* p : ljubimci) delete p;

    return 0;
}
```

**Ispis programa**

```text
Pas Rex (pasmina: labrador)
Vau! Vau!
---
Macka Tom (preostalo zivota: 9)
Mijau!
---
Pas Bela (pasmina: pudl)
Vau! Vau!
---
Macka Cica (preostalo zivota: 7)
Mijau!
---
```

**Na što paziti (česte greške na kolokviju)**

- Staviti podatkovne članove u sučelje – onda to više nije čisti interface; rješenje drži podatke u `Dog`/`Cat`.
- Zaboraviti `virtual ~Pet()` – `delete p` preko `Pet*` bez virtualnog destruktora je nedefinirano ponašanje.
- Ne obrisati objekte stvorene s `new`; rješenje ima petlju `delete` (provjereno AddressSanitizerom).
- Deklarirati funkcije bez `= 0` (obične virtualne s praznim tijelom) – klasa tada nije apstraktna i može se greškom instancirati.
- Promijeniti potpis pri nadjačavanju (npr. izostaviti `const`) – bez `override` kompajler ne bi javio grešku, a polimorfizam ne bi radio.

**Napomene uz tekst zadatka**

Zadatak ne propisuje podatke ni format ispisa; odabrani su `ime` + `pasmina` za psa i `ime` + broj života za mačku. "Niz pokazivača" realiziran je kao obično C polje `Pet* ljubimci[]` (moglo bi biti i `vector<Pet*>`). `main` nije zadan.

---

<a id="a14"></a>

### A14 · Vehicle / Car / Bike (displayInfo, operator<<)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Apstraktne klase i interface, 14.) · **Težina:** ★★☆ srednje
 — Interface s čisto virtualnom metodom, dvije izvedene klase s različitim članovima i po jedan `friend operator<<` za svaku; polimorfizam kroz vektor pokazivača — tipičan Animal/Dog/Cat obrazac proširen operatorom.

<blockquote markdown="1">

Implementirajte jednostavnu simulaciju vozila koristeći koncepte nasljeđivanja, preopterećenja operatora i interfacea.

- Interface Vehicle - Apstraktna klasa s čistom virtualnom metodom displayInfo(), koja ispisuje informacije o vozilu.
- Klasa Car - Nasljeđuje Vehicle i treba sadržavati podatkovne članove kao što su brand, model i year.
- Klasa Bike - Nasljeđuje Vehicle, sadrži podatkovne članove poput type i gearCount.
- Preopterećenje operatora << - Implementirajte preopterećenje operatora << za ispis objekata Car i Bike.

Funkcija main:

- Stvorite nekoliko objekata Car i Bike pomoću konstruktora s argumentima.
- Demonstrirajte polimorfizam spremanjem objekata u vektor pokazivača na Vehicle.
- Iterirajte kroz vektor i pozovite displayInfo() za svaki objekt.
- Ispišite informacije o svakom vozilu koristeći preopterećeni operator <<.

</blockquote>

**Ključni pojmovi:** interface (čisto apstraktna klasa), čisto virtualna metoda, polimorfizam, vector pokazivača na baznu klasu, friend operator<<, override

**Ideja rješenja**

`Vehicle` je *interface*: klasa bez podatkovnih članova, samo s virtualnim destruktorom i čisto virtualnom `displayInfo() const = 0`. `Car` čuva `brand`, `model`, `year`, a `Bike` čuva `type` i `gearCount`; obje implementiraju `displayInfo()` (označeno s `override` da kompajler provjeri potpis) s detaljnim višerednim ispisom. Za svaku klasu posebno je preopterećen `operator<<` kao `friend` funkcija — lijevi operand je `ostream`, pa operator ne može biti članica, a `friend` mu daje pristup privatnim članovima; vraća `ostream&` radi ulančavanja i daje kratki jednoredni ispis. U `main`-u se objekti stvaraju konstruktorima s argumentima kao lokalne varijable, a u `vector<Vehicle*>` se spremaju njihove adrese (upcasting) — zato nije potreban `new`/`delete`, objekti se sami unište na kraju `main`-a. Petlja kroz vektor poziva `v->displayInfo()`, a kasno vezivanje bira verziju stvarne klase (Car ili Bike). Na kraju se svaki objekt ispiše operatorom `<<`; on je definiran za konkretne tipove `Car` i `Bike`, ne za `Vehicle`, pa se primjenjuje na same objekte, ne preko pokazivača.

**Rješenje** — datoteka `02_Apstraktne_klase/A14_vehicle_display_info.cpp`

```cpp
// ============================================================
// Zadatak A14 - Vehicle / Car / Bike (displayInfo, operator<<)   (Apstraktne klase i interface, zadatak 14)
// Tezina: ** (srednje)
// Pojmovi: interface (cisto apstraktna klasa), cisto virtualna metoda, polimorfizam, vector pokazivaca, friend operator<<
// ------------------------------------------------------------
// Interface Vehicle ima samo cisto virtualnu metodu displayInfo(). Klasa Car
// (brand, model, year) i klasa Bike (type, gearCount) je implementiraju, a za
// obje je preopterecen operator<< za kratki ispis. U main-u se objekti stvaraju
// konstruktorima, spremaju u vector<Vehicle*>, polimorfno se poziva
// displayInfo(), a zatim se svaki objekt ispisuje operatorom <<.
// ============================================================

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Interface: klasa BEZ clanova-podataka, samo cisto virtualna metoda.
class Vehicle {
public:
    virtual ~Vehicle() {}   // virtualni destruktor - obavezan u polimorfnoj baznoj klasi
    virtual void displayInfo() const = 0;
};

class Car : public Vehicle {
    string brand;
    string model;
    int year;
public:
    Car(const string& b, const string& m, int y) : brand(b), model(m), year(y) {}

    // Detaljan ispis - poziva se polimorfno preko Vehicle*.
    void displayInfo() const override {
        cout << "Automobil:" << endl
             << "  marka:  " << brand << endl
             << "  model:  " << model << endl
             << "  godina: " << year << endl;
    }

    // friend: operator<< nije clanica (lijevi operand je ostream), a treba
    // pristup privatnim clanovima; vraca os da se pozivi mogu ulancavati.
    friend ostream& operator<<(ostream& os, const Car& c) {
        return os << "Car[" << c.brand << " " << c.model << ", " << c.year << "]";
    }
};

class Bike : public Vehicle {
    string type;     // npr. "brdski", "gradski"
    int gearCount;   // broj brzina
public:
    Bike(const string& t, int gears) : type(t), gearCount(gears) {}

    void displayInfo() const override {
        cout << "Bicikl:" << endl
             << "  vrsta:  " << type << endl
             << "  brzine: " << gearCount << endl;
    }

    friend ostream& operator<<(ostream& os, const Bike& b) {
        return os << "Bike[" << b.type << ", " << b.gearCount << " brzina]";
    }
};

int main() {
    // Objekti stvoreni konstruktorima s argumentima.
    Car golf("Volkswagen", "Golf", 2018);
    Car tesla("Tesla", "Model 3", 2022);
    Bike trek("brdski", 21);
    Bike gradski("gradski", 7);

    // Polimorfizam: u vektor pokazivaca na Vehicle stanu i Car* i Bike*
    // (upcasting). Spremamo adrese lokalnih objekata, pa nema new/delete -
    // objekti se sami uniste na kraju main-a.
    vector<Vehicle*> vozila = { &golf, &tesla, &trek, &gradski };

    cout << "--- displayInfo() preko Vehicle* ---" << endl;
    for (const Vehicle* v : vozila)
        v->displayInfo();   // poziva se verzija stvarne klase (Car ili Bike)

    // operator<< je definiran za Car i Bike (ne za Vehicle), pa se
    // primjenjuje na konkretne objekte.
    cout << "--- kratki ispis operatorom << ---" << endl;
    cout << golf << endl;
    cout << tesla << endl;
    cout << trek << endl;
    cout << gradski << endl;

    return 0;
}
```

**Ispis programa**

```text
--- displayInfo() preko Vehicle* ---
Automobil:
  marka:  Volkswagen
  model:  Golf
  godina: 2018
Automobil:
  marka:  Tesla
  model:  Model 3
  godina: 2022
Bicikl:
  vrsta:  brdski
  brzine: 21
Bicikl:
  vrsta:  gradski
  brzine: 7
--- kratki ispis operatorom << ---
Car[Volkswagen Golf, 2018]
Car[Tesla Model 3, 2022]
Bike[brdski, 21 brzina]
Bike[gradski, 7 brzina]
```

**Na što paziti (česte greške na kolokviju)**

- Pokušaj `cout << *v` preko `Vehicle*` — `operator<<` nije definiran za `Vehicle`, pa to ne kompilira; rješenje ga poziva na konkretnim objektima.
- Zaboravljen `virtual ~Vehicle()` u polimorfnoj baznoj klasi; rješenje ga ima iako se ovdje ne briše preko pokazivača.
- `displayInfo()` bez `const` u izvedenoj klasi ne nadjačava baznu verziju i klasa ostaje apstraktna; `override` to odmah otkriva.
- Spremanje objekata umjesto pokazivača (`vector<Vehicle>`) — apstraktna klasa se ne može instancirati, a s konkretnom bazom bi došlo do *slicinga*.
- Definiranje `operator<<` kao članice klase — tada bi poziv bio `car << cout`, što je pogrešan redoslijed operanada.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main ni konkretne podatke. Odabrano je da se objekti stvore kao lokalne varijable i da se u vektor spremaju njihove adrese (nema `new`/`delete`); jednako ispravno bi bilo dinamički alocirati objekte i obrisati ih na kraju. `displayInfo()` i `operator<<` namjerno daju različit (detaljan vs. kratki) ispis da se vidi razlika između dva mehanizma.

---

## 3. Template

Predlošci klasa i funkcija, non-type parametri (`template<typename T, size_t N>`), specijalizacija, bacanje iznimki iz generičkog koda.

<a id="t01"></a>

### T01 · Vektor (2D, skalarni produkt)  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 1.) · **Težina:** ★☆☆ lako
 — Jedna template klasa s dva člana i dva preopterećenja istog operatora; nema rubnih slučajeva ni iznimaka.

<blockquote markdown="1">

Napišite template klasu Vektor koja predstavlja dvodimenzionalni vektor. Klasa treba sadržavati:

- Metodu za izračun skalarnog produkta dvaju vektora koristeći operator *.
- Metodu za množenje vektora skalarom koristeći operator *.

U funkciji main kreirajte dva vektora i jedan skalar i ispišite rezultate skalarnog produkta i množenja vektora sa skalarom.

</blockquote>

**Ključni pojmovi:** template klasa, preopterećenje operatora, višestruko preopterećenje operatora *, friend funkcija u template klasi, const metode

**Ideja rješenja**

Klasa `Vektor<T>` čuva koordinate `x` i `y` tipa `T`; konstruktor ima podrazumijevane vrijednosti `T()` (nula za brojevne tipove). Ključna ideja zadatka je da se **isti operator `*` preoptereti dva puta** jer se verzije razlikuju po tipu desnog operanda: `T operator*(const Vektor&) const` vraća skalarni produkt `x1*x2 + y1*y2` kao **broj**, a `Vektor operator*(T) const` vraća **novi vektor** pomnožen skalarom (po vrijednosti, jer je rezultat novi objekt). Obje su `const` jer ne mijenjaju operande, a desni operand se prima po `const` referenci. Za `skalar * vektor` lijevi operand nije `Vektor` pa to ne može biti članska funkcija; zato je dodan `friend` operator definiran unutar klase koji samo poziva već napisani članski operator. `operator<<` je također hidden friend (lijevi operand je `ostream`) i vraća `ostream&` radi ulančavanja. U `main` se stvore dva `Vektor<int>` i skalar te se ispišu oba produkta, a isti predložak se demonstrira i s `double`.

**Rješenje** — datoteka `03_Template/T01_vektor_2d.cpp`

```cpp
// ============================================================
// Zadatak T01 - Vektor (2D, skalarni produkt)   (Template, zadatak 1)
// Tezina: * (lako)
// Pojmovi: template klasa, preopterecenje operatora, visestruko
//          preopterecenje istog operatora (*), friend funkcija,
//          const metode
// ------------------------------------------------------------
// Template klasa Vektor<T> predstavlja 2D vektor (x, y). Operator *
// je preopterecen dva puta: Vektor * Vektor daje skalarni produkt
// (broj tipa T), a Vektor * skalar daje novi Vektor. U main-u se
// kreiraju dva vektora i jedan skalar te se ispisuju rezultati.
// ============================================================
#include <iostream>

using namespace std;

template <typename T>
class Vektor {
private:
    T x, y;

public:
    // T() je "nula" za brojevne tipove -> radi i Vektor<int> v;
    Vektor(T x = T(), T y = T()) : x(x), y(y) {}

    T getX() const { return x; }
    T getY() const { return y; }

    // Skalarni produkt: Vektor * Vektor -> BROJ (tip T), ne vektor!
    // Isti operator * smije biti preopterecen vise puta jer se
    // verzije razlikuju po tipu desnog operanda (Vektor odnosno T).
    // const: ne mijenja ni jedan operand.
    T operator*(const Vektor& other) const {
        return x * other.x + y * other.y;
    }

    // Mnozenje skalarom: Vektor * skalar -> NOVI Vektor (po vrijednosti).
    Vektor operator*(T skalar) const {
        return Vektor(x * skalar, y * skalar);
    }

    // skalar * Vektor: lijevi operand nije Vektor pa operator ne moze
    // biti clanska funkcija -> friend definiran unutar klase
    // (za svaki Vektor<T> kompajler generira odgovarajucu verziju).
    friend Vektor operator*(T skalar, const Vektor& v) {
        return v * skalar;   // iskoristimo vec napisani clanski operator
    }

    // Ispis u obliku (x, y). friend jer je lijevi operand ostream,
    // a vraca referencu na tok da se moze ulancavati (cout << a << b).
    friend ostream& operator<<(ostream& os, const Vektor& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }
};

int main() {
    Vektor<int> a(2, 3), b(4, -1);
    int skalar = 5;

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "skalar = " << skalar << endl;

    // 2*4 + 3*(-1) = 5
    cout << "a * b (skalarni produkt) = " << a * b << endl;
    // (2*5, 3*5) = (10, 15)
    cout << "a * skalar = " << a * skalar << endl;
    // skalar s lijeve strane -> friend verzija
    cout << "skalar * b = " << skalar * b << endl;

    // isti predlozak radi i za realne brojeve
    Vektor<double> c(1.5, 2.0), d(0.5, 4.0);
    cout << "c = " << c << ", d = " << d << endl;
    cout << "c * d = " << c * d << endl;
    cout << "c * 2.0 = " << c * 2.0 << endl;

    return 0;
}
```

**Ispis programa**

```text
a = (2, 3)
b = (4, -1)
skalar = 5
a * b (skalarni produkt) = 5
a * skalar = (10, 15)
skalar * b = (20, -5)
c = (1.5, 2), d = (0.5, 4)
c * d = 8.75
c * 2.0 = (3, 4)
```

**Na što paziti (česte greške na kolokviju)**

- Skalarni produkt mora vratiti **broj** (tip `T`), a ne `Vektor` - česta greška je oba `*` napisati da vraćaju `Vektor`.
- Mnozenje skalarom mora vratiti **novi** objekt po vrijednosti, a ne mijenjati `*this` ili vraćati referencu na lokalnu varijablu.
- `friend operator<<` u template klasi najlakše je definirati **unutar** klase; deklaracija unutar + definicija izvan zahtijeva forward deklaraciju i `operator<< <>` sintaksu, što se na ispitu često pogriješi.
- `skalar * v` ne radi ako postoji samo članski `operator*(T)` - treba slobodna (friend) funkcija s obrnutim redoslijedom parametara.
- Zaboravljen `const` na operatorima znači da se ne mogu pozvati nad `const Vektor` objektima ili privremenim vrijednostima.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main niti format ispisa; vektor se ispisuje kao `(x, y)`. Dodan je i `friend operator*(T, const Vektor&)` za `skalar * vektor` (nije izričito traženo, ali čini množenje komutativnim) te `operator<<` radi ispisa.

---

<a id="t02"></a>

### T02 · Calculator (množenje, dijeljenje)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 2.) · **Težina:** ★★☆ srednje
 — Template klasa s dva tipska parametra, određivanje zajedničkog tipa rezultata i bacanje/hvatanje iznimke pri dijeljenju s nulom - više od jednog koncepta, ali bez zahtjevne semantike.

<blockquote markdown="1">

Napišite template klasu Calculator koja omogućava izvođenje matematičkih operacija (*, /) nad različitim tipovima podataka. Klasa treba sadržavati:

- Metode multiply i divide.
- Metoda divide treba baciti iznimku ako je dijeljenje s nulom.
- Konstruktore koji omogućuju inicijalizaciju dvaju operanada različitih tipova.

Implementirajte funkciju main koja demonstrira rad klase s različitim tipovima podataka (npr. int, double) te hvata iznimke kod dijeljenja s nulom.

</blockquote>

**Ključni pojmovi:** template klasa s dva tipa, std::common_type_t, iznimke (std::invalid_argument), try/catch po const referenci, const metode

**Ideja rješenja**

Klasa `Calculator<T, U>` ima **dva template parametra** pa se operandi `a` (tip `T`) i `b` (tip `U`) mogu inicijalizirati različitim tipovima, npr. `Calculator<int, double>`. Tip rezultata definiran je kao `using Rezultat = common_type_t<T, U>;` - to je isti "zajednički" tip koji bi C++ sam odabrao u izrazu `a * b` (`int*int -> int`, `int*double -> double`). Klasa ima defaultni konstruktor (oba operanda nula) i konstruktor `(const T&, const U&)`. Metode `multiply()` i `divide()` su `const` jer ne mijenjaju objekt. `divide()` prije dijeljenja provjerava `if (b == U{})` - `U{}` je nula odgovarajućeg tipa (0 ili 0.0) - i baca `std::invalid_argument` s porukom; bez te provjere dijeljenje `int` s nulom ruši program, a `double` daje `inf`. U `main` se demonstriraju kombinacije `int/int` (cjelobrojno dijeljenje 10/4 = 2), `int/double` (10/4.0 = 2.5) i `double/int`, a dva `try` bloka hvataju iznimku za `int` i za `double` po `const` referenci i ispisuju `e.what()`.

**Rješenje** — datoteka `03_Template/T02_calculator_mul_div.cpp`

```cpp
// ============================================================
// Zadatak T02 - Calculator (mnozenje, dijeljenje)   (Template, zadatak 2)
// Tezina: ** (srednje)
// Pojmovi: template klasa s dva tipa, std::common_type_t, iznimke, try/catch, const metode
// ------------------------------------------------------------
// Template klasa Calculator<T, U> cuva dva operanda (moguce razlicitih tipova)
// i nudi metode multiply() i divide(). divide() baca iznimku pri dijeljenju
// s nulom. main demonstrira rad s int i double te hvata iznimke.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <type_traits>

using namespace std;

// Dva template parametra: operandi smiju biti razlicitih tipova (npr. int i double).
template <typename T, typename U>
class Calculator {
public:
    // Tip rezultata je "zajednicki" tip operanada: int*int -> int, int*double -> double.
    // To je isti tip koji bi C++ sam odabrao u izrazu a * b.
    using Rezultat = common_type_t<T, U>;

private:
    T a;
    U b;

public:
    Calculator() : a(T{}), b(U{}) {}                          // oba operanda su nula
    Calculator(const T& prvi, const U& drugi) : a(prvi), b(drugi) {}  // operandi razlicitih tipova

    // Metode ne mijenjaju objekt -> const.
    Rezultat multiply() const { return a * b; }

    // Dijeljenje s nulom nije definirano: za int rusi program, za double daje inf/nan.
    // Zato provjeravamo djelitelj i bacamo iznimku koju main hvata.
    Rezultat divide() const {
        if (b == U{})   // U{} je nula odgovarajuceg tipa (0, 0.0, ...)
            throw invalid_argument("Dijeljenje s nulom nije dozvoljeno!");
        return a / b;
    }

    const T& getA() const { return a; }
    const U& getB() const { return b; }
};

int main() {
    // 1) Isti tipovi: int i int -> cjelobrojno dijeljenje (10 / 4 = 2)
    Calculator<int, int> c1(10, 4);
    cout << c1.getA() << " * " << c1.getB() << " = " << c1.multiply() << '\n';
    cout << c1.getA() << " / " << c1.getB() << " = " << c1.divide() << " (cjelobrojno)\n";

    // 2) Razliciti tipovi: int i double -> rezultat je double (10 / 4.0 = 2.5)
    Calculator<int, double> c2(10, 4.0);
    cout << c2.getA() << " * " << c2.getB() << " = " << c2.multiply() << '\n';
    cout << c2.getA() << " / " << c2.getB() << " = " << c2.divide() << '\n';

    // 3) Razliciti tipovi u drugom redoslijedu: double i int
    Calculator<double, int> c3(7.5, 2);
    cout << c3.getA() << " * " << c3.getB() << " = " << c3.multiply() << '\n';
    cout << c3.getA() << " / " << c3.getB() << " = " << c3.divide() << '\n';

    // 4) Dijeljenje s nulom (int) -> iznimka se hvata po const referenci
    try {
        Calculator<int, int> c4(5, 0);
        cout << c4.getA() << " * " << c4.getB() << " = " << c4.multiply() << '\n';
        // Rezultat prvo spremamo u varijablu: kad bi divide() bio usred lanca <<,
        // dio retka bi se ispisao prije nego iznimka prekine ispis.
        int kvocijent = c4.divide();   // baca iznimku
        cout << c4.getA() << " / " << c4.getB() << " = " << kvocijent << '\n';
        cout << "Ovo se nece ispisati.\n";
    } catch (const invalid_argument& e) {
        cout << "Greska (int): " << e.what() << '\n';
    }

    // 5) Dijeljenje s nulom (double) -> bez provjere dobili bismo inf, ovako iznimku
    try {
        Calculator<double, double> c5(3.14, 0.0);
        double kvocijent = c5.divide();   // baca iznimku
        cout << c5.getA() << " / " << c5.getB() << " = " << kvocijent << '\n';
    } catch (const invalid_argument& e) {
        cout << "Greska (double): " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
10 * 4 = 40
10 / 4 = 2 (cjelobrojno)
10 * 4 = 40
10 / 4 = 2.5
7.5 * 2 = 15
7.5 / 2 = 3.75
5 * 0 = 0
Greska (int): Dijeljenje s nulom nije dozvoljeno!
Greska (double): Dijeljenje s nulom nije dozvoljeno!
```

**Na što paziti (česte greške na kolokviju)**

- Samo jedan template parametar `template<typename T>` ne dopušta inicijalizaciju operanada različitih tipova - zadatak to izričito traži, pa su potrebna dva parametra.
- Tip rezultata fiksiran na `T` gubi preciznost kod `int * double`; rješenje koristi `common_type_t<T, U>` (alternativa: `decltype(a * b)`).
- Provjera `b == 0` radi, ali `b == U{}` je generička i radi za bilo koji tip koji ima nulu; zaboravljena provjera znači rušenje programa (int) ili `inf` (double), a ne iznimku.
- Iznimku hvatati po `const` referenci (`catch (const invalid_argument& e)`), ne po vrijednosti.
- Ako je `divide()` usred lanca `cout << ... << c.divide() << ...`, dio retka se ispiše prije nego iznimka prekine ispis - zato se rezultat prvo sprema u varijablu.

**Napomene uz tekst zadatka**

Zadatak ne definira tip rezultata; odabran je zajednički tip operanada (`common_type_t`), pa je dijeljenje `int/int` cjelobrojno (10/4 = 2), a `int/double` realno (2.5). Tip iznimke nije zadan - odabran je `std::invalid_argument` (jednako je prihvatljiv `std::runtime_error`). "Konstruktore" u množini je protumačeno kao defaultni konstruktor + konstruktor s dva operanda.

---

<a id="t03"></a>

### T03 · Calculator (+, -, *, /)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 3.) · **Težina:** ★★☆ srednje
 — Template klasa s četiri generičke metode i iznimkom pri dijeljenju s nulom; jednostavna struktura, ali kombinira templata, iznimke i rad s više tipova (int, double, string).

<blockquote markdown="1">

Napišite template klasu Calculator koja omogućava izvođenje osnovnih matematičkih operacija (+, -, *, /) nad različitim tipovima podataka. Klasa treba sadržavati:

- Metode add, subtract, multiply i divide.
- Metoda divide treba baciti iznimku ako je dijeljenje s nulom.

</blockquote>

**Ključni pojmovi:** template klasa, generičke metode, iznimke (std::invalid_argument), try/catch, lijena instancijacija članova templata, prijenos po const referenci

**Ideja rješenja**

Klasa `Calculator<T>` je **bez stanja**: metode `add`, `subtract`, `multiply` i `divide` primaju dva operanda tipa `T` po `const` referenci i vraćaju `T`, pa jedan objekt (`Calculator<int> ci;`) računa s proizvoljno mnogo parova brojeva. Prijenos po `const T&` za `int`/`double` ne košta ništa, a za "teže" tipove poput `string` izbjegava kopiranje. `divide()` provjerava `if (b == T{})` - `T{}` je nula odgovarajućeg tipa - i baca `std::invalid_argument`; inače bi `int` dijeljenje nulom srušilo program, a `double` dalo `inf`. `main` demonstrira sve četiri operacije za `int` (dijeljenje je cjelobrojno: 12/5 = 2) i `double` (7.5/2 = 3.75), a dodatno `Calculator<string>` pokazuje da `add` radi kao spajanje nizova - `subtract`/`multiply`/`divide` se za `string` uopće ne instanciraju dok ih ne pozovemo, pa program uredno prevodi (lijena instancijacija članova templata). Dva `try` bloka hvataju iznimku po `const` referenci za `int` i `double`.

**Rješenje** — datoteka `03_Template/T03_calculator_full.cpp`

```cpp
// ============================================================
// Zadatak T03 - Calculator (+, -, *, /)   (Template, zadatak 3)
// Tezina: ** (srednje)
// Pojmovi: template klasa, generic metode, iznimke, try/catch, lijena instancijacija templata
// ------------------------------------------------------------
// Template klasa Calculator<T> s metodama add, subtract, multiply i divide
// koje primaju dva operanda tipa T. divide() baca iznimku pri dijeljenju
// s nulom. main demonstrira rad s int, double i string te hvata iznimke.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

// Kalkulator ne cuva stanje: operandi se predaju metodama, pa jedan objekt
// moze racunati s proizvoljno mnogo parova brojeva istog tipa T.
template <typename T>
class Calculator {
public:
    // Operandi po const referenci: za int/double nema razlike, ali za "teze"
    // tipove (npr. string) izbjegavamo nepotrebno kopiranje.
    T add(const T& a, const T& b) const      { return a + b; }
    T subtract(const T& a, const T& b) const { return a - b; }
    T multiply(const T& a, const T& b) const { return a * b; }

    // Dijeljenje s nulom: za int rusi program, za double daje inf/nan.
    // Zato provjeravamo djelitelj i bacamo iznimku koju pozivatelj hvata.
    T divide(const T& a, const T& b) const {
        if (b == T{})   // T{} je nula odgovarajuceg tipa (0, 0.0, ...)
            throw invalid_argument("Dijeljenje s nulom nije dozvoljeno!");
        return a / b;
    }
};

int main() {
    // 1) Cijeli brojevi -> dijeljenje je cjelobrojno (12 / 5 = 2)
    Calculator<int> ci;
    cout << "int:    12 + 5 = " << ci.add(12, 5) << '\n';
    cout << "int:    12 - 5 = " << ci.subtract(12, 5) << '\n';
    cout << "int:    12 * 5 = " << ci.multiply(12, 5) << '\n';
    cout << "int:    12 / 5 = " << ci.divide(12, 5) << " (cjelobrojno)\n";

    // 2) Realni brojevi
    Calculator<double> cd;
    cout << "double: 7.5 + 2 = " << cd.add(7.5, 2.0) << '\n';
    cout << "double: 7.5 - 2 = " << cd.subtract(7.5, 2.0) << '\n';
    cout << "double: 7.5 * 2 = " << cd.multiply(7.5, 2.0) << '\n';
    cout << "double: 7.5 / 2 = " << cd.divide(7.5, 2.0) << '\n';

    // 3) Template radi i sa string-om: add() koristi operator+ (spajanje).
    //    subtract/multiply/divide se za string NE instanciraju dok ih ne pozovemo,
    //    pa program uredno prevodi (lijena instancijacija clanova templata).
    Calculator<string> cs;
    cout << "string: " << cs.add("Objektno ", "programiranje") << '\n';

    // 4) Dijeljenje s nulom (int) -> iznimka se hvata po const referenci
    try {
        // Rezultat prvo spremamo u varijablu: kad bi divide() bio usred lanca <<,
        // dio retka bi se ispisao prije nego iznimka prekine ispis.
        int kvocijent = ci.divide(5, 0);   // baca iznimku
        cout << "int:    5 / 0 = " << kvocijent << '\n';
        cout << "Ovo se nece ispisati.\n";
    } catch (const invalid_argument& e) {
        cout << "Greska (int): " << e.what() << '\n';
    }

    // 5) Dijeljenje s nulom (double) -> bez provjere dobili bismo inf, ovako iznimku
    try {
        double kvocijent = cd.divide(1.5, 0.0);   // baca iznimku
        cout << "double: 1.5 / 0 = " << kvocijent << '\n';
    } catch (const invalid_argument& e) {
        cout << "Greska (double): " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
int:    12 + 5 = 17
int:    12 - 5 = 7
int:    12 * 5 = 60
int:    12 / 5 = 2 (cjelobrojno)
double: 7.5 + 2 = 9.5
double: 7.5 - 2 = 5.5
double: 7.5 * 2 = 15
double: 7.5 / 2 = 3.75
string: Objektno programiranje
Greska (int): Dijeljenje s nulom nije dozvoljeno!
Greska (double): Dijeljenje s nulom nije dozvoljeno!
```

**Na što paziti (česte greške na kolokviju)**

- Zaboravljena provjera djelitelja: `int` dijeljenje nulom ruši program, `double` tiho daje `inf` - rješenje uvijek baca iznimku prije `a / b`.
- Provjera `b == 0` umjesto `b == T{}` radi za brojeve, ali generički oblik je čišći i radi za sve tipove koji imaju "nulu".
- Iznimku hvatati po `const` referenci (`catch (const invalid_argument& e)`), ne po vrijednosti (sjecanje objekta, nepotrebno kopiranje).
- Očekivati 12/5 = 2.4 kod `Calculator<int>` - dijeljenje cijelih brojeva je cjelobrojno; za realan rezultat treba `Calculator<double>`.
- Ako je `divide()` usred lanca `cout << ...`, dio retka se ispiše prije nego iznimka prekine ispis - rezultat se zato prvo sprema u varijablu.

**Napomene uz tekst zadatka**

Zadatak ne kaže čuva li kalkulator operande ili ih prima kao argumente; za razliku od T02 (gdje se traže konstruktori) ovdje je odabrana verzija bez stanja s metodama koje primaju dva operanda, što je uobičajen oblik `Calculator<T>` na ispitu. Zadatak nema zadan `main`, pa je napisan demonstracijski `main` s int, double i string te s hvatanjem iznimki. Tip iznimke nije zadan - odabran je `std::invalid_argument`.

---

<a id="t04"></a>

### T04 · Stack  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 4.) · **Težina:** ★★☆ srednje
 — Jedna template klasa s tri metode, ali traži se ispravno bacanje i hvatanje iznimke te const-korektnost; spremnik `std::vector` rješava memoriju pa nema pravila trojke.

<blockquote markdown="1">

Napišite template klasu Stack koja omogućava rad sa stogom. Klasa treba sadržavati:

- Metode push, pop i top.
- Bacanje iznimke ako se pokušava izvaditi element iz praznog stoga.

</blockquote>

**Ključni pojmovi:** template klasa, std::vector kao spremnik, iznimke (std::out_of_range), const/ne-const preopterećenje metode, try/catch po const referenci

**Ideja rješenja**

Stog je LIFO struktura, pa je najjednostavnije vrh stoga držati kao **zadnji element** `std::vector<T>`: `push()` je `push_back()`, `pop()` je `pop_back()`, a `top()` vraća `back()` – sve O(1) i bez ručnog upravljanja memorijom (vektor sam kopira i briše, pa pravilo trojke nije potrebno). Provjera praznog stoga izdvojena je u privatnu metodu `provjeriNijePrazan()` koja baca `std::out_of_range` s porukom koja kaže koja je metoda pozvana; koriste je i `pop()` i `top()`. `pop()` po uzoru na `std::stack` **ne vraća vrijednost** – tko treba element, prvo pozove `top()`, pa `pop()`. `top()` postoji u dvije verzije: `const T& top() const` (radi i nad const stogom) i `T& top()` (vraća referencu pa se vrh može mijenjati, npr. `s.top() += "!"`). `main` puni stog, prazni ga u LIFO redoslijedu, zatim namjerno zove `pop()` i `top()` na praznom stogu i hvata iznimke po const referenci, te pokazuje da isti predložak radi i za `std::string`.

**Rješenje** — datoteka `03_Template/T04_stack.cpp`

```cpp
// ============================================================
// Zadatak T04 - Stack   (Template, zadatak 4)
// Tezina: ** (srednje)
// Pojmovi: template klasa, std::vector kao spremnik, iznimke (std::out_of_range),
//          const metode i const/ne-const preopterecenje, try/catch
// ------------------------------------------------------------
// Template klasa Stack<T> je stog (LIFO): push() stavlja element na vrh,
// top() vraca element s vrha, pop() skida vrh. Ako je stog prazan,
// pop() i top() bacaju iznimku. main demonstrira rad s int i string
// te hvata iznimke.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

template <typename T>
class Stack {
    // Vrh stoga je ZADNJI element vektora: push_back/pop_back/back su O(1).
    // vector sam upravlja memorijom, pa nam ne treba pravilo trojke.
    vector<T> elementi;

    // Zajednicka provjera za pop() i top(): iznimka umjesto nedefiniranog ponasanja.
    void provjeriNijePrazan(const string& metoda) const {
        if (empty())
            throw out_of_range(metoda + ": stog je prazan");
    }

public:
    // Element se prima po const referenci (bez nepotrebne kopije za velike T).
    void push(const T& x) { elementi.push_back(x); }

    // Skidanje s vrha. Kao i std::stack, pop() ne vraca vrijednost:
    // tko treba vrijednost, prvo pozove top(), a zatim pop().
    void pop() {
        provjeriNijePrazan("pop()");
        elementi.pop_back();
    }

    // Dvije verzije top(): const (samo citanje, radi i nad const stogom)
    // i ne-const (vraca referencu pa se vrh moze i mijenjati).
    const T& top() const {
        provjeriNijePrazan("top()");
        return elementi.back();
    }
    T& top() {
        provjeriNijePrazan("top()");
        return elementi.back();
    }

    bool empty() const { return elementi.empty(); }
    size_t size() const { return elementi.size(); }
};

int main() {
    Stack<int> s;
    cout << boolalpha;
    cout << "Prazan stog? " << s.empty() << '\n';

    for (int i = 1; i <= 5; ++i) {
        s.push(i * 10);
        cout << "push(" << i * 10 << ")  ->  vrh = " << s.top()
             << ", velicina = " << s.size() << '\n';
    }

    // top() + pop(): elementi izlaze obrnutim redoslijedom (LIFO)
    cout << "Skidanje s vrha: ";
    while (!s.empty()) {
        cout << s.top() << ' ';
        s.pop();
    }
    cout << '\n';
    cout << "Prazan stog? " << s.empty() << '\n';

    // pop() na praznom stogu -> iznimka (hvata se po const referenci)
    try {
        s.pop();
        cout << "Ovo se nece ispisati.\n";
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // top() na praznom stogu -> iznimka
    try {
        int vrh = s.top();   // baca iznimku prije nego ista ispisemo
        cout << "vrh = " << vrh << '\n';
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // isti predlozak radi i za string
    Stack<string> rijeci;
    rijeci.push("prvi");
    rijeci.push("drugi");
    rijeci.push("treci");
    rijeci.top() += "!";   // ne-const top() vraca referencu -> vrh se moze mijenjati
    cout << "Stog stringova (s vrha prema dnu): ";
    while (!rijeci.empty()) {
        cout << rijeci.top() << ' ';
        rijeci.pop();
    }
    cout << '\n';

    return 0;
}
```

**Ispis programa**

```text
Prazan stog? true
push(10)  ->  vrh = 10, velicina = 1
push(20)  ->  vrh = 20, velicina = 2
push(30)  ->  vrh = 30, velicina = 3
push(40)  ->  vrh = 40, velicina = 4
push(50)  ->  vrh = 50, velicina = 5
Skidanje s vrha: 50 40 30 20 10 
Prazan stog? true
Greska: pop(): stog je prazan
Greska: top(): stog je prazan
Stog stringova (s vrha prema dnu): treci! drugi prvi
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti provjeru praznog stoga: `pop_back()`/`back()` na praznom vektoru je nedefinirano ponašanje (ne baca iznimku sam od sebe) – rješenje eksplicitno provjerava i baca `out_of_range`.
- Primati element u `push()` po vrijednosti umjesto po `const T&` – nepotrebna kopija za velike tipove.
- `top()` bez `const` verzije – ne može se pozvati nad `const Stack<T>&`.
- Hvatanje iznimke po vrijednosti (`catch (out_of_range e)`) umjesto po const referenci – radi, ali kopira i „reže“ izvedene tipove.
- Pisati `cout << "vrh = " << s.top()` u try bloku: dio retka se ispiše prije iznimke; rješenje prvo sprema `s.top()` u varijablu.

**Napomene uz tekst zadatka**

Zadatak ne daje `main()` niti tip iznimke, pa je odabran `std::out_of_range`. `pop()` je implementiran kao `void` (konvencija `std::stack`); jednako bi bilo prihvatljivo da vraća skinuti element.

---

<a id="t05"></a>

### T05 · VectorOperations  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 5.) · **Težina:** ★★☆ srednje
 — Template klasa kombinirana sa `std::vector` i bacanjem/hvatanjem iznimke (`invalid_argument`) uz provjeru dimenzija; po rubrici je to "template s iznimkama".

<blockquote markdown="1">

Napišite template klasu VectorOperations koja omogućava izvođenje osnovnih matematičkih operacija nad vektorima. Klasa treba sadržavati:

- Metodu dotProduct() koja računa skalarni produkt dvaju vektora.
- Metodu multiplyByScalar() za množenje vektora skalarom.
- Bacanje iznimke ako su vektori različitih dimenzija.

</blockquote>

**Ključni pojmovi:** template klasa, statičke metode, std::vector, iznimke (std::invalid_argument), try/catch, const referenca

**Ideja rješenja**

`VectorOperations<T>` je *pomoćna* (utility) klasa bez vlastitog stanja, pa su obje metode **statičke** i pozivaju se kao `VectorOperations<int>::dotProduct(a, b)`; vektori su `std::vector<T>` i primaju se po `const` referenci (bez kopiranja, bez izmjene). `dotProduct()` prvo provjerava `a.size() != b.size()` i u tom slučaju baca `std::invalid_argument` s porukom koja sadrži obje dimenzije (`to_string`), inače petljom zbraja `a[i]*b[i]` u akumulator inicijaliziran s `T()` (nula). `multiplyByScalar()` napravi **kopiju** ulaznog vektora, svaki element pomnoži skalarom (`for (T& x : rezultat) x *= skalar;`) i vrati je po vrijednosti - ulazni vektor ostaje nepromijenjen, što `main` i pokazuje. Za ispis vektora dodana je mala slobodna template funkcija `ispisi()`. U `main` se demonstriraju obje operacije nad `int` i `double` vektorima te iznimka: poziv `dotProduct(a, c)` s vektorima duljine 3 i 2 nalazi se u `try` bloku, a hvata se `const invalid_argument&` i ispisuje `e.what()`.

**Rješenje** — datoteka `03_Template/T05_vector_operations.cpp`

```cpp
// ============================================================
// Zadatak T05 - VectorOperations   (Template, zadatak 5)
// Tezina: ** (srednje)
// Pojmovi: template klasa, staticke metode, std::vector, iznimke
//          (std::invalid_argument), try/catch, const referenca
// ------------------------------------------------------------
// Template klasa VectorOperations<T> nudi operacije nad vektorima
// (std::vector<T>): dotProduct() racuna skalarni produkt, a
// multiplyByScalar() vraca novi vektor pomnozen skalarom. Ako
// vektori nemaju istu dimenziju, dotProduct() baca iznimku.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

template <typename T>
class VectorOperations {
public:
    // Skalarni produkt: a1*b1 + a2*b2 + ... + an*bn.
    // Metode su static jer klasa nema nikakvo stanje - sluzi samo kao
    // "kutija" za operacije; poziv: VectorOperations<int>::dotProduct(a, b).
    // Vektori se primaju po const referenci (bez kopiranja, bez izmjene).
    static T dotProduct(const vector<T>& a, const vector<T>& b) {
        // razlicite dimenzije -> skalarni produkt nije definiran
        if (a.size() != b.size())
            throw invalid_argument("vektori nisu iste dimenzije (" +
                                   to_string(a.size()) + " i " +
                                   to_string(b.size()) + ")");

        T rezultat = T();   // T() = 0 za brojevne tipove
        for (size_t i = 0; i < a.size(); ++i)
            rezultat += a[i] * b[i];
        return rezultat;
    }

    // Mnozenje skalarom: vraca NOVI vektor, ulazni ostaje nepromijenjen.
    static vector<T> multiplyByScalar(const vector<T>& v, T skalar) {
        vector<T> rezultat(v);        // kopija ulaznog vektora
        for (T& x : rezultat)
            x *= skalar;
        return rezultat;
    }
};

// pomocna funkcija za ispis vektora u obliku [1, 2, 3]
template <typename T>
void ispisi(const vector<T>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

int main() {
    vector<int> a = {1, 2, 3};
    vector<int> b = {4, 5, 6};
    vector<int> c = {1, 2};          // kriva dimenzija

    cout << "a = "; ispisi(a); cout << endl;
    cout << "b = "; ispisi(b); cout << endl;

    // 1*4 + 2*5 + 3*6 = 32
    cout << "a . b = " << VectorOperations<int>::dotProduct(a, b) << endl;

    // (1*3, 2*3, 3*3) = [3, 6, 9]
    cout << "a * 3 = ";
    ispisi(VectorOperations<int>::multiplyByScalar(a, 3));
    cout << endl;
    cout << "a nakon mnozenja (nepromijenjen) = "; ispisi(a); cout << endl;

    // isti predlozak radi i za realne brojeve
    vector<double> d = {0.5, 1.5, 2.5};
    cout << "d * 2.0 = ";
    ispisi(VectorOperations<double>::multiplyByScalar(d, 2.0));
    cout << endl;
    // 0.5*0.5 + 1.5*1.5 + 2.5*2.5 = 8.75
    cout << "d . d = " << VectorOperations<double>::dotProduct(d, d) << endl;

    // vektori razlicitih dimenzija -> iznimka
    try {
        cout << "c = "; ispisi(c); cout << endl;
        int p = VectorOperations<int>::dotProduct(a, c);   // baca iznimku
        cout << "a . c = " << p << endl;                    // ne izvrsava se
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
a = [1, 2, 3]
b = [4, 5, 6]
a . b = 32
a * 3 = [3, 6, 9]
a nakon mnozenja (nepromijenjen) = [1, 2, 3]
d * 2.0 = [1, 3, 5]
d . d = 8.75
c = [1, 2]
Greska: vektori nisu iste dimenzije (3 i 2)
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti provjeru dimenzija ili je staviti **poslije** petlje - tada je pristup `b[i]` izvan granica (nedefinirano ponašanje) prije nego što se iznimka baci.
- Hvatati iznimku po vrijednosti (`catch (invalid_argument e)`) umjesto po `const` referenci - gubi se polimorfizam i radi nepotrebna kopija.
- `multiplyByScalar` koji mijenja ulazni vektor (prima ga po ne-const referenci) umjesto da vrati novi - zadatak traži operaciju, ne mutaciju.
- Akumulator `T rezultat;` bez inicijalizacije za `int`/`double` sadrži smeće - treba `T rezultat = T();` (ili `{}`).
- Ispisivanje `cout << "a . c = " << dotProduct(a, c)` u jednom izrazu: dio teksta se ispiše prije nego što iznimka prekine izraz; zato se rezultat prvo spremi u varijablu pa ispiše.

**Napomene uz tekst zadatka**

Zadatak ne kaže jesu li metode statičke ni koji tip vektora se koristi; odabrano je `std::vector<T>` i statičke metode jer klasa nema stanje (alternativa s ne-statičkim metodama bila bi jednako ispravna). Tip iznimke nije zadan - odabran je `std::invalid_argument`. Main nije zadan pa je napisan tako da pokaže obje operacije i put iznimke.

---

<a id="t06a"></a>

### T06a · MatLista  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 6a.) · **Težina:** ★☆☆ lako
 — Jedna template klasa s dvije metode nad std::vector; jedini stvarni detalj je da se prosjek računa kao double, a ne cjelobrojno.

<blockquote markdown="1">

Napišite template klasu MatLista koja može pohraniti niz elemenata proizvoljnog tipa i sadrži funkciju koja dodaje element u listu i funkciju koja vraća broj elemenata većih od prosječne vrijednosti.

</blockquote>

**Ključni pojmovi:** template klasa, std::vector kao spremnik, prosjek kao double, std::count_if + lambda, const metode, rubni slučaj prazne liste

**Ideja rješenja**

Klasa `MatLista<T>` interno drži `vector<T>`, pa nema ručnog upravljanja memorijom (nema `new`/`delete`, rule of three nije potreban). Metoda `dodaj(const T&)` samo radi `push_back`. Ključna odluka je da se `prosjek()` računa u `double` varijabli: da se zbroj dijelio kao `T`, za `MatLista<int>` bi `(2+3+4+10)/4` dalo 4 umjesto 4.75 i rezultat bi bio krivi (2 umjesto 1). `brojVecihOdProsjeka()` izračuna prosjek jednom, a zatim pomoću `std::count_if` i lambde koja hvata prosjek po vrijednosti prebroji elemente koji su strogo veći. Prazna lista je posebno obrađena: `prosjek()` vraća 0.0, a brojač 0, jer nema elemenata. Za lijep ispis dodan je `friend operator<<`. U `main`-u se klasa demonstrira s `int` (dva primjera, jedan s necijelim prosjekom), s `double` i s praznom listom.

**Rješenje** — datoteka `03_Template/T06a_matlista.cpp`

```cpp
// ============================================================
// Zadatak T06a - MatLista   (Template, zadatak 6a)
// Tezina: * (lako)
// Pojmovi: template klasa, std::vector kao spremnik, prosjek kao
//          double, std::count_if + lambda, const metode, rubni
//          slucaj prazne liste
// ------------------------------------------------------------
// Template klasa MatLista<T> pohranjuje niz elemenata proizvoljnog
// (brojevnog) tipa. Metoda dodaj() dodaje element na kraj liste, a
// brojVecihOdProsjeka() vraca koliko je elemenata strogo vece od
// prosjecne vrijednosti svih elemenata (prosjek se racuna kao double).
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

template <typename T>
class MatLista {
private:
    vector<T> elementi;   // vector sam brine o memoriji -> nema new/delete

public:
    // Dodavanje elementa na kraj liste. Prima const referencu da se
    // element ne kopira dva puta (za velike tipove to je vazno).
    void dodaj(const T& x) { elementi.push_back(x); }

    size_t velicina() const { return elementi.size(); }

    // Prosjek se racuna kao double, inace bi za MatLista<int> dijeljenje
    // 13 / 4 dalo 3 umjesto 3.25 (cjelobrojno dijeljenje!).
    // Prazna lista nema prosjek -> vracamo 0.0 (dogovor, dokumentiran).
    double prosjek() const {
        if (elementi.empty()) return 0.0;
        double suma = 0.0;
        for (const T& x : elementi)
            suma += x;
        return suma / elementi.size();
    }

    // Broj elemenata STROGO vecih od prosjeka.
    // count_if prolazi kroz sve elemente i broji one za koje lambda
    // vrati true; lambda "hvata" prosjek po vrijednosti ([p]).
    // Za praznu listu vraca 0 (nema elemenata pa nema ni vecih).
    size_t brojVecihOdProsjeka() const {
        if (elementi.empty()) return 0;
        double p = prosjek();
        return count_if(elementi.begin(), elementi.end(),
                        [p](const T& x) { return x > p; });
    }

    // Ispis u obliku [1, 2, 3] - friend jer je lijevi operand ostream.
    friend ostream& operator<<(ostream& os, const MatLista& l) {
        os << "[";
        for (size_t i = 0; i < l.elementi.size(); ++i) {
            if (i > 0) os << ", ";
            os << l.elementi[i];
        }
        return os << "]";
    }
};

int main() {
    // cijeli brojevi: prosjek = (3+7+1+9+5)/5 = 5.0 -> veci su 7 i 9
    MatLista<int> li;
    li.dodaj(3);
    li.dodaj(7);
    li.dodaj(1);
    li.dodaj(9);
    li.dodaj(5);
    cout << "Lista int:    " << li << endl;
    cout << "Prosjek:      " << li.prosjek() << endl;
    cout << "Vecih od prosjeka: " << li.brojVecihOdProsjeka() << endl;

    // prosjek nije cijeli broj: (2+3+4+10)/4 = 4.75 -> veci je samo 10
    // (da se prosjek racunao kao int, dobili bismo 4 i krivi rezultat 2)
    MatLista<int> li2;
    li2.dodaj(2);
    li2.dodaj(3);
    li2.dodaj(4);
    li2.dodaj(10);
    cout << "\nLista int:    " << li2 << endl;
    cout << "Prosjek:      " << li2.prosjek() << endl;
    cout << "Vecih od prosjeka: " << li2.brojVecihOdProsjeka() << endl;

    // realni brojevi: prosjek = (1.5+2.5+4.0+8.0)/4 = 4.0 -> veci je 8.0
    MatLista<double> ld;
    ld.dodaj(1.5);
    ld.dodaj(2.5);
    ld.dodaj(4.0);
    ld.dodaj(8.0);
    cout << "\nLista double: " << ld << endl;
    cout << "Prosjek:      " << ld.prosjek() << endl;
    cout << "Vecih od prosjeka: " << ld.brojVecihOdProsjeka() << endl;

    // rubni slucaj: prazna lista -> 0 elemenata vecih od prosjeka
    MatLista<double> prazna;
    cout << "\nPrazna lista: " << prazna << endl;
    cout << "Vecih od prosjeka: " << prazna.brojVecihOdProsjeka() << endl;

    return 0;
}
```

**Ispis programa**

```text
Lista int:    [3, 7, 1, 9, 5]
Prosjek:      5
Vecih od prosjeka: 2

Lista int:    [2, 3, 4, 10]
Prosjek:      4.75
Vecih od prosjeka: 1

Lista double: [1.5, 2.5, 4, 8]
Prosjek:      4
Vecih od prosjeka: 1

Prazna lista: []
Vecih od prosjeka: 0
```

**Na što paziti (česte greške na kolokviju)**

- Cjelobrojni prosjek: `suma / n` gdje su oboje `int` odbacuje decimale; rješenje zbraja u `double` i dijeli kao `double`.
- Dijeljenje s nulom za praznu listu (`0/0`); rješenje provjerava `empty()` i vraća 0.
- Računanje prosjeka iznova u svakoj iteraciji petlje umjesto jednom prije brojanja.
- Zaboravljen `const` na metodama koje ne mijenjaju listu (`prosjek`, `brojVecihOdProsjeka`, `velicina`).
- Predaja elementa po vrijednosti u `dodaj` umjesto `const T&`.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main() niti definira što se događa s praznom listom; odabrano je da prazna lista ima prosjek 0.0 i 0 elemenata većih od prosjeka (dokumentirano u komentaru). "Veći od prosjeka" tumačeno kao strogo veći (>).

---

<a id="t06b"></a>

### T06b · SafeArray<T, N>  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 6b.) · **Težina:** ★★☆ srednje
 — Template s non-type parametrom, iznimka u at(), const/non-const parovi metoda i begin()/end() koji moraju biti ispravni da range-for i STL algoritmi rade - više povezanih zahtjeva, ali svaki je sam po sebi jednostavan.

<blockquote markdown="1">

Napišite template klasu `SafeArray<T, N>` (fiksne duljine). Implementirati:

- size_t size() const,
- T& at(size_t) koji baca std::out_of_range.
- operator[] bez provjere granica,
- begin(), end() za range-based for.
- Metodu fill(const T& value) koja vraća novopopunjeno polje.

</blockquote>

**Ključni pojmovi:** template s non-type parametrom (size_t N), iznimke (std::out_of_range), operator[] const i non-const, begin()/end() za range-based for, static_assert, const metode

**Ideja rješenja**

`SafeArray<T, N>` ima dva parametra predloška: tip `T` i `size_t N` (non-type parametar), pa je veličina poznata u vrijeme prevođenja i podatke drži obično C-polje `T data[N]{}` (`{}` inicijalizira sve elemente na `T()`). Zato nema dinamičke memorije, kopiranje po vrijednosti je automatski ispravno i rule of three nije potreban. `size()` samo vraća `N`. `at(i)` provjerava `i >= N` i baca `std::out_of_range` s porukom koja sadrži indeks i dopušteni raspon; `operator[]` pristupa bez provjere. Obje metode imaju const i non-const verziju da rade i nad `const` objektom (vraćanje `T&` omogućuje `a.at(1) = 100`). `begin()`/`end()` vraćaju obične pokazivače `T*` (`data` i `data + N`) što je dovoljno za range-based for, ali i za STL algoritme poput `std::sort`. `fill(value)` je `const` metoda koja stvara novi `SafeArray`, popuni ga sa `std::fill` i vrati ga po vrijednosti - `this` se ne mijenja, kako zadatak kaže ("vraća novopopunjeno polje"). `static_assert(N > 0)` sprječava besmisleno polje duljine 0.

**Rješenje** — datoteka `03_Template/T06b_safe_array.cpp`

```cpp
// ============================================================
// Zadatak T06b - SafeArray<T, N>   (Template, zadatak 6b)
// Tezina: ** (srednje)
// Pojmovi: template klasa s non-type parametrom (std::size_t N),
//          iznimke (std::out_of_range), operator[] s const i non-const
//          verzijom, begin()/end() za range-based for, static_assert
// ------------------------------------------------------------
// Template klasa SafeArray<T, N> je polje FIKSNE duljine N (N je
// parametar predloska, poznat u vrijeme prevodjenja). Nudi size(),
// at() koji provjerava granice i baca std::out_of_range, operator[]
// bez provjere, begin()/end() da radi range-based for petlja te
// fill(value) koji vraca NOVO polje popunjeno zadanom vrijednoscu.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <string>
#include <cstddef>
#include <algorithm>

using namespace std;

// N je "non-type" parametar predloska: SafeArray<int, 5> i
// SafeArray<int, 10> su DVA razlicita tipa, a velicina se zna vec pri
// prevodjenju pa polje moze biti obicno C-polje (bez new/delete).
template <typename T, size_t N>
class SafeArray {
private:
    T data[N]{};   // {} -> svi elementi inicijalizirani na T() (npr. 0)

public:
    // polje duljine 0 nema smisla (T data[0] nije dopusteno)
    static_assert(N > 0, "SafeArray mora imati barem jedan element");

    // velicina je konstanta predloska - ne treba je pamtiti u clanu
    size_t size() const { return N; }

    // Pristup S provjerom granica: indeks izvan [0, N) -> iznimka.
    // Vraca referencu da se moze i citati i pisati: a.at(2) = 7;
    T& at(size_t i) {
        if (i >= N)
            throw out_of_range("SafeArray::at: indeks " + to_string(i) +
                               " izvan granica [0, " + to_string(N) + ")");
        return data[i];
    }
    // const verzija - da at() radi i nad const objektom (samo citanje)
    const T& at(size_t i) const {
        if (i >= N)
            throw out_of_range("SafeArray::at: indeks " + to_string(i) +
                               " izvan granica [0, " + to_string(N) + ")");
        return data[i];
    }

    // Pristup BEZ provjere (brzi, kao kod obicnog polja) - odgovornost
    // je na pozivatelju. Obje verzije (const i non-const) su potrebne.
    T& operator[](size_t i) { return data[i]; }
    const T& operator[](size_t i) const { return data[i]; }

    // Za range-based for kompajler trazi begin() i end(); obicni
    // pokazivaci T* su sasvim dobri iteratori nad C-poljem.
    // end() pokazuje na element IZA zadnjeg (data + N), ne na zadnji!
    T* begin() { return data; }
    T* end() { return data + N; }
    const T* begin() const { return data; }
    const T* end() const { return data + N; }

    // Vraca NOVO polje iste velicine popunjeno vrijednoscu value;
    // ovaj objekt (this) se NE mijenja - zato je metoda const.
    // (Tako pise u zadatku; std::array::fill za usporedbu mijenja
    // samo sebe i vraca void.)
    SafeArray fill(const T& value) const {
        SafeArray rezultat;
        std::fill(rezultat.begin(), rezultat.end(), value);
        return rezultat;   // kopira se po vrijednosti (nema dinamicke memorije)
    }

    // Ispis u obliku [1, 2, 3] - friend jer je lijevi operand ostream.
    friend ostream& operator<<(ostream& os, const SafeArray& a) {
        os << "[";
        for (size_t i = 0; i < N; ++i) {
            if (i > 0) os << ", ";
            os << a.data[i];
        }
        return os << "]";
    }
};

int main() {
    SafeArray<int, 5> a;
    cout << "size() = " << a.size() << endl;
    cout << "Prazno polje: " << a << endl;

    // operator[] bez provjere - pisanje
    for (size_t i = 0; i < a.size(); ++i)
        a[i] = static_cast<int>(i * i);
    cout << "Nakon a[i] = i*i: " << a << endl;

    // at() s provjerom - pisanje i citanje
    a.at(1) = 100;
    cout << "a.at(1) = " << a.at(1) << ", a[4] = " << a[4] << endl;

    // range-based for koristi begin()/end()
    cout << "Range-for: ";
    for (int x : a)
        cout << x << " ";
    cout << endl;

    // preko begin()/end() mozemo koristiti i STL algoritme
    sort(a.begin(), a.end());
    cout << "Sortirano:  " << a << endl;

    // indeks izvan granica -> at() baca std::out_of_range
    try {
        cout << "a.at(10) = ";
        cout << a.at(10) << endl;      // ne ispisuje se
    } catch (const out_of_range& e) {
        cout << "\nGreska: " << e.what() << endl;
    }

    // fill() vraca novo polje, original ostaje nepromijenjen
    SafeArray<int, 5> b = a.fill(7);
    cout << "b = a.fill(7): " << b << endl;
    cout << "a (nepromijenjen): " << a << endl;

    // radi i za druge tipove i velicine; const objekt koristi const verzije
    const SafeArray<string, 3> imena = SafeArray<string, 3>().fill("ana");
    cout << "imena = " << imena << ", imena.at(2) = " << imena.at(2)
         << ", size = " << imena.size() << endl;

    return 0;
}
```

**Ispis programa**

```text
size() = 5
Prazno polje: [0, 0, 0, 0, 0]
Nakon a[i] = i*i: [0, 1, 4, 9, 16]
a.at(1) = 100, a[4] = 16
Range-for: 0 100 4 9 16 
Sortirano:  [0, 4, 9, 16, 100]
a.at(10) = 
Greska: SafeArray::at: indeks 10 izvan granica [0, 5)
b = a.fill(7): [7, 7, 7, 7, 7]
a (nepromijenjen): [0, 4, 9, 16, 100]
imena = [ana, ana, ana], imena.at(2) = ana, size = 3
```

**Na što paziti (česte greške na kolokviju)**

- `end()` koji vraća `data + N - 1` (zadnji element) umjesto `data + N` (iza zadnjeg) - range-for tada preskače zadnji element.
- Provjera granica napisana kao `i < 0 || i >= N` - `size_t` je neoznačen pa `i < 0` nikad nije istina (a kompajler uz -Werror to i odbija).
- Zaboravljene const verzije `at`, `operator[]`, `begin`/`end`, pa kod ne radi nad `const SafeArray`.
- `fill` koji mijenja `this` i vraća `void` (kao `std::array::fill`) - zadatak traži novo polje kao rezultat.
- Neinicijalizirano polje `T data[N];` pa ispis novog objekta daje smeće; rješenje koristi `T data[N]{}`.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main(). "fill(const T& value) koja vraća novopopunjeno polje" tumačeno (prema uputi) kao metoda koja vraća NOVI SafeArray popunjen vrijednošću, dok objekt nad kojim je pozvana ostaje nepromijenjen - zato je metoda const; razlika prema std::array::fill dokumentirana je u komentaru. Uz traženi `T& at(size_t)` dodana je i const verzija, kao i const verzije operator[] i begin()/end(), da klasa radi nad const objektima.

---

<a id="t07"></a>

### T07 · Matrix (unos, ispis, operator+)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 7.) · **Težina:** ★★☆ srednje
 — Template klasa s više povezanih zahtjeva: konstruktor s početnom vrijednošću, unos preko istream& (radi i s cin i s ifstream), ispis te operator+ koji baca iznimku. Nema teške semantike, ali kombinira predloške, tokove i iznimke.

<blockquote markdown="1">

Napišite template klasu Matrix koja predstavlja dvodimenzionalnu matricu. Klasa treba sadržavati:

- Konstruktor koji prima broj redaka i stupaca te inicijalizira matricu zadanom vrijednošću.
- Metode za ispis i unos vrijednosti u matricu (može biti čitanje sa konzole ili iz datoteke).
- Metodu operator+ za zbrajanje matrica. Operator operator+ treba baciti iznimku ako matrice nemaju jednake dimenzije.

</blockquote>

**Ključni pojmovi:** template klasa, vector<vector<T>> kao spremnik, unos iz istream& (cin i ifstream), preopterećenje operator+, iznimke (std::invalid_argument, std::runtime_error), try/catch

**Ideja rješenja**

Klasa `Matrix<T>` čuva dimenzije `redaka` i `stupaca` te elemente u `vector<vector<T>>`; konstruktor `Matrix(r, c, init = T{})` odmah stvara `r` redaka po `c` elemenata s vrijednošću `init`, a `vector` sam upravlja memorijom pa nije potrebno pravilo trojke.

Ključna odluka je da metoda `unos(istream&)` prima **referencu na općeniti ulazni tok**: `cin` i `ifstream` su oba `istream`, pa isti kod čita i s konzole i iz datoteke (u `main` se prvo čita 2x3 matrica s `cin`, a zatim datoteka `T07_matrica.txt` čiji prvi redak sadrži dimenzije). Ako čitanje nekog elementa ne uspije, baca se `runtime_error`. Simetrično, `ispis(ostream& = cout)` ispisuje redak po redak i radi i za `ofstream`.

`operator+` je `const` član koji prima `const Matrix&`, prvo provjerava jednakost dimenzija i baca `invalid_argument` s porukom koja sadrži obje dimenzije, a inače vraća **novu** matricu po vrijednosti sa zbrojevima po elementima. U `main` je demonstriran svaki zahtjev, uključujući uhvaćenu iznimku pri zbrajanju 2x3 i 3x2 te `Matrix<double>` kao dokaz da predložak radi za više tipova.

**Rješenje** — datoteka `03_Template/T07_matrix_basic.cpp`

```cpp
// ============================================================
// Zadatak T07 - Matrix (unos, ispis, operator+)   (Template, zadatak 7)
// Tezina: ** (srednje)
// Pojmovi: template klasa, vector<vector<T>> kao spremnik, unos iz
//          istream& (isti kod za cin i ifstream), ispis u ostream&,
//          operator+ koji baca iznimku (std::invalid_argument),
//          std::runtime_error, try/catch
// ------------------------------------------------------------
// Template klasa Matrix<T> je matrica r x c. Konstruktor popunjava sve
// elemente zadanom vrijednoscu, unos(istream&) cita elemente s konzole
// ILI iz datoteke (cin i ifstream su oba istream), ispis(ostream&) ih
// ispisuje redak po redak, a operator+ zbraja dvije matrice i baca
// iznimku ako im dimenzije nisu jednake.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

template <typename T>
class Matrix {
private:
    size_t redaka, stupaca;
    vector<vector<T>> el;   // el[i][j] = element u i-tom retku i j-tom stupcu

public:
    // r redaka, c stupaca, svi elementi = init (podrazumijevano T{}, za int 0).
    // vector sam upravlja memorijom pa nam ne treba pravilo trojke.
    Matrix(size_t r, size_t c, const T& init = T{})
        : redaka(r), stupaca(c), el(r, vector<T>(c, init)) {}

    size_t rows() const { return redaka; }
    size_t cols() const { return stupaca; }

    // Unos iz BILO KOJEG ulaznog toka: cin i ifstream su oba istream, pa
    // isti kod cita i s konzole i iz datoteke. Elementi se citaju redak po
    // redak; ako podataka nema dovoljno (ili nisu brojevi), bacamo iznimku.
    void unos(istream& is) {
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                if (!(is >> el[i][j]))
                    throw runtime_error("Matrix::unos: neuspjelo citanje elementa (" +
                                        to_string(i) + "," + to_string(j) + ")");
    }

    // Ispis redak po redak. os je podrazumijevano cout, ali moze biti i
    // ofstream - ispis u datoteku ide istim kodom.
    void ispis(ostream& os = cout) const {
        for (size_t i = 0; i < redaka; ++i) {
            for (size_t j = 0; j < stupaca; ++j) {
                if (j > 0) os << ' ';
                os << el[i][j];
            }
            os << '\n';
        }
    }

    // Zbrajanje po elementima. Vraca NOVU matricu po vrijednosti, operande
    // ne mijenja (zato const). Razlicite dimenzije nemaju smisla -> iznimka.
    Matrix operator+(const Matrix& d) const {
        if (redaka != d.redaka || stupaca != d.stupaca)
            throw invalid_argument("Matrix::operator+: dimenzije ne odgovaraju (" +
                                   to_string(redaka) + "x" + to_string(stupaca) + " i " +
                                   to_string(d.redaka) + "x" + to_string(d.stupaca) + ")");
        Matrix rez(redaka, stupaca);
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                rez.el[i][j] = el[i][j] + d.el[i][j];
        return rez;
    }
};

int main() {
    try {
        // 1) unos s konzole (cin je istream)
        Matrix<int> a(2, 3);
        cout << "Unesite elemente matrice 2x3 (6 cijelih brojeva):" << endl;
        a.unos(cin);
        cout << "Matrica a (s konzole):" << endl;
        a.ispis();

        // 2) unos iz datoteke (ifstream je takodjer istream): prvi redak
        //    datoteke sadrzi dimenzije, zatim slijede elementi
        ifstream dat("T07_matrica.txt");
        if (!dat)
            throw runtime_error("ne mogu otvoriti datoteku T07_matrica.txt");
        size_t r, c;
        if (!(dat >> r >> c))
            throw runtime_error("neispravne dimenzije u datoteci");
        Matrix<int> b(r, c);
        b.unos(dat);
        cout << "Matrica b (iz datoteke, " << b.rows() << "x" << b.cols() << "):" << endl;
        b.ispis();

        // 3) zbrajanje matrica jednakih dimenzija
        Matrix<int> zbroj = a + b;
        cout << "a + b:" << endl;
        zbroj.ispis();

        // 4) razlicite dimenzije -> operator+ baca iznimku
        Matrix<int> d(3, 2, 1);
        cout << "Matrica d (3x2, sve jedinice):" << endl;
        d.ispis();
        try {
            Matrix<int> los = a + d;
            cout << "Ovo se nece ispisati." << endl;
            los.ispis();
        } catch (const invalid_argument& e) {
            cout << "Greska: " << e.what() << endl;
        }

        // 5) isti predlozak radi i za druge tipove
        Matrix<double> e(2, 2, 0.5);
        Matrix<double> f = e + e;
        cout << "Matrix<double> e + e:" << endl;
        f.ispis();
    } catch (const exception& e) {
        // greske pri citanju (datoteka, neispravan unos)
        cout << "Greska: " << e.what() << endl;
        return 1;
    }
    return 0;
}
```

**Ispis programa** (ulaz: `1 2 3\n4 5 6\n`)

```text
Unesite elemente matrice 2x3 (6 cijelih brojeva):
Matrica a (s konzole):
1 2 3
4 5 6
Matrica b (iz datoteke, 2x3):
10 20 30
40 50 60
a + b:
11 22 33
44 55 66
Matrica d (3x2, sve jedinice):
1 1
1 1
1 1
Greska: Matrix::operator+: dimenzije ne odgovaraju (2x3 i 3x2)
Matrix<double> e + e:
1 1
1 1
```

**Na što paziti (česte greške na kolokviju)**

- Pisanje dvije odvojene metode za unos (jedna za `cin`, jedna za datoteku) s kopiranim kodom; rješenje koristi jednu metodu `unos(istream&)` koja pokriva oba slučaja.
- `operator+` koji mijenja lijevi operand ili vraća referencu na lokalni objekt; ovdje je `const` član i vraća novu matricu po vrijednosti.
- Zaboravljena provjera dimenzija (ili provjera samo redaka) pa se indeksira izvan granica; rješenje provjerava i retke i stupce prije zbrajanja i baca iznimku.
- Nepohvatana iznimka koja ruši program: u `main` se `invalid_argument` hvata u unutarnjem `try/catch`, a greške čitanja u vanjskom.
- Ne provjeravanje uspjeha `is >> el[i][j]` (tiho ostavljanje smeća u matrici); rješenje baca `runtime_error`.

**Napomene uz tekst zadatka**

Zadatak ne propisuje tip iznimke u `operator+`; odabran je `std::invalid_argument`. Zadatak kaže da unos može biti s konzole ili iz datoteke; napravljene su obje varijante kroz jednu metodu `unos(istream&)`. Format datoteke nije zadan, pa je odabran: prvi redak `r c`, zatim elementi po recima. Datoteka `T07_matrica.txt` koju kod čita nije postojala u mapi (postojeći .cpp je bio iz WIP commita) - sada je kreirana.

---

<a id="t08"></a>

### T08 · Matrix<T> (at, transpose, operator<<)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 8.) · **Težina:** ★★☆ srednje
 — Template klasa s više metoda i dva tipa iznimki (`out_of_range` u `at`, `invalid_argument` u `operator+`), transponiranjem i friend `operator<<`. Svaki dio je jednostavan, ali ih treba pravilno povezati i paziti na const-ispravnost.

<blockquote markdown="1">

Napravite generičku (template) klasu `Matrix<T>` koja predstavlja pravokutnu matricu dinamičnih dimenzija. Implementirajte:

- Konstruktor Matrix(size_t r, size_t c, const T& init = T{}) stvara matricu s r redaka i c stupaca te sve elemente postavlja na vrijednost init.
- Metode rows() i cols() vraćaju broj redaka i broj stupaca.
- Metoda at(size_t i, size_t j) vraća referencu na element uz provjeru granica; ako su i ili j izvan raspona, treba baciti std::out_of_range.
- Preopteretite operator+ za zbrajanje dviju matrica istih dimenzija. Ako dimenzije ne odgovaraju, bacite std::invalid_argument.
- Implementirajte metodu transpose() koja vraća transponiranu matricu.
- Preopteretite operator<< za tablični ispis matrice (svaki redak u novom retku, elementi razdvojeni razmakom).

U main funkciji demonstrirajte zbrajanje, transponiranje i ispisivanje s `Matrix<int>`.

</blockquote>

**Ključni pojmovi:** template klasa, std::vector<T> (row-major, indeks i*c+j), at() s provjerom granica + std::out_of_range, operator+ + std::invalid_argument, transpose(), friend operator<<

**Ideja rješenja**

`Matrix<T>` čuva `redaka`, `stupaca` i sve elemente u **jednom** `vector<T>` duljine `r*c`; element `(i, j)` je na indeksu `i*stupaca + j` (row-major). Konstruktor `Matrix(size_t r, size_t c, const T& init = T{})` u inicijalizacijskoj listi stvara `data(r*c, init)`, pa nema `new`/`delete` ni pravila trojke.

`at(i, j)` prvo poziva privatnu pomoćnu `provjeri(i, j)` koja baca `std::out_of_range` ako je `i >= redaka` ili `j >= stupaca`, a zatim vraća **referencu** (pa se element može i čitati i pisati: `a.at(i, j) = v`). Postoji i `const` verzija da `at` radi nad `const` matricom.

`operator+` je `const` član: provjeri dimenzije, baci `std::invalid_argument`, inače zbroji vektore element po element (isti raspored u memoriji znači iste indekse) i vrati novu matricu. `transpose()` je također `const` i vraća novu matricu `c x r` u kojoj element `(i, j)` odlazi na `(j, i)`. `operator<<` je `friend` jer mu je lijevi operand `ostream`, ispisuje svaki redak u novom retku s razmacima između elemenata i vraća `os` radi ulančavanja. U `main` se s `Matrix<int>` demonstrira zbrajanje, transponiranje (i dvostruko transponiranje koje vraća original), pisanje kroz `at`, obje iznimke te `const Matrix<double>`.

**Rješenje** — datoteka `03_Template/T08_matrix_full.cpp`

```cpp
// ============================================================
// Zadatak T08 - Matrix<T> (at, transpose, operator<<)   (Template, zadatak 8)
// Tezina: ** (srednje)
// Pojmovi: template klasa, std::vector<T> kao spremnik (r*c elemenata,
//          "row-major" indeksiranje i*c+j), at() s provjerom granica
//          (std::out_of_range) u const i non-const verziji, operator+
//          koji baca std::invalid_argument, transpose(), friend operator<<
// ------------------------------------------------------------
// Template klasa Matrix<T> je pravokutna matrica r x c. Konstruktor sve
// elemente postavlja na init (podrazumijevano T{}), rows()/cols() vracaju
// dimenzije, at(i, j) vraca referencu uz provjeru granica, operator+
// zbraja matrice istih dimenzija, transpose() vraca novu transponiranu
// matricu, a operator<< ispisuje matricu tablicno (redak po redak).
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <cstddef>

using namespace std;

template <typename T>
class Matrix {
private:
    size_t redaka, stupaca;
    vector<T> data;   // svih r*c elemenata u JEDNOM vektoru, redak po redak:
                      // element (i, j) je na indeksu i*stupaca + j

    string dim() const { return to_string(redaka) + "x" + to_string(stupaca); }

    // zajednicka provjera granica za obje verzije at()
    void provjeri(size_t i, size_t j) const {
        if (i >= redaka || j >= stupaca)
            throw out_of_range("Matrix::at: indeks (" + to_string(i) + ", " +
                               to_string(j) + ") izvan raspona matrice " + dim());
    }

public:
    // r redaka, c stupaca, svi elementi = init. T{} je "nula" tipa T
    // (0 za int, 0.0 za double, "" za string). vector sam upravlja
    // memorijom pa nam ne trebaju destruktor ni pravilo trojke.
    Matrix(size_t r, size_t c, const T& init = T{})
        : redaka(r), stupaca(c), data(r * c, init) {}

    size_t rows() const { return redaka; }
    size_t cols() const { return stupaca; }

    // Pristup S provjerom granica. Vraca REFERENCU da se element moze i
    // citati i mijenjati: m.at(0, 1) = 5;
    T& at(size_t i, size_t j) {
        provjeri(i, j);
        return data[i * stupaca + j];
    }
    // const verzija - da at() radi i nad const matricom (samo citanje)
    const T& at(size_t i, size_t j) const {
        provjeri(i, j);
        return data[i * stupaca + j];
    }

    // Zbrajanje po elementima. Vraca NOVU matricu po vrijednosti, operande
    // ne mijenja (zato const). Razlicite dimenzije -> std::invalid_argument.
    Matrix operator+(const Matrix& d) const {
        if (redaka != d.redaka || stupaca != d.stupaca)
            throw invalid_argument("Matrix::operator+: dimenzije ne odgovaraju (" +
                                   dim() + " i " + d.dim() + ")");
        Matrix rez(redaka, stupaca);
        for (size_t k = 0; k < data.size(); ++k)   // isti raspored -> isti indeksi
            rez.data[k] = data[k] + d.data[k];
        return rez;
    }

    // Transponirana matrica ima dimenzije c x r: element (i, j) prelazi
    // na mjesto (j, i). Ovaj objekt se ne mijenja - vraca se nova matrica.
    Matrix transpose() const {
        Matrix t(stupaca, redaka);
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                t.at(j, i) = at(i, j);
        return t;
    }

    // Tablicni ispis: svaki redak u novom retku, elementi odvojeni razmakom.
    // friend jer je lijevi operand ostream (ne moze biti clanska funkcija),
    // a treba pristup privatnim clanovima.
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        for (size_t i = 0; i < m.redaka; ++i) {
            for (size_t j = 0; j < m.stupaca; ++j) {
                if (j > 0) os << ' ';
                os << m.data[i * m.stupaca + j];
            }
            os << '\n';
        }
        return os;   // vracamo tok da se moze ulancavati: cout << a << b;
    }
};

int main() {
    // 3x2 matrica; konstruktor je popuni nulama, a mi je preko at()
    // popunimo brojevima 1..6
    Matrix<int> a(3, 2);
    int v = 1;
    for (size_t i = 0; i < a.rows(); ++i)
        for (size_t j = 0; j < a.cols(); ++j)
            a.at(i, j) = v++;
    cout << "a (" << a.rows() << "x" << a.cols() << "):\n" << a;

    // treci argument konstruktora: sve elemente postavi na 10
    Matrix<int> b(3, 2, 10);
    cout << "b (3x2, sve 10):\n" << b;

    // zbrajanje matrica istih dimenzija
    Matrix<int> zbroj = a + b;
    cout << "a + b:\n" << zbroj;

    // transponiranje: 3x2 -> 2x3
    Matrix<int> t = a.transpose();
    cout << "transpose(a) (" << t.rows() << "x" << t.cols() << "):\n" << t;
    cout << "transpose(transpose(a)):\n" << t.transpose();

    // citanje i pisanje preko at()
    cout << "a.at(2, 1) = " << a.at(2, 1) << endl;
    a.at(2, 1) = 60;
    cout << "nakon a.at(2, 1) = 60:\n" << a;

    // indeks izvan raspona -> at() baca std::out_of_range
    try {
        cout << "Pokusaj a.at(3, 0)..." << endl;
        a.at(3, 0) = 99;
        cout << "Ovo se nece ispisati." << endl;
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // razlicite dimenzije (3x2 + 2x3) -> operator+ baca std::invalid_argument
    try {
        cout << "Pokusaj a + transpose(a)..." << endl;
        Matrix<int> los = a + t;
        cout << "Ovo se nece ispisati.\n" << los;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // isti predlozak radi i za druge tipove; const objekt koristi const at()
    const Matrix<double> d(2, 2, 1.5);
    cout << "d (const Matrix<double>, sve 1.5):\n" << d;
    cout << "d.at(1, 1) = " << d.at(1, 1) << endl;

    return 0;
}
```

**Ispis programa**

```text
a (3x2):
1 2
3 4
5 6
b (3x2, sve 10):
10 10
10 10
10 10
a + b:
11 12
13 14
15 16
transpose(a) (2x3):
1 3 5
2 4 6
transpose(transpose(a)):
1 2
3 4
5 6
a.at(2, 1) = 6
nakon a.at(2, 1) = 60:
1 2
3 4
5 60
Pokusaj a.at(3, 0)...
Greska: Matrix::at: indeks (3, 0) izvan raspona matrice 3x2
Pokusaj a + transpose(a)...
Greska: Matrix::operator+: dimenzije ne odgovaraju (3x2 i 2x3)
d (const Matrix<double>, sve 1.5):
1.5 1.5
1.5 1.5
d.at(1, 1) = 1.5
```

**Na što paziti (česte greške na kolokviju)**

- Zamjena indeksa u row-major formuli (`j*redaka + i` umjesto `i*stupaca + j`) daje ispremiješanu matricu; rješenje formulu koristi na jednom mjestu i komentira je.
- `at()` koji vraća kopiju (`T`) umjesto reference pa `m.at(i,j) = x` ne mijenja matricu; ovdje se vraća `T&` (i `const T&` za const objekt).
- Provjera granica samo za jedan indeks ili sa `>` umjesto `>=`; rješenje provjerava `i >= redaka || j >= stupaca`.
- `transpose()` koji stvori matricu istih dimenzija `r x c` umjesto `c x r`; ovdje je `Matrix t(stupaca, redaka)`.
- `operator<<` kao član klase (nemoguće jer je lijevi operand `ostream`) ili koji ne vraća `os`; rješenje ga definira kao `friend` s konvencionalnim potpisom.

**Napomene uz tekst zadatka**

Zadatak ne propisuje način spremanja elemenata; odabran je jedan `vector<T>` s row-major indeksiranjem (alternativa `vector<vector<T>>` je korištena u T07). `const` verzija `at()` nije izričito tražena, ali je dodana radi const-ispravnosti. Tekstovi poruka iznimki su vlastiti izbor.

---

<a id="t09"></a>

### T09 · Matrix (+, -, *)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 9.) · **Težina:** ★★☆ srednje
 — Predložak klase s tri aritmetička operatora, matričnim množenjem s tri ugniježđene petlje i iznimkama za neusklađene dimenzije; nema zahtjevne semantike ni zadanog maina, ali traži više povezanih koncepata (template, operatori, friend, iznimke).

<blockquote markdown="1">

Napišite predložak klase Matrix koja predstavlja 2D matricu. Klasa treba sadržavati funkcije za zbrajanje, oduzimanje i množenje matrica. Osigurajte da klasa radi za bilo koji numerički tip podataka.

</blockquote>

**Ključni pojmovi:** template klasa, preopterećenje operatora +, -, *, friend operator<< unutar predloška, iznimke (invalid_argument, out_of_range), vector<vector<T>> kao spremnik, static_assert + is_arithmetic

**Ideja rješenja**

`Matrix<T>` čuva dimenzije (`redaka`, `stupaca`) i elemente u `vector<vector<T>>`, pa memorijom upravlja `vector` i pravilo trojke nije potrebno. Konstruktor `Matrix(r, c, init)` puni matricu zadanom vrijednošću (podrazumijevano `T{}` = 0), a dodatni konstruktor iz `initializer_list<initializer_list<T>>` omogućuje pisanje `Matrix<int> a = {{1,2,3},{4,5,6}};` i baca `invalid_argument` ako retci nisu jednake duljine. Operatori `+` i `-` su `const` članske funkcije koje vraćaju **novu** matricu po vrijednosti; zajednička privatna pomoćna funkcija `provjeriIsteDimenzije` baca `invalid_argument` s porukom u obliku `2x3 i 3x2`. Operator `*` je pravo matrično množenje: provjerava `cols(A) == rows(B)`, rezultat je `rows(A) x cols(B)` inicijaliziran nulama, a element `rez[i][j]` se akumulira kao skalarni produkt i-tog retka lijeve i j-tog stupca desne (`rez[i][j] += a[i][k] * b[k][j]`). `operator()(i, j)` u const i ne-const verziji daje pristup elementu uz provjeru granica (`out_of_range`). `operator<<` je `friend` jer mu je lijevi operand `ostream`, a definiran je **unutar** predloška: tako svaka instanca `Matrix<T>` dobije svoj obični operator i izbjegava se komplicirana prethodna deklaracija predloška funkcije. `static_assert(is_arithmetic<T>::value, ...)` pretvara zahtjev "radi za numeričke tipove" u jasnu poruku prevoditelja ako netko pokuša `Matrix<string>`. `main` demonstrira sve operacije na `int` (uključujući `a*c` i `c*a` različitih dimenzija) i `double`, te zasebno hvata svaku iznimku.

**Rješenje** — datoteka `03_Template/T09_matrix_arithmetic.cpp`

```cpp
// ============================================================
// Zadatak T09 - Matrix (+, -, *)   (Template, zadatak 9)
// Tezina: ** (srednje)
// Pojmovi: template klasa, vector<vector<T>> kao spremnik, preopterecenje
//          operatora +, -, * (vracanje po vrijednosti, const metode),
//          friend operator<< definiran unutar predloska, iznimke
//          (std::invalid_argument, std::out_of_range), static_assert
//          s std::is_arithmetic, initializer_list konstruktor
// ------------------------------------------------------------
// Predlozak klase Matrix<T> je 2D matrica r x c za bilo koji numericki tip.
// Operatori + i - rade po elementima (matrice moraju biti jednakih
// dimenzija), operator * je matricno mnozenje (broj stupaca lijeve mora
// biti jednak broju redaka desne). Neusklacene dimenzije -> iznimka.
// main demonstrira rad s int i double te hvata iznimke.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <initializer_list>
#include <type_traits>

using namespace std;

template <typename T>
class Matrix {
    // "Radi za bilo koji numericki tip": za ne-numericki T (npr. string)
    // dobijemo jasnu poruku prevoditelja umjesto zbunjujuce greske u operatoru *.
    static_assert(is_arithmetic<T>::value, "Matrix<T>: T mora biti numericki tip");

    size_t redaka, stupaca;
    vector<vector<T>> el;   // el[i][j] = element u i-tom retku i j-tom stupcu
                            // vector sam upravlja memorijom -> ne treba pravilo trojke

    // Pomocne funkcije za poruke u iznimkama, npr. "2x3".
    string dim() const { return to_string(redaka) + "x" + to_string(stupaca); }

    // Zajednicka provjera za + i -: obje matrice moraju biti istih dimenzija.
    void provjeriIsteDimenzije(const Matrix& d, const char* op) const {
        if (redaka != d.redaka || stupaca != d.stupaca)
            throw invalid_argument(string("Matrix::operator") + op +
                                   ": dimenzije ne odgovaraju (" + dim() + " i " + d.dim() + ")");
    }

public:
    // r redaka, c stupaca, svi elementi = init (podrazumijevano T{}, tj. 0).
    Matrix(size_t r, size_t c, const T& init = T{})
        : redaka(r), stupaca(c), el(r, vector<T>(c, init)) {}

    // Konstruktor iz ugnijezdene liste, npr. Matrix<int> a = {{1,2},{3,4}};
    // Svi retci moraju imati jednak broj stupaca, inace iznimka.
    Matrix(initializer_list<initializer_list<T>> redovi)
        : redaka(redovi.size()), stupaca(redovi.size() ? redovi.begin()->size() : 0) {
        el.reserve(redaka);
        for (const auto& red : redovi) {
            if (red.size() != stupaca)
                throw invalid_argument("Matrix: svi retci moraju imati jednak broj stupaca");
            el.push_back(vector<T>(red));
        }
    }

    size_t rows() const { return redaka; }
    size_t cols() const { return stupaca; }

    // Pristup elementu m(i, j) uz provjeru granica. Dvije verzije:
    // const (samo citanje) i ne-const (vraca referencu pa se element moze mijenjati).
    const T& operator()(size_t i, size_t j) const {
        if (i >= redaka || j >= stupaca)
            throw out_of_range("Matrix::operator(): indeks (" + to_string(i) + "," +
                               to_string(j) + ") izvan matrice " + dim());
        return el[i][j];
    }
    T& operator()(size_t i, size_t j) {
        if (i >= redaka || j >= stupaca)
            throw out_of_range("Matrix::operator(): indeks (" + to_string(i) + "," +
                               to_string(j) + ") izvan matrice " + dim());
        return el[i][j];
    }

    // Zbrajanje i oduzimanje po elementima. Operatori su const (operande ne
    // mijenjaju) i vracaju NOVU matricu po vrijednosti.
    Matrix operator+(const Matrix& d) const {
        provjeriIsteDimenzije(d, "+");
        Matrix rez(redaka, stupaca);
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                rez.el[i][j] = el[i][j] + d.el[i][j];
        return rez;
    }

    Matrix operator-(const Matrix& d) const {
        provjeriIsteDimenzije(d, "-");
        Matrix rez(redaka, stupaca);
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < stupaca; ++j)
                rez.el[i][j] = el[i][j] - d.el[i][j];
        return rez;
    }

    // Matricno mnozenje: (r x n) * (n x c) = (r x c). Broj stupaca lijeve
    // matrice mora biti jednak broju redaka desne. Element rezultata je
    // skalarni produkt i-tog retka lijeve i j-tog stupca desne matrice.
    Matrix operator*(const Matrix& d) const {
        if (stupaca != d.redaka)
            throw invalid_argument("Matrix::operator*: dimenzije ne odgovaraju (" + dim() +
                                   " i " + d.dim() + "): broj stupaca lijeve mora biti "
                                   "jednak broju redaka desne");
        Matrix rez(redaka, d.stupaca);   // svi elementi su T{} = 0
        for (size_t i = 0; i < redaka; ++i)
            for (size_t j = 0; j < d.stupaca; ++j)
                for (size_t k = 0; k < stupaca; ++k)
                    rez.el[i][j] += el[i][k] * d.el[k][j];
        return rez;
    }

    // Ispis: friend jer je lijevi operand ostream (ne moze biti clanica).
    // Definiran UNUTAR predloska: svaka instanca Matrix<T> dobije svoj
    // obicni (ne-template) operator<<, pa nije potrebna prethodna deklaracija
    // predloska funkcije. Redak po redak, elementi odvojeni razmakom.
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        for (size_t i = 0; i < m.redaka; ++i) {
            for (size_t j = 0; j < m.stupaca; ++j) {
                if (j > 0) os << ' ';
                os << m.el[i][j];
            }
            os << '\n';
        }
        return os;
    }
};

int main() {
    // 1) cjelobrojne matrice
    Matrix<int> a = {{1, 2, 3},
                     {4, 5, 6}};          // 2x3
    Matrix<int> b = {{6, 5, 4},
                     {3, 2, 1}};          // 2x3
    Matrix<int> c = {{1, 2},
                     {3, 4},
                     {5, 6}};             // 3x2

    cout << "a (" << a.rows() << "x" << a.cols() << "):\n" << a;
    cout << "b (" << b.rows() << "x" << b.cols() << "):\n" << b;
    cout << "c (" << c.rows() << "x" << c.cols() << "):\n" << c;

    cout << "a + b:\n" << a + b;
    cout << "a - b:\n" << a - b;
    cout << "a * c (2x3 * 3x2 = 2x2):\n" << a * c;
    cout << "c * a (3x2 * 2x3 = 3x3):\n" << c * a;

    // 2) neusklacene dimenzije -> iznimke (svaka se hvata zasebno)
    try {
        Matrix<int> los = a + c;   // 2x3 + 3x2
        cout << "Ovo se nece ispisati.\n" << los;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    try {
        Matrix<int> los = a * b;   // 2x3 * 2x3: 3 != 2
        cout << "Ovo se nece ispisati.\n" << los;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    try {
        int x = a(5, 0);   // indeks izvan matrice -> iznimka prije ispisa
        cout << "a(5,0) = " << x << '\n';
    } catch (const out_of_range& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    try {
        Matrix<int> los = {{1, 2, 3}, {4, 5}};   // retci razlicite duljine
        cout << "Ovo se nece ispisati.\n" << los;
    } catch (const invalid_argument& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // 3) isti predlozak radi i za realne brojeve
    Matrix<double> d = {{0.5, 1.5},
                        {2.5, 3.5}};
    Matrix<double> e(2, 2, 2.0);   // 2x2, svi elementi 2.0
    e(0, 0) = 1.0;                 // ne-const operator() vraca referencu

    cout << "d:\n" << d;
    cout << "e:\n" << e;
    cout << "d + e:\n" << d + e;
    cout << "d - e:\n" << d - e;
    cout << "d * e:\n" << d * e;

    return 0;
}
```

**Ispis programa**

```text
a (2x3):
1 2 3
4 5 6
b (2x3):
6 5 4
3 2 1
c (3x2):
1 2
3 4
5 6
a + b:
7 7 7
7 7 7
a - b:
-5 -3 -1
1 3 5
a * c (2x3 * 3x2 = 2x2):
22 28
49 64
c * a (3x2 * 2x3 = 3x3):
9 12 15
19 26 33
29 40 51
Greska: Matrix::operator+: dimenzije ne odgovaraju (2x3 i 3x2)
Greska: Matrix::operator*: dimenzije ne odgovaraju (2x3 i 2x3): broj stupaca lijeve mora biti jednak broju redaka desne
Greska: Matrix::operator(): indeks (5,0) izvan matrice 2x3
Greska: Matrix: svi retci moraju imati jednak broj stupaca
d:
0.5 1.5
2.5 3.5
e:
1 2
2 2
d + e:
1.5 3.5
4.5 5.5
d - e:
-0.5 -0.5
0.5 1.5
d * e:
3.5 4
9.5 12
```

**Na što paziti (česte greške na kolokviju)**

- Množenje matrica nije množenje po elementima: uvjet je `cols(A) == rows(B)`, rezultat je `rows(A) x cols(B)` i treba treća petlja po `k`. Rješenje to eksplicitno provjerava i akumulira u nulama inicijaliziranu matricu.
- Vraćanje rezultata operatora po referenci na lokalnu varijablu (visi pokazivač) ili mijenjanje lijevog operanda; ovdje su operatori `const` i vraćaju po vrijednosti.
- `operator<<` kao članska funkcija ne može raditi jer je lijevi operand `ostream`; deklaracija `friend` za predložak izvan klase zahtijeva `template<> ... operator<< <>` sintaksu, što se lako pogriješi. Definicija friend funkcije unutar predloška to zaobilazi.
- Zaboraviti provjeru dimenzija pa pristupati izvan `vector`-a (nedefinirano ponašanje umjesto iznimke). Rješenje baca `invalid_argument` prije ikakvog pristupa elementima.
- Ispis `cout << "x = " << a(5,0)` ispiše prefiks prije nego iznimka pukne; vrijednost se prvo sprema u varijablu, a zatim ispisuje.

**Napomene uz tekst zadatka**

Zadatak ne daje `main()` ni očekivani ispis, pa je napisan vlastiti demonstracijski `main`. Nije rečeno što napraviti pri neusklađenim dimenzijama; prema uputi voditelja bacaju se iznimke (`std::invalid_argument`). "Osigurajte da klasa radi za bilo koji numerički tip" protumačeno je kao generički predložak + `static_assert(is_arithmetic<T>)`, što namjerno isključuje ne-aritmetičke tipove poput `std::complex` (ako bi to trebalo, dovoljno je obrisati jednu liniju). Konstruktor iz `initializer_list` i `operator()(i,j)` su dodani radi čitljivog testiranja, nisu izričito traženi. Napomena: `T07_matrica.txt` koji se pojavio u mapi kao untracked nije dio ovog zadatka (stvoren je istovremeno za zadatak T07).

---

<a id="t10"></a>

### T10 · Queue  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 10.) · **Težina:** ★★☆ srednje
 — Template klasa s iznimkama, ali ostvarena vezanom listom pa zahtijeva ispravno održavanje `head`/`tail` pokazivača i pravilo trojke (destruktor, kopirajući konstruktor, `operator=`).

<blockquote markdown="1">

Napišite template klasu Queue koja omogućava rad s redom. Klasa treba sadržavati:

- Metode enqueue, dequeue i front.
- Bacanje iznimke ako se pokušava dohvatiti element iz praznog reda.

</blockquote>

**Ključni pojmovi:** template klasa, jednostruko vezana lista (head/tail), pravilo trojke, iznimke (std::out_of_range), FIFO red

**Ideja rješenja**

Red je FIFO struktura: dodaje se na kraj, skida s početka. Da obje operacije budu O(1), red je ostvaren **jednostruko vezanom listom** s dva pokazivača: `head` (početak, odavde se skida) i `tail` (kraj, ovdje se dodaje) te brojačem `n` da `size()` bude O(1). `enqueue()` stvara novi čvor i veže ga iza `tail`; poseban je slučaj prazan red gdje novi čvor postaje i `head`. `dequeue()` kopira vrijednost prvog čvora, pomakne `head`, obriše stari čvor i vrati vrijednost; ako je red time ostao prazan, i `tail` se postavlja na `nullptr`. `front()` vraća `const T&` na prvi element. Provjera praznog reda je u privatnoj metodi koja baca `std::out_of_range`. Budući da klasa **posjeduje dinamički alocirane čvorove**, implementirano je pravilo trojke: destruktor zove `clear()`, kopirajući konstruktor gradi vlastite čvorove pozivima `enqueue()`, a `operator=` uz zaštitu od samopridruživanja prvo obriše stare čvorove pa kopira. `main` demonstrira FIFO redoslijed, neovisnost kopija, obje iznimke i rad s `std::string`.

**Rješenje** — datoteka `03_Template/T10_queue.cpp`

```cpp
// ============================================================
// Zadatak T10 - Queue   (Template, zadatak 10)
// Tezina: ** (srednje)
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
```

**Ispis programa**

```text
Prazan red? true
enqueue(10)  ->  front = 10, velicina = 1
enqueue(20)  ->  front = 10, velicina = 2
enqueue(30)  ->  front = 10, velicina = 3
enqueue(40)  ->  front = 10, velicina = 4
Skidanje s pocetka: 10 20 30 40 
Original prazan? true | kopija: 4 elemenata, front = 10 | druga: 4 elemenata, front = 10
Greska: dequeue(): red je prazan
Greska: front(): red je prazan
Na redu je: Ana
Posluzen(a): Ana
Na redu je: Marko, ceka jos 2
```

**Na što paziti (česte greške na kolokviju)**

- Bez pravila trojke kopija bi dijelila iste čvorove s originalom i destruktor bi ih obrisao dvaput (double free) – rješenje ima destruktor, kopirajući konstruktor i `operator=`.
- Zaboraviti `tail = nullptr` kad `dequeue()` isprazni red – sljedeći `enqueue()` bi pisao u obrisani čvor.
- Zaboraviti poseban slučaj praznog reda u `enqueue()` (`tail->next` na `nullptr` ruši program).
- U `clear()` pročitati `head->next` NAKON `delete head` – zapamtiti sljedeći čvor prije brisanja.
- `operator=` bez provjere `this != &d`: `q = q` bi obrisao izvor prije kopiranja.

**Napomene uz tekst zadatka**

Zadatak ne daje `main()` ni tip iznimke; odabran je `std::out_of_range`. `dequeue()` je implementiran tako da vraća skinuti element (prirodno za red), dok `std::queue` ima `pop()` bez povratne vrijednosti – u komentaru je to napomenuto. Red je namjerno ostvaren vezanom listom (a ne `std::deque`/`std::list`) da se pokaže rad s pokazivačima i pravilo trojke.

---

<a id="t11"></a>

### T11 · BoundedQueue<T, N> (kružni red)  <span class="badge d3">★★★ teško</span>

**Zadatak** (Template, 11.) · **Težina:** ★★★ teško
 — Kružni buffer s ne-tipskim template parametrom N traži ispravno modulo indeksiranje (head, count, kraj = (head+count)%N) i dvije različite standardne iznimke; lako je pogriješiti u uvjetu punog/praznog reda ili ostaviti front() bez provjere.

<blockquote markdown="1">

Definirajte template klasu `BoundedQueue<T, N>` – kružni red fiksne veličine.

- Implementirajte void push(const T&) (baca std::overflow_error ako je puna) i void pop() (baca std::underflow_error ako je prazna).
- Napišite T& front(), bool empty() const, bool full() const, size_t size() const.

U main demonstrirajte rad s `BoundedQueue<std::string,4>`.

</blockquote>

**Ključni pojmovi:** template s ne-tipskim parametrom (size_t N), kružni buffer / modulo indeksiranje, std::overflow_error i std::underflow_error, front() vraća referencu (T&), const metode, static_assert

**Ideja rješenja**

`BoundedQueue<T, N>` drži obično polje `T data[N]` (veličina je dio tipa pa nema `new`/`delete`, a time ni pravila trojke), indeks prvog elementa `head` i broj elemenata `count`. Kraj reda se ne pamti posebno nego se računa kao `(head + count) % N` – to je mjesto na koje `push()` upisuje novi element. `pop()` samo pomakne `head = (head + 1) % N` i smanji `count`; ništa se ne kopira, a oslobođeno mjesto na početku polja ponovno iskoristi sljedeći `push()` (kruženje). Stanje reda određuje isključivo `count`: `empty()` je `count == 0`, `full()` je `count == N`, pa nema klasične dvosmislenosti "head == tail". `push()` provjerava `full()` PRIJE upisa i baca `std::overflow_error`, `pop()` i `front()` provjeravaju `empty()` i bacaju `std::underflow_error`. `front()` vraća `T&` (uz `const` preopterećenje) pa se prvi element može mijenjati na mjestu – u main-u `red.front() += " (VIP)"`. Pomoćna metoda `ispisiSpremnik()` ispisuje fizički raspored polja da se vidi kako Luka i Maja završe na indeksima 0 i 1 iako su logički na kraju reda; `static_assert(N > 0)` odbija besmislenu veličinu već pri prevođenju.

**Rješenje** — datoteka `03_Template/T11_bounded_queue_circular.cpp`

```cpp
// ============================================================
// Zadatak T11 - BoundedQueue<T, N> (kruzni red)   (Template, zadatak 11)
// Tezina: *** (tesko)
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
```

**Ispis programa**

```text
Novi red: [] (0/4), prazan? true
push(Ana)  ->  [Ana] (1/4)
push(Marko)  ->  [Ana, Marko] (2/4)
push(Ivana)  ->  [Ana, Marko, Ivana] (3/4)
push(Petar)  ->  [Ana, Marko, Ivana, Petar] (4/4)
Pun? true, front = Ana, size = 4
Greska: push(): red je pun (N = 4)
Nakon 2x pop(): [Ivana, Petar] (2/4), front = Ivana
spremnik: [0]=- [1]=- [2]=Ivana [3]=Petar  head=2
push(Luka), push(Maja): [Ivana, Petar, Luka, Maja] (4/4)
spremnik: [0]=Luka [1]=Maja [2]=Ivana [3]=Petar  head=2
Nakon front() += " (VIP)": [Ivana (VIP), Petar, Luka, Maja] (4/4)
Praznjenje: Ivana (VIP) Petar Luka Maja  ->  [] (0/4), prazan? true
Greska: pop(): red je prazan
Greska: front(): red je prazan
Greska (runtime_error): push(): red je pun (N = 2)
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti modulo: `data[head + count]` ispada iz polja nakon prvog kruženja; rješenje svugdje koristi `% N`.
- Miješati uvjete punog i praznog reda (oba bi imala `head == tail` da se pamti indeks kraja); rješenje pamti `count` pa su `full()`/`empty()` trivijalni i jednoznačni.
- Zamijeniti iznimke: `push` u pun red je **overflow** (prelijevanje), `pop` iz praznog je **underflow** (podlijevanje); obje su u `<stdexcept>` i nasljeđuju `runtime_error`.
- Upisati element pa tek onda provjeriti punoću (red se pokvari), ili `pop()` napisati kao pomicanje svih elemenata (O(N) i gubi smisao kružnog buffera).
- `front()` bez provjere vraća referencu na "mrtav" podatak; rješenje baca `underflow_error`, a nudi i `const` verziju da radi nad `const` redom.

**Napomene uz tekst zadatka**

Zadatak ne kaže što `front()` radi nad praznim redom – odabrano je bacanje `std::underflow_error` (kao i `pop()`). Zadatak ne daje main; napisan je vlastiti prema uputi (napuni 4, 5. push -> iznimka, 2x pop, push opet radi kruženja, pražnjenje, pop/front nad praznim). Dodana je pomoćna metoda `ispisiSpremnik()` (nije tražena) samo radi vizualizacije kruženja indeksa te `static_assert(N > 0)`.

---

<a id="t12"></a>

### T12 · Red s ograničenom veličinom  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 12.) · **Težina:** ★★☆ srednje
 — Tekst zadatka ne traži kružni buffer (za razliku od T11), nego samo red s maksimalnom veličinom, enqueue/dequeue i iznimku kad je pun – to je razina Stack/Queue s iznimkama (T04/T10), pa je ** a ne ***.

<blockquote markdown="1">

Napisati template klasu koja predstavlja red (engl. queue). Implementirati potrebne funkcije. Red ima ograničenu maksimalnu veličinu, veličinu, funkcije za dodavanje na kraj reda (enqueue), skidanje elementa sa početka reda (dequeue). Ako red dosegne maksimalnu veličinu, funkcija za dodavanje elemenata treba baciti iznimku.

</blockquote>

**Ključni pojmovi:** template klasa, kružni buffer (modulo indeksiranje), vlastite klase iznimaka (nasljeđivanje std::runtime_error), friend operator<<, explicit konstruktor, const metode

**Ideja rješenja**

Maksimalna veličina zadaje se u konstruktoru (označen `explicit` da se `int` ne pretvara tiho u red). Elementi se čuvaju u **kružnom bufferu**: `std::vector<T>` fiksne veličine `kapacitet`, indeks `pocetak` prvog elementa i `brojElemenata`. Kraj reda nije poseban podatak nego se računa kao `(pocetak + brojElemenata) % kapacitet`. `enqueue()` prvo provjeri `full()` i baci `QueueFullException`, inače upiše element na indeks kraja i poveća brojač. `dequeue()` provjeri `empty()` (baca `QueueEmptyException`), kopira element s `pocetak`, pomakne `pocetak` za jedan **modulo kapacitet** (zato se oslobođeno mjesto na početku polja ponovno koristi, a ništa se ne pomiče – O(1)) i vrati element. `front()` vraća `const T&` prvog elementa. Iznimke su vlastite klase izvedene iz `std::runtime_error`, pa ih se može hvatati i posebno (`catch (const QueueFullException&)`) i općenito (`catch (const exception&)` zbog `what()`). `friend operator<<` ispisuje od početka prema kraju s istim modulo izrazom `spremnik[(pocetak + i) % kapacitet]`. `main` puni red do maksimuma, izaziva iznimku punog reda, pokazuje kruženje (nakon `dequeue` novi element stane, FIFO ostaje), prazni red, izaziva iznimke praznog reda i konstruktora s veličinom 0, te pokazuje `std::string` verziju.

**Rješenje** — datoteka `03_Template/T12_queue_bounded.cpp`

```cpp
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
```

**Ispis programa**

```text
Novi red: [] (0/3), prazan? true
enqueue(10)  ->  [10] (1/3)
enqueue(20)  ->  [10, 20] (2/3)
enqueue(30)  ->  [10, 20, 30] (3/3)
Pun? true, front = 10
Greska: enqueue(): red je pun (max 3)
dequeue() -> 10, sada [20, 30] (2/3)
enqueue(40) -> [20, 30, 40] (3/3)
dequeue() -> 20, sada [30, 40] (2/3)
enqueue(50) -> [30, 40, 50] (3/3)
Praznjenje: 30 40 50 -> [] (0/3)
Greska: dequeue(): red je prazan
Greska: front(): red je prazan
Greska: maksimalna velicina reda mora biti veca od 0
Cekaonica: [Ana, Marko] (2/2)
Greska: enqueue(): red je pun (max 2)
Na redu je: Ana, ostaje [Marko] (1/2)
```

**Na što paziti (česte greške na kolokviju)**

- Naivna izvedba s `vector::erase(begin())` je O(n) po `dequeue`; kružni buffer to rješava u O(1), ali se lako zaboravi `% kapacitet` pri pomicanju `pocetak` ili računanju kraja.
- Provjeru `full()` obaviti PRIJE upisa – inače se prepiše prvi element.
- Ispis (operator<<) ne smije ići od indeksa 0 do `brojElemenata`, nego od `pocetak` s modulo indeksiranjem – inače nakon kruženja ispisuje krivi redoslijed.
- Kapacitet 0 dovodi do dijeljenja s nulom u `% kapacitet` – konstruktor baca `invalid_argument`.
- Pisati `cout << q.dequeue() << q` u istom lancu `<<` – ovisi o redoslijedu evaluacije; rješenje prvo sprema rezultat `dequeue()` u varijablu.

**Napomene uz tekst zadatka**

Zadatak ne daje `main()`. Maksimalna veličina interpretirana je kao parametar konstruktora (alternativa bi bio non-type template parametar `template <typename T, size_t N>` s poljem `T data[N]`). „Implementirati potrebne funkcije“ interpretirano kao: `enqueue`, `dequeue` (vraća skinuti element), `front`, `size`, `maxSize`, `empty`, `full` i `operator<<`. Iznimka za prazan red i za kapacitet 0 nisu izričito tražene, ali su dodane jer bi inače ponašanje bilo nedefinirano; tipovi iznimaka su vlastite klase `QueueFullException`/`QueueEmptyException` (zadatak ne propisuje tip).

---

<a id="t13"></a>

### T13 · point i tangens  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 13.) · **Težina:** ★☆☆ lako
 — Jedna template struktura s dva člana i jedna obična funkcija koja dijeli y/x i baca iznimku kad je x == 0. Nema rubnih slučajeva osim provjere dijeljenja nulom.

<blockquote markdown="1">

Napišite template strukturu point (članovi x i y). Napišite funkciju tg koja vraća tangens u točki (za koordinate tipa double). Funkcija baca iznimku u slučaju nedefiniranog tangensa. U programu unesite koordinate i ispišite tangens, u slučaju iznimke ispišite poruku o greški.

Primjer unosa i ispisa:

```
-2.5
6
tan(-2.5, 6) = -2.4
```

Napomena: vrijednost tangensa je y/x.

</blockquote>

**Ključni pojmovi:** template struktura, instanciranje predloška (point<double>), bacanje iznimke, std::domain_error, try/catch po const referenci, provjera ulaza

**Ideja rješenja**

`point<T>` je template **struktura** pa su članovi `x` i `y` javni i program ih čita izravno (`cin >> p.x >> p.y`). Zadatak izričito traži tangens za koordinate tipa `double`, pa je `tg` obična (ne-template) funkcija koja prima `const point<double>&` i vraća `y / x`. Ključna odluka: dijeljenje nulom s `double` **ne ruši** program nego daje `inf`/`nan`, zato se `x == 0.0` provjerava ručno i baca se `std::domain_error` (standardna iznimka za argument izvan domene funkcije, izvedena iz `std::exception`). U `main`-u se poziv `tg(p)` nalazi u `try` bloku, rezultat se ispisuje u formatu `tan(-2.5, 6) = -2.4` (podrazumijevani format `cout`-a daje točno taj ispis), a u `catch (const domain_error& e)` ispisuje se `e.what()`. Dodana je i provjera neuspjelog unosa (`if (!(cin >> ...))`) da program ne radi s neinicijaliziranim vrijednostima.

**Rješenje** — datoteka `03_Template/T13_point_tg.cpp`

```cpp
// ============================================================
// Zadatak T13 - point i tangens   (Template, zadatak 13)
// Tezina: * (lako)
// Pojmovi: template struktura, obicna funkcija nad instancom
//          templata (point<double>), bacanje i hvatanje iznimke,
//          std::domain_error, provjera ulaza
// ------------------------------------------------------------
// Template struktura point<T> s clanovima x i y. Funkcija tg prima
// point<double> i vraca tangens y/x; ako je x == 0 tangens nije
// definiran pa se baca iznimka. main cita x i y, ispisuje
// "tan(x, y) = y/x", a u slucaju iznimke poruku o greski.
// ============================================================
#include <iostream>
#include <stdexcept>

using namespace std;

// Struktura: clanovi su javni (za razliku od klase), pa se
// koordinate mogu citati/pisati izravno (p.x, p.y).
template <typename T>
struct point {
    T x, y;
};

// Zadatak trazi tangens za koordinate tipa double, pa je tg obicna
// (ne-template) funkcija koja prima konkretnu instancu point<double>.
// const referenca: ne kopiramo i ne mijenjamo tocku.
double tg(const point<double>& p) {
    // Tangens = y/x nije definiran kad je x == 0 (dijeljenje nulom
    // s double ne rusi program nego daje inf/nan, zato provjeravamo sami).
    // domain_error je standardna iznimka za argument izvan domene funkcije.
    if (p.x == 0.0)
        throw domain_error("tangens nije definiran (x = 0)");
    return p.y / p.x;
}

int main() {
    point<double> p;

    // Unos koordinata (format kao u primjeru: svaka koordinata u svom retku)
    if (!(cin >> p.x >> p.y)) {
        cout << "Greska: neispravan unos koordinata." << endl;
        return 1;
    }

    // Poziv koji moze baciti iznimku stavljamo u try blok;
    // hvatamo po const referenci da izbjegnemo kopiranje i "slicing".
    try {
        double t = tg(p);
        cout << "tan(" << p.x << ", " << p.y << ") = " << t << endl;
    }
    catch (const domain_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
tan(-2.5, 6) = -2.4
Greska: tangens nije definiran (x = 0)
```

**Na što paziti (česte greške na kolokviju)**

- Osloniti se da će dijeljenje nulom baciti iznimku: s `double` to se NE događa (dobije se `inf`), iznimku moramo baciti sami.
- Zaboraviti `#include <stdexcept>` za `domain_error`/`runtime_error`.
- Hvatati iznimku po vrijednosti (`catch (domain_error e)`) umjesto po `const&` - nepotrebno kopiranje i mogući slicing.
- Pisati `tg` kao član strukture i onda zaboraviti `const`; ovdje je obična funkcija s `const point<double>&` parametrom.
- Ispisati rezultat u pogrešnom formatu (npr. `setprecision` daje `-2.40000`); podrazumijevani `cout` ispisuje `-2.4` kao u primjeru.

**Napomene uz tekst zadatka**

Primjer unosa nema tekstualne upite (samo dva broja u zasebnim recima), pa program ne ispisuje prompt prije unosa. Nije rečeno koju iznimku baciti - odabran je `std::domain_error` s porukom; `runtime_error` bi bio jednako prihvatljiv.

---

<a id="t14"></a>

### T14 · double_gt_k (specijalizacija za char)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Template, 14.) · **Težina:** ★★☆ srednje
 — Kombinira template funkciju, dva STL algoritma (find + for_each s lambdom), iznimku i eksplicitnu specijalizaciju templata čiji potpis mora točno odgovarati primarnom predlošku. Nijedan dio nije težak sam po sebi, ali ih je nekoliko i specijalizacija je česta točka pogreške.

<blockquote markdown="1">

Napišite template funkciju double_gt_k koja prima vektor vec i vrijednost k. Funkcija treba udvostručiti vrijednost svakog elementa u vektoru koji je veći od vrijednosti k. Koristiti funkcije standardne biblioteke. Ako vrijednost k nije pronađena u vektoru, funkcija treba baciti iznimku std::runtime_error s porukom ”Vrijednost k nije pronađena u vektoru”. Napišite specijalizaciju za char koja samo baca iznimku s porukom o krivom tipu podataka. U main funkciji testirajte funkciju i implementirajte obradu izuzetaka.

</blockquote>

**Ključni pojmovi:** template funkcija, eksplicitna specijalizacija templata (template<>), std::find, std::for_each + lambda, iznimke (runtime_error, invalid_argument), try/catch

**Ideja rješenja**

Primarni predložak `template <typename T> void double_gt_k(vector<T>& vec, T k)` prima vektor **po referenci** (jer ga mijenja) i vrijednost `k`. Najprije `std::find(vec.begin(), vec.end(), k)` provjerava postoji li `k`; ako vrati `end()`, baca se `std::runtime_error("Vrijednost k nije pronadjena u vektoru")`. Zatim `std::for_each` s lambdom `[&k](T& x){ if (x > k) x *= 2; }` udvostručuje elemente veće od `k` *na mjestu* – lambda prima element po referenci `T&`, inače bi mijenjala kopiju. Eksplicitna specijalizacija piše se kao `template <> void double_gt_k<char>(vector<char>&, char)` – ključna riječ `template<>` i **identičan potpis** kao primarni predložak uz `T = char`; tijelo samo baca `std::invalid_argument` s porukom o krivom tipu. Parametri specijalizacije su bez imena da ne bi bilo upozorenja o nekorištenim parametrima. `main` ima četiri `try` bloka: `int` (k postoji), `double` (k postoji), `int` s nepostojećim `k` (hvata `runtime_error`) i `char` (poziva se specijalizacija). Iznimke se hvataju po `const` referenci na `std::exception` odnosno `std::runtime_error`.

**Rješenje** — datoteka `03_Template/T14_double_gt_k.cpp`

```cpp
// ============================================================
// Zadatak T14 - double_gt_k (specijalizacija za char)   (Template, zadatak 14)
// Tezina: ** (srednje)
// Pojmovi: template funkcija, eksplicitna specijalizacija templata,
//          std::find, std::for_each + lambda, iznimke (runtime_error),
//          try/catch
// ------------------------------------------------------------
// Template funkcija double_gt_k(vec, k) udvostrucuje svaki element vektora
// koji je veci od k. Ako k uopce nije u vektoru, baca std::runtime_error.
// Specijalizacija za char samo baca iznimku o krivom tipu podataka.
// main testira int, double, slucaj kad k ne postoji i char - sve uz try/catch.
// ============================================================
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

// Opci (primarni) template: radi za svaki T koji podrzava == , > i *= 2.
// Vektor se predaje po referenci jer ga funkcija MIJENJA.
template <typename T>
void double_gt_k(vector<T>& vec, T k) {
    // 1) std::find vraca end() ako element nije pronadjen -> iznimka.
    if (find(vec.begin(), vec.end(), k) == vec.end())
        throw runtime_error("Vrijednost k nije pronadjena u vektoru");

    // 2) std::for_each obilazi sve elemente; lambda prima element po
    //    referenci (T&) da bi ga mogla promijeniti "na mjestu".
    for_each(vec.begin(), vec.end(), [&k](T& x) {
        if (x > k)
            x *= 2;
    });
}

// Eksplicitna specijalizacija za char: template<> + isti potpis kao primarni
// template uz T = char. Za char "udvostrucavanje" nema smisla, pa samo bacamo
// iznimku. Parametri su bez imena da prevoditelj ne javlja upozorenje o
// nekoristenim parametrima.
template <>
void double_gt_k<char>(vector<char>&, char) {
    throw invalid_argument("Krivi tip podataka: double_gt_k nije definirana za char");
}

// Pomocni ispis vektora (const referenca - samo cita).
template <typename T>
void ispisi(const string& naziv, const vector<T>& vec) {
    cout << naziv << ": ";
    for (const T& x : vec)
        cout << x << ' ';
    cout << '\n';
}

int main() {
    // 1) int: k = 3 postoji, elementi veci od 3 (5, 8, 5) se udvostrucuju
    vector<int> vi = {1, 5, 3, 8, 2, 5};
    try {
        ispisi("int prije", vi);
        double_gt_k(vi, 3);
        ispisi("int poslije", vi);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // 2) double: k = 2.5 postoji, samo 4.0 je veci -> 8.0
    vector<double> vd = {1.5, 2.5, 4.0, 0.5};
    try {
        ispisi("double prije", vd);
        double_gt_k(vd, 2.5);
        ispisi("double poslije", vd);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // 3) k ne postoji u vektoru -> runtime_error, vektor ostaje nepromijenjen
    try {
        double_gt_k(vi, 100);
        ispisi("int poslije (k = 100)", vi);
    } catch (const runtime_error& e) {
        cout << "Greska (runtime_error): " << e.what() << '\n';
    }

    // 4) char -> poziva se specijalizacija koja odmah baca iznimku
    vector<char> vc = {'a', 'b', 'c'};
    try {
        double_gt_k(vc, 'b');
        ispisi("char poslije", vc);
    } catch (const exception& e) {
        cout << "Greska (char): " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
int prije: 1 5 3 8 2 5 
int poslije: 1 10 3 16 2 10 
double prije: 1.5 2.5 4 0.5 
double poslije: 1.5 2.5 8 0.5 
Greska (runtime_error): Vrijednost k nije pronadjena u vektoru
Greska (char): Krivi tip podataka: double_gt_k nije definirana za char
```

**Na što paziti (česte greške na kolokviju)**

- Ručna `for` petlja umjesto STL algoritama – zadatak izričito traži funkcije standardne biblioteke (`std::find`, `std::for_each`/`std::transform`).
- Lambda koja prima element po vrijednosti (`T x`) pa mijenja kopiju – vektor ostaje nepromijenjen; treba `T& x`.
- Specijalizacija napisana bez `template<>` ili s drukčijim potpisom (npr. `const char&` umjesto `char`) – prevoditelj to ne prepoznaje kao specijalizaciju nego kao grešku/obično preopterećenje.
- Poziv `double_gt_k(vd, 2)` za `vector<double>` – dedukcija `T` daje `double` iz vektora i `int` iz `k`, pa je poziv dvosmislen; literal mora biti istog tipa (`2.0`) ili se `T` navede eksplicitno.
- Zaboravljena provjera postojanja `k` prije transformacije ili hvatanje iznimke po vrijednosti umjesto `const exception&`.

**Napomene uz tekst zadatka**

Poruka iz zadatka "Vrijednost k nije pronađena u vektoru" napisana je ASCII-jem ("pronadjena") jer izvorni kod smije sadržavati samo ASCII. Tip iznimke za char nije zadan – odabran je `std::invalid_argument` (poruka o krivom tipu podataka); `k` se prima po vrijednosti prema uputi voditelja. Nema zadanog main-a, pa je napisan vlastiti koji pokriva sve četiri situacije.

---

<a id="t15"></a>

### T15 · maxElement (iteratori)  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 15.) · **Težina:** ★☆☆ lako
 — Jedna kratka template funkcija koja omota `std::max_element`; jedini rubni slučaj je prazan raspon. Novost za studenta je da je template parametar tip iteratora i kako iz njega dobiti tip elementa.

<blockquote markdown="1">

Napišite predložak funkcije maxElement koja prima dva iteratora i vraća najveći element u rasponu koristeći algoritam std::max_element. Osigurajte da funkcija radi s različitim vrstama spremnika, poput std::vector i std::list.

</blockquote>

**Ključni pojmovi:** template funkcija nad iteratorima, std::max_element, std::iterator_traits, genericnost prema spremniku (vector, list, polje), iznimka za prazan raspon

**Ideja rješenja**

Predložak `template <typename It> typename iterator_traits<It>::value_type maxElement(It first, It last)` ima kao template parametar **tip iteratora**, a ne tip spremnika – zato ista funkcija radi za `vector<int>::iterator`, `list<double>::iterator`, `int*` (obično polje) i bilo koji podraspon. Tip elementa (povratni tip) dobiva se iz iteratora preko `std::iterator_traits<It>::value_type` (ispred mora stajati `typename` jer je to zavisni tip); alternativa u C++14+ je jednostavno `auto`. Tijelo prvo provjerava `first == last` i za prazan raspon baca `std::invalid_argument`, jer `std::max_element` tada vraća `last` koji se ne smije dereferencirati. Inače vraća `*max_element(first, last)` – algoritam vraća **iterator** na najveći element, pa ga dereferenciramo i vraćamo kopiju vrijednosti. `main` demonstrira `vector<int>`, `list<double>` (dvosmjerni iteratori bez `operator[]`), `vector<string>` (leksikografska usporedba), obično polje preko `std::begin/std::end`, podraspon `vi.begin(), vi.begin()+3` te prazan vektor u `try/catch`.

**Rješenje** — datoteka `03_Template/T15_max_element.cpp`

```cpp
// ============================================================
// Zadatak T15 - maxElement (iteratori)   (Template, zadatak 15)
// Tezina: * (lako)
// Pojmovi: template funkcija nad iteratorima, std::max_element,
//          std::iterator_traits, genericnost prema spremniku
//          (vector, list, polje), iznimka za prazan raspon
// ------------------------------------------------------------
// Predlozak funkcije maxElement(first, last) prima dva iteratora i vraca
// najveci element raspona [first, last) koristeci std::max_element.
// Radi s bilo kojim spremnikom (vector, list, obicno polje, ...).
// Prazan raspon nema najveci element -> baca se iznimka.
// ============================================================
#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Template parametar je TIP ITERATORA, ne tip spremnika - zato ista funkcija
// radi za vector<int>::iterator, list<double>::iterator, int* (polje) ...
// Tip elementa dobivamo iz iteratora preko std::iterator_traits
// (isto bi dao i "auto" povratni tip u C++14).
template <typename It>
typename iterator_traits<It>::value_type maxElement(It first, It last) {
    // std::max_element za prazan raspon vraca last, a *last se NE smije
    // dereferencirati -> prazan raspon prijavljujemo iznimkom.
    if (first == last)
        throw invalid_argument("Prazan raspon - nema najveceg elementa");

    // max_element vraca ITERATOR na najveci element, pa ga dereferenciramo
    // i vracamo kopiju vrijednosti.
    return *max_element(first, last);
}

int main() {
    // 1) std::vector<int> - iteratori s izravnim pristupom
    vector<int> vi = {3, 9, -2, 7, 9, 1};
    cout << "vector<int>     max = " << maxElement(vi.begin(), vi.end()) << '\n';

    // 2) std::list<double> - dvosmjerni iteratori (nema operator[], ali
    //    max_element treba samo ++ i *, pa radi jednako)
    list<double> ld = {2.5, -1.0, 8.25, 3.75};
    cout << "list<double>    max = " << maxElement(ld.begin(), ld.end()) << '\n';

    // 3) std::vector<string> - usporedba preko operator< za string (leksikografski)
    vector<string> vs = {"jabuka", "kruska", "banana", "sljiva"};
    cout << "vector<string>  max = " << maxElement(vs.begin(), vs.end()) << '\n';

    // 4) obicno polje - pokazivaci su takodjer iteratori (std::begin/std::end)
    int polje[] = {4, 12, 6, 12, 1};
    cout << "int polje       max = " << maxElement(begin(polje), end(polje)) << '\n';

    // 5) podraspon: samo prva tri elementa vektora vi (3, 9, -2)
    cout << "vi prva 3       max = " << maxElement(vi.begin(), vi.begin() + 3) << '\n';

    // 6) prazan raspon -> iznimka (rezultat prvo spremamo u varijablu da se
    //    u slucaju iznimke ne ispise "pola retka")
    vector<int> prazan;
    try {
        int m = maxElement(prazan.begin(), prazan.end());
        cout << "prazan vektor   max = " << m << '\n';
    } catch (const invalid_argument& e) {
        cout << "Greska (prazan vektor): " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
vector<int>     max = 9
list<double>    max = 8.25
vector<string>  max = sljiva
int polje       max = 12
vi prva 3       max = 9
Greska (prazan vektor): Prazan raspon - nema najveceg elementa
```

**Na što paziti (česte greške na kolokviju)**

- Template parametar postavljen na tip spremnika (`vector<T>&`) umjesto na tip iteratora – onda funkcija ne radi za `std::list` niti za podraspone, što zadatak izričito traži.
- Vraćanje iteratora umjesto elementa, ili zaboravljena dereferenca `*max_element(...)`.
- Nema provjere praznog raspona – `*max_element(first, last)` na praznom rasponu dereferencira `end()` (nedefinirano ponašanje).
- Ispuštena riječ `typename` ispred `iterator_traits<It>::value_type` – kod se ne prevodi jer je riječ o zavisnom tipu.
- Ručno pisanje petlje za traženje maksimuma umjesto zadanog algoritma `std::max_element`.

**Napomene uz tekst zadatka**

Zadatak ne kaže vraća li se element ili iterator – "vraća najveći element" protumačeno je kao vrijednost (kopija). Ponašanje za prazan raspon nije zadano; prema uputi voditelja baca se `std::invalid_argument`. Nema zadanog main-a, pa je napisan vlastiti s vector, list, string, poljem, podrasponom i praznim rasponom.

---

<a id="t16"></a>

### T16 · Box  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 16.) · **Težina:** ★☆☆ lako
 — Jedna template klasa s jednim članom i dvije trivijalne metode; jedini koncept je instanciranje predloška s različitim tipovima.

<blockquote markdown="1">

Napišite predložak (template) klase Box koja može pohraniti jedan element bilo kojeg tipa podataka. Klasa treba imati funkcije set() i get(). Kreirajte nekoliko objekata klase Box s različitim tipovima (npr. int, double, std::string) i demonstrirajte rad funkcija u main() funkciji.

</blockquote>

**Ključni pojmovi:** template klasa, set/get metode, const metoda, prijenos po const referenci, T() kao zadana vrijednost

**Ideja rješenja**

Klasa `Box<T>` ima jedan privatni član `T value`. Zadani konstruktor inicijalizira ga s `T()` (nula za brojeve, prazan string za `std::string`) da `Box<int> b;` ne sadrži smeće, a drugi konstruktor prima početnu vrijednost. `set()` prima `const T&` da se veliki tipovi ne kopiraju, a `get()` je `const` metoda koja vraća `const T&` — bez kopije, a pozivatelj ne može kroz referencu mijenjati sadržaj. Kompajler za svaki upotrijebljeni tip (`Box<int>`, `Box<double>`, `Box<string>`) generira zasebnu klasu. U `main()` se demonstrira `set()`/`get()` za sva tri tipa, korištenje `get()` unutar izraza (`bd.set(bd.get() * 2)`), implicitna pretvorba `"Pozdrav"` u `std::string` te poziv `get()` nad `const` objektom, što radi samo zato što je metoda označena kao `const`.

**Rješenje** — datoteka `03_Template/T16_box.cpp`

```cpp
// ============================================================
// Zadatak T16 - Box   (Template, zadatak 16)
// Tezina: * (lako)
// Pojmovi: template klasa, set/get metode, const metoda,
//          prijenos po const referenci, T() kao zadana vrijednost,
//          instanciranje templata (int, double, string)
// ------------------------------------------------------------
// Template klasa Box<T> cuva jedan element tipa T. set() postavlja
// vrijednost, get() je vraca. U main() se stvaraju Box<int>,
// Box<double> i Box<string> i demonstrira rad obje funkcije.
// ============================================================
#include <iostream>
#include <string>

using namespace std;

// T je "parametar tipa": kompajler za svaki upotrijebljeni tip
// (Box<int>, Box<double>, ...) generira zasebnu klasu.
template <typename T>
class Box {
private:
    T value;

public:
    // T() je vrijednost "nula" za brojeve, prazan string za std::string...
    // pa Box<int> b; ne ostavlja smece u value.
    Box() : value(T()) {}
    explicit Box(const T& v) : value(v) {}

    // const referenca: za velike tipove (string) izbjegavamo kopiranje.
    void set(const T& v) { value = v; }

    // const metoda: dohvat ne smije mijenjati objekt, pa get() radi i
    // nad const objektom. Vraca const referencu -> nema kopije, a
    // pozivatelj ne moze kroz nju promijeniti sadrzaj kutije.
    const T& get() const { return value; }
};

int main() {
    // Box<int>: prazna kutija, pa set()
    Box<int> bi;
    cout << "Box<int> prije set(): " << bi.get() << endl;   // 0 (T() = int() = 0)
    bi.set(42);
    cout << "Box<int> nakon set(42): " << bi.get() << endl;

    // Box<double>: vrijednost zadana u konstruktoru, pa promijenjena
    Box<double> bd(3.14);
    cout << "Box<double>: " << bd.get() << endl;
    bd.set(bd.get() * 2);                 // get() se moze koristiti u izrazu
    cout << "Box<double> nakon set(2 * 3.14): " << bd.get() << endl;

    // Box<string>: "Pozdrav" (const char*) implicitno postaje std::string
    Box<string> bs;
    bs.set("Pozdrav");
    cout << "Box<string>: " << bs.get()
         << " (duljina " << bs.get().size() << ")" << endl;

    // get() radi i nad const objektom jer je const metoda
    const Box<string> bc("Konstantna kutija");
    cout << "const Box<string>: " << bc.get() << endl;

    return 0;
}
```

**Ispis programa**

```text
Box<int> prije set(): 0
Box<int> nakon set(42): 42
Box<double>: 3.14
Box<double> nakon set(2 * 3.14): 6.28
Box<string>: Pozdrav (duljina 7)
const Box<string>: Konstantna kutija
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti `const` na `get()` — tada se `get()` ne može pozvati nad `const Box<T>` objektom (rješenje: `const T& get() const`).
- Pisati `template <typename T>` samo iznad klase, a onda kod definicije metoda izvan klase zaboraviti ponoviti `template <typename T>` i `Box<T>::` — ovdje su metode definirane unutar klase pa toga nema.
- Ostaviti član neinicijaliziran u zadanom konstruktoru; `value(T())` daje definiranu vrijednost za svaki tip.
- Primati parametar `set(T v)` po vrijednosti — radi, ali nepotrebno kopira `std::string`; ispravno je `const T&`.

---

<a id="t17"></a>

### T17 · Pair (usporedba)  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 17.) · **Težina:** ★☆☆ lako
 — Jedna template klasa s dva get-a i jednom usporedbom; nema rubnih slučajeva, samo se mora znati sintaksa predloška s dva parametra i friend operator<<.

<blockquote markdown="1">

Napišite predložak klase Pair koja pohranjuje par podataka bilo kojeg tipa. Implementirajte funkcije za dohvat prvog i drugog elementa te funkciju za usporedbu dva para. Osigurajte da klasa radi s različitim tipovima podataka, kao što su int, double, std::string, itd. Testirajte klasu s nekoliko različitih tipova podataka.

</blockquote>

**Ključni pojmovi:** template klasa s dva parametra tipa, zadani template argument, funkcija za usporedbu / operator==, const get metode, friend operator<< u templatu, template funkcija nad template klasom

**Ideja rješenja**

Klasa je `Pair<T1, T2 = T1>`: dva parametra tipa omogućuju i miješane parove (`Pair<int, string>`), a zadani argument `T2 = T1` dopušta kraći zapis `Pair<int>` umjesto `Pair<int, int>`. `getFirst()` i `getSecond()` su `const` metode koje vraćaju `const` referencu. Funkcija za usporedbu `isEqual(const Pair& other) const` vraća `true` kad su jednaki i prvi i drugi element — oslanja se na `operator==` tipova `T1` i `T2`, pa radi za `int`, `double`, `string`... `operator==` i `operator!=` su samo ljepši zapis iste usporedbe. `operator<<` je `friend` definiran unutar klase jer je lijevi operand `ostream`; definicijom unutar predloška izbjegava se komplicirana sintaksa friend-templata. Pomoćna template funkcija `usporedi(const Pair<T1,T2>&, const Pair<T1,T2>&)` pokazuje kako kompajler sam deducira `T1` i `T2` iz argumenata. U `main()` se testira `Pair<int>`, `Pair<double>`, `Pair<string>` (usporedba je osjetljiva na velika/mala slova) i `Pair<int, string>`.

**Rješenje** — datoteka `03_Template/T17_pair_compare.cpp`

```cpp
// ============================================================
// Zadatak T17 - Pair (usporedba)   (Template, zadatak 17)
// Tezina: * (lako)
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
```

**Ispis programa**

```text
a = (1, 2): prvi = 1, drugi = 2
(1, 2) i (1, 2) su jednaki
(1, 2) i (2, 1) su razliciti
(1.5, 2.25) i (1.5, 2.5) su razliciti
d1 != d2 ? da
(Ana, Ivo) i (Ana, Ivo) su jednaki
(Ana, Ivo) i (Ana, ivo) su razliciti
s1 == s2 ? da
m1 = (1, jedan), drugi element ima 5 slova
(1, jedan) i (1, jedan) su jednaki
(1, jedan) i (2, dva) su razliciti
```

**Na što paziti (česte greške na kolokviju)**

- Usporediti samo prvi element (ili samo drugi) — parovi su jednaki tek kad su jednaka OBA elementa (`first == other.first && second == other.second`).
- Zaboraviti `const` na metodi usporedbe i na parametru; tada se usporedba ne može pozvati nad `const` parovima niti s privremenim objektima.
- Pokušati definirati `operator<<` kao člansku funkciju — lijevi operand je `ostream`, pa mora biti slobodna (friend) funkcija.
- Pisati `Pair<int, string>` s jednim parametrom `template <typename T>` — s jednim parametrom oba elementa moraju biti istog tipa.
- Unutar template klase pisati `Pair<T1, T2>&` umjesto `Pair&` nije greška, ali `Pair` se unutar klase smije koristiti bez argumenata (injected class name).

**Napomene uz tekst zadatka**

Zadatak kaže "funkcija za usporedbu" bez preciziranja — odabrana je usporedba na jednakost (`isEqual`) uz `operator==`/`operator!=`, a ne leksikografski poredak. "Par podataka bilo kojeg tipa" protumačeno je kao dva neovisna parametra tipa `T1`, `T2` sa zadanim `T2 = T1`, pa rade i `Pair<int>` i `Pair<int, string>`.

---

<a id="t18"></a>

### T18 · Pair (getFirst, getSecond)  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 18.) · **Težina:** ★☆☆ lako
 — Najjednostavnija varijanta Pair-a: dva člana, konstruktor i dva get-a; jedini koncept je predložak s dva parametra tipa.

<blockquote markdown="1">

Napišite predložak (template) klase Pair koja pohranjuje dva elementa bilo kojih tipova. Klasa treba imati funkcije getFirst() i getSecond(). Kreirajte nekoliko objekata klase Pair s različitim tipovima podataka (npr. int i std::string) i ispišite vrijednosti tih objekata.

</blockquote>

**Ključni pojmovi:** template klasa s dva parametra tipa, const get metode, lista inicijalizacije, template funkcija nad template klasom, dedukcija argumenata templata

**Ideja rješenja**

Klasa `Pair<T1, T2>` ima privatne članove `T1 first` i `T2 second`; dva parametra tipa su nužna jer zadatak izričito traži elemente različitih tipova (`Pair<int, string>`). Konstruktor prima oba elementa po `const` referenci i puni članove kroz listu inicijalizacije (izravna konstrukcija umjesto zadani konstruktor + pridruživanje). `getFirst()` i `getSecond()` su `const` metode koje vraćaju `const T1&` odnosno `const T2&` — nema kopije, a par se izvana ne može promijeniti. Ispis je namjerno ostavljen izvan klase: template funkcija `ispisi(const string&, const Pair<T1,T2>&)` koristi isključivo javne get funkcije, a kompajler sam deducira `T1` i `T2` iz argumenta, pa se poziva samo `ispisi("p1", p1)`. U `main()` se stvaraju `Pair<int,string>`, `Pair<string,double>`, `Pair<int,int>`, `Pair<char,bool>` i `const Pair<string,string>`; posljednji pokazuje da get metode rade i nad `const` objektom, a zbrajanje `getFirst() + getSecond()` pokazuje da se vraćene vrijednosti mogu koristiti u izrazima.

**Rješenje** — datoteka `03_Template/T18_pair_get.cpp`

```cpp
// ============================================================
// Zadatak T18 - Pair (getFirst, getSecond)   (Template, zadatak 18)
// Tezina: * (lako)
// Pojmovi: template klasa s dva parametra tipa, const get metode,
//          konstruktor s listom inicijalizacije, template funkcija
//          nad template klasom, dedukcija argumenata templata
// ------------------------------------------------------------
// Template klasa Pair<T1, T2> cuva dva elementa (mogu biti razlicitih
// tipova). getFirst() i getSecond() vracaju elemente. U main() se
// stvaraju parovi Pair<int, string>, Pair<string, double>, ... i
// ispisuju im se vrijednosti pomocu get funkcija.
// ============================================================
#include <iostream>
#include <string>

using namespace std;

// Dva parametra tipa: prvi i drugi element smiju biti razlicitih tipova
// (npr. Pair<int, string>). Za isti tip pise se Pair<int, int>.
template <typename T1, typename T2>
class Pair {
private:
    T1 first;
    T2 second;

public:
    // Lista inicijalizacije: clanovi se izravno konstruiraju iz argumenata
    // (bez zadanog konstruktora + naknadnog pridruzivanja).
    // const referenca: bez kopiranja velikih tipova (string).
    Pair(const T1& f, const T2& s) : first(f), second(s) {}

    // const metode: dohvat ne mijenja par, pa rade i nad const objektom.
    // Vracaju const referencu -> nema kopije, a par se izvana ne moze
    // promijeniti kroz vracenu referencu.
    const T1& getFirst() const { return first; }
    const T2& getSecond() const { return second; }
};

// Template funkcija koja radi s bilo kojim Pair<T1, T2>: tipove T1 i T2
// kompajler sam izvodi iz argumenta (dedukcija), pa se poziva samo
// ispisi(p). Ispis ide iskljucivo preko javnih get funkcija.
template <typename T1, typename T2>
void ispisi(const string& ime, const Pair<T1, T2>& p) {
    cout << ime << ": prvi = " << p.getFirst()
         << ", drugi = " << p.getSecond() << endl;
}

int main() {
    // int i string: "jedan" (const char*) implicitno postaje std::string
    Pair<int, string> p1(1, "jedan");
    ispisi("p1 <int, string>", p1);

    // string i double
    Pair<string, double> p2("pi", 3.14159);
    ispisi("p2 <string, double>", p2);

    // dva ista tipa
    Pair<int, int> p3(10, 20);
    ispisi("p3 <int, int>", p3);
    cout << "  zbroj elemenata p3: " << p3.getFirst() + p3.getSecond() << endl;

    // char i bool
    Pair<char, bool> p4('A', true);
    cout << "p4 <char, bool>: prvi = " << p4.getFirst()
         << ", drugi = " << boolalpha << p4.getSecond() << endl;

    // get funkcije su const pa rade i nad const objektom
    const Pair<string, string> p5("ime", "prezime");
    ispisi("p5 const <string, string>", p5);
    cout << "  spojeno: " << p5.getFirst() + " " + p5.getSecond() << endl;

    return 0;
}
```

**Ispis programa**

```text
p1 <int, string>: prvi = 1, drugi = jedan
p2 <string, double>: prvi = pi, drugi = 3.14159
p3 <int, int>: prvi = 10, drugi = 20
  zbroj elemenata p3: 30
p4 <char, bool>: prvi = A, drugi = true
p5 const <string, string>: prvi = ime, drugi = prezime
  spojeno: ime prezime
```

**Na što paziti (česte greške na kolokviju)**

- Koristiti jedan parametar tipa `template <typename T>` — tada `Pair<int, string>` ne može postojati; trebaju dva parametra `T1` i `T2`.
- Zaboraviti `const` na `getFirst()`/`getSecond()` pa ih nije moguće pozvati nad `const Pair` objektom ili kroz `const` referencu u funkciji `ispisi`.
- Pisati konstruktor `Pair(T1 f, T2 s) { first = f; second = s; }` — radi, ali nepotrebno kopira i zahtijeva zadani konstruktor članova; ispravnije je `const T1&` + lista inicijalizacije.
- Kod template funkcije koja prima `Pair` zaboraviti navesti `Pair<T1, T2>` (izvan klase ime `Pair` bez argumenata nije tip).

---

<a id="t19"></a>

### T19 · Point (udaljenost od ishodišta)  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 19.) · **Težina:** ★☆☆ lako
 — Jedna template klasa s dva člana, konstruktorom i jednom const metodom koja računa sqrt(x*x+y*y) i baca iznimku u ishodištu. Jedini detalj vrijedan pažnje je redoslijed ispisa u slučaju iznimke.

<blockquote markdown="1">

Napišite predložak klase Point s članovima x i y. Dodajte funkciju distance_to_origin() koja vraća udaljenost točke od ishodišta koristeći formulu za euklidsku udaljenost. U slučaju da je točka na ishodištu, bacite iznimku s porukom.

Primjer unosa i ispisa:

```
Unesi x: 3
Unesi y: 4
Udaljenost od šishodita: 5
```

Napomena: Udaljenost se računa kao `sqrt(x*x + y*y)`.

</blockquote>

**Ključni pojmovi:** template klasa, const metoda, sqrt iz <cmath>, std::runtime_error s porukom, try/catch u main-u, redoslijed evaluacije lanca <<

**Ideja rješenja**

`Point<T>` ima privatne članove `x`, `y`, konstruktor s podrazumijevanim vrijednostima `T()` i gettere. Metoda `distance_to_origin()` je `const` (ne mijenja točku) i vraća `double` neovisno o `T`, jer je korijen realan broj (npr. `Point<int>(1,1)` ima udaljenost 1.41421). Prvo se provjerava `x == T() && y == T()` i u tom slučaju baca `std::runtime_error` s porukom; tek onda se računa `sqrt(dx*dx + dy*dy)` gdje su `dx`, `dy` eksplicitno pretvoreni u `double` (izbjegava int overflow i osigurava poziv `sqrt(double)` na svakom kompajleru). U `main`-u se čitaju `x` i `y` uz upite `Unesi x: ` / `Unesi y: `, konstruira `Point<double>` i u `try` bloku se udaljenost **najprije sprema u varijablu**, pa tek onda ispisuje - inače bi tekst `Udaljenost od ishodista: ` bio ispisan prije nego što metoda baci iznimku. Podrazumijevani format `cout`-a ispisuje `5`, a ne `5.0`, kako traži primjer.

**Rješenje** — datoteka `03_Template/T19_point_distance.cpp`

```cpp
// ============================================================
// Zadatak T19 - Point (udaljenost od ishodista)   (Template, zadatak 19)
// Tezina: * (lako)
// Pojmovi: template klasa, const metoda, sqrt iz <cmath>,
//          bacanje iznimke s porukom (std::runtime_error),
//          try/catch u main-u
// ------------------------------------------------------------
// Predlozak klase Point<T> s clanovima x i y. Metoda
// distance_to_origin() vraca euklidsku udaljenost sqrt(x*x + y*y)
// od ishodista; ako je tocka u ishodistu (x == 0 i y == 0) baca
// iznimku s porukom. main cita x i y i ispisuje udaljenost ili poruku.
// ============================================================
#include <iostream>
#include <stdexcept>
#include <cmath>

using namespace std;

template <typename T>
class Point {
private:
    T x, y;

public:
    // T() je "nula" za brojevne tipove -> radi i Point<int> p;
    Point(T x = T(), T y = T()) : x(x), y(y) {}

    T getX() const { return x; }
    T getY() const { return y; }

    // const: racunanje udaljenosti ne mijenja tocku.
    // Vraca double neovisno o T, jer sqrt daje realan broj
    // (npr. Point<int>(1, 1) ima udaljenost 1.41421...).
    double distance_to_origin() const {
        // Iznimka se baca PRIJE racunanja; runtime_error nosi poruku
        // koju main dohvaca preko e.what().
        if (x == T() && y == T())
            throw runtime_error("tocka je u ishodistu - udaljenost nije definirana");

        // Pretvorba u double prije mnozenja: izbjegava int overflow
        // i osigurava da se poziva sqrt(double) na svakom kompajleru.
        double dx = static_cast<double>(x);
        double dy = static_cast<double>(y);
        return sqrt(dx * dx + dy * dy);
    }
};

int main() {
    double x, y;

    cout << "Unesi x: ";
    cin >> x;
    cout << "Unesi y: ";
    cin >> y;

    if (!cin) {
        cout << "Greska: neispravan unos." << endl;
        return 1;
    }

    Point<double> p(x, y);

    // Udaljenost najprije spremimo u varijablu pa tek onda ispisujemo:
    // da je poziv unutar lanca "cout << ... << p.distance_to_origin()",
    // tekst "Udaljenost od ishodista: " bi se ispisao PRIJE bacanja iznimke
    // (C++17 lanac << evaluira slijeva nadesno) i poruka o greski bi bila
    // nalijepljena na isti redak.
    // cout po defaultu ispisuje 5 (a ne 5.0) za sqrt(25) -> format iz primjera
    try {
        double d = p.distance_to_origin();
        cout << "Udaljenost od ishodista: " << d << endl;
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
Unesi x: Unesi y: Udaljenost od ishodista: 5

Unesi x: Unesi y: Greska: tocka je u ishodistu - udaljenost nije definirana
```

**Na što paziti (česte greške na kolokviju)**

- Pisati `cout << "Udaljenost...: " << p.distance_to_origin()` - u C++17 lanac `<<` se evaluira slijeva nadesno pa se labela ispiše prije iznimke i poruka o grešci završi u istom retku; rješenje: prvo izračunaj u varijablu, pa ispiši.
- Zaboraviti `const` na `distance_to_origin()` (metoda ne mijenja objekt; bez `const` se ne može pozvati na `const Point`).
- Vratiti `T` umjesto `double` - za `Point<int>` bi se korijen odrezao na cijeli broj.
- Zaboraviti `#include <cmath>` (`sqrt`) ili `#include <stdexcept>` (`runtime_error`).
- Nametnuti `fixed`/`setprecision` pa ispisati `5.00000` umjesto `5` iz primjera.

**Napomene uz tekst zadatka**

Primjer u PDF-u ima tipfeler 'šishodita' - ispisuje se 'Udaljenost od ishodista' (ASCII, bez dijakritika). Nije zadano koji tip koristiti u main-u; odabran je `Point<double>` da rade i realni unosi, a za 3 i 4 ispis je `5` kao u primjeru. Vrsta iznimke nije zadana - korišten je `std::runtime_error` s porukom.

---

<a id="t20"></a>

### T20 · vektor (operator<<, operator*)  <span class="badge d1">★ lako</span>

**Zadatak** (Template, 20.) · **Težina:** ★☆☆ lako
 — Jedna template klasa i dva jednostavna operatora uz zadani main; jedina zamka je ispravna sintaksa friend `operator<<` u template klasi.

<blockquote markdown="1">

Napišite template klasu vektor i potrebne operatore tako da sljedeći program

```cpp
int main()
{
    vektor<int> v1(2,3), v2(3,4);
    cout << "skalarni produkt vektora" << v1 << "i" << v2 << "je" << v1 * v2 << endl;
}
```

pravilno ispisuje skalarni produkt vektora (u primjeru je skalarni produkt 18).

</blockquote>

**Ključni pojmovi:** template klasa, friend operator<< u template klasi, operator* kao skalarni produkt, zadani main, const metode

**Ideja rješenja**

Zadani `main` traži da postoji `vektor<int>` s konstruktorom od dvije koordinate, da se `v1 * v2` može ispisati kao broj i da se sam vektor može poslati u `cout`. Klasa `vektor<T>` čuva `x` i `y`, a `T operator*(const vektor&) const` vraća skalarni produkt `x1*x2 + y1*y2` - **broj tipa `T`**, ne vektor; za (2,3)·(3,4) to je `2*3 + 3*4 = 18`. `operator<<` mora biti slobodna (`friend`) funkcija jer je lijevi operand `ostream`; definiran je **unutar** template klase (tzv. hidden friend) pa kompajler za svaki `vektor<T>` generira običnu ne-template funkciju koja vidi privatne članove, čime se izbjegava komplicirana sintaksa s forward deklaracijom i `operator<< <>` koja je potrebna kad se friend template definira izvan klase. Vraća `ostream&` da se poziv može ulančavati u dugom izrazu iz `main`-a. Operator `*` ima veći prioritet od `<<`, pa se `v1 * v2` računa prije ispisa i zagrade nisu potrebne. Program ispisuje zadani tekst s vektorima u obliku `(2, 3)` i rezultatom 18.

**Rješenje** — datoteka `03_Template/T20_vektor_skalarni.cpp`

```cpp
// ============================================================
// Zadatak T20 - vektor (operator<<, operator*)   (Template, zadatak 20)
// Tezina: * (lako)
// Pojmovi: template klasa, friend operator<< u template klasi,
//          operator* kao skalarni produkt, zadani main, const metode
// ------------------------------------------------------------
// Template klasa vektor<T> s dvije koordinate. operator<< ispisuje
// vektor kao (x, y), a operator* vraca skalarni produkt (broj tipa T).
// Zadani main mora raditi bez izmjena i za (2,3)*(3,4) ispisati 18.
// ============================================================
#include <iostream>

using namespace std;

template <typename T>
class vektor {
private:
    T x, y;

public:
    // T() je "nula" za brojevne tipove -> radi i vektor<int> v;
    vektor(T x = T(), T y = T()) : x(x), y(y) {}

    // Skalarni produkt: x1*x2 + y1*y2 -> BROJ tipa T, ne vektor!
    // const: ne mijenja ni jedan operand; desni operand po const referenci.
    T operator*(const vektor& other) const {
        return x * other.x + y * other.y;
    }

    // friend jer je lijevi operand ostream (ne moze biti clanska funkcija).
    // Definiran UNUTAR template klase: za svaki vektor<T> kompajler
    // generira obicnu (ne-template) funkciju koja vidi privatne clanove.
    // Time izbjegavamo kompliciranu sintaksu (forward deklaracija +
    // "operator<< <>") potrebnu kad se friend template definira izvan klase.
    friend ostream& operator<<(ostream& os, const vektor& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }
};

// zadani main (bez izmjena)
int main()
{
    vektor<int> v1(2,3), v2(3,4);
    // v1 * v2 ima veci prioritet od << pa zagrade nisu potrebne
    cout << "skalarni produkt vektora" << v1 << "i" << v2 << "je" << v1 * v2 << endl;
}
```

**Ispis programa**

```text
skalarni produkt vektora(2, 3)i(3, 4)je18
```

**Na što paziti (česte greške na kolokviju)**

- `operator*` koji vraća `vektor` umjesto broja - tada bi se ispisao vektor, a ne skalarni produkt 18.
- Deklarirati `friend ostream& operator<<(ostream&, const vektor<T>&)` unutar klase, a definirati ga izvan kao obični template - to je *drugačija* (template) funkcija, pa friend ne vrijedi i pristup privatnim članovima ne prolazi ili linker javlja nedefinirani simbol. Rješenje: definicija unutar klase.
- `operator<<` koji vraća `void` ili `ostream` po vrijednosti - ulančavanje `cout << v1 << "i"` tada ne kompajlira.
- Zaboravljen `const` na `operator*` - radi u ovom mainu, ali ne bi radio nad `const` objektima ili privremenim vrijednostima.

**Napomene uz tekst zadatka**

Main je preuzet doslovno (samo uvučen). Stringovi u zadanom mainu nemaju razmake (`"skalarni produkt vektora" << v1 << "i" ...`), pa je ispis 'slijepljen': `skalarni produkt vektora(2, 3)i(3, 4)je18`. Prema uputi voditelja vektor se ispisuje kao `(2, 3)` bez dodatnih razmaka; alternativno bi `operator<<` mogao dodati razmake oko zagrada, ali `je18` bi ostalo slijepljeno u svakom slučaju jer je rezultat obični `int`.

---

## 4. Iznimke

`throw` / `try` / `catch`, standardne iznimke (`std::invalid_argument`, `std::runtime_error`, `std::out_of_range`, `std::logic_error`), validacija unosa.

<a id="i01"></a>

### I01 · Unos pozitivnih brojeva uz iznimke  <span class="badge d1">★ lako</span>

**Zadatak** (Iznimke, 1.) · **Težina:** ★☆☆ lako
 — Jedna funkcija za unos i jedna pomocna za validaciju stringa; jedini koncepti su bacanje i hvatanje iznimke te provjera znamenki. Nema klasa ni slozene semantike.

<blockquote markdown="1">

Napišite funkciju koji traži unos brojeva od korisnika i brojeve sprema u vektor. Korisnik unosi stringove. Ako korisnik unese nevažeći unos (npr. slovo umjesto broja) funkcija baca iznimku. Osigurajte da korisnik može unositi samo pozitivne cijele brojeve, a unos završava kada unese 0. U main funkciji ispišite vektor.

</blockquote>

**Ključni pojmovi:** iznimke (throw / try / catch), std::invalid_argument, validacija stringa (isdigit), std::stoi i std::out_of_range, vektor po referenci, redoslijed catch blokova

**Ideja rješenja**

Funkcija `unosBrojeva(vector<int>&)` u petlji cita string s `cin >> unos`, pretvara ga pomocnom funkcijom `pretvoriUBroj` u `int`, a rezultat 0 prekida petlju (0 se ne sprema). Vektor se prima **po referenci** pa `main` i nakon iznimke ima sve brojeve unesene prije greske i ispisuje ih u oba slucaja.

`pretvoriUBroj(const string&)` radi u tri koraka. (1) Provjera oblika: eventualni vodeci `-` pa barem jedna znamenka i nista drugo (`isdigit` uz cast u `unsigned char`); sve ostalo (slova, decimalni brojevi, `+5`, sam `-`, `-abc`) baca `invalid_argument` s porukom "'...' nije pozitivan cijeli broj". (2) Kad znamo da je string cijeli broj, primjenjuju se pravila zadatka: vodeci `-` znaci negativan broj (posebna poruka), a string dulji od jednog znaka koji pocinje nulom ("007", "00") baca iznimku "broj ne smije pocinjati nulom" - nula smije biti samo sama, kao signal za kraj. (3) `stoi` pretvara string u broj; njegov `out_of_range` (prevelik broj) hvatamo i **prevodimo** u nas `invalid_argument` s razumljivom porukom, pa iz funkcije prema `main`-u izlazi samo `invalid_argument`.

U `main`-u je poziv unutar `try`, a catch blokovi idu od izvedene klase (`invalid_argument`) prema baznoj (`exception`) jer bi obrnuti redoslijed "progutao" sve iznimke u prvom bloku. Bazni blok u praksi hvata samo `runtime_error` koji funkcija baca ako ulaz zavrsi bez unesene 0 (EOF, Ctrl+D), umjesto da se vrti u beskonacnoj petlji.

Nakon recenzije ispravljeno: (a) brojevi s vodecom nulom sada bacaju iznimku, kako trazi uputa voditelja ("nula-vodeci broj -> baci iznimku"); (b) sam znak `-` vise se ne prijavljuje kao "negativan broj" nego prolazi kroz provjeru oblika i dobiva tocnu poruku da nije cijeli broj.

**Rješenje** — datoteka `04_Iznimke/I01_unos_brojeva.cpp`

```cpp
// ============================================================
// Zadatak I01 - Unos pozitivnih brojeva uz iznimke   (Iznimke, zadatak 1)
// Tezina: * (lako)
// Pojmovi: iznimke (throw / try / catch), std::invalid_argument,
//          validacija stringa (isdigit), std::stoi, vektor po referenci,
//          redoslijed catch blokova (izvedena prije bazne)
// ------------------------------------------------------------
// Funkcija trazi od korisnika unos brojeva kao stringova i sprema ih u
// vektor. Dozvoljeni su samo pozitivni cijeli brojevi; unos zavrsava s 0.
// Nevazeci unos (slovo, negativan broj, decimalni broj, broj s vodecom
// nulom...) baca iznimku koju main hvata, a zatim ispisuje vektor s dotad
// unesenim brojevima.
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>     // isdigit
using namespace std;

// Pretvara uneseni string u nenegativan cijeli broj (0 je signal za kraj).
// Baca std::invalid_argument ako string nije ispravan unos.
int pretvoriUBroj(const string& s) {
    // 1) oblik: eventualni vodeci '-' pa barem jedna znamenka i NISTA drugo;
    //    tako otpadaju slova, decimalni brojevi, predznak '+', sam '-'...
    //    (cast u unsigned char: isdigit nije definiran za negativne vrijednosti
    //    char-a, npr. za znakove izvan ASCII-ja)
    size_t pocetak = (s[0] == '-') ? 1 : 0;
    if (pocetak == s.size())   // prazan string ili sam '-' - nema znamenki
        throw invalid_argument("'" + s + "' nije pozitivan cijeli broj");
    for (size_t i = pocetak; i < s.size(); ++i)
        if (!isdigit(static_cast<unsigned char>(s[i])))
            throw invalid_argument("'" + s + "' nije pozitivan cijeli broj");

    // 2) sada znamo da je s cijeli broj - provjeravamo dodatna pravila zadatka
    if (pocetak == 1)
        throw invalid_argument("negativni brojevi nisu dozvoljeni: " + s);
    if (s.size() > 1 && s[0] == '0')   // "007", "00": nula smije biti samo sama
        throw invalid_argument("broj ne smije pocinjati nulom: " + s);

    // 3) stoi sam baca std::out_of_range ako broj ne stane u int; tu iznimku
    //    "prevodimo" u nasu s razumljivom porukom (poruka od stoi je samo "stoi")
    try {
        return stoi(s);
    }
    catch (const out_of_range&) {
        throw invalid_argument("broj " + s + " je prevelik za int");
    }
}

// Vektor primamo po referenci: ako se dogodi iznimka, main i dalje
// ima sve brojeve koji su uneseni prije greske.
void unosBrojeva(vector<int>& brojevi) {
    string unos;
    while (true) {
        cout << "Unesite pozitivan cijeli broj (0 za kraj): ";
        if (!(cin >> unos))   // kraj ulaza bez 0 (npr. Ctrl+D) - ne vrtimo se u beskonacnost
            throw runtime_error("neocekivan kraj unosa, nije unesena 0");

        int broj = pretvoriUBroj(unos);   // moze baciti iznimku
        if (broj == 0)
            break;                        // 0 oznacava kraj unosa, ne sprema se
        brojevi.push_back(broj);
    }
}

void ispisi(const vector<int>& v) {
    cout << "Uneseni brojevi (" << v.size() << "): ";
    for (int x : v)
        cout << x << ' ';
    cout << endl;
}

int main() {
    vector<int> brojevi;

    try {
        unosBrojeva(brojevi);
        cout << "Unos uspjesno zavrsen." << endl;
    }
    catch (const invalid_argument& e) {   // nas nevazeci unos
        cout << "Greska u unosu: " << e.what() << endl;
    }
    catch (const exception& e) {          // ostalo, npr. runtime_error (kraj ulaza bez 0)
        // bazna klasa mora doci NAKON izvedene, inace bi "progutala" sve iznimke
        cout << "Greska: " << e.what() << endl;
    }

    // vektor ispisujemo u oba slucaja - i nakon iznimke sadrzi dotad unesene brojeve
    ispisi(brojevi);
    return 0;
}
```

**Ispis programa** (ulaz: `3\n8\n0\n`)

```text
== printf '3\n8\n0\n' ==
Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Unos uspjesno zavrsen.
Uneseni brojevi (2): 3 8 

== printf '5\n7\nabc\n' ==
Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Greska u unosu: 'abc' nije pozitivan cijeli broj
Uneseni brojevi (2): 5 7 

== printf '1\n99999999999\n0\n' ==
Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Greska u unosu: broj 99999999999 je prevelik za int
Uneseni brojevi (1): 1 

== printf '4\n-3\n0\n' ==
Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Greska u unosu: negativni brojevi nisu dozvoljeni: -3
Uneseni brojevi (1): 4 

== printf '5\n007\n0\n' (vodeca nula) ==
Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Greska u unosu: broj ne smije pocinjati nulom: 007
Uneseni brojevi (1): 5 

== printf '1\n-\n' (sam minus) ==
Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Greska u unosu: '-' nije pozitivan cijeli broj
Uneseni brojevi (1): 1 

== printf '2\n6\n' (kraj ulaza bez 0) ==
Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Unesite pozitivan cijeli broj (0 za kraj): Greska: neocekivan kraj unosa, nije unesena 0
Uneseni brojevi (2): 2 6
```

**Na što paziti (česte greške na kolokviju)**

- Provjera `if (broj < 0)` nakon `stoi` nije dovoljna: `stoi("12abc")` vraca 12 bez greske, a `stoi("abc")` baca `invalid_argument` s neinformativnom porukom "stoi". Rjesenje zato rucno provjerava da su SVI znakovi (nakon eventualnog `-`) znamenke prije poziva `stoi`.
- Provjera `s[0] == '-'` prije provjere znamenki daje krivu poruku za unos koji je samo `-` ili `-abc` ("negativni brojevi nisu dozvoljeni: -"). Zato se prvo provjerava oblik (minus + barem jedna znamenka), a tek onda pravilo o negativnim brojevima.
- Vodece nule: `stoi("007")` tiho vraca 7, a `"00"` bi se protumacilo kao kraj unosa; zadatak/uputa traze da takav unos baci iznimku, pa rjesenje odbija svaki string dulji od jednog znaka koji pocinje s '0'.
- Predaja vektora po vrijednosti ili vracanje vektora kao rezultata: kad funkcija baci iznimku, dotad uneseni brojevi su izgubljeni. Rjesenje puni vektor iz `main`-a preko reference.
- Catch blokovi u krivom redoslijedu: `catch (const exception&)` prije `catch (const invalid_argument&)` hvata sve, a specificni blok postaje mrtav kod (kompajler daje upozorenje). Uvijek izvedena klasa prije bazne.
- Hvatanje po vrijednosti (`catch (exception e)`) reze objekt (slicing) i `e.what()` moze dati krivu poruku; hvatamo `const&`.
- `isdigit(c)` s obicnim `char` je nedefinirano za negativne vrijednosti (znakovi izvan ASCII-ja; MSVC u debug modu asertira). Rjesenje castira u `unsigned char`.
- Petlja `while (true)` bez provjere uspjeha `cin >> unos` vrti se beskonacno nakon kraja ulaza; rjesenje tada baca `runtime_error`.
- Komentari moraju odgovarati stvarnom toku iznimaka: `out_of_range` iz `stoi` nikad ne stize do baznog catch bloka jer je vec preveden u `invalid_argument` unutar `pretvoriUBroj`.

**Napomene uz tekst zadatka**

Zadatak ne kaze smije li se unos nastaviti nakon greske; prema uputi voditelja odabrano je da iznimka prekida unos, `main` je hvata i ispisuje dotad unesene brojeve. Znak `+` ispred broja i decimalni brojevi tretiraju se kao nevazeci unos (samo znamenke su dozvoljene). Brojevi s vodecom nulom ("007", "00") sada bacaju iznimku, u skladu s uputom voditelja ("nula-vodeci broj -> baci iznimku") - obje recenzentove primjedbe bile su tocne i ispravljene su; nula je dozvoljena samo kao samostalan znak "0" i znaci kraj unosa (ne sprema se u vektor). Unos "-0" prijavljuje se kao negativan broj (nije ni pozitivan broj ni signal za kraj). Prevelik broj (koji ne stane u int) i kraj ulaza bez unesene 0 takodjer se prijavljuju iznimkom, iako ih zadatak ne spominje.

---

## 5. STL

Algoritmi iz `<algorithm>` i `<numeric>` (`remove_if`+`erase`, `transform`, `copy`/`copy_if`, `count_if`, `find_if`, `replace_if`, `for_each`, `sort`, `accumulate`, `generate`), lambde i funkcijski objekti, iteratori toka.

<a id="s01"></a>

### S01 · remove_if, transform, copy  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 1.) · **Težina:** ★☆☆ lako
 — Tri kratke funkcije, svaka je jedan poziv STL algoritma s lambdom; nema klasa ni rubnih slučajeva. Jedini "trik" je erase-remove idiom.

<blockquote markdown="1">

Koristeći funkcije standardne biblioteke, implementirajte sljedeće funkcije koje rade s vektorom cijelih brojeva:

- funkciju koja uklanja sve negativne brojeve iz vektora koristeći erase i remove_if,
- funkciju koja zamjenjuje svaki element vektora njegovom apsolutnom vrijednošću koristeći transform,
- funkciju koja kopira sve parne brojeve iz jednog vektora u drugi koristeći copy.

</blockquote>

**Ključni pojmovi:** erase-remove idiom (std::remove_if + erase), std::transform na mjestu, std::copy_if + std::back_inserter, std::copy + ostream_iterator, lambda izrazi

**Ideja rješenja**

Svaka od tri funkcije prima `vector<int>&` (ili `const vector<int>&` za izvor koji se ne mijenja) i sastoji se od jednog poziva algoritma iz `<algorithm>` s lambdom kao predikatom. `ukloniNegativne` koristi **erase-remove idiom**: `remove_if` samo premjesti zadržane elemente na početak i vrati iterator na novi kraj, a tek `v.erase(novi_kraj, v.end())` stvarno smanji vektor. `apsolutneVrijednosti` poziva `transform(v.begin(), v.end(), v.begin(), ...)` - izvor i odredište su isti raspon, pa se rezultat `abs(x)` upisuje preko starog elementa. `kopirajParne` koristi `copy_if` (inačica `copy` s predikatom) i `back_inserter(odrediste)`, koji za svaki element poziva `push_back`, pa odredišni vektor može biti prazan. Pomoćna funkcija `ispisi` pokazuje i običan `copy` u `ostream_iterator<int>(cout, " ")`. U `main`-u se koristi isti niz brojeva kao u `brojevi.txt`, a svaka funkcija radi na svojoj kopiji kako bi sve dobile isti početni ulaz.

**Rješenje** — datoteka `05_STL/S01_vector_remove_abs_copy.cpp`

```cpp
// ============================================================
// Zadatak S01 - remove_if, transform, copy   (STL, zadatak 1)
// Tezina: * (lako)
// Pojmovi: erase-remove idiom (std::remove_if + erase), std::transform,
//          std::copy_if / std::copy, std::back_inserter, ostream_iterator,
//          lambda izrazi
// ------------------------------------------------------------
// Tri funkcije nad vector<int>: uklanjanje svih negativnih brojeva
// (erase + remove_if), zamjena svakog elementa njegovom apsolutnom
// vrijednoscu (transform) i kopiranje svih parnih brojeva iz jednog
// vektora u drugi (copy_if + back_inserter).
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // remove_if, transform, copy, copy_if
#include <iterator>    // back_inserter, ostream_iterator
#include <cstdlib>     // abs
using namespace std;

// Pomocna funkcija za ispis: std::copy iz vektora u ostream_iterator,
// koji svaki element salje na cout i iza njega ispise razmak.
void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << '\n';
}

// 1) Uklanjanje negativnih brojeva - "erase-remove" idiom.
// remove_if NE mijenja velicinu vektora: elemente koje zadrzavamo
// premjesti na pocetak i vrati iterator na "novi kraj"; iza njega ostaju
// nedefinirane vrijednosti. Tek erase(novi_kraj, end) stvarno izbaci
// suvisne elemente i smanji velicinu vektora.
void ukloniNegativne(vector<int>& v) {
    v.erase(remove_if(v.begin(), v.end(), [](int x) { return x < 0; }),
            v.end());
}

// 2) Svaki element zamijeni njegovom apsolutnom vrijednoscu.
// transform "na mjestu": izvor i odrediste su isti raspon, pa se rezultat
// lambde upisuje preko ulaznog elementa.
void apsolutneVrijednosti(vector<int>& v) {
    transform(v.begin(), v.end(), v.begin(), [](int x) { return abs(x); });
}

// 3) Kopiranje parnih brojeva iz izvora u odrediste.
// std::copy kopira SVE elemente (nema predikat), pa se za kopiranje
// samo onih koji zadovoljavaju uvjet koristi njegova inacica copy_if.
// back_inserter za svaki kopirani element poziva odrediste.push_back(),
// pa odrediste ne mora unaprijed imati dovoljnu velicinu.
// Izvor se ne mijenja - zato const referenca.
void kopirajParne(const vector<int>& izvor, vector<int>& odrediste) {
    copy_if(izvor.begin(), izvor.end(), back_inserter(odrediste),
            [](int x) { return x % 2 == 0; });   // vrijedi i za negativne parne
}

int main() {
    // isti brojevi kao u datoteci brojevi.txt
    vector<int> v = {5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3};
    ispisi("Pocetni vektor:        ", v);

    // svaka funkcija radi na kopiji da bi sve dobile isti pocetni ulaz
    vector<int> bezNegativnih = v;
    ukloniNegativne(bezNegativnih);
    ispisi("Bez negativnih:        ", bezNegativnih);
    cout << "  (velicina " << v.size() << " -> " << bezNegativnih.size() << ")\n";

    vector<int> apsolutne = v;
    apsolutneVrijednosti(apsolutne);
    ispisi("Apsolutne vrijednosti: ", apsolutne);

    vector<int> parni;                 // prazan - back_inserter ga puni
    kopirajParne(v, parni);
    ispisi("Parni brojevi:         ", parni);
    cout << "  (kopirano " << parni.size() << " parnih)\n";
    return 0;
}
```

**Ispis programa**

```text
Pocetni vektor:        5 -3 12 7 -8 0 15 -1 9 4 11 -6 2 8 3 
Bez negativnih:        5 12 7 0 15 9 4 11 2 8 3 
  (velicina 15 -> 11)
Apsolutne vrijednosti: 5 3 12 7 8 0 15 1 9 4 11 6 2 8 3 
Parni brojevi:         12 -8 0 4 -6 2 8 
  (kopirano 7 parnih)
```

**Na što paziti (česte greške na kolokviju)**

- Pozvati samo `remove_if` bez `erase` - vektor zadrži staru veličinu i na kraju ostaju "smeće" vrijednosti; rješenje uvijek spaja `v.erase(remove_if(...), v.end())`.
- Koristiti obični `copy` za filtrirano kopiranje - `copy` nema predikat i kopira sve; za uvjet treba `copy_if`.
- Kopirati u prazan vektor preko `odrediste.begin()` umjesto `back_inserter` - pisanje izvan granica (UB); `back_inserter` sam poziva `push_back`.
- Kod `transform` zaboraviti treći argument (početak odredišta) ili ga postaviti na prazan vektor.
- Provjera parnosti `x % 2 == 1` ne prepoznaje negativne neparne (u C++ je `-1 % 2 == -1`); rješenje koristi `x % 2 == 0`, što ispravno radi i za negativne brojeve.

**Napomene uz tekst zadatka**

Zadatak traži kopiranje parnih brojeva "koristeći copy", no `std::copy` nema predikat pa doslovno ne može filtrirati; korištena je njegova inačica `std::copy_if` (uz `back_inserter`), a obični `std::copy` je prikazan u pomoćnoj funkciji za ispis. Zadatak ne daje main - napisan je vlastiti koji demonstrira sve tri funkcije na brojevima iz `brojevi.txt`.

---

<a id="s02"></a>

### S02 · Riječi iz datoteke (copy, remove_if, transform)  <span class="badge d2">★★ srednje</span>

**Zadatak** (STL, 2.) · **Težina:** ★★☆ srednje
 — Kombinacija četiri STL algoritma (copy s istream/ostream iteratorima, remove_if + erase, ugniježđeni transform) nad datotekom uz iznimku za neotvorivu datoteku; nema složene semantike, ali treba poznavati idiome.

<blockquote markdown="1">

Koristeći funkcije standardne biblioteke, implementirajte sljedeće funkcije:

- funkciju koja koristeći samo standardne algoritme čita tekstualnu datoteku i stringove sprema u vektor (copy),
- funkciju koja izbacuje sve riječi kraće od 3 znaka (remove_if),
- funkciju koja konvertira sva velika slova u mala (transform)
- funkciju koja ispisuje riječi (copy).

</blockquote>

**Ključni pojmovi:** istream_iterator + std::copy, erase-remove idiom (std::remove_if), std::transform (ugniježđeni), ostream_iterator, tolower / unsigned char, std::runtime_error

**Ideja rješenja**

Rješenje ima četiri kratke funkcije nad `vector<string>`. `ucitajRijeci` otvara `ifstream`, baca `runtime_error` ako otvaranje ne uspije, a zatim jednim pozivom `copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci))` učita riječ po riječ (razdvojeno bjelinama, kao `ulaz >> rijec`). `izbaciKratke` koristi erase-remove idiom: `remove_if` s lambdom `s.size() < 3` samo zgura zadržane elemente na početak i vrati novi logički kraj, a `erase` stvarno skrati vektor. Za mala slova postoji pomoćna `uMala(string s)` koja `transform`-om nad znakovima primjenjuje `tolower` (znak se prvo pretvara u `unsigned char`), a `uMalaSlova` `transform`-om nad vektorom svaku riječ zamijeni njezinom malom verzijom, pišući rezultat na isto mjesto (`rijeci.begin()`). `ispisi` kopira vektor u `ostream_iterator<string>(cout, " ")`. `main` demonstrira sve korake redom (učitaj, izbaci, mala slova, ispis) i zasebno hvata iznimku za nepostojeću datoteku.

**Rješenje** — datoteka `05_STL/S02_datoteka_rijeci.cpp`

```cpp
// ============================================================
// Zadatak S02 - Rijeci iz datoteke (copy, remove_if, transform)   (STL, zadatak 2)
// Tezina: ** (srednje)
// Pojmovi: istream_iterator + std::copy, erase-remove idiom (std::remove_if),
//          std::transform (ugnijezdeni), ostream_iterator, tolower, runtime_error
// ------------------------------------------------------------
// Cetiri funkcije nad vector<string>: ucitavanje rijeci iz tekstualne
// datoteke (copy), izbacivanje rijeci kracih od 3 znaka (remove_if),
// pretvaranje velikih slova u mala (transform) i ispis rijeci (copy).
// Nepostojeca datoteka -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // copy, remove_if, transform
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
#include <cctype>      // tolower
using namespace std;

// 1) ucitavanje: istream_iterator<string> cita rijec po rijec (isto kao
//    ulaz >> rijec, razdvojeno bjelinama), a prazan istream_iterator<string>()
//    oznacava kraj toka. back_inserter poziva push_back pa vektor ne treba
//    unaprijed dimenzionirati. Interpunkcija ostaje dio rijeci ("alat.")
//    jer zadatak ne trazi njezino uklanjanje.
vector<string> ucitajRijeci(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<string> rijeci;
    copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci));
    return rijeci;
}

// 2) izbacivanje kratkih rijeci: remove_if NE brise nista - samo "zgura"
//    elemente koje zadrzavamo na pocetak i vrati iterator na novi logicki
//    kraj; stvarno skracivanje vektora obavlja erase (erase-remove idiom).
//    Vektor se mijenja pa ga primamo po (ne-const) referenci.
void izbaciKratke(vector<string>& rijeci) {
    rijeci.erase(remove_if(rijeci.begin(), rijeci.end(),
                           [](const string& s) { return s.size() < 3; }),
                 rijeci.end());
}

// pomocna: jedna rijec u mala slova - transform nad znakovima stringa.
// Prima kopiju jer je upravo ta kopija rezultat. unsigned char zato sto
// tolower nije definiran za negativan char (znakovi izvan ASCII-ja).
string uMala(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

// 3) transform nad vektorom: svaku rijec zamijeni njezinom "malom" verzijom.
//    Odredisni iterator je opet begin() jer rezultat pisemo na isto mjesto.
void uMalaSlova(vector<string>& rijeci) {
    transform(rijeci.begin(), rijeci.end(), rijeci.begin(), uMala);
}

// 4) ispis: copy u ostream_iterator, koji nakon svakog elementa ispise
//    zadani separator. const& jer ispis ne mijenja vektor.
void ispisi(const vector<string>& rijeci) {
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(cout, " "));
    cout << '\n';
}

int main() {
    try {
        vector<string> rijeci = ucitajRijeci("dat.txt");
        cout << "Ucitano rijeci: " << rijeci.size() << '\n';
        ispisi(rijeci);

        izbaciKratke(rijeci);
        cout << "\nNakon izbacivanja rijeci kracih od 3 znaka (" << rijeci.size() << "):\n";
        ispisi(rijeci);

        uMalaSlova(rijeci);
        cout << "\nNakon pretvaranja u mala slova:\n";
        ispisi(rijeci);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        ispisi(ucitajRijeci("nepostojeca.txt"));
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano rijeci: 52
Programiranje u C++ je zabavno, a STL je mocan alat. Vektori, liste i mape su spremnici. Algoritmi kao sto su sort, copy i transform rade s iteratorima. Kad se nauci, STL je jednostavan; a kad se ne nauci, sve je tesko. Je li to tako? Da, to je tako. Programiranje je vjestina. 

Nakon izbacivanja rijeci kracih od 3 znaka (31):
Programiranje C++ zabavno, STL mocan alat. Vektori, liste mape spremnici. Algoritmi kao sto sort, copy transform rade iteratorima. Kad nauci, STL jednostavan; kad nauci, sve tesko. tako? Da, tako. Programiranje vjestina. 

Nakon pretvaranja u mala slova:
programiranje c++ zabavno, stl mocan alat. vektori, liste mape spremnici. algoritmi kao sto sort, copy transform rade iteratorima. kad nauci, stl jednostavan; kad nauci, sve tesko. tako? da, tako. programiranje vjestina. 

--- nepostojeca datoteka ---
Greska: Ne mogu otvoriti datoteku: nepostojeca.txt
```

**Na što paziti (česte greške na kolokviju)**

- Zaboravljen `erase` nakon `remove_if`: vektor ostaje iste veličine s "smećem" na kraju. Rješenje koristi puni erase-remove idiom.
- `tolower(char)` s negativnim `char` vrijednostima je nedefinirano ponašanje; lambda prima `unsigned char` i rezultat vraća `static_cast<char>`.
- Čitanje petljom `while (ulaz >> rijec)` umjesto traženog `copy`; rješenje koristi `istream_iterator<string>` + `back_inserter`.
- Predaja vektora po vrijednosti u funkcije koje ga mijenjaju (promjene se gube); `izbaciKratke` i `uMalaSlova` primaju `vector<string>&`, a `ispisi` `const vector<string>&`.
- Nema provjere je li datoteka otvorena; rješenje baca `runtime_error` i hvata ga u `main`.

**Napomene uz tekst zadatka**

Zadatak ne zadaje ime datoteke ni main - korištena je postojeća `dat.txt`, a main sam napisao tako da demonstrira sve četiri funkcije i iznimku. Interpunkcija se ne uklanja jer je zadatak ne spominje, pa je npr. "alat." jedna riječ, a "C++" ima 3 znaka i ostaje. Redoslijed koraka (izbacivanje pa mala slova) slijedi redoslijed u zadatku.

---

<a id="s03"></a>

### S03 · replace_if, count_if, for_each  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 3.) · **Težina:** ★☆☆ lako
 — Tri jednolinijske funkcije, svaka je jedan STL algoritam s lambdom; jedini novi detalj je hvatanje granice u lambdu i tip koji vraća count_if.

<blockquote markdown="1">

Koristeći funkcije standardne biblioteke, implementirajte sljedeće funkcije koje rade s vektorom cijelih brojeva:

- funkciju koja koristi replace_if za zamjenu svih negativnih brojeva u vektoru nulom.
- funkciju koja koristi count_if za brojanje svih brojeva većih od zadane vrijednosti.
- funkciju koja koristi for_each za ispis svih elemenata vektora.

</blockquote>

**Ključni pojmovi:** std::replace_if, std::count_if, std::for_each, lambda s hvatanjem varijable [granica], difference_type / static_cast<int>

**Ideja rješenja**

`zamijeniNegativneNulom` poziva `replace_if(v.begin(), v.end(), [](int x){ return x < 0; }, 0)` - četvrti argument je nova vrijednost koja se upisuje gdje god predikat vrati `true`; radi na mjestu i ne mijenja veličinu. `prebrojiVeceOd(const vector<int>&, int granica)` koristi `count_if` s lambdom koja **hvata** `granica` po vrijednosti (`[granica](int x){ return x > granica; }`), jer granica nije poznata dok se piše lambda. `count_if` vraća `difference_type` (`ptrdiff_t`), pa se rezultat eksplicitno pretvara u `int` sa `static_cast` da s `-Wall -Wextra` nema upozorenja. `ispisi` koristi `for_each`, koji lambdu poziva jednom za svaki element redom, a lambda samo ispiše element i razmak. `main` pokazuje brojanje s tri različite granice, zatim zamjenu negativnih i ponovno brojanje (nakon zamjene svi elementi su veći od -1, što je jednako veličini vektora).

**Rješenje** — datoteka `05_STL/S03_replace_count_foreach.cpp`

```cpp
// ============================================================
// Zadatak S03 - replace_if, count_if, for_each   (STL, zadatak 3)
// Tezina: * (lako)
// Pojmovi: std::replace_if, std::count_if, std::for_each, lambda izrazi,
//          hvatanje varijable u lambdi ([granica]), difference_type
// ------------------------------------------------------------
// Tri funkcije nad vector<int>: zamjena svih negativnih brojeva nulom
// (replace_if), brojanje elemenata vecih od zadane vrijednosti (count_if)
// i ispis svih elemenata (for_each).
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>   // replace_if, count_if, for_each
using namespace std;

// 1) Svaki negativni broj zamijeni nulom.
// replace_if(pocetak, kraj, predikat, nova_vrijednost): za svaki element
// za koji predikat vrati true upisuje nova_vrijednost. Radi na mjestu,
// velicina vektora se ne mijenja.
void zamijeniNegativneNulom(vector<int>& v) {
    replace_if(v.begin(), v.end(), [](int x) { return x < 0; }, 0);
}

// 2) Broj elemenata vecih od zadane granice.
// Granica nije poznata u trenutku pisanja lambde, pa se "hvata" po
// vrijednosti u [granica]. count_if vraca difference_type (ptrdiff_t),
// pa ga eksplicitno pretvaramo u int da ne bude upozorenja.
int prebrojiVeceOd(const vector<int>& v, int granica) {
    return static_cast<int>(
        count_if(v.begin(), v.end(), [granica](int x) { return x > granica; }));
}

// 3) Ispis svih elemenata.
// for_each poziva lambdu jednom za svaki element raspona, redom.
void ispisi(const vector<int>& v) {
    for_each(v.begin(), v.end(), [](int x) { cout << x << ' '; });
    cout << '\n';
}

int main() {
    // isti brojevi kao u datoteci brojevi.txt
    vector<int> v = {5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3};

    cout << "Pocetni vektor:  ";
    ispisi(v);

    cout << "Brojeva vecih od 5:  " << prebrojiVeceOd(v, 5) << '\n';
    cout << "Brojeva vecih od 0:  " << prebrojiVeceOd(v, 0) << '\n';
    cout << "Brojeva vecih od 20: " << prebrojiVeceOd(v, 20) << '\n';

    zamijeniNegativneNulom(v);
    cout << "Nakon replace_if: ";
    ispisi(v);

    // nakon zamjene vise nema negativnih, pa je broj vecih od -1 = velicina
    cout << "Brojeva vecih od -1 nakon zamjene: " << prebrojiVeceOd(v, -1)
         << " (velicina vektora " << v.size() << ")\n";
    return 0;
}
```

**Ispis programa**

```text
Pocetni vektor:  5 -3 12 7 -8 0 15 -1 9 4 11 -6 2 8 3 
Brojeva vecih od 5:  6
Brojeva vecih od 0:  10
Brojeva vecih od 20: 0
Nakon replace_if: 5 0 12 7 0 0 15 0 9 4 11 0 2 8 3 
Brojeva vecih od -1 nakon zamjene: 15 (velicina vektora 15)
```

**Na što paziti (česte greške na kolokviju)**

- Zamijeniti redoslijed argumenata `replace_if` (npr. staviti novu vrijednost prije predikata) - ispravno je `(first, last, predikat, nova_vrijednost)`.
- Pokušati koristiti `replace` umjesto `replace_if` - `replace` zamjenjuje samo elemente jednake zadanoj vrijednosti, ne one koji zadovoljavaju uvjet.
- Zaboraviti uhvatiti granicu u lambdu (`[]` umjesto `[granica]`) - lambda ne vidi lokalnu varijablu i kod se ne prevodi.
- Vraćati `count_if` izravno kao `int` bez pretvorbe - moguća upozorenja o suženju (`ptrdiff_t` -> `int`); rješenje koristi `static_cast<int>`.
- Predati vektor po vrijednosti funkciji koja ga mijenja - `replace_if` bi tada promijenio kopiju; rješenje prima `vector<int>&`, a funkcije koje samo čitaju `const vector<int>&`.

**Napomene uz tekst zadatka**

Zadatak ne daje main niti podatke - napisan je vlastiti main s brojevima iz `brojevi.txt`; granica za `count_if` je parametar funkcije, a u mainu se demonstrira s više vrijednosti (5, 0, 20, -1).

---

<a id="s04"></a>

### S04 · Riječi iz datoteke u novu datoteku  <span class="badge d2">★★ srednje</span>

**Zadatak** (STL, 4.) · **Težina:** ★★☆ srednje
 — Ista obrada kao S02 (copy, remove_if, transform), ali s dodatnim zapisom u novu datoteku preko ostream_iteratora nad ofstream-om i dvije vrste iznimaka (ulazna i izlazna datoteka).

<blockquote markdown="1">

Koristeći funkcije standardne biblioteke, implementirajte sljedeće funkcije:

- Funkciju koja koristi std::copy za učitavanje stringova iz tekstualne datoteke u vektor.
- Funkciju koja koristi std::remove_if za izbacivanje riječi kraćih od 3 znaka.
- Funkciju koja koristi std::transform za konverziju svih slova u mala.
- Funkciju koja koristi std::copy za spremanje preostalih riječi u novu datoteku.

</blockquote>

**Ključni pojmovi:** istream_iterator + std::copy, erase-remove idiom (std::remove_if), std::transform (ugniježđeni), ostream_iterator nad ofstream, tolower / unsigned char, std::runtime_error

**Ideja rješenja**

Prve tri funkcije su iste kao u S02: `ucitajRijeci` čita riječi `copy`-jem iz `istream_iterator<string>` u `back_inserter`, `izbaciKratke` primjenjuje erase-remove idiom s predikatom `s.size() < 3`, a `uMalaSlova` `transform`-om nad vektorom poziva pomoćnu `uMala` koja `transform`-om nad znakovima primjenjuje `tolower` (preko `unsigned char`). Ključna razlika je `spremiRijeci(const vector<string>&, const string&)`: otvori `ofstream`, provjeri uspjeh (inače `runtime_error`) i zatim `copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(izlaz, "\n"))` zapiše svaku riječ u svoj redak - `ostream_iterator` radi nad bilo kojim `ostream`-om, pa je jedina razlika u odnosu na ispis na ekran to što se umjesto `cout` preda `ofstream`. Datoteku nije potrebno ručno zatvarati jer je destruktor `ofstream`-a zatvara i isprazni buffer (RAII). `main` obradi `dat.txt`, zapiše rezultat u `S04_rijeci_out.txt`, za provjeru ponovno učita izlaznu datoteku i ispiše je, a zatim demonstrira obje iznimke (nepostojeća ulazna datoteka i izlazna datoteka u nepostojećem direktoriju).

**Rješenje** — datoteka `05_STL/S04_datoteka_rijeci_spremi.cpp`

```cpp
// ============================================================
// Zadatak S04 - Rijeci iz datoteke u novu datoteku   (STL, zadatak 4)
// Tezina: ** (srednje)
// Pojmovi: istream_iterator + std::copy, erase-remove idiom (std::remove_if),
//          std::transform (ugnijezdeni), ostream_iterator nad ofstream,
//          tolower, runtime_error
// ------------------------------------------------------------
// Rijeci iz tekstualne datoteke ucitaju se u vector<string> (copy), izbace
// se rijeci krace od 3 znaka (remove_if), sva slova pretvore u mala
// (transform) i preostale rijeci zapisu u NOVU datoteku (copy u
// ostream_iterator). Nepostojeca ulazna / neotvoriva izlazna datoteka
// -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // copy, remove_if, transform
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
#include <cctype>      // tolower
using namespace std;

// 1) ucitavanje: istream_iterator<string> cita rijec po rijec (kao ulaz >> rijec),
//    prazan istream_iterator<string>() je kraj toka; back_inserter poziva
//    push_back. Interpunkcija ostaje dio rijeci jer zadatak ne trazi ciscenje.
vector<string> ucitajRijeci(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<string> rijeci;
    copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci));
    return rijeci;
}

// 2) remove_if samo premjesti zadrzane elemente na pocetak i vrati novi
//    logicki kraj; erase zatim stvarno skrati vektor (erase-remove idiom).
void izbaciKratke(vector<string>& rijeci) {
    rijeci.erase(remove_if(rijeci.begin(), rijeci.end(),
                           [](const string& s) { return s.size() < 3; }),
                 rijeci.end());
}

// pomocna: jedna rijec u mala slova (transform nad znakovima).
// unsigned char jer tolower nije definiran za negativan char.
string uMala(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

// 3) transform nad vektorom - rezultat pisemo preko izvornih rijeci (begin()).
void uMalaSlova(vector<string>& rijeci) {
    transform(rijeci.begin(), rijeci.end(), rijeci.begin(), uMala);
}

// 4) spremanje: ostream_iterator radi nad BILO KOJIM ostream-om, pa umjesto
//    cout-a predamo ofstream - svaka rijec u svoj redak. Vektor je const&
//    jer ga samo citamo.
void spremiRijeci(const vector<string>& rijeci, const string& imeDatoteke) {
    ofstream izlaz(imeDatoteke);
    if (!izlaz)
        throw runtime_error("Ne mogu stvoriti datoteku: " + imeDatoteke);

    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(izlaz, "\n"));
}

int main() {
    const string ulazna = "dat.txt";
    const string izlazna = "S04_rijeci_out.txt";

    try {
        vector<string> rijeci = ucitajRijeci(ulazna);
        cout << "Ucitano rijeci iz " << ulazna << ": " << rijeci.size() << '\n';

        izbaciKratke(rijeci);
        cout << "Nakon izbacivanja rijeci kracih od 3 znaka: " << rijeci.size() << '\n';

        uMalaSlova(rijeci);
        spremiRijeci(rijeci, izlazna);
        cout << "Rijeci zapisane u: " << izlazna << '\n';

        // provjera: ponovno ucitamo izlaznu datoteku i ispisemo je u jednom retku
        vector<string> provjera = ucitajRijeci(izlazna);
        cout << "Sadrzaj izlazne datoteke (" << provjera.size() << " rijeci):\n";
        copy(provjera.begin(), provjera.end(), ostream_iterator<string>(cout, " "));
        cout << '\n';
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimki: ulazna datoteka ne postoji / izlazna se ne moze stvoriti
    cout << "\n--- nepostojeca ulazna datoteka ---\n";
    try {
        vector<string> rijeci = ucitajRijeci("nepostojeca.txt");
        spremiRijeci(rijeci, izlazna);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    cout << "\n--- izlazna datoteka u nepostojecem direktoriju ---\n";
    try {
        spremiRijeci(vector<string>{"proba"}, "nepostojeci_dir/izlaz.txt");
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano rijeci iz dat.txt: 52
Nakon izbacivanja rijeci kracih od 3 znaka: 31
Rijeci zapisane u: S04_rijeci_out.txt
Sadrzaj izlazne datoteke (31 rijeci):
programiranje c++ zabavno, stl mocan alat. vektori, liste mape spremnici. algoritmi kao sto sort, copy transform rade iteratorima. kad nauci, stl jednostavan; kad nauci, sve tesko. tako? da, tako. programiranje vjestina. 

--- nepostojeca ulazna datoteka ---
Greska: Ne mogu otvoriti datoteku: nepostojeca.txt

--- izlazna datoteka u nepostojecem direktoriju ---
Greska: Ne mogu stvoriti datoteku: nepostojeci_dir/izlaz.txt
```

**Na što paziti (česte greške na kolokviju)**

- Zapis bez separatora (`ostream_iterator<string>(izlaz)`) zalijepi sve riječi u jedan niz; rješenje daje `"\n"` kao separator, pa je svaka riječ u svom retku.
- Provjerava se samo ulazna, a ne i izlazna datoteka; `ofstream` također može ne uspjeti (npr. nepostojeći direktorij), pa i tu bacamo `runtime_error`.
- Zaboravljen `erase` nakon `remove_if` - u datoteku bi otišle i "zaostale" riječi s kraja vektora.
- `tolower` nad negativnim `char`-om je UB; lambda prima `unsigned char`.
- Funkcija za spremanje prima vektor po vrijednosti (nepotrebno kopiranje); rješenje koristi `const vector<string>&`.

**Napomene uz tekst zadatka**

Zadatak ne zadaje imena datoteka ni main: ulaz je postojeća `dat.txt`, izlaz je nova `S04_rijeci_out.txt` (jedna riječ po retku), a main sam napisao. Interpunkcija se ne uklanja jer zadatak to ne traži.

---

<a id="s05"></a>

### S05 · fill, count_if, sort, replace_if  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 5.) · **Težina:** ★☆☆ lako
 — Četiri kratke funkcije, svaka jedan poziv STL algoritma; jedino treba znati da sort za silazni redoslijed traži komparator i da fill ne mijenja veličinu vektora.

<blockquote markdown="1">

Koristeći funkcije standardne biblioteke, implementirajte sljedeće funkcije:

- Funkciju koja koristi std::fill za inicijalizaciju vektora s određenom vrijednošću.
- Funkciju koja koristi std::count_if za brojanje brojeva većih od određene vrijednosti.
- Funkciju koja koristi std::sort za sortiranje vektora u silaznom redoslijedu.
- Funkciju koja koristi std::replace_if za zamjenu svih negativnih brojeva nulom.

</blockquote>

**Ključni pojmovi:** std::fill, std::count_if, std::sort s komparatorom (std::greater<int>), std::replace_if, lambda izrazi, ostream_iterator

**Ideja rješenja**

`inicijaliziraj(vector<int>& v, int vrijednost)` poziva `fill(v.begin(), v.end(), vrijednost)` - `fill` postavlja sve **postojeće** elemente, pa vektor mora već imati veličinu (u mainu `vector<int> popunjen(8)`), a na praznom vektoru ne radi ništa. `prebrojiVeceOd` koristi `count_if` s lambdom koja hvata granicu po vrijednosti i rezultat pretvara u `int` (`count_if` vraća `ptrdiff_t`). `sortirajSilazno` poziva `sort(v.begin(), v.end(), greater<int>())` - bez trećeg argumenta `sort` sortira uzlazno pomoću `operator<`, a `greater<int>` iz `<functional>` daje silazni redoslijed (ekvivalentno lambdi `[](int a, int b){ return a > b; }`). `zamijeniNegativneNulom` koristi `replace_if(begin, end, predikat, 0)`. `main` prvo pokaže `fill` na vektoru od 8 elemenata, a zatim ostale tri funkcije redom na brojevima iz `brojevi.txt`, s kontrolnim brojanjem nakon zamjene.

**Rješenje** — datoteka `05_STL/S05_fill_count_sort_replace.cpp`

```cpp
// ============================================================
// Zadatak S05 - fill, count_if, sort, replace_if   (STL, zadatak 5)
// Tezina: * (lako)
// Pojmovi: std::fill, std::count_if, std::sort s komparatorom
//          (std::greater<int>), std::replace_if, lambda izrazi, ostream_iterator
// ------------------------------------------------------------
// Cetiri funkcije nad vector<int>: punjenje svih elemenata zadanom
// vrijednoscu (fill), brojanje elemenata vecih od zadane vrijednosti
// (count_if), sortiranje u silaznom redoslijedu (sort + greater<int>)
// i zamjena svih negativnih brojeva nulom (replace_if).
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // fill, count_if, sort, replace_if, copy
#include <functional>  // greater<int>
#include <iterator>    // ostream_iterator
using namespace std;

// Pomocna funkcija za ispis (copy u ostream_iterator).
void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << '\n';
}

// 1) Inicijalizacija: svi POSTOJECI elementi dobivaju zadanu vrijednost.
// fill ne mijenja velicinu vektora - na praznom vektoru ne radi nista,
// pa vektor mora imati velicinu prije poziva (npr. vector<int> v(8)).
void inicijaliziraj(vector<int>& v, int vrijednost) {
    fill(v.begin(), v.end(), vrijednost);
}

// 2) Broj elemenata vecih od granice. Granica se hvata u lambdu po
// vrijednosti; count_if vraca ptrdiff_t, pa se pretvara u int.
int prebrojiVeceOd(const vector<int>& v, int granica) {
    return static_cast<int>(
        count_if(v.begin(), v.end(), [granica](int x) { return x > granica; }));
}

// 3) Sortiranje silazno. sort bez treceg argumenta koristi operator<
// (uzlazno); za silazni redoslijed predajemo komparator greater<int>
// (isto bi dala lambda [](int a, int b) { return a > b; }).
void sortirajSilazno(vector<int>& v) {
    sort(v.begin(), v.end(), greater<int>());
}

// 4) Svaki negativni broj zamijeni nulom: replace_if(pocetak, kraj,
// predikat, nova_vrijednost) upisuje 0 gdje predikat vrati true.
void zamijeniNegativneNulom(vector<int>& v) {
    replace_if(v.begin(), v.end(), [](int x) { return x < 0; }, 0);
}

int main() {
    // --- fill: vektor od 8 elemenata, svi postavljeni na 7 ---
    vector<int> popunjen(8);            // 8 nula; fill im daje vrijednost
    inicijaliziraj(popunjen, 7);
    ispisi("Nakon fill(7):      ", popunjen);

    // --- count_if, sort, replace_if na brojevima iz brojevi.txt ---
    vector<int> v = {5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3};
    ispisi("Pocetni vektor:     ", v);

    cout << "Brojeva vecih od 5:  " << prebrojiVeceOd(v, 5) << '\n';
    cout << "Brojeva vecih od 10: " << prebrojiVeceOd(v, 10) << '\n';

    sortirajSilazno(v);
    ispisi("Sortirano silazno:  ", v);

    zamijeniNegativneNulom(v);
    ispisi("Negativni -> 0:     ", v);

    cout << "Brojeva vecih od -1 nakon zamjene: " << prebrojiVeceOd(v, -1)
         << " (velicina " << v.size() << ")\n";
    return 0;
}
```

**Ispis programa**

```text
Nakon fill(7):      7 7 7 7 7 7 7 7 
Pocetni vektor:     5 -3 12 7 -8 0 15 -1 9 4 11 -6 2 8 3 
Brojeva vecih od 5:  6
Brojeva vecih od 10: 3
Sortirano silazno:  15 12 11 9 8 7 5 4 3 2 0 -1 -3 -6 -8 
Negativni -> 0:     15 12 11 9 8 7 5 4 3 2 0 0 0 0 0 
Brojeva vecih od -1 nakon zamjene: 15 (velicina 15)
```

**Na što paziti (česte greške na kolokviju)**

- Pozvati `fill` na praznom vektoru i očekivati da se napuni - `fill` ne dodaje elemente; treba prije `vector<int> v(n)` ili `v.resize(n)` (ili koristiti `assign`/`fill_n` s `back_inserter`).
- Za silazno sortiranje pozvati `sort` bez komparatora pa `reverse` - radi, ali dva prolaza; jednostavnije je `sort(..., greater<int>())` i ne zaboraviti `#include <functional>`.
- Napisati komparator s `>=` umjesto `>` - `sort` zahtijeva strogi poredak, s `>=` je ponašanje nedefinirano.
- Zaboraviti uhvatiti granicu u lambdu za `count_if` ili vratiti `ptrdiff_t` bez pretvorbe u `int`.
- Zamijeniti `replace` i `replace_if` - `replace` traži konkretnu vrijednost, a uvjet (negativan) traži `replace_if`.

**Napomene uz tekst zadatka**

Zadatak ne kaže ima li vektor za `fill` već zadanu veličinu; odabrano je da funkcija puni sve postojeće elemente (`fill` po definiciji ne mijenja veličinu), pa se u mainu vektor stvara s `vector<int> popunjen(8)`. Zadatak ne daje main - napisan je vlastiti s brojevima iz `brojevi.txt`.

---

<a id="s06a"></a>

### S06a · Proizvodi iz datoteke (filtriranje po cijeni)  <span class="badge d2">★★ srednje</span>

**Zadatak** (STL, 6a.) · **Težina:** ★★☆ srednje
 — Kombinira vlastitu strukturu s operatorima >> i <<, istream/ostream_iterator, copy_if s lambdom koja hvata varijablu te rad s datotekama uz iznimke. Više povezanih koncepata, ali svaki je standardan.

<blockquote markdown="1">

Napišite program koji koristi STL algoritme za učitavanje popisa proizvoda iz datoteke, filtriranje proizvoda s cijenom većom od određene vrijednosti i spremanje rezultata u novu datoteku koristeći std::copy.

</blockquote>

**Ključni pojmovi:** struct s operator>> i operator<<, istream_iterator + std::copy, std::copy_if s lambdom, ostream_iterator, ifstream/ofstream, std::runtime_error

**Ideja rješenja**

Redak datoteke `naziv cijena` modeliran je strukturom `Proizvod` s dva javna člana, a slobodne funkcije `operator>>` i `operator<<` čitaju/pišu točno taj format (friend nije potreban jer su članovi javni). Zahvaljujući `operator>>`, `istream_iterator<Proizvod>` zna pročitati jedan zapis, pa se cijela datoteka učita jednim pozivom `copy(istream_iterator<Proizvod>(ulaz), istream_iterator<Proizvod>(), back_inserter(v))`. Nakon učitavanja provjerava se `ulaz.eof()`: ako čitanje nije stalo zbog kraja datoteke, sadržaj je neispravan i baca se `runtime_error`. Filtriranje radi `copy_if` s lambdom `[granica](const Proizvod& p) { return p.cijena > granica; }` u novi vektor, tako da izvorni podaci ostaju netaknuti. Spremanje je opet `copy` u `ostream_iterator<Proizvod>(izlaz, "\n")`, pa izlazna datoteka `S06a_skupi.txt` ima isti format kao ulazna i program je odmah ponovno učita kao provjeru. Sve greške s datotekama javljaju se iznimkama koje `main` hvata i ispisuje; demonstrira se i nepostojeća datoteka.

**Rješenje** — datoteka `05_STL/S06a_proizvodi_filter.cpp`

```cpp
// ============================================================
// Zadatak S06a - Proizvodi iz datoteke (filtriranje po cijeni)   (STL, zadatak 6a)
// Tezina: ** (srednje)
// Pojmovi: struct s operator>> i operator<<, istream_iterator, ostream_iterator,
//          back_inserter, std::copy, std::copy_if, lambda s hvatanjem varijable,
//          ifstream/ofstream, std::runtime_error
// ------------------------------------------------------------
// Program iz datoteke proizvodi.txt (po retku: "naziv cijena") ucita
// proizvode u vector<Proizvod> pomocu std::copy + istream_iterator,
// s std::copy_if izdvoji one s cijenom vecom od zadane granice i rezultat
// pomocu std::copy + ostream_iterator zapise u novu datoteku S06a_skupi.txt.
// ============================================================
#include <iostream>
#include <fstream>
#include <iomanip>     // fixed, setprecision
#include <vector>
#include <string>
#include <algorithm>   // copy, copy_if
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
using namespace std;

// Jedan redak datoteke: naziv i cijena.
struct Proizvod {
    string naziv;
    double cijena = 0.0;
};

// istream_iterator<Proizvod> cita elemente operatorom >>, pa ga moramo
// definirati; format je isti kao u datoteci: "naziv cijena".
// Ne treba biti friend jer su clanovi strukture javni - obicna slobodna funkcija.
istream& operator>>(istream& is, Proizvod& p) {
    return is >> p.naziv >> p.cijena;
}

// ostream_iterator<Proizvod> ispisuje operatorom <<. Ispisujemo u istom
// formatu kao u ulaznoj datoteci, pa se izlazna datoteka moze ponovno
// ucitati istim kodom.
ostream& operator<<(ostream& os, const Proizvod& p) {
    return os << p.naziv << ' ' << fixed << setprecision(2) << p.cijena;
}

// Ucitavanje: istream_iterator<Proizvod>(ulaz) poziva nas operator>> za
// svaki element sve dok citanje ne uspije; prazan istream_iterator<Proizvod>()
// oznacava "kraj toka". back_inserter poziva push_back pa vektor ne treba
// unaprijed dimenzionirati.
vector<Proizvod> ucitajProizvode(const string& ime) {
    ifstream ulaz(ime);
    if (!ulaz)
        throw runtime_error("ne mogu otvoriti datoteku '" + ime + "'");

    vector<Proizvod> proizvodi;
    copy(istream_iterator<Proizvod>(ulaz), istream_iterator<Proizvod>(),
         back_inserter(proizvodi));

    // istream_iterator tiho stane i na neispravnom zapisu (npr. cijena koja
    // nije broj) - tada je postavljen failbit, ali ne i eofbit: javimo gresku
    if (!ulaz.eof())
        throw runtime_error("neispravan sadrzaj datoteke '" + ime + "'");
    return proizvodi;
}

// Filtriranje: copy_if u odrediste kopira samo elemente za koje predikat
// vrijedi (izvorni vektor ostaje netaknut). Lambda hvata granicu po
// vrijednosti ([granica]) jer joj treba vrijednost iz okolne funkcije.
vector<Proizvod> skupljiOd(const vector<Proizvod>& proizvodi, double granica) {
    vector<Proizvod> rezultat;
    copy_if(proizvodi.begin(), proizvodi.end(), back_inserter(rezultat),
            [granica](const Proizvod& p) { return p.cijena > granica; });
    return rezultat;
}

// Spremanje: ostream_iterator<Proizvod>(izlaz, "\n") nakon svakog elementa
// upise separator, pa copy u datoteku daje jedan proizvod po retku.
void spremiProizvode(const vector<Proizvod>& proizvodi, const string& ime) {
    ofstream izlaz(ime);
    if (!izlaz)
        throw runtime_error("ne mogu stvoriti datoteku '" + ime + "'");
    copy(proizvodi.begin(), proizvodi.end(), ostream_iterator<Proizvod>(izlaz, "\n"));
}

// Ispis na ekran - isti trik s ostream_iterator, samo na cout.
void ispisi(const vector<Proizvod>& proizvodi) {
    copy(proizvodi.begin(), proizvodi.end(), ostream_iterator<Proizvod>(cout, "\n"));
}

int main() {
    const string ulazna = "proizvodi.txt";
    const string izlazna = "S06a_skupi.txt";
    const double granica = 2.0;
    cout << fixed << setprecision(2);   // cijene s dvije decimale

    try {
        vector<Proizvod> proizvodi = ucitajProizvode(ulazna);
        cout << "Ucitano iz " << ulazna << " (" << proizvodi.size() << " proizvoda):\n";
        ispisi(proizvodi);

        vector<Proizvod> skupi = skupljiOd(proizvodi, granica);
        cout << "\nProizvodi s cijenom vecom od " << granica
             << " (" << skupi.size() << "):\n";
        ispisi(skupi);

        spremiProizvode(skupi, izlazna);
        cout << "\nRezultat spremljen u: " << izlazna << '\n';

        // provjera: ucitamo natrag ono sto smo upravo zapisali
        cout << "Sadrzaj datoteke " << izlazna << ":\n";
        ispisi(ucitajProizvode(izlazna));
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        ispisi(ucitajProizvode("nepostojeca.txt"));
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }
    return 0;
}
```

**Ispis programa**

```text
Ucitano iz proizvodi.txt (7 proizvoda):
kruh 1.49
mlijeko 1.09
sir 4.99
maslac 2.99
jabuke 1.89
kava 7.49
cokolada 2.29

Proizvodi s cijenom vecom od 2.00 (4):
sir 4.99
maslac 2.99
kava 7.49
cokolada 2.29

Rezultat spremljen u: S06a_skupi.txt
Sadrzaj datoteke S06a_skupi.txt:
sir 4.99
maslac 2.99
kava 7.49
cokolada 2.29

--- nepostojeca datoteka ---
Greska: ne mogu otvoriti datoteku 'nepostojeca.txt'
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti definirati `operator>>` za vlastiti tip: `istream_iterator<Proizvod>` bez njega ne prolazi kompilaciju.
- `istream_iterator` tiho stane na prvom neispravnom zapisu i program "radi" s pola podataka; rješenje nakon `copy` provjerava `eof()` i baca iznimku.
- Prosljeđivati vektor po vrijednosti u funkcije koje ga samo čitaju; ovdje je svugdje `const vector<Proizvod>&`.
- Ne provjeriti je li datoteka otvorena (`if (!ulaz)`) prije čitanja/pisanja.
- Filtriranje s `remove_if` nad izvornim vektorom umjesto `copy_if` u novi: gubi se originalni popis, a zadatak traži spremanje rezultata u novu datoteku.

**Napomene uz tekst zadatka**

Zadatak ne kaže koja je granična cijena, pa je u `main` konstanta `granica = 2.0` (4 od 7 proizvoda prolaze). Izlazna datoteka nazvana je `S06a_skupi.txt`. Cijene se ispisuju s dvije decimale (`fixed`, `setprecision(2)`).

---

<a id="s06b"></a>

### S06b · Imena studenata (replace, find_if, transform)  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 6b.) · **Težina:** ★☆☆ lako
 — Tri neovisna jednolinijska poziva algoritama (replace, find_if, transform) nad vektorom stringova bez datoteka i bez iznimaka – ista razina kao S03, S05 i S08 koji su ocijenjeni s *.

<blockquote markdown="1">

Napišite program koji koristi STL algoritme nad vektorom stringova koji sadrze imena studenata i koji izvodi sljedeće operacije:

- replace za zamjenu jednog imena,
- find_if za pronalaženje prvog imena dužeg od 5 slova,
- transform za pretvaranje svih slova imena u velika slova.

</blockquote>

**Ključni pojmovi:** std::replace, std::find_if + provjera end(), std::transform (ugniježđeni), toupper i unsigned char, lambda s hvatanjem, std::distance

**Ideja rješenja**

Vektor imena obrađuje se redom kako zadatak traži. `replace(begin, end, string("Ana"), string("Anja"))` zamijeni **sve** elemente jednake staroj vrijednosti; obje vrijednosti moraju biti `string` jer se tip `T` deducira iz oba argumenta, a goli literali `"Ana"` i `"Anja"` imaju različite tipove (`const char[4]` i `const char[5]`). Pomoćna funkcija `ispisiPrvoDuzeOd(imena, n)` koristi `find_if` s lambdom `[n](const string& ime) { return ime.size() > n; }`, obavezno provjerava `it != end()` prije dereferenciranja i ispisuje ime i indeks (`distance(begin, it)`); poziva se za 5 (nađe `Kristina`) i za 10 (ne nađe ništa) da se vide oba ishoda. Pretvaranje u velika slova radi `transform` nad vektorom s funkcijom `uVelika`, koja opet koristi `transform` nad znakovima stringa: znak se prima kao `unsigned char` (jer `toupper` nije definiran za negativne vrijednosti `char`-a) i rezultat se eksplicitno pretvara u `char`. Odredišni raspon je isti kao izvorni, pa se vektor mijenja na mjestu.

**Rješenje** — datoteka `05_STL/S06b_imena_studenata.cpp`

```cpp
// ============================================================
// Zadatak S06b - Imena studenata (replace, find_if, transform)   (STL, zadatak 6b)
// Tezina: * (lako)
// Pojmovi: vector<string>, std::replace, std::find_if, std::transform,
//          lambda predikat s hvatanjem, toupper (unsigned char),
//          std::distance, ostream_iterator
// ------------------------------------------------------------
// Nad vektorom imena studenata: replace zamijeni jedno ime drugim (sve
// njegove pojave), find_if pronadje prvo ime duze od 5 slova (uz provjeru
// je li uopce pronadjeno), transform sva imena pretvori u velika slova
// (transform nad vektorom, a unutar njega transform nad znakovima stringa).
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // replace, find_if, transform, copy
#include <iterator>    // ostream_iterator, distance
#include <cctype>      // toupper
using namespace std;

// Vraca kopiju stringa s velikim slovima (parametar po vrijednosti = kopija
// koju smijemo mijenjati). transform nad znakovima: izvorni i odredisni
// raspon smiju biti isti. Znak primamo kao unsigned char jer toupper nije
// definiran za negativne vrijednosti char-a; toupper vraca int pa ga
// eksplicitno pretvaramo natrag u char.
string uVelika(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return s;
}

// find_if vraca iterator na prvi element za koji predikat vrijedi ili end()
// ako takvog nema - to OBAVEZNO provjeriti prije dereferenciranja *it.
// Lambda hvata n po vrijednosti ([n]) jer joj treba granica iz okolne funkcije.
void ispisiPrvoDuzeOd(const vector<string>& imena, size_t n) {
    auto it = find_if(imena.begin(), imena.end(),
                      [n](const string& ime) { return ime.size() > n; });
    if (it != imena.end())
        cout << "Prvo ime duze od " << n << " slova: " << *it
             << " (indeks " << distance(imena.begin(), it) << ")\n";
    else
        cout << "Nema imena duzeg od " << n << " slova.\n";
}

void ispisi(const string& naslov, const vector<string>& imena) {
    cout << naslov;
    copy(imena.begin(), imena.end(), ostream_iterator<string>(cout, " "));
    cout << '\n';
}

int main() {
    vector<string> imena = { "Ana", "Marko", "Ivana", "Petar", "Ana", "Kristina", "Luka" };
    ispisi("Pocetna imena:  ", imena);

    // 1) replace: SVE elemente jednake staroj vrijednosti zamijeni novom
    // (zato su obje "Ana" postale "Anja"). Obje vrijednosti moraju biti istog
    // tipa (string): tip T dedukcijom se odredjuje iz oba argumenta, a "Ana"
    // i "Anja" su nizovi znakova razlicite duljine (const char[4] i const
    // char[5]) pa gola slova ne bi prosla kompilaciju.
    replace(imena.begin(), imena.end(), string("Ana"), string("Anja"));
    ispisi("Nakon replace:  ", imena);

    // 2) find_if: prvo ime duze od 5 slova; drugi poziv pokazuje sto se
    // ispise kad takvog imena nema (find_if vrati end()).
    ispisiPrvoDuzeOd(imena, 5);
    ispisiPrvoDuzeOd(imena, 10);

    // 3) transform: svaki element izvornog raspona preslika funkcijom uVelika
    // u odredisni raspon; odrediste je isti vektor pa se mijenja "na mjestu".
    transform(imena.begin(), imena.end(), imena.begin(), uVelika);
    ispisi("Velika slova:   ", imena);

    return 0;
}
```

**Ispis programa**

```text
Pocetna imena:  Ana Marko Ivana Petar Ana Kristina Luka 
Nakon replace:  Anja Marko Ivana Petar Anja Kristina Luka 
Prvo ime duze od 5 slova: Kristina (indeks 5)
Nema imena duzeg od 10 slova.
Velika slova:   ANJA MARKO IVANA PETAR ANJA KRISTINA LUKA
```

**Na što paziti (česte greške na kolokviju)**

- `replace(b, e, "Ana", "Anja")` s golim literalima ne prolazi kompilaciju (različiti tipovi nizova); rješenje koristi `string("Ana")`, `string("Anja")`.
- Dereferencirati rezultat `find_if` bez provjere `it != end()` je nedefinirano ponašanje kad imena nema; rješenje uvijek provjerava.
- `transform(s.begin(), s.end(), s.begin(), ::toupper)` je krhko (višeznačna preopterećenja s `<locale>`, negativni `char`); rješenje koristi lambdu s `unsigned char` i `static_cast<char>`.
- Očekivati da `replace` mijenja samo jednu pojavu: mijenja sve jednake elemente (obje `Ana`); za jednu pojavu trebalo bi `find` pa dodjela.

**Napomene uz tekst zadatka**

"zamjena jednog imena" protumačeno je kao zamjena jedne vrijednosti imena drugom (`Ana` -> `Anja`); `std::replace` pritom zamijeni sve jednake elemente, što je namjerno demonstrirano duplikatom u podacima. Popis imena je zadan u kodu jer zadatak ne spominje unos ni datoteku.

---

<a id="s07"></a>

### S07 · Lista brojeva (remove_if, sort, count)  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 7.) · **Težina:** ★☆☆ lako
 — Tri jednolinijska poziva algoritama nad jednim kontejnerom bez rubnih slučajeva; jedina prava zamka je erase-remove idiom (i to da `std::sort` ne radi na `std::list`).

<blockquote markdown="1">

Napišite program koji koristi STL algoritme za rad s listom brojeva:

- remove_if za uklanjanje svih brojeva manjih od nule,
- sort za sortiranje liste,
- count za prebrojavanje svih pojava broja 5.

</blockquote>

**Ključni pojmovi:** erase-remove idiom (std::remove_if + erase), std::sort, std::count, lambda predikat, std::list::sort i list::remove_if, ostream_iterator

**Ideja rješenja**

Osnovna verzija radi nad `vector<int>` jer zadatak traži STL algoritme. `remove_if` s lambdom `[](int x) { return x < 0; }` samo premjesti zadržane elemente na početak i vrati iterator na novi logički kraj, veličina vektora se ne mijenja, pa se rep stvarno briše s `erase` (erase-remove idiom). `sort(begin, end)` sortira uzlazno, a `count(begin, end, 5)` vraća broj petica (tip rezultata je `difference_type`, zato `auto`). Ispis je zajednički template `ispisi` koji radi za bilo koji kontejner preko `copy` u `ostream_iterator`. Budući da je u zadatku riječ o "listi", na kraju je ista obrada nad `std::list<int>`: `std::sort` na listi ne prolazi kompilaciju (traži random-access iteratore), pa se koristi članska `lista.sort()`; članska `lista.remove_if` odmah briše elemente (nije potreban `erase`), dok `std::count` radi i na listi jer mu je dovoljan ulazni iterator. Podaci sadrže više petica i jednu `-5` da se vidi da se negativna petica ukloni i ne broji.

**Rješenje** — datoteka `05_STL/S07_lista_brojeva.cpp`

```cpp
// ============================================================
// Zadatak S07 - Lista brojeva (remove_if, sort, count)   (STL, zadatak 7)
// Tezina: * (lako)
// Pojmovi: erase-remove idiom (std::remove_if + erase), std::sort, std::count,
//          lambda predikat, ostream_iterator, std::list (clanske remove_if i sort)
// ------------------------------------------------------------
// Nad nizom cijelih brojeva: remove_if ukloni sve negativne, sort sortira
// uzlazno, count prebroji koliko se puta pojavljuje broj 5. Osnovna verzija
// radi nad vector<int> (sva tri su STL algoritmi), a na kraju je ista obrada
// nad std::list, gdje std::sort NE radi pa se koriste clanske funkcije.
// ============================================================
#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>   // remove_if, sort, count, copy
#include <iterator>    // ostream_iterator
using namespace std;

// Ispis bilo kojeg kontejnera int-ova (vector, list, ...): template jer oba
// imaju begin()/end(), a ostream_iterator radi s bilo kojim ulaznim iteratorom.
template <typename Kontejner>
void ispisi(const string& naslov, const Kontejner& k) {
    cout << naslov;
    copy(k.begin(), k.end(), ostream_iterator<int>(cout, " "));
    cout << '\n';
}

int main() {
    const vector<int> pocetni = { 5, -3, 12, 5, 7, -8, 0, 5, 15, -5, 9, 4, -1, 5, 2 };

    // ---------- vector<int> + STL algoritmi ----------
    vector<int> brojevi = pocetni;
    ispisi("Pocetni brojevi: ", brojevi);

    // 1) remove_if samo "zbije" elemente koje zadrzavamo na pocetak i vrati
    // iterator na novi logicki kraj - velicina vektora se NE mijenja!
    // Stvarno brisanje repa radi erase (erase-remove idiom).
    brojevi.erase(remove_if(brojevi.begin(), brojevi.end(),
                            [](int x) { return x < 0; }),
                  brojevi.end());
    ispisi("Bez negativnih:  ", brojevi);

    // 2) sort: uzlazno (operator<); zahtijeva random-access iteratore
    // (vector, deque, obicni niz)
    sort(brojevi.begin(), brojevi.end());
    ispisi("Sortirano:       ", brojevi);

    // 3) count vraca broj elemenata jednakih zadanoj vrijednosti; tip
    // rezultata je difference_type (ptrdiff_t), zato auto, a ne int
    auto brojPetica = count(brojevi.begin(), brojevi.end(), 5);
    cout << "Broj 5 pojavljuje se " << brojPetica << " puta.\n";

    // ---------- ista obrada nad std::list ----------
    // list nema random-access iteratore pa std::sort(l.begin(), l.end())
    // NE prolazi kompilaciju - koristi se clanska l.sort(). Clanska
    // l.remove_if odmah brise elemente (ne treba erase), a std::count radi
    // i na listi jer mu je dovoljan obicni ulazni iterator.
    cout << "\n--- std::list ---\n";
    list<int> lista(pocetni.begin(), pocetni.end());   // konstruktor iz raspona
    ispisi("Pocetna lista:   ", lista);

    lista.remove_if([](int x) { return x < 0; });
    ispisi("Bez negativnih:  ", lista);

    lista.sort();
    ispisi("Sortirana:       ", lista);

    cout << "Broj 5 pojavljuje se " << count(lista.begin(), lista.end(), 5) << " puta.\n";
    return 0;
}
```

**Ispis programa**

```text
Pocetni brojevi: 5 -3 12 5 7 -8 0 5 15 -5 9 4 -1 5 2 
Bez negativnih:  5 12 5 7 0 5 15 9 4 5 2 
Sortirano:       0 2 4 5 5 5 5 7 9 12 15 
Broj 5 pojavljuje se 4 puta.

--- std::list ---
Pocetna lista:   5 -3 12 5 7 -8 0 5 15 -5 9 4 -1 5 2 
Bez negativnih:  5 12 5 7 0 5 15 9 4 5 2 
Sortirana:       0 2 4 5 5 5 5 7 9 12 15 
Broj 5 pojavljuje se 4 puta.
```

**Na što paziti (česte greške na kolokviju)**

- Pozvati `remove_if` bez `erase`: vektor zadrži staru veličinu, a na kraju ostanu "smeće" elementi; rješenje koristi `v.erase(remove_if(...), v.end())`.
- `std::sort(lista.begin(), lista.end())` nad `std::list` ne kompilira; za listu treba `lista.sort()`.
- Spremati rezultat `count` u `int` umjesto `difference_type`/`auto` (formalno sužavanje tipa).
- Miješati `std::remove_if` (algoritam, ne briše) i `list::remove_if` (članska, briše) - kod liste je članska funkcija ispravan i efikasniji izbor.

**Napomene uz tekst zadatka**

"lista brojeva" može značiti bilo koji niz ili baš `std::list`. Glavna verzija koristi `vector<int>` jer samo tako sva tri zahtjeva idu kroz STL algoritme (`std::sort` ne radi na `std::list`); dodatno je prikazana ista obrada nad `std::list` s članskim `sort`/`remove_if`. Podaci su zadani u kodu (zadatak ne spominje datoteku), s više petica radi smislenog `count`.

---

<a id="s08"></a>

### S08 · Zbroj neparnih, zbroj različitih, množenje  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 8.) · **Težina:** ★☆☆ lako
 — Tri neovisne jednolinijske primjene algoritama (dva `accumulate` s lambdom i jedan `transform`), bez klasa i bez rubnih slučajeva.

<blockquote markdown="1">

Koristeći funkcije standardne biblioteke (algorithm) za vektor cijelih brojeva napravite sljedeće:

- (a) Zbrojite sve vrijednosti u vektoru koje su neparne.
- (b) Zbrojite sve vrijednosti u vektoru koje su različite od dane vrijednosti.
- (c) Pomnožite sve elemente vektora danim brojem.

</blockquote>

**Ključni pojmovi:** std::accumulate s vlastitom binarnom operacijom, std::transform na mjestu, lambda s hvatanjem varijable, const referenca, ostream_iterator

**Ideja rješenja**

Rješenje ima tri male funkcije, po jednu za svaki podzadatak. **(a)** `zbrojNeparnih` koristi `accumulate(v.begin(), v.end(), 0, op)` gdje je `op` lambda `[](int zbroj, int x)` – prvi argument je dosadašnji zbroj (akumulator), drugi tekući element; neparan element se dodaje, a za paran se samo vrati akumulator nepromijenjen. **(b)** `zbrojRazlicitihOd(v, vrijednost)` radi po istom načelu, ali lambda mora uhvatiti `vrijednost` (`[vrijednost]`) jer je to parametar funkcije koji lambda inače ne vidi. **(c)** `pomnozi(v, k)` koristi `transform(v.begin(), v.end(), v.begin(), ...)` – izlazni iterator je opet `v.begin()`, pa se rezultat upisuje preko starih vrijednosti ("na mjestu"); zato taj vektor ide po ne-const referenci, dok (a) i (b) primaju `const vector<int>&` jer ga ne mijenjaju. Ispis je preko `copy` u `ostream_iterator<int>(cout, " ")`. Test u `main` je izabran tako da se rezultati lako provjere ručno: neparni 5, -3, 7, 15, 7 daju 31; ukupan zbroj 39 minus dvije sedmice daje 25.

**Rješenje** — datoteka `05_STL/S08_accumulate_transform.cpp`

```cpp
// ============================================================
// Zadatak S08 - Zbroj neparnih, zbroj razlicitih, mnozenje   (STL, zadatak 8)
// Tezina: * (lako)
// Pojmovi: std::accumulate s vlastitom binarnom operacijom (uvjetno zbrajanje),
//          std::transform na mjestu, lambda koja hvata vanjsku varijablu,
//          ostream_iterator, const referenca
// ------------------------------------------------------------
// Za vektor cijelih brojeva, koristeci algoritme standardne biblioteke:
// (a) zbrojiti sve neparne vrijednosti,
// (b) zbrojiti sve vrijednosti razlicite od zadane vrijednosti,
// (c) pomnoziti sve elemente vektora zadanim brojem.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // transform, copy
#include <numeric>     // accumulate
#include <iterator>    // ostream_iterator
using namespace std;

// (a) accumulate s vlastitom binarnom operacijom: prvi argument lambde je
//     dosadasnji zbroj (akumulator), drugi je trenutni element. Neparan
//     element dodajemo, paran preskacemo tako da vratimo akumulator kakav jest.
//     Uvjet x % 2 != 0 radi i za negativne brojeve (-3 % 2 == -1), dok bi
//     x % 2 == 1 negativne neparne brojeve krivo preskocio.
int zbrojNeparnih(const vector<int>& v) {
    return accumulate(v.begin(), v.end(), 0,
                      [](int zbroj, int x) { return x % 2 != 0 ? zbroj + x : zbroj; });
}

// (b) isto nacelo; lambda mora uhvatiti vrijednost ([vrijednost]) jer je to
//     parametar funkcije, a lambda bez hvatanja ne vidi lokalne varijable.
int zbrojRazlicitihOd(const vector<int>& v, int vrijednost) {
    return accumulate(v.begin(), v.end(), 0,
                      [vrijednost](int zbroj, int x) { return x != vrijednost ? zbroj + x : zbroj; });
}

// (c) transform: izlazni iterator je opet v.begin(), pa se rezultat upisuje
//     preko starih vrijednosti - vektor se mijenja "na mjestu", zato ga
//     primamo po ne-const referenci.
void pomnozi(vector<int>& v, int k) {
    transform(v.begin(), v.end(), v.begin(), [k](int x) { return x * k; });
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    vector<int> v = { 5, -3, 12, 7, -8, 0, 15, 7, 4 };
    ispisi("Vektor: ", v);

    // (a) neparni su 5, -3, 7, 15, 7 -> 31
    cout << "(a) Zbroj neparnih: " << zbrojNeparnih(v) << endl;

    // (b) ukupni zbroj je 39, dvije sedmice se preskacu -> 25
    const int vrijednost = 7;
    cout << "(b) Zbroj razlicitih od " << vrijednost << ": "
         << zbrojRazlicitihOd(v, vrijednost) << endl;

    // (c) svaki element pomnozen s k
    const int k = 3;
    pomnozi(v, k);
    ispisi("(c) Pomnozeno s " + to_string(k) + ": ", v);

    return 0;
}
```

**Ispis programa**

```text
Vektor: 5 -3 12 7 -8 0 15 7 4 
(a) Zbroj neparnih: 31
(b) Zbroj razlicitih od 7: 25
(c) Pomnozeno s 3: 15 -9 36 21 -24 0 45 21 12
```

**Na što paziti (česte greške na kolokviju)**

- Uvjet neparnosti pisan kao `x % 2 == 1` krivo preskače negativne neparne brojeve (u C++ je `-3 % 2 == -1`); rješenje koristi `x % 2 != 0`.
- Zaboravljeno hvatanje `[vrijednost]` u lambdi – lambda bez hvatanja ne vidi lokalne varijable i ne prevodi se.
- Redoslijed argumenata lambde u `accumulate`: prvi je akumulator, drugi element; zamjena daje krivi rezultat.
- Zaboraviti `#include <numeric>` – `accumulate` NIJE u `<algorithm>`.
- Nulta početna vrijednost `0` određuje tip zbroja; za velike brojeve ili `double` treba `0LL`/`0.0`.

**Napomene uz tekst zadatka**

Zadatak kaže "funkcije standardne biblioteke (algorithm)", ali `accumulate` se nalazi u zaglavlju `<numeric>`, pa su uključena oba zaglavlja. Zadatak ne daje `main` ni podatke; vektor i konstante (`vrijednost = 7`, `k = 3`) su izabrani tako da rezultati budu ručno provjerljivi.

---

<a id="s09a"></a>

### S09a · Brojevi iz datoteke (istream_iterator, ostream_iterator)  <span class="badge d2">★★ srednje</span>

**Zadatak** (STL, 9a.) · **Težina:** ★★☆ srednje
 — Lanac četiri STL algoritma (copy, remove_if, transform, sort) nad datotekama uz istream/ostream iteratore i iznimku. Nema teške semantike, ali treba točno znati erase-remove idiom i kako se konstruiraju stream-iteratori (prazan iterator = kraj toka).

<blockquote markdown="1">

Koristeći STL algoritme i iteratore, implementirajte funkcije za obradu cijelih brojeva iz datoteka:

- Učitavanje cijelih brojeva iz tekstualne datoteke u `std::vector<int>` koristeći std::istream_iterator i std::copy.
- Uklanjanje negativnih brojeva pomoću std::remove_if.
- Kvadriranje preostalih elemenata pomoću std::transform.
- Sortiranje pomoću std::sort i spremanje rezultata u novu datoteku koristeći std::ostream_iterator.

</blockquote>

**Ključni pojmovi:** istream_iterator + std::copy + back_inserter, ostream_iterator, std::remove_if + erase (erase-remove idiom), std::transform, std::sort, std::runtime_error uz datoteke

**Ideja rješenja**

Zadatak je riješen s četiri male funkcije, svaka za jedan korak. `ucitajBrojeve` otvori `ifstream`, baci `runtime_error` ako datoteka ne postoji, i zatim `copy(istream_iterator<int>(ulaz), istream_iterator<int>(), back_inserter(v))` pročita sve brojeve: prvi iterator čita iz toka operatorom `>>`, prazan `istream_iterator<int>()` označava kraj toka, a `back_inserter` poziva `push_back` pa vektor ne treba unaprijed dimenzionirati. `ukloniNegativne` koristi erase-remove idiom: `remove_if` s lambdom `x < 0` samo zbije zadržane elemente na početak i vrati novi logički kraj, a `erase` stvarno obriše rep. `kvadriraj` zove `transform` s istim rasponom kao izvor i odredište (rad "na mjestu"). `sortirajISpremi` sortira i zatim `copy` u `ostream_iterator<int>(izlaz, " ")` zapisuje brojeve u novu datoteku s razmakom kao separatorom; isti trik s `cout` koristi pomoćna funkcija `ispisi`. U `main` se svaki korak ispiše, rezultat se pročita natrag iz izlazne datoteke radi provjere, a na kraju se demonstrira iznimka za nepostojeću datoteku.

**Rješenje** — datoteka `05_STL/S09a_brojevi_datoteka_iteratori.cpp`

```cpp
// ============================================================
// Zadatak S09a - Brojevi iz datoteke (istream_iterator, ostream_iterator)   (STL, zadatak 9a)
// Tezina: ** (srednje)
// Pojmovi: istream_iterator, ostream_iterator, back_inserter, std::copy,
//          erase-remove idiom (std::remove_if), std::transform, std::sort,
//          ifstream/ofstream, std::runtime_error
// ------------------------------------------------------------
// Funkcije koje cijele brojeve iz tekstualne datoteke ucitaju u vector<int>
// (istream_iterator + copy), uklone negativne (remove_if), kvadriraju
// preostale (transform), sortiraju (sort) i rezultat zapisu u novu datoteku
// (ostream_iterator). Datoteka koja se ne moze otvoriti -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // copy, remove_if, transform, sort
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
using namespace std;

// Ucitavanje: istream_iterator<int>(ulaz) cita brojeve iz toka operatorom >>
// sve do kraja datoteke (ili prvog znaka koji nije broj); prazan
// istream_iterator<int>() oznacava "kraj toka". back_inserter dodaje
// elemente na kraj vektora (poziva push_back), pa vektor ne treba
// unaprijed dimenzionirati.
vector<int> ucitajBrojeve(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<int> brojevi;
    copy(istream_iterator<int>(ulaz), istream_iterator<int>(), back_inserter(brojevi));
    return brojevi;
}

// Erase-remove idiom: remove_if samo "zbije" elemente koje zadrzavamo na
// pocetak i vrati iterator na novi logicki kraj - velicina vektora se NE
// mijenja. Stvarno brisanje repa radi erase. Vektor se prima po referenci
// jer ga mijenjamo.
void ukloniNegativne(vector<int>& v) {
    v.erase(remove_if(v.begin(), v.end(), [](int x) { return x < 0; }), v.end());
}

// Kvadriranje "na mjestu": izvorni i odredisni raspon smiju biti isti.
void kvadriraj(vector<int>& v) {
    transform(v.begin(), v.end(), v.begin(), [](int x) { return x * x; });
}

// Sortiranje pa zapis: ostream_iterator<int>(tok, " ") nakon svakog
// elementa ispise separator, pa copy u datoteku radi kao "ispis" vektora.
void sortirajISpremi(vector<int>& v, const string& imeDatoteke) {
    sort(v.begin(), v.end());

    ofstream izlaz(imeDatoteke);
    if (!izlaz)
        throw runtime_error("Ne mogu stvoriti datoteku: " + imeDatoteke);

    copy(v.begin(), v.end(), ostream_iterator<int>(izlaz, " "));
    izlaz << '\n';
}

// Pomocni ispis na ekran - isti trik s ostream_iterator, samo na cout.
void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << '\n';
}

int main() {
    const string ulazna = "brojevi.txt";
    const string izlazna = "S09a_kvadrati_sortirano.txt";

    try {
        vector<int> brojevi = ucitajBrojeve(ulazna);
        ispisi("Ucitano iz " + ulazna + ": ", brojevi);

        ukloniNegativne(brojevi);
        ispisi("Bez negativnih:          ", brojevi);

        kvadriraj(brojevi);
        ispisi("Kvadrirano:              ", brojevi);

        sortirajISpremi(brojevi, izlazna);
        ispisi("Sortirano:               ", brojevi);
        cout << "Rezultat spremljen u: " << izlazna << '\n';

        // provjera: ucitamo natrag ono sto smo upravo zapisali
        vector<int> provjera = ucitajBrojeve(izlazna);
        ispisi("Sadrzaj izlazne datoteke: ", provjera);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        vector<int> v = ucitajBrojeve("nepostojeca.txt");
        ispisi("Ucitano: ", v);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano iz brojevi.txt: 5 -3 12 7 -8 0 15 -1 9 4 11 -6 2 8 3 
Bez negativnih:          5 12 7 0 15 9 4 11 2 8 3 
Kvadrirano:              25 144 49 0 225 81 16 121 4 64 9 
Sortirano:               0 4 9 16 25 49 64 81 121 144 225 
Rezultat spremljen u: S09a_kvadrati_sortirano.txt
Sadrzaj izlazne datoteke: 0 4 9 16 25 49 64 81 121 144 225 

--- nepostojeca datoteka ---
Greska: Ne mogu otvoriti datoteku: nepostojeca.txt
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti `erase` nakon `remove_if` — vektor tada ostaje iste veličine s "otpadom" na kraju; rješenje uvijek piše `v.erase(remove_if(...), v.end())`.
- Pogrešna konstrukcija stream-iteratora: drugi argument `copy`-ja mora biti prazan `istream_iterator<int>()` (kraj toka), a ne `istream_iterator<int>(ulaz)`.
- Kopiranje u prazan vektor preko `v.begin()` umjesto `back_inserter(v)` je nedefinirano ponašanje jer vektor nema mjesta; `back_inserter` radi `push_back`.
- Ne provjeriti je li datoteka otvorena — s `istream_iterator` bi se tiho dobio prazan vektor; rješenje baca `runtime_error` s imenom datoteke.
- Funkcije koje mijenjaju vektor moraju ga primati po referenci (`vector<int>&`), inače se mijenja kopija.

**Napomene uz tekst zadatka**

Zadatak ne daje main, ne imenuje izlaznu datoteku i ne spominje iznimke; odabrano ime `S09a_kvadrati_sortirano.txt` i bacanje `std::runtime_error` kad se ulazna/izlazna datoteka ne može otvoriti (demonstrirano u main s nepostojećom datotekom). Ulaz je postojeći `brojevi.txt`.

---

<a id="s09b"></a>

### S09b · Riječi iz datoteke (interpunkcija, duplikati, sortiranje po duljini)  <span class="badge d3">★★★ teško</span>

**Zadatak** (STL, 9b.) · **Težina:** ★★★ teško
 — Šest međusobno ovisnih koraka (normalizacija riječi ugniježđenim erase-remove-om nad stringom, filtriranje po duljini, deduplikacija sort+unique, sortiranje po dva kriterija, zapis, statistika) uz iznimku. Redoslijed koraka utječe na rezultat: brojati treba prije uklanjanja duplikata, a duljinu filtrirati tek nakon čišćenja interpunkcije.

<blockquote markdown="1">

Učitajte riječi iz tekstualne datoteke u `std::vector<std::string>` koristeći std::istream_iterator.

- Uklonite interpunkciju iz riječi i pretvorite sva slova u mala (std::transform).
- Odbacite riječi kraće od 3 znaka (std::remove_if).
- Odbacite duplikate.
- Sortirajte po duljini od najduže do najkraće riječi (std::sort).
- Zapišite različite riječi u novu datoteku (po jedna po redu) koristeći std::ostream_iterator. Ako se datoteka ne može otvoriti, baciti std::runtime_error.

Ispišite ukupan broj riječi nakon filtriranja, broj različitih riječi i 5 najdužih riječi.

</blockquote>

**Ključni pojmovi:** istream_iterator / ostream_iterator, std::transform (normalizacija riječi), erase-remove idiom (std::remove_if), std::sort + std::unique (duplikati), sortiranje po više kriterija (lambda), ispunct/tolower s unsigned char, std::runtime_error

**Ideja rješenja**

`ucitajRijeci` otvori datoteku (inače baca `runtime_error`) i s `copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci))` pročita riječ po riječ, jer `istream_iterator<string>` radi kao `ulaz >> rijec`. Funkcija `normaliziraj(string s)` radi nad jednom riječi: erase-remove s `ispunct` izbaci interpunkciju, a `transform` s `tolower` pretvori slova u mala; znak se prima kao `unsigned char` jer `ispunct`/`tolower` nisu definirani za negativne vrijednosti `char`-a. Ta se funkcija primijeni na cijeli vektor jednim `transform(rijeci.begin(), rijeci.end(), rijeci.begin(), normaliziraj)`. Zatim se erase-remove idiomom odbace riječi kraće od 3 znaka (tek sad, jer npr. "C++" nakon čišćenja postaje "c") i zapamti se `ukupno` — broj riječi nakon filtriranja. Duplikati se uklanjaju klasičnim `sort` + `unique` + `erase` (`unique` briše samo susjedne duplikate pa se prije mora sortirati). Konačno sortiranje koristi lambdu s dva kriterija: prvo duljina silazno, pa abecedno za jednako duge, čime je ispis determinističan iako `std::sort` nije stabilan. Različite riječi se zapišu u `S09b_rijeci_out.txt` preko `ostream_iterator<string>(izlaz, "\n")` (jedna po retku), ispiše se statistika i prvih `min(5, size)` riječi, a `main` još pročita izlaznu datoteku radi provjere i demonstrira iznimku za nepostojeću datoteku.

**Rješenje** — datoteka `05_STL/S09b_rijeci_datoteka_obrada.cpp`

```cpp
// ============================================================
// Zadatak S09b - Rijeci iz datoteke (interpunkcija, duplikati, sortiranje po duljini)   (STL, zadatak 9b)
// Tezina: *** (tesko)
// Pojmovi: istream_iterator, ostream_iterator, std::transform, erase-remove
//          idiom (std::remove_if), std::sort + std::unique, sortiranje po
//          vise kriterija (lambda), ispunct/tolower, std::runtime_error
// ------------------------------------------------------------
// Rijeci iz tekstualne datoteke ucitaju se u vector<string>, ukloni im se
// interpunkcija i pretvore se u mala slova, odbace se rijeci krace od 3
// znaka i duplikati, sortiraju se po duljini silazno i zapisu u novu
// datoteku (jedna po retku). Ispisuje se broj rijeci nakon filtriranja,
// broj razlicitih rijeci i 5 najduzih. Nepostojeca datoteka -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // transform, remove_if, sort, unique, copy, min
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
#include <cctype>      // ispunct, tolower
using namespace std;

// istream_iterator<string> cita "rijec po rijec" (razdvojene bjelinama),
// bas kao ulaz >> rijec; prazan istream_iterator<string>() oznacava kraj.
vector<string> ucitajRijeci(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<string> rijeci;
    copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci));
    return rijeci;
}

// Normalizacija JEDNE rijeci: erase-remove nad stringom izbaci interpunkciju,
// a transform nad znakovima sve pretvori u mala slova. Prima se kopija jer
// je koristimo kao rezultat (transform nad vektorom je zove za svaku rijec).
// Znak pretvaramo u unsigned char jer ispunct/tolower nisu definirani za
// negativne vrijednosti (char moze biti negativan za znakove izvan ASCII-ja).
string normaliziraj(string s) {
    s.erase(remove_if(s.begin(), s.end(),
                      [](unsigned char c) { return ispunct(c) != 0; }),
            s.end());
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

// Cijela obrada: ucitaj -> ocisti -> filtriraj -> ukloni duplikate ->
// sortiraj -> zapisi -> statistika. Redoslijed koraka je bitan:
// "C++" tek NAKON ciscenja postaje "c" i tada ispada kao prekratka rijec.
void obradiDatoteku(const string& ulazna, const string& izlazna) {
    vector<string> rijeci = ucitajRijeci(ulazna);
    cout << "Ucitano rijeci iz " << ulazna << ": " << rijeci.size() << '\n';

    // 1) interpunkcija + mala slova - transform nad cijelim vektorom
    transform(rijeci.begin(), rijeci.end(), rijeci.begin(), normaliziraj);

    // 2) odbaci rijeci krace od 3 znaka (npr. "je", "i", "su", "c")
    rijeci.erase(remove_if(rijeci.begin(), rijeci.end(),
                           [](const string& s) { return s.size() < 3; }),
                 rijeci.end());
    const size_t ukupno = rijeci.size();   // ukupan broj rijeci NAKON filtriranja

    // 3) duplikati: unique izbacuje samo SUSJEDNE duplikate pa prvo sortiramo
    sort(rijeci.begin(), rijeci.end());
    rijeci.erase(unique(rijeci.begin(), rijeci.end()), rijeci.end());

    // 4) od najduze prema najkracoj; jednako duge abecedno, da ispis bude
    //    deterministican (std::sort nije stabilan)
    sort(rijeci.begin(), rijeci.end(),
         [](const string& a, const string& b) {
             if (a.size() != b.size()) return a.size() > b.size();
             return a < b;
         });

    // 5) zapis razlicitih rijeci u novu datoteku, jedna po retku
    ofstream izlaz(izlazna);
    if (!izlaz)
        throw runtime_error("Ne mogu stvoriti datoteku: " + izlazna);
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(izlaz, "\n"));

    // 6) statistika
    cout << "Rijeci nakon filtriranja (>= 3 znaka): " << ukupno << '\n';
    cout << "Razlicitih rijeci: " << rijeci.size() << '\n';
    cout << "5 najduzih rijeci:\n";
    const size_t n = min<size_t>(5, rijeci.size());   // ako ih ima manje od 5
    for (size_t i = 0; i < n; ++i)
        cout << "  " << rijeci[i] << " (" << rijeci[i].size() << ")\n";
    cout << "Razlicite rijeci zapisane u: " << izlazna << '\n';
}

int main() {
    const string izlazna = "S09b_rijeci_out.txt";

    try {
        obradiDatoteku("dat.txt", izlazna);

        // provjera: procitamo izlaznu datoteku i ispisemo je u jednom retku
        ifstream provjera(izlazna);
        cout << "Sadrzaj izlazne datoteke: ";
        copy(istream_iterator<string>(provjera), istream_iterator<string>(),
             ostream_iterator<string>(cout, " "));
        cout << '\n';
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        obradiDatoteku("nepostojeca.txt", izlazna);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano rijeci iz dat.txt: 52
Rijeci nakon filtriranja (>= 3 znaka): 29
Razlicitih rijeci: 24
5 najduzih rijeci:
  programiranje (13)
  iteratorima (11)
  jednostavan (11)
  algoritmi (9)
  spremnici (9)
Razlicite rijeci zapisane u: S09b_rijeci_out.txt
Sadrzaj izlazne datoteke: programiranje iteratorima jednostavan algoritmi spremnici transform vjestina vektori zabavno liste mocan nauci tesko alat copy mape rade sort tako kad kao stl sto sve 

--- nepostojeca datoteka ---
Greska: Ne mogu otvoriti datoteku: nepostojeca.txt
```

**Na što paziti (česte greške na kolokviju)**

- Filtrirati duljinu prije uklanjanja interpunkcije: "C++" ili "Da," bi prošli kao dovoljno dugi, a nakon čišćenja postaju "c"/"da"; rješenje prvo normalizira, zatim filtrira.
- Brojati "ukupan broj riječi" nakon `unique` — tada su ukupan i različit broj isti; rješenje sprema `ukupno` prije deduplikacije (29 vs. 24).
- Zvati `unique` bez prethodnog `sort` — uklanjaju se samo SUSJEDNI duplikati (npr. dva "stl" na razmaknutim mjestima ostaju).
- Sortirati samo po duljini: `std::sort` nije stabilan, pa redoslijed jednako dugih riječi ovisi o implementaciji; drugi kriterij (`a < b`) to rješava.
- Predavati `char` izravno u `::tolower`/`::ispunct` (UB za negativne vrijednosti) ili koristiti `std::tolower` bez lambde u `transform` (višeznačno zbog preopterećenja iz <locale>); lambde s `unsigned char` izbjegavaju oboje.
- Pristupati `rijeci[4]` bez provjere da vektor ima barem 5 elemenata; rješenje koristi `min<size_t>(5, rijeci.size())`.

**Napomene uz tekst zadatka**

"Ukupan broj riječi nakon filtriranja" protumačeno kao broj riječi nakon odbacivanja kraćih od 3 znaka, ali PRIJE uklanjanja duplikata (29), dok je "broj različitih riječi" broj nakon deduplikacije (24) — inače bi oba broja bila jednaka. Po uputi voditelja dodan je abecedni redoslijed kao drugi kriterij sortiranja za jednako duge riječi. Ime izlazne datoteke nije zadano; odabrano `S09b_rijeci_out.txt`. Riječ "C++" nakon uklanjanja interpunkcije postaje "c" i ispada kao prekratka. Zadatak ne daje main; napisan main koji obrađuje `dat.txt` i zatim pokušava obraditi `nepostojeca.txt` da se vidi `runtime_error`.

---

<a id="s10"></a>

### S10 · FillAscending (generate, funkcijski objekt)  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 10.) · **Težina:** ★☆☆ lako
 — Jedan mali funkcijski objekt sa stanjem i jedan poziv `std::generate`; jedina zamka je nesklad između teksta zadatka i prikazanog ispisa.

<blockquote markdown="1">

Koristeći std::generate i funkcijski objekt napišite funkciju koja prima dva iteratora i puni elemente između njih tako da prva vrijednost od prve proslijeđene pozicije bude 0, druga 1, itd.

```cpp
int main() {
    std::vector<int> v(10, 0);
    FillAscending(v.begin() + 4, v.end());
    std::copy(v.begin(), v.end(), std::ostream_iterator<int>(std::cout, " "));
    return 0;
}
```

Ispis:

```
0 0 0 0 2 4 6 8 10 12
```

</blockquote>

**Ključni pojmovi:** std::generate, funkcijski objekt sa stanjem, predložak funkcije nad iteratorima, defaultni argumenti, ostream_iterator

**Ideja rješenja**

`std::generate(first, last, gen)` poziva `gen()` jednom po elementu i rezultat upisuje u element, pa generator mora **pamtiti** koju vrijednost vraća sljedeći put – zato je to funkcijski objekt (klasa `Ascending`) s članovima `value` i `step`, a ne obična funkcija. `operator()` nije `const` jer mijenja stanje: vrati trenutnu vrijednost i poveća je za korak. `FillAscending` je predložak nad iteratorima (radi za `vector`, `list`, obično polje...) s defaultnim parametrima `start = 0, step = 1`, pa zadani `main` daje `0 1 2 3 4 5` kako kaže tekst zadatka, a poziv `FillAscending(w.begin() + 4, w.end(), 2, 2)` reproducira ispis iz zadatka `0 0 0 0 2 4 6 8 10 12`. Važno: `generate` prima generator **po vrijednosti** (radi na svojoj kopiji), pa svaki poziv `FillAscending` kreće ispočetka od `start`. Konstruktor je `explicit` jer bi se inače `int` implicitno pretvarao u `Ascending`.

**Rješenje** — datoteka `05_STL/S10_fill_ascending_generate.cpp`

```cpp
// ============================================================
// Zadatak S10 - FillAscending (generate, funkcijski objekt)   (STL, zadatak 10)
// Tezina: * (lako)
// Pojmovi: std::generate, funkcijski objekt sa stanjem (operator()),
//          predlozak funkcije nad iteratorima, defaultni argumenti,
//          ostream_iterator
// ------------------------------------------------------------
// Funkcija FillAscending prima dva iteratora i pomocu std::generate i
// funkcijskog objekta puni elemente [first, last) rastucim vrijednostima:
// prvi element 0, drugi 1, treci 2, ... Funkcijski objekt pamti sljedecu
// vrijednost i korak, pa se lako dobije i niz 2 4 6 8 ... iz ispisa zadatka.
// NAPOMENA: u zadatku postoji nesklad - tekst trazi 0, 1, 2, ..., a
// prikazani ispis je "0 0 0 0 2 4 6 8 10 12" (pocetak 2, korak 2).
// Rjesenje podrzava oboje: zadani main daje 0 1 2 3 4 5 (prema tekstu),
// a drugi primjer s pocetkom 2 i korakom 2 daje ispis iz zadatka.
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>   // std::generate
#include <iterator>    // std::ostream_iterator
using namespace std;

// Funkcijski objekt (generator): svaki poziv operator() vraca trenutnu
// vrijednost i povecava je za korak. Stanje (value) mora biti u objektu,
// jer std::generate poziva generator bez argumenata - jednom po elementu.
class Ascending {
    int value;   // vrijednost koju ce vratiti sljedeci poziv
    int step;    // korak izmedju dva uzastopna elementa
public:
    explicit Ascending(int start = 0, int increment = 1) : value(start), step(increment) {}

    // nije const jer mijenja stanje objekta
    int operator()() {
        int trenutna = value;
        value += step;
        return trenutna;
    }
};

// Predlozak: radi s bilo kojim iteratorom (vector, list, deque, obicno polje).
// std::generate prima generator PO VRIJEDNOSTI (radi na vlastitoj kopiji),
// pa svaki poziv FillAscending krece ispocetka od 'start'.
template <typename Iterator>
void FillAscending(Iterator first, Iterator last, int start = 0, int step = 1) {
    generate(first, last, Ascending(start, step));
}

int main() {
    // --- zadani main, doslovno (tekst zadatka: 0, 1, 2, ...) ---
    std::vector<int> v(10, 0);
    FillAscending(v.begin() + 4, v.end());
    std::copy(v.begin(), v.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    // --- dodatni primjer: ispis iz zadatka "0 0 0 0 2 4 6 8 10 12" ---
    // isti funkcijski objekt, samo s pocetkom 2 i korakom 2
    std::vector<int> w(10, 0);
    FillAscending(w.begin() + 4, w.end(), 2, 2);
    std::copy(w.begin(), w.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    // --- radi i na obicnom polju (pokazivaci su iteratori) ---
    int polje[5] = {};
    FillAscending(polje, polje + 5, 10, -3);   // korak moze biti i negativan
    std::copy(polje, polje + 5, std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;
    return 0;
}
```

**Ispis programa**

```text
0 0 0 0 0 1 2 3 4 5 
0 0 0 0 2 4 6 8 10 12 
10 7 4 1 -2
```

**Na što paziti (česte greške na kolokviju)**

- Pokušaj rješenja običnom funkcijom ili lambdom bez stanja – generator nema odakle znati koji je element na redu; treba član objekta (ili `[n = 0]() mutable`).
- Zaboravljena obrada nesklada 0,1,2 vs. 2,4,6: rješenje parametrizira početak i korak i u komentaru jasno kaže koja varijanta daje koji ispis.
- Statički brojač u funkciji (`static int n`) – radi samo za prvi poziv, drugi poziv nastavlja gdje je prvi stao.
- Ime parametra konstruktora jednako imenu člana (`step(step)`) – radi, ali sjenčanje zbunjuje i MSVC ga prijavljuje kao upozorenje; parametar je preimenovan u `increment`.

**Napomene uz tekst zadatka**

Tekst zadatka traži vrijednosti 0, 1, 2, ..., a prikazani ispis je `0 0 0 0 2 4 6 8 10 12` (početak 2, korak 2). Zadani `main` je zadržan doslovno (daje `0 0 0 0 0 1 2 3 4 5` prema tekstu), dodan je samo `std::cout << std::endl` iza ispisa, a nakon njega drugi primjer s `start = 2, step = 2` koji daje ispis iz zadatka; nesklad je komentiran u zaglavlju i u `main`-u.

---

<a id="s11"></a>

### S11 · Lista sa standardnog ulaza (replace_if, transform)  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 11.) · **Težina:** ★☆☆ lako
 — Jedna petlja za unos i dva standardna algoritma (replace_if, transform) nad std::list; nema klasa ni rubnih slučajeva osim prekida unosa.

<blockquote markdown="1">

Napišite program koji sa standardnog ulaza učitava nenegativne cijele brojeve i stavlja ih u listu dok se ne unese neki znak. Koristeći standardne algoritme zamijenite sve brojeve veće od 31 sa 31, a zatim zamijenite vrijednost svakog elementa liste x sa 2x.

</blockquote>

**Ključni pojmovi:** std::list, čitanje sa stdin do neispravnog unosa, std::replace_if s lambdom, std::transform na mjestu, std::copy + ostream_iterator

**Ideja rješenja**

Brojevi se čitaju petljom `while (cin >> x)`: čim korisnik unese nešto što nije cijeli broj (npr. slovo `q`), `cin >> x` ne uspije, postavi se failbit i petlja prirodno završi – to je upravo traženi "dok se ne unese neki znak" (isto vrijedi i za kraj ulaza, Ctrl+D/Ctrl+Z). Negativni brojevi se preskaču uz poruku jer zadatak traži nenegativne, a ostali se dodaju s `push_back` u `list<int>`. Zatim `replace_if(begin, end, [](int v){ return v > 31; }, 31)` sve elemente veće od 31 postavi na 31, a `transform(begin, end, begin, [](int v){ return 2*v; })` svaki element preslika u 2x i rezultat upiše na isto mjesto (odredišni iterator je opet `begin()` iste liste). Oba algoritma traže samo forward iteratore pa rade i nad listom (za razliku od npr. `std::sort`). Ispis je `copy` na `ostream_iterator<int>(cout, " ")`, a pomoćna funkcija `ispisi` prima listu po `const&`.

**Rješenje** — datoteka `05_STL/S11_lista_stdin.cpp`

```cpp
// ============================================================
// Zadatak S11 - Lista sa standardnog ulaza (replace_if, transform)   (STL, zadatak 11)
// Tezina: * (lako)
// Pojmovi: std::list, citanje sa stdin do neispravnog unosa (while (cin >> x)),
//          std::replace_if s lambdom, std::transform na mjestu,
//          ispis pomocu std::copy + ostream_iterator
// ------------------------------------------------------------
// Program sa standardnog ulaza cita nenegativne cijele brojeve i stavlja
// ih u listu sve dok se ne unese nesto sto nije broj (npr. slovo).
// Zatim standardnim algoritmima: sve brojeve vece od 31 zamijeni s 31
// (replace_if), pa svaki element x zamijeni s 2x (transform) i ispise listu.
// ============================================================
#include <iostream>
#include <list>
#include <string>
#include <algorithm>   // replace_if, transform, copy
#include <iterator>    // ostream_iterator
using namespace std;

// Ispis liste: copy kopira elemente na izlazni iterator koji ih pise na cout
// razdvojene razmakom. Lista se ne mijenja pa je primamo po const referenci.
void ispisi(const string& naslov, const list<int>& l) {
    cout << naslov;
    copy(l.begin(), l.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    list<int> brojevi;
    int x;

    cout << "Unesite nenegativne cijele brojeve (bilo koji znak za kraj): ";
    // cin >> x ne uspije cim naidje na nesto sto nije cijeli broj (npr. 'q'):
    // postavlja se failbit i uvjet petlje postaje false - to je zeljeni kraj unosa.
    while (cin >> x) {
        if (x < 0) {                       // zadatak trazi nenegativne brojeve
            cout << "  (preskacem negativan broj " << x << ")" << endl;
            continue;
        }
        brojevi.push_back(x);
    }

    if (brojevi.empty()) {
        cout << "Nije unesen niti jedan broj." << endl;
        return 0;
    }
    ispisi("Ucitana lista:       ", brojevi);

    // 1) replace_if: svaki element za koji je predikat istinit (x > 31)
    //    zamijeni vrijednoscu 31. Radi i nad listom jer trazi samo
    //    forward iteratore (za razliku od npr. std::sort).
    replace_if(brojevi.begin(), brojevi.end(), [](int v) { return v > 31; }, 31);
    ispisi("Nakon zamjene >31:   ", brojevi);

    // 2) transform: svaki element preslika lambdom i rezultat upise na isto
    //    mjesto (odredisni iterator je opet begin() iste liste) -> x postaje 2x.
    transform(brojevi.begin(), brojevi.end(), brojevi.begin(), [](int v) { return 2 * v; });
    ispisi("Nakon udvostrucenja: ", brojevi);

    return 0;
}
```

**Ispis programa** (ulaz: `5 40 31 -2 32 0 100 17 q\n`)

```text
Unesite nenegativne cijele brojeve (bilo koji znak za kraj):   (preskacem negativan broj -2)
Ucitana lista:       5 40 31 32 0 100 17 
Nakon zamjene >31:   5 31 31 31 0 31 17 
Nakon udvostrucenja: 10 62 62 62 0 62 34
```

**Na što paziti (česte greške na kolokviju)**

- Provjera kraja unosa preko `cin.fail()` ili posebnog "stop broja" umjesto jednostavnog `while (cin >> x)` – neuspjeli unos sam prekida petlju.
- Pisanje ručne petlje za zamjenu umjesto standardnih algoritama, što zadatak izričito zabranjuje; rješenje koristi `replace_if` i `transform`.
- `transform` bez trećeg (odredišnog) iteratora ili s odredištem u praznu listu bez `back_inserter` – ovdje je odredište `begin()` iste liste pa se elementi prepisuju na mjestu.
- Pokušaj korištenja `std::sort` ili indeksiranja `l[i]` nad listom – lista nema random-access iteratore; `replace_if`/`transform` rade jer im trebaju samo forward iteratori.
- Zamjena redoslijeda koraka (prvo 2x pa onda >31) daje drugačiji rezultat; zadatak traži prvo ograničenje na 31, pa udvostručenje.

**Napomene uz tekst zadatka**

Zadatak ne kaže što s negativnim brojem ako ga korisnik ipak unese – odabrano je da se preskoči uz poruku (ne prekida unos). Prazna lista (odmah unesen znak) ispisuje poruku i završava.

---

<a id="s12"></a>

### S12 · BiasedSort (sort, funkcijski objekt)  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 12.) · **Težina:** ★☆☆ lako
 — Jedan komparator kao funkcijski objekt i jedan poziv `std::sort`; jedino treba paziti da usporedba bude strogo slabo uređenje.

<blockquote markdown="1">

Koristeći std::sort i funkcijski objekt napišite funkciju koja prima vektor stringova i jedan string i sortira vektor, ali tako da na početak stavi sve elemente jednake danom stringu, a ostale sortira uzlazno.

```cpp
int main() {
    vector<string> vec = {"apple", "banana", "cherry", "apple", "cherry"};
    string first = "cherry";
    BiasedSort(vec, first);
    copy(vec.begin(), vec.end(), ostream_iterator<string>(cout, " "));
}
```

Ispis:

```
cherry cherry apple apple banana
```

</blockquote>

**Ključni pojmovi:** std::sort s komparatorom, funkcijski objekt sa stanjem, strogo slabo uređenje, ostream_iterator, const operator()

**Ideja rješenja**

Komparator za `std::sort` mora odgovoriti na pitanje „ide li `a` prije `b`?“, a ovdje odgovor ovisi o stringu `first` – zato je komparator funkcijski objekt `BiasedLess` koji `first` čuva kao član (obična funkcija s dva parametra nema gdje spremiti taj podatak). Pravilo u `operator()`: ako je `a == first`, ide prije svega osim samog `first` (`return b != first`); ako je `b == first`, ništa ne ide prije njega (`return false`); inače običan `a < b`. Time je `comp(x, x)` uvijek `false`, što `sort` zahtijeva (strogo slabo uređenje) – u suprotnom je ponašanje nedefinirano i program se može srušiti. `operator()` je `const` i prima `const string&` da se stringovi ne kopiraju pri svakoj usporedbi. `BiasedSort` prima vektor po ne-const referenci (mijenja ga) i `first` po `const&`, a sortira jednim pozivom `sort(vec.begin(), vec.end(), BiasedLess(first))`.

**Rješenje** — datoteka `05_STL/S12_biased_sort.cpp`

```cpp
// ============================================================
// Zadatak S12 - BiasedSort (sort, funkcijski objekt)   (STL, zadatak 12)
// Tezina: * (lako)
// Pojmovi: std::sort s vlastitim komparatorom, funkcijski objekt sa
//          stanjem, strogo slabo uredjenje (strict weak ordering),
//          ostream_iterator
// ------------------------------------------------------------
// Funkcija BiasedSort prima vektor stringova i jedan string 'first' te
// sortira vektor tako da svi elementi jednaki 'first' dodju na pocetak,
// a ostali se sortiraju uzlazno (leksikografski). Usporedbu radi
// funkcijski objekt koji u sebi cuva 'first'.
// Primjer: {apple, banana, cherry, apple, cherry}, first = "cherry"
//          -> cherry cherry apple apple banana
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // std::sort
#include <iterator>    // std::ostream_iterator
using namespace std;

// Komparator: "a ide prije b?" Funkcijski objekt jer mora pamtiti 'first'
// (obicna funkcija bool(const string&, const string&) nema gdje spremiti taj podatak).
class BiasedLess {
    string first;   // string koji ima prednost
public:
    explicit BiasedLess(const string& f) : first(f) {}

    // const: usporedba ne mijenja stanje; parametri const& da se stringovi ne kopiraju
    bool operator()(const string& a, const string& b) const {
        if (a == first) return b != first;  // 'first' ide prije svega, ali NE prije samog sebe
        if (b == first) return false;       // nista ne ide prije 'first'
        return a < b;                       // ostali uzlazno
    }
    // Ovo je strogo slabo uredjenje: comp(x, x) je uvijek false (i za x == first),
    // sto std::sort zahtijeva - inace je ponasanje nedefinirano (moguce i rusenje).
};

void BiasedSort(vector<string>& vec, const string& first) {
    sort(vec.begin(), vec.end(), BiasedLess(first));
}

int main() {
    // --- zadani main, doslovno ---
    vector<string> vec = {"apple", "banana", "cherry", "apple", "cherry"};
    string first = "cherry";
    BiasedSort(vec, first);
    copy(vec.begin(), vec.end(), ostream_iterator<string>(cout, " "));
    cout << endl;

    // --- dodatni primjer: string kojeg nema u vektoru -> obicno uzlazno sortiranje ---
    vector<string> vec2 = {"kruh", "mlijeko", "jaja", "sir", "jaja"};
    BiasedSort(vec2, "banana");
    copy(vec2.begin(), vec2.end(), ostream_iterator<string>(cout, " "));
    cout << endl;

    // --- i kad je 'first' u sredini abecede ---
    BiasedSort(vec2, "mlijeko");
    copy(vec2.begin(), vec2.end(), ostream_iterator<string>(cout, " "));
    cout << endl;
    return 0;
}
```

**Ispis programa**

```text
cherry cherry apple apple banana 
jaja jaja kruh mlijeko sir 
mlijeko jaja jaja kruh sir
```

**Na što paziti (česte greške na kolokviju)**

- Komparator koji za `a == first` uvijek vraća `true` – tada je `comp(first, first) == true`, nije strogo slabo uređenje i `std::sort` može čitati izvan raspona; rješenje vraća `b != first`.
- Pokušaj da se `first` proslijedi običnoj funkciji-komparatoru preko globalne varijable – radi, ali je loš stil; funkcijski objekt drži stanje.
- Zaboraviti `const` na `operator()` ili primati stringove po vrijednosti (nepotrebno kopiranje).
- Pokušaj rješenja u dva koraka (`partition` + `sort` na ostatku) umjesto jednog `sort`-a s komparatorom kako zadatak traži.

**Napomene uz tekst zadatka**

Zadani `main` je zadržan doslovno; dodan je samo `cout << endl` iza ispisa i zatim dodatni primjeri (string kojeg nema u vektoru, string u sredini abecede). Zadani `main` nema `return 0;` – dodan je na kraju.

---

<a id="s13"></a>

### S13 · Zamjena * i +  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 13.) · **Težina:** ★☆☆ lako
 — Jedna funkcija s jednim `std::transform` i lambdom; jedina zamka je da zamjena mora biti istovremena.

<blockquote markdown="1">

Dan je string u kojem su svi samoglasnici zamjenjeni znakom ”\*” ili znakom ”+”. Napišite funkciju koja će, koristeći funkcije standardne biblioteke, zamijeniti zvjezdice znakom ”+”, a znakove ”+” znakom ”\*”.

</blockquote>

**Ključni pojmovi:** std::transform s lambdom, std::replace, istovremena zamjena dvaju znakova, iteratori stringa, const-ispravnost

**Ideja rješenja**

Ključno je da zamjena bude **istovremena**: dva uzastopna `std::replace` (`*`→`+` pa `+`→`*`) bi nakon prvog koraka sve zvjezdice već pretvorila u `+`, pa bi drugi korak sve pretvorio u `*`. Zato glavna funkcija `zamijeni` koristi `std::transform(s.begin(), s.end(), s.begin(), lambda)` – svaki znak se pogleda točno jednom i lambda vrati `+` za `*`, `*` za `+`, a sve ostalo nepromijenjeno; izlazni iterator je opet `s.begin()` pa se piše na isto mjesto. Kao alternativa prikazan je i `std::replace` u **tri** koraka preko privremenog znaka (`'\x01'`, koji se ne može pojaviti u tekstu) – isti princip kao zamjena dviju varijabli preko treće. Treća varijanta `zamijenjeno(const string&)` ne dira original nego vraća novi string. U `main`-u je namjerno prikazan i pogrešan pristup s dva `replace`-a da se vidi zašto ne radi.

**Rješenje** — datoteka `05_STL/S13_zamjena_zvjezdica_plus.cpp`

```cpp
// ============================================================
// Zadatak S13 - Zamjena * i +   (STL, zadatak 13)
// Tezina: * (lako)
// Pojmovi: std::transform s lambdom (na mjestu), std::replace,
//          istovremena zamjena dvaju znakova (privremeni znak),
//          rad s iteratorima stringa
// ------------------------------------------------------------
// U stringu su svi samoglasnici zamijenjeni znakom '*' ili '+'. Funkcija
// pomocu standardne biblioteke zamijeni svaku zvjezdicu znakom '+', a
// svaki '+' zvjezdicom - ISTOVREMENO (dva uzastopna replace-a bi sve
// pretvorila u isti znak). Primjer: "pr*gr+m*r+nj*" -> "pr+gr*m+r*nj+"
// ============================================================
#include <iostream>
#include <string>
#include <algorithm>   // std::transform, std::replace
using namespace std;

// Varijanta 1 (preporucena): std::transform obidje sve znakove i svaki
// pretvori lambdom; izlaz upisujemo na isto mjesto (s.begin()).
// Svaki znak se pogleda samo jednom, pa je zamjena "istovremena".
void zamijeni(string& s) {
    transform(s.begin(), s.end(), s.begin(), [](char c) {
        if (c == '*') return '+';
        if (c == '+') return '*';
        return c;   // sve ostalo (suglasnici, razmaci...) ostaje
    });
}

// Varijanta 2: std::replace u tri koraka preko privremenog znaka koji se
// sigurno ne pojavljuje u stringu (kao zamjena dviju varijabli preko trece).
void zamijeniReplace(string& s) {
    const char privremeni = '\x01';   // kontrolni znak - ne moze biti dio teksta
    replace(s.begin(), s.end(), '*', privremeni);   // * -> privremeni
    replace(s.begin(), s.end(), '+', '*');          // + -> *
    replace(s.begin(), s.end(), privremeni, '+');   // privremeni -> +
}

// Varijanta 3: ne mijenja original nego vraca novi string (const&-ispravno)
string zamijenjeno(const string& s) {
    string rezultat = s;
    zamijeni(rezultat);
    return rezultat;
}

int main() {
    string s = "pr*gr+m*r+nj*";
    cout << "Original:            " << s << endl;

    string kopija = s;
    zamijeni(kopija);
    cout << "transform:           " << kopija << endl;

    kopija = s;
    zamijeniReplace(kopija);
    cout << "replace (3 koraka):  " << kopija << endl;

    cout << "novi string:         " << zamijenjeno(s) << endl;

    // Cesta greska: dva uzastopna replace-a NISU istovremena -
    // nakon prvog su svi '*' postali '+', pa drugi sve pretvori u '*'.
    kopija = s;
    replace(kopija.begin(), kopija.end(), '*', '+');
    replace(kopija.begin(), kopija.end(), '+', '*');
    cout << "POGRESNO (2 replace): " << kopija << endl;

    // Jos jedan primjer, s razmacima i znakovima koji se ne diraju
    string recenica = "*bj+ktn* *r+j*nt+r*n* pr+gr*m+r*nj+!";
    cout << "\nOriginal: " << recenica << endl;
    cout << "Zamjena:  " << zamijenjeno(recenica) << endl;
    return 0;
}
```

**Ispis programa**

```text
Original:            pr*gr+m*r+nj*
transform:           pr+gr*m+r*nj+
replace (3 koraka):  pr+gr*m+r*nj+
novi string:         pr+gr*m+r*nj+
POGRESNO (2 replace): pr*gr*m*r*nj*

Original: *bj+ktn* *r+j*nt+r*n* pr+gr*m+r*nj+!
Zamjena:  +bj*ktn+ +r*j+nt*r+n+ pr*gr+m*r+nj*!
```

**Na što paziti (česte greške na kolokviju)**

- Dva uzastopna `std::replace` – nije istovremeno, sve završi kao `*`; rješenje koristi `transform` (ili tri `replace`-a s privremenim znakom).
- Lambda u `transform`-u koja ne vraća znak za „sve ostalo“ (zaboravljen `return c`) – ostali znakovi bi se izgubili ili ne bi kompajliralo.
- Miješanje tipova povratne vrijednosti u lambdi (npr. `return "+"` kao string umjesto `'+'` kao char) – lambda mora vraćati `char`.
- Ručna `for` petlja umjesto funkcija standardne biblioteke – zadatak izričito traži STL.

**Napomene uz tekst zadatka**

Zadatak ne daje `main` ni primjer, pa je demonstrirano na primjeru iz uputa `pr*gr+m*r+nj*` -> `pr+gr*m+r*nj+` i na duljoj rečenici s razmacima i interpunkcijom. Navodnici u zadatku (”*”, ”+”) tumačeni su kao pojedinačni znakovi `'*'` i `'+'`.

---

<a id="s14"></a>

### S14 · Riječi (sortiranje po duljini, funkcijski objekti)  <span class="badge d2">★★ srednje</span>

**Zadatak** (STL, 14.) · **Težina:** ★★☆ srednje
 — Traži pisanje dvaju funkcijskih objekata (komparator bez stanja i predikat sa stanjem n) i njihovo uklapanje u stable_sort i remove_if, uz čitanje datoteke copy-jem i iznimku; više koncepata, ali svaki je standardan.

<blockquote markdown="1">

Koristeći algorithm iz standardne biblioteke i funkcijske objekte napišite funkcije koje rade sljedeće:

- čita datoteku i sprema je u vektor stringova (koristiti std::copy),
- sortira riječi u vektoru po duljini riječi (koristiti funkcijski objekt),
- iz vektora izbacuje sve riječi koje su kraće od n znakova (koristiti funkcijski objekt),
- ispisuje preostale riječi (koristiti std::copy).

</blockquote>

**Ključni pojmovi:** funkcijski objekt (operator()), funkcijski objekt sa stanjem, std::stable_sort s komparatorom, erase-remove idiom (std::remove_if), istream_iterator / ostream_iterator + std::copy, std::runtime_error

**Ideja rješenja**

Funkcijski objekt je klasa s `operator()`, pa ga algoritam može pozivati kao funkciju. `KracaJe` je komparator za sortiranje: `operator()(const string& a, const string& b) const` vraća `a.size() < b.size()` - stroga relacija "<" koju `sort` zahtijeva. `KracaOd` je predikat SA STANJEM: granicu `n` dobije kroz `explicit` konstruktor i pamti je u članu, pa ga `remove_if` može zvati s jednim argumentom, a `n` ne mora biti hardkodiran. `ucitajRijeci` otvara datoteku (`runtime_error` ako ne uspije) i `copy`-jem iz `istream_iterator<string>` u `back_inserter` puni vektor. `sortirajPoDuljini` zove `stable_sort(begin, end, KracaJe())` - privremeni objekt s zagradama; `stable_sort` umjesto `sort` zato što `sort` nije stabilan i riječi jednake duljine bi mogle završiti u različitom redoslijedu na različitim prevoditeljima. `izbaciKraceOd(rijeci, n)` primjenjuje erase-remove idiom s `KracaOd(n)`, a `ispisi` kopira vektor u `ostream_iterator<string>(cout, " ")`. `main` s `n = 5` pokazuje sve korake i iznimku za nepostojeću datoteku.

**Rješenje** — datoteka `05_STL/S14_rijeci_funkcijski_objekti.cpp`

```cpp
// ============================================================
// Zadatak S14 - Rijeci (sortiranje po duljini, funkcijski objekti)   (STL, zadatak 14)
// Tezina: ** (srednje)
// Pojmovi: funkcijski objekt (operator()), funkcijski objekt sa stanjem,
//          std::stable_sort s komparatorom, erase-remove idiom (std::remove_if),
//          istream_iterator/ostream_iterator + std::copy, runtime_error
// ------------------------------------------------------------
// Rijeci iz datoteke ucitaju se u vector<string> (copy), sortiraju po
// duljini pomocu funkcijskog objekta-komparatora, iz vektora se izbace sve
// rijeci krace od n znakova pomocu funkcijskog objekta koji pamti n, a
// preostale rijeci se ispisu (copy). Nepostojeca datoteka -> runtime_error.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>   // copy, stable_sort, remove_if
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>   // runtime_error
using namespace std;

// Funkcijski objekt = klasa s operator(); algoritam ga poziva kao funkciju.
// Komparator za sort: "a ide ispred b ako je a kraca". Mora biti const
// (ne mijenja stanje) i primati const& (bez kopiranja stringova).
struct KracaJe {
    bool operator()(const string& a, const string& b) const {
        return a.size() < b.size();
    }
};

// Funkcijski objekt SA STANJEM - prednost pred obicnom funkcijom: granicu n
// dobije kroz konstruktor pa remove_if moze zvati operator() s jednim argumentom.
class KracaOd {
    size_t n;
public:
    explicit KracaOd(size_t granica) : n(granica) {}
    bool operator()(const string& s) const { return s.size() < n; }
};

// 1) ucitavanje: istream_iterator<string> cita rijec po rijec (kao ulaz >> rijec),
//    prazan istream_iterator<string>() je kraj toka; back_inserter zove push_back.
//    Interpunkcija ostaje dio rijeci ("alat.") jer zadatak ne trazi ciscenje.
vector<string> ucitajRijeci(const string& imeDatoteke) {
    ifstream ulaz(imeDatoteke);
    if (!ulaz)
        throw runtime_error("Ne mogu otvoriti datoteku: " + imeDatoteke);

    vector<string> rijeci;
    copy(istream_iterator<string>(ulaz), istream_iterator<string>(), back_inserter(rijeci));
    return rijeci;
}

// 2) sortiranje po duljini: komparator je privremeni objekt KracaJe().
//    stable_sort umjesto sort zato sto sort NIJE stabilan - rijeci jednake
//    duljine mogle bi zavrsiti u razlicitom redoslijedu na razlicitim
//    prevoditeljima; stable_sort cuva njihov izvorni (ulazni) redoslijed.
void sortirajPoDuljini(vector<string>& rijeci) {
    stable_sort(rijeci.begin(), rijeci.end(), KracaJe());
}

// 3) izbacivanje rijeci kracih od n: remove_if samo premjesti zadrzane
//    elemente na pocetak i vrati novi logicki kraj, erase zatim skrati vektor
//    (erase-remove idiom). Predikat je objekt KracaOd(n) koji "nosi" n.
void izbaciKraceOd(vector<string>& rijeci, size_t n) {
    rijeci.erase(remove_if(rijeci.begin(), rijeci.end(), KracaOd(n)),
                 rijeci.end());
}

// 4) ispis: copy u ostream_iterator koji iza svake rijeci ispise separator.
void ispisi(const vector<string>& rijeci) {
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(cout, " "));
    cout << '\n';
}

int main() {
    const size_t n = 5;   // granica: izbacujemo rijeci krace od n znakova

    try {
        vector<string> rijeci = ucitajRijeci("dat.txt");
        cout << "Ucitano rijeci: " << rijeci.size() << '\n';
        ispisi(rijeci);

        sortirajPoDuljini(rijeci);
        cout << "\nSortirano po duljini:\n";
        ispisi(rijeci);

        izbaciKraceOd(rijeci, n);
        cout << "\nNakon izbacivanja rijeci kracih od " << n << " znakova ("
             << rijeci.size() << "):\n";
        ispisi(rijeci);
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke: datoteka koja ne postoji
    cout << "\n--- nepostojeca datoteka ---\n";
    try {
        ispisi(ucitajRijeci("nepostojeca.txt"));
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano rijeci: 52
Programiranje u C++ je zabavno, a STL je mocan alat. Vektori, liste i mape su spremnici. Algoritmi kao sto su sort, copy i transform rade s iteratorima. Kad se nauci, STL je jednostavan; a kad se ne nauci, sve je tesko. Je li to tako? Da, to je tako. Programiranje je vjestina. 

Sortirano po duljini:
u a i i s a je je su su se je se ne je Je li to to je je C++ STL kao sto Kad STL kad sve Da, mape copy rade mocan alat. liste sort, tako? tako. nauci, nauci, tesko. zabavno, Vektori, Algoritmi transform vjestina. spremnici. iteratorima. jednostavan; Programiranje Programiranje 

Nakon izbacivanja rijeci kracih od 5 znakova (19):
mocan alat. liste sort, tako? tako. nauci, nauci, tesko. zabavno, Vektori, Algoritmi transform vjestina. spremnici. iteratorima. jednostavan; Programiranje Programiranje 

--- nepostojeca datoteka ---
Greska: Ne mogu otvoriti datoteku: nepostojeca.txt
```

**Na što paziti (česte greške na kolokviju)**

- Komparator koji vraća `<=` umjesto `<` nije strict weak ordering i uzrokuje nedefinirano ponašanje u `sort`-u; `KracaJe` koristi `<`.
- Predaja tipa umjesto objekta (`stable_sort(..., KracaJe)`) ne kompajlira - treba instanca `KracaJe()`; isto za `KracaOd(n)`.
- `operator()` bez `const` - algoritmi često rade s const kopijom predikata, pa je dobar običaj (i ovdje) označiti ga `const`.
- Hardkodirana granica u predikatu (npr. `s.size() < 5`) umjesto člana klase; rješenje pamti `n` u objektu, pa isti razred radi za bilo koji n.
- Zaboravljen `erase` nakon `remove_if` - vektor ostaje jednako dug.

**Napomene uz tekst zadatka**

Zadatak ne zadaje vrijednost n, ime datoteke ni main: odabran je n = 5 kao konstanta u main-u, ulaz je `dat.txt`, a main sam napisao. "Funkcijski objekt" tumačen je kao klasa s `operator()` (ne lambda). Za sortiranje je korišten `stable_sort` umjesto `sort` radi determinističkog ispisa riječi jednake duljine - na ispitu bi i `sort` bio prihvaćen. Interpunkcija ostaje dio riječi jer zadatak ne traži čišćenje.

---

<a id="s15"></a>

### S15 · Zamjena brojeva manjih od m (iznimka)  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 15.) · **Težina:** ★☆☆ lako
 — Jedna funkcija s dva standardna algoritma (find, replace_if) i jednom iznimkom; jedini detalj na koji treba paziti je redoslijed provjere i zamjene te hvatanje m u lambdi.

<blockquote markdown="1">

Napisati funkciju u kojem će se u vektoru brojeva svako pojavljivanje broja manjeg od m zamijeniti brojem n. Ako nema broja m u vektoru, funkcija baca iznimku. Koristiti standardne algoritme. U main funkciji testirati funkciju i uhvatiti iznimku ako je bačena.

</blockquote>

**Ključni pojmovi:** std::find, std::replace_if s lambdom koja hvata m, vlastita klasa iznimke (runtime_error), try/catch u main-u, ostream_iterator

**Ideja rješenja**

Funkcija `zamijeniManjeOd(vector<int>& v, int m, int n)` prima vektor po ne-const referenci jer ga mijenja. Prvo `find(v.begin(), v.end(), m)` provjerava postoji li m u vektoru – ako vrati `end()`, baca se iznimka `NemaBroja` (mala klasa izvedena iz `runtime_error`, s porukom sastavljenom preko `to_string(m)`), i to PRIJE bilo kakve izmjene, pa vektor ostaje netaknut. Zatim `replace_if(v.begin(), v.end(), [m](int x){ return x < m; }, n)` svaki element manji od m zamijeni s n; lambda mora uhvatiti `m` jer je to parametar funkcije. Pomoćna funkcija `testiraj` prima kopiju vektora (po vrijednosti) i zamata poziv u `try/catch`, pa `main` na istom početnom vektoru pokazuje tri slučaja: m postoji i ima manjih (zamjena), m postoji ali nema manjih (vektor nepromijenjen) i m ne postoji (iznimka uhvaćena po `const NemaBroja&` i ispisana s `what()`). Ispis je `copy` na `ostream_iterator`.

**Rješenje** — datoteka `05_STL/S15_zamjena_manjih_od_m.cpp`

```cpp
// ============================================================
// Zadatak S15 - Zamjena brojeva manjih od m (iznimka)   (STL, zadatak 15)
// Tezina: * (lako)
// Pojmovi: std::find, std::replace_if s lambdom koja hvata m,
//          vlastita klasa iznimke (nasljedjuje runtime_error),
//          try/catch u main-u, ostream_iterator
// ------------------------------------------------------------
// Funkcija u vektoru cijelih brojeva svaki broj manji od m zamijeni brojem n.
// Ako broj m uopce ne postoji u vektoru, funkcija baca iznimku (vektor ostaje
// nepromijenjen). Koriste se standardni algoritmi (find, replace_if).
// U main-u se funkcija testira u oba slucaja i iznimka se hvata i ispisuje.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // find, replace_if, copy
#include <iterator>    // ostream_iterator
#include <stdexcept>   // runtime_error
using namespace std;

// Vlastita iznimka: nasljedjuje runtime_error pa je hvata i opceniti
// catch (const exception&), a poruka se dohvaca s what().
class NemaBroja : public runtime_error {
public:
    explicit NemaBroja(int m)
        : runtime_error("broj " + to_string(m) + " ne postoji u vektoru") {}
};

// Vektor se mijenja pa ga primamo po (ne-const) referenci.
void zamijeniManjeOd(vector<int>& v, int m, int n) {
    // 1) provjera PRIJE izmjene: find vraca end() ako m nije pronadjen.
    //    Tako vektor ostaje netaknut kad se baci iznimka.
    if (find(v.begin(), v.end(), m) == v.end())
        throw NemaBroja(m);

    // 2) replace_if: svaki element za koji predikat vrijedi zamijeni s n.
    //    Lambda mora uhvatiti m ([m]) jer je to lokalna varijabla funkcije.
    replace_if(v.begin(), v.end(), [m](int x) { return x < m; }, n);
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

// Pomocna funkcija za testiranje: poziv funkcije zamotan u try/catch,
// pa main moze pokazati vise razlicitih slucajeva bez ponavljanja koda.
void testiraj(vector<int> v, int m, int n) {
    cout << "\nm = " << m << ", n = " << n << endl;
    ispisi("  prije:   ", v);
    try {
        zamijeniManjeOd(v, m, n);
        ispisi("  poslije: ", v);
    } catch (const NemaBroja& e) {
        cout << "  Iznimka: " << e.what() << endl;
    }
}

int main() {
    const vector<int> v = { 5, -3, 12, 7, -8, 0, 15, 7, 4 };

    testiraj(v, 7, 0);      // 7 postoji -> svi manji od 7 postaju 0
    testiraj(v, -8, 100);   // -8 postoji, ali nema manjih -> vektor nepromijenjen
    testiraj(v, 100, 0);    // 100 ne postoji -> iznimka

    return 0;
}
```

**Ispis programa**

```text

m = 7, n = 0
  prije:   5 -3 12 7 -8 0 15 7 4 
  poslije: 0 0 12 7 0 0 15 7 0 

m = -8, n = 100
  prije:   5 -3 12 7 -8 0 15 7 4 
  poslije: 5 -3 12 7 -8 0 15 7 4 

m = 100, n = 0
  prije:   5 -3 12 7 -8 0 15 7 4 
  Iznimka: broj 100 ne postoji u vektoru
```

**Na što paziti (česte greške na kolokviju)**

- Zaboravljena provjera postoji li m (`find`) ili provjera napravljena nakon `replace_if` – rješenje provjerava prije izmjene pa je vektor nepromijenjen kad se baci iznimka.
- Lambda `[](int x){ return x < m; }` bez hvatanja `m` ne prevodi se; potrebno je `[m]`.
- Miješanje `replace` (zamjenjuje točno jednu vrijednost) i `replace_if` (zamjenjuje po predikatu) – ovdje treba `replace_if` jer uvjet je `x < m`.
- Iznimka koja nije uhvaćena u `main`-u ruši program; ovdje je poziv u `try/catch` i hvata se po const referenci.
- Predaja vektora po vrijednosti u funkciju za zamjenu – tada bi se mijenjala kopija; funkcija zato prima `vector<int>&`.

**Napomene uz tekst zadatka**

Zadatak ne propisuje tip iznimke – odabrana je vlastita klasa `NemaBroja` izvedena iz `runtime_error` (mogla bi biti i obična `runtime_error`/`invalid_argument`). Testni vektor i vrijednosti m, n su odabrani u rješenju jer ih zadatak ne zadaje.

---

<a id="s16"></a>

### S16 · Izbacivanje prostih, kopiranje parnih  <span class="badge d2">★★ srednje</span>

**Zadatak** (STL, 16.) · **Težina:** ★★☆ srednje
 — Kombinacija cetiri STL algoritma (copy s istream/ostream_iteratorom, remove_if + erase, copy_if) uz citanje datoteke i iznimku; svaki dio je jednostavan, ali treba znati erase-remove idiom, da transform_if ne postoji i napisati robustan predikat za proste brojeve.

<blockquote markdown="1">

Koristeći funkcije iz algorithm napišite:

- funkciju koja otvara datoteku i sprema njen sadržaj u vektor cijelih brojeva (koristite std::copy).
- funkciju koja iz vektor izbacuje sve brojeve koji su prosti.
- funkciju koja parne brojeve iz vektora prebaci u drugi vektor (koristite std::transform_if).
- funkciju koja ispisuje vektor (koristite std::copy i ispišite drugi vektor).

</blockquote>

**Ključni pojmovi:** std::copy + istream_iterator/ostream_iterator, back_inserter, erase-remove idiom (remove_if), std::copy_if, lambda predikat, citanje datoteke uz iznimku, predikat za proste bez prekoracenja int

**Ideja rješenja**

Rjesenje je podijeljeno u cetiri funkcije, tocno kako zadatak trazi. `ucitajIzDatoteke` otvara `ifstream`, baca `runtime_error` ako datoteka ne postoji i puni vektor s `copy(istream_iterator<int>(dat), istream_iterator<int>(), back_inserter(v))` - prazni `istream_iterator` oznacava kraj toka, a `back_inserter` poziva `push_back` pa vektor ne treba dimenzionirati unaprijed. `izbaciProste` koristi erase-remove idiom: `remove_if` s pomocnim predikatom `jeProst` (brojevi manji od 2 nisu prosti) gura zadrzane elemente na pocetak i vraca novi logicki kraj, a `erase` stvarno skrati vektor. Petlja u `jeProst` koristi uvjet `d <= n / d` umjesto `d * d <= n`, pa nema prekoracenja int-a ni za proste blizu INT_MAX (npr. 2147483647). `kopirajParne` umjesto nepostojeceg `std::transform_if` koristi `copy_if` s lambdom `x % 2 == 0` (radi i za 0 i negativne brojeve) u novi vektor koji vraca po vrijednosti. `ispisi` ispisuje vektor s `copy` u `ostream_iterator<int>(cout, " ")`. `main` sve poziva unutar `try` bloka i ispisuje pocetni vektor, vektor bez prostih i drugi (parni) vektor.

**Rješenje** — datoteka `05_STL/S16_prosti_parni.cpp`

```cpp
// ============================================================
// Zadatak S16 - Izbacivanje prostih, kopiranje parnih   (STL, zadatak 16)
// Tezina: ** (srednje)
// Pojmovi: std::copy + istream_iterator/ostream_iterator, back_inserter,
//          erase-remove idiom (remove_if), copy_if, predikat (lambda),
//          citanje datoteke uz iznimku
// ------------------------------------------------------------
// Iz datoteke brojevi.txt ucitamo cijele brojeve u vektor (std::copy),
// izbacimo sve proste brojeve (remove_if + erase), parne brojeve
// prebacimo u drugi vektor (copy_if, jer std::transform_if ne postoji)
// i ispisemo vektore pomocu std::copy u ostream_iterator.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>
using namespace std;

// 1) Otvara datoteku i sadrzaj sprema u vektor pomocu std::copy.
//    istream_iterator<int> cita brojeve iz toka dok ne dodje do kraja;
//    back_inserter poziva push_back pa vektor ne treba unaprijed dimenzionirati.
vector<int> ucitajIzDatoteke(const string& ime) {
    ifstream dat(ime);
    if (!dat)
        throw runtime_error("Ne mogu otvoriti datoteku: " + ime);

    vector<int> v;
    copy(istream_iterator<int>(dat), istream_iterator<int>(), back_inserter(v));
    return v;
}

// Pomocni predikat: je li n prost? (0, 1 i negativni brojevi nisu prosti)
//    Uvjet d <= n / d umjesto d * d <= n: za proste blizu INT_MAX (npr. 2147483647)
//    bi d * d = 46341 * 46341 premasio int (nedefinirano ponasanje).
bool jeProst(int n) {
    if (n < 2) return false;
    for (int d = 2; d <= n / d; ++d)
        if (n % d == 0) return false;
    return true;
}

// 2) Izbacuje sve proste brojeve iz vektora.
//    remove_if samo "gura" elemente koje zadrzavamo na pocetak i vraca
//    iterator na novi logicki kraj - velicina se NE mijenja, pa je obavezan erase.
void izbaciProste(vector<int>& v) {
    v.erase(remove_if(v.begin(), v.end(), jeProst), v.end());
}

// 3) Parne brojeve prebaci u drugi vektor.
//    NAPOMENA: u zadatku pise std::transform_if, ali ta funkcija NE postoji u
//    standardnoj biblioteci. Kopiranje uz uvjet radi std::copy_if
//    (alternativa: remove_copy_if s obrnutim predikatom).
vector<int> kopirajParne(const vector<int>& v) {
    vector<int> parni;
    copy_if(v.begin(), v.end(), back_inserter(parni),
            [](int x) { return x % 2 == 0; });   // radi i za negativne i za 0
    return parni;
}

// 4) Ispis vektora pomocu std::copy u ostream_iterator (separator " ").
void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    try {
        vector<int> brojevi = ucitajIzDatoteke("brojevi.txt");
        ispisi("Ucitano iz datoteke: ", brojevi);

        izbaciProste(brojevi);
        ispisi("Bez prostih brojeva:  ", brojevi);

        vector<int> parni = kopirajParne(brojevi);
        ispisi("Parni (drugi vektor): ", parni);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << endl;
        return 1;
    }
    return 0;
}
```

**Ispis programa**

```text
Ucitano iz datoteke: 5 -3 12 7 -8 0 15 -1 9 4 11 -6 2 8 3 
Bez prostih brojeva:  -3 12 -8 0 15 -1 9 4 -6 8 
Parni (drugi vektor): 12 -8 0 4 -6 8
```

**Na što paziti (česte greške na kolokviju)**

- Pozvati `remove_if` bez `erase` - velicina vektora se ne mijenja, na kraju ostaju "smece" elementi; rjesenje koristi `v.erase(remove_if(...), v.end())`.
- Pokusaj koristenja `std::transform_if` koji ne postoji u standardu (ne kompajlira se); ispravno je `copy_if` (ili `remove_copy_if` s obrnutim predikatom).
- Predikat za proste koji za 0, 1 ili negativne brojeve vraca `true`; `jeProst` prvo provjerava `n < 2`.
- Uvjet petlje `d * d <= n` za proste blizu INT_MAX (2147483647) prekoraci int (46341 * 46341 > INT_MAX, nedefinirano ponasanje, prost broj ostane u vektoru); ispravno je `d <= n / d` (ili `long long`). Provjereno s UBSan-om na ulazu 2147483647, 2147483629, 46349.
- `copy` u vektor bez `back_inserter` (pisanje preko `begin()` praznog vektora je nedefinirano ponasanje).
- Ne provjeriti je li datoteka otvorena - program bi tiho radio s praznim vektorom.

**Napomene uz tekst zadatka**

U zadatku pise `std::transform_if` - ta funkcija ne postoji u standardnoj biblioteci, koristen je `std::copy_if` (oznaceno NAPOMENOM u kodu). Rijec "prebaci" protumacena je kao kopiranje parnih u drugi vektor (izvorni vektor ostaje nepromijenjen), u skladu s uputom voditelja. Ulazna datoteka je postojeca `brojevi.txt`. Recenzentov nalaz o prekoracenju u `jeProst` je tocan i ispravljen (uvjet `d <= n / d`); izlaz na uzorku brojevi.txt ostaje isti.

---

<a id="s17"></a>

### S17 · Prvi negativni (find_if, replace_if, iznimke)  <span class="badge d2">★★ srednje</span>

**Zadatak** (STL, 17.) · **Težina:** ★★☆ srednje
 — Datoteke uz iznimke, vlastita klasa iznimke i dva STL algoritma (find_if, replace_if) – više povezanih zahtjeva, ali svaki je kratak.

<blockquote markdown="1">

Napišite C++ program koji čita cijele brojeve iz datoteke i pohranjuje ih u std::vector. Program treba omogućiti:

- Pronalaženje prvog negativnog broja u vektoru koristeći std::find_if. Ako se pronađe negativan broj, program treba baciti iznimku i uhvatiti je kako bi prikazao odgovarajuću poruku o pogrešci.
- Zamjenu svih negativnih brojeva s nulom koristeći std::replace_if.

Koristite iznimke za upravljanje pogreškama prilikom ulazno-izlaznih operacija s datotekama. Nakon obrade, program treba ispisati izmijenjeni vektor.

Napomena: Korisnik unosi brojeve u datoteku, a program ih zatim učitava iz te datoteke za daljnju obradu.

</blockquote>

**Ključni pojmovi:** std::find_if, std::replace_if, vlastita iznimka (nasljeđuje runtime_error), ugniježđeni try/catch, čitanje datoteke uz iznimke, lambda predikat

**Ideja rješenja**

`ucitajBrojeve` otvara datoteku i baca `runtime_error` ako otvaranje ne uspije; brojevi se čitaju petljom `while (dat >> x)`, a nakon nje provjera `!dat.eof()` otkriva da je čitanje stalo na podatku koji nije cijeli broj – i to je greška koja se javlja iznimkom. Klasa `NegativanBroj` nasljeđuje `runtime_error` (pa je hvata i generički `catch (const exception&)`), poruku gradi s `to_string`, a dodatno pamti pronađenu vrijednost. `provjeriNegativne` koristi `find_if` s lambdom `x < 0`; ako iterator nije `end()`, baca `NegativanBroj(*it, it - v.begin())` (razlika iteratora daje indeks). U `main` je ta provjera u **unutarnjem** `try` bloku – iznimka se uhvati i ispiše, a program nastavlja: `zamijeniNegativneNulom` s `replace_if(begin, end, predikat, 0)` zamijeni sve negativne nulom i vektor se ispiše s `copy` u `ostream_iterator`. Vanjski `try` hvata greške s datotekom, a na kraju se dodatno demonstrira otvaranje nepostojeće datoteke. Napomena iz zadatka o korisnikovom unosu znači samo da se brojevi upisuju u datoteku prije pokretanja – koristi se postojeća `brojevi.txt`.

**Rješenje** — datoteka `05_STL/S17_negativni_find_if.cpp`

```cpp
// ============================================================
// Zadatak S17 - Prvi negativni (find_if, replace_if, iznimke)   (STL, zadatak 17)
// Tezina: ** (srednje)
// Pojmovi: citanje datoteke uz iznimke, std::find_if, std::replace_if,
//          vlastita klasa iznimke (nasljedjuje runtime_error), lambda predikat,
//          ostream_iterator
// ------------------------------------------------------------
// Program ucitava cijele brojeve iz datoteke brojevi.txt u vektor.
// find_if trazi prvi negativan broj - ako postoji, baca se iznimka koju
// main hvata i ispisuje poruku. Zatim replace_if sve negativne zamijeni
// nulom i ispise se izmijenjeni vektor. Greske pri radu s datotekom
// (nepostojeca datoteka, neispravan sadrzaj) takodjer se javljaju iznimkama.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <stdexcept>
using namespace std;

// Vlastita iznimka: nasljedjuje runtime_error pa je "obicni" catch(exception&)
// takodjer hvata, a dodatno pamti pronadjenu vrijednost.
class NegativanBroj : public runtime_error {
    int vrijednost;
public:
    NegativanBroj(int v, size_t pozicija)
        : runtime_error("pronadjen negativan broj " + to_string(v) +
                        " na poziciji " + to_string(pozicija)),
          vrijednost(v) {}
    int getVrijednost() const { return vrijednost; }
};

// Ucitava brojeve iz datoteke; sve greske javlja iznimkom.
// (Korisnik brojeve upisuje u datoteku prije pokretanja programa.)
vector<int> ucitajBrojeve(const string& ime) {
    ifstream dat(ime);
    if (!dat.is_open())
        throw runtime_error("ne mogu otvoriti datoteku '" + ime + "'");

    vector<int> v;
    int x;
    while (dat >> x)
        v.push_back(x);

    // petlja staje ili na kraju datoteke (u redu) ili na podatku koji nije
    // cijeli broj (failbit bez eof) - to je greska pri citanju
    if (!dat.eof())
        throw runtime_error("neispravan sadrzaj datoteke '" + ime + "'");
    return v;
}

// find_if vraca iterator na prvi element za koji je predikat istinit
// (ili end() ako takvog nema). Ako negativan postoji - bacamo iznimku.
void provjeriNegativne(const vector<int>& v) {
    auto it = find_if(v.begin(), v.end(), [](int x) { return x < 0; });
    if (it != v.end())
        throw NegativanBroj(*it, it - v.begin());   // it - begin() = indeks
}

// replace_if: svaki element za koji predikat vrijedi zamijeni zadanom vrijednoscu
void zamijeniNegativneNulom(vector<int>& v) {
    replace_if(v.begin(), v.end(), [](int x) { return x < 0; }, 0);
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    try {
        vector<int> brojevi = ucitajBrojeve("brojevi.txt");
        ispisi("Ucitano: ", brojevi);

        // Trazenje prvog negativnog: iznimku hvatamo odmah da bi program
        // mogao nastaviti sa zamjenom negativnih brojeva nulom.
        try {
            provjeriNegativne(brojevi);
            cout << "Nema negativnih brojeva." << endl;
        } catch (const NegativanBroj& e) {
            cout << "Greska: " << e.what()
                 << " (vrijednost " << e.getVrijednost() << ")" << endl;
        }

        zamijeniNegativneNulom(brojevi);
        ispisi("Nakon zamjene negativnih nulom: ", brojevi);
    } catch (const exception& e) {   // greske s datotekom
        cout << "Greska s datotekom: " << e.what() << endl;
        return 1;
    }

    // Demonstracija iznimke pri otvaranju nepostojece datoteke
    try {
        vector<int> v = ucitajBrojeve("ne_postoji.txt");
        ispisi("Ucitano: ", v);
    } catch (const exception& e) {
        cout << "Greska s datotekom: " << e.what() << endl;
    }
    return 0;
}
```

**Ispis programa**

```text
Ucitano: 5 -3 12 7 -8 0 15 -1 9 4 11 -6 2 8 3 
Greska: pronadjen negativan broj -3 na poziciji 1 (vrijednost -3)
Nakon zamjene negativnih nulom: 5 0 12 7 0 0 15 0 9 4 11 0 2 8 3 
Greska s datotekom: ne mogu otvoriti datoteku 'ne_postoji.txt'
```

**Na što paziti (česte greške na kolokviju)**

- Dereferencirati rezultat `find_if` bez provjere `!= end()` – nedefinirano ponašanje kad negativnog nema.
- Staviti `find_if` i `replace_if` u isti `try` blok: iznimka bi preskočila zamjenu i ispis; rješenje ima ugniježđeni `try` samo oko provjere.
- Hvatati iznimku po vrijednosti (`catch (NegativanBroj e)`) – gubi se polimorfizam i nepotrebno kopira; ispravno je `const NegativanBroj&`.
- Pogrešan redoslijed argumenata `replace_if` (predikat pa nova vrijednost, ne obrnuto).
- Ne provjeriti otvaranje datoteke ili tiho ignorirati neispravan sadržaj (failbit bez eof).

**Napomene uz tekst zadatka**

Zadatak kaže "korisnik unosi brojeve u datoteku" – po uputi to je samo objašnjeno u komentaru, koristi se pripremljena `brojevi.txt`. Tip iznimke nije zadan; odabrana je vlastita klasa izvedena iz `runtime_error`. Redoslijed: prvo find_if (iznimka se uhvati), zatim replace_if i ispis, kako sugerira voditelj.

---

<a id="s18"></a>

### S18 · sort, transform, accumulate  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 18.) · **Težina:** ★☆☆ lako
 — Jedna funkcija s tri uzastopna standardna poziva (`sort`, `transform`, `accumulate`), svaki u jednoj liniji, bez rubnih slučajeva.

<blockquote markdown="1">

Napišite C++ program koji koristi std::vector za pohranu cijelih brojeva. Implementirajte funkciju koja koristi STL algoritme std::sort, std::transform, i std::accumulate za:

- Sortiranje brojeva.
- Množenje svakog elementa s k koristeći std::transform.
- Zbrajanje svih brojeva koristeći std::accumulate.

</blockquote>

**Ključni pojmovi:** std::sort, std::transform na mjestu, std::accumulate, lambda koja hvata k, ne-const referenca

**Ideja rješenja**

Sva tri zahtjeva su u jednoj funkciji `int obradi(vector<int>& v, int k)`. Vektor ide po ne-const referenci jer ga funkcija mijenja (sortira i množi), a zbroj se vraća kao povratna vrijednost. Prvo `sort(v.begin(), v.end())` sortira uzlazno zadanom usporedbom `operator<`. Zatim `transform(v.begin(), v.end(), v.begin(), [k](int x){ return x * k; })` množi svaki element s `k` – izlazni iterator je opet `v.begin()`, pa se rezultat upisuje preko starih vrijednosti; lambda hvata `k` jer je to parametar funkcije. Na kraju `accumulate(v.begin(), v.end(), 0)` zbraja sve elemente počevši od 0. U `main` se ispisuje vektor prije i poslije (preko `copy` u `ostream_iterator`) te vraćeni zbroj: zbroj originala je 58, pomnožen s 3 daje 174.

**Rješenje** — datoteka `05_STL/S18_sort_transform_accumulate.cpp`

```cpp
// ============================================================
// Zadatak S18 - sort, transform, accumulate   (STL, zadatak 18)
// Tezina: * (lako)
// Pojmovi: std::sort, std::transform na mjestu, std::accumulate,
//          lambda koja hvata k, ne-const referenca, ostream_iterator
// ------------------------------------------------------------
// Program cuva cijele brojeve u std::vector. Funkcija obradi(v, k) pomocu
// STL algoritama sortira brojeve (sort), pomnozi svaki element s k
// (transform) i vrati zbroj svih elemenata (accumulate).
// Vektor se sortira i mnozi na mjestu, a zbroj je povratna vrijednost.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // sort, transform, copy
#include <numeric>     // accumulate
#include <iterator>    // ostream_iterator
using namespace std;

// Vektor se mijenja (sortira i mnozi) pa ga primamo po ne-const referenci;
// rezultat zbrajanja vracamo kao povratnu vrijednost.
int obradi(vector<int>& v, int k) {
    // 1) sort: uzlazno, zadana usporedba je operator<
    sort(v.begin(), v.end());

    // 2) transform: ulaz [begin, end), izlaz opet od begin -> upisuje preko
    //    starih vrijednosti. Lambda hvata k ([k]) jer je k parametar funkcije.
    transform(v.begin(), v.end(), v.begin(), [k](int x) { return x * k; });

    // 3) accumulate: zbraja sve elemente pocevsi od pocetne vrijednosti 0.
    //    Tip pocetne vrijednosti odredjuje tip zbroja (0 -> int).
    return accumulate(v.begin(), v.end(), 0);
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main() {
    vector<int> brojevi = { 5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3 };
    const int k = 3;

    ispisi("Prije:   ", brojevi);
    int zbroj = obradi(brojevi, k);
    ispisi("Poslije (sortirano i pomnozeno s " + to_string(k) + "): ", brojevi);
    cout << "Zbroj svih elemenata: " << zbroj << endl;

    return 0;
}
```

**Ispis programa**

```text
Prije:   5 -3 12 7 -8 0 15 -1 9 4 11 -6 2 8 3 
Poslije (sortirano i pomnozeno s 3): -24 -18 -9 -3 0 6 9 12 15 21 24 27 33 36 45 
Zbroj svih elemenata: 174
```

**Na što paziti (česte greške na kolokviju)**

- Zaboraviti `#include <numeric>` za `accumulate` (nije u `<algorithm>`).
- Primiti vektor po vrijednosti ili `const&` – onda `sort`/`transform` mijenjaju kopiju ili se uopće ne prevode.
- Lambda bez hvatanja `[k]` ne vidi parametar `k` i ne prevodi se.
- Krivi tip početne vrijednosti u `accumulate` (npr. `0.0` daje `double` zbroj, a `0` uz `double` elemente reže decimale).

**Napomene uz tekst zadatka**

Zadatak ne propisuje potpis funkcije ni `main`; izabrano je da funkcija mijenja vektor na mjestu i vraća zbroj kao `int`. Brojevi u `main` su isti kao u `brojevi.txt`, ali se ne čitaju iz datoteke jer zadatak traži samo `std::vector` kao pohranu.

---

<a id="s19"></a>

### S19 · Uklanjanje negativnih (remove_if)  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 19.) · **Težina:** ★☆☆ lako
 — Jedna funkcija s jednim algoritmom (`remove_if` + `erase`), rubrika ju izričito navodi kao lak zadatak.

<blockquote markdown="1">

Napišite program koji koristi std::vector za pohranu brojeva. Implementirajte funkciju koja koristi STL algoritme std::remove_if kako bi uklonila sve negativne brojeve iz vektora. Na kraju, ispišite modificirani vektor.

</blockquote>

**Ključni pojmovi:** std::remove_if + erase (erase-remove idiom), lambda predikat, ne-const referenca, ostream_iterator

**Ideja rješenja**

Funkcija `ukloniNegativne(vector<int>& v)` prima vektor po ne-const referenci jer ga mijenja. Ključno je razumjeti da `remove_if` **ne mijenja veličinu** vektora – algoritam radi samo s iteratorima i ne zna za spremnik. On elemente koje treba zadržati "pregura" na početak raspona i vrati iterator na kraj tog korisnog dijela; ostatak `[noviKraj, end())` je smeće. Tek `v.erase(noviKraj, v.end())` stvarno izbaci te elemente – to je tzv. *erase-remove idiom*. Predikat je lambda `[](int x){ return x < 0; }`. `main` ispisuje vektor prije i poslije (uz `size()` da se vidi da se veličina doista smanjila) i dodatno pokazuje rubni slučaj u kojem su svi elementi negativni pa vektor ostane prazan.

**Rješenje** — datoteka `05_STL/S19_remove_if_negativni.cpp`

```cpp
// ============================================================
// Zadatak S19 - Uklanjanje negativnih (remove_if)   (STL, zadatak 19)
// Tezina: * (lako)
// Pojmovi: std::remove_if + erase (erase-remove idiom), lambda predikat,
//          ne-const referenca, ostream_iterator
// ------------------------------------------------------------
// Program cuva brojeve u std::vector. Funkcija ukloniNegativne(v) pomocu
// std::remove_if (i vector::erase) izbaci sve negativne brojeve iz vektora,
// a main zatim ispise izmijenjeni vektor.
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // remove_if, copy
#include <iterator>    // ostream_iterator
using namespace std;

// Vektor se mijenja pa ga primamo po ne-const referenci.
void ukloniNegativne(vector<int>& v) {
    // remove_if NE mijenja velicinu vektora (algoritam ne zna za spremnik):
    // samo elemente koje treba zadrzati "pregura" na pocetak i vrati iterator
    // na kraj tog korisnog dijela. Ostatak [noviKraj, end()) je smece
    // koje tek erase stvarno izbaci iz vektora - tzv. erase-remove idiom.
    auto noviKraj = remove_if(v.begin(), v.end(), [](int x) { return x < 0; });
    v.erase(noviKraj, v.end());
}

void ispisi(const string& naslov, const vector<int>& v) {
    cout << naslov;
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << "(velicina " << v.size() << ")" << endl;
}

int main() {
    vector<int> brojevi = { 5, -3, 12, 7, -8, 0, 15, -1, 9, 4, 11, -6, 2, 8, 3 };

    ispisi("Prije:   ", brojevi);
    ukloniNegativne(brojevi);
    ispisi("Poslije: ", brojevi);

    // rubni slucaj: svi elementi negativni -> vektor ostaje prazan
    vector<int> samoNegativni = { -1, -2, -3 };
    ispisi("\nPrije:   ", samoNegativni);
    ukloniNegativne(samoNegativni);
    ispisi("Poslije: ", samoNegativni);

    return 0;
}
```

**Ispis programa**

```text
Prije:   5 -3 12 7 -8 0 15 -1 9 4 11 -6 2 8 3 (velicina 15)
Poslije: 5 12 7 0 15 9 4 11 2 8 3 (velicina 11)

Prije:   -1 -2 -3 (velicina 3)
Poslije: (velicina 0)
```

**Na što paziti (česte greške na kolokviju)**

- Pozvati samo `remove_if` bez `erase` – vektor zadrži staru veličinu, a na kraju ostanu "smeće" vrijednosti.
- Brisati u petlji preko indeksa/iteratora uz `v.erase(it)` bez ažuriranja iteratora – preskakanje elemenata ili nevaljani iterator.
- Predikat mora vratiti `true` za elemente koje treba UKLONITI (`x < 0`), ne za one koje treba zadržati.
- Nula nije negativna – uvjet `x <= 0` bi krivo izbacio i nule.

**Napomene uz tekst zadatka**

Zadatak ne daje `main` ni podatke; korišteni su brojevi iz `brojevi.txt` (sadrže negativne i nulu), a dodan je i rubni slučaj s isključivo negativnim brojevima. "Brojeve" je protumačeno kao cijele brojeve (`int`).

---

<a id="s20"></a>

### S20 · transform_to_abs  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 20.) · **Težina:** ★☆☆ lako
 — Jedna funkcija s jednim pozivom `transform`; jedina finesa je što zadani `main` zahtijeva promjenu vektora na mjestu.

<blockquote markdown="1">

Napišite funkciju koja prima vektor cijelih brojeva i vraća vektor gdje su svi negativni brojevi zamijenjeni s apsolutnim vrijednostima. Koristite funkcije standardne biblioteke.

```cpp
int main() {
    vector<int> vec = {-5, 10, -3, 4, -8};
    transform_to_abs(vec);
    copy(vec.begin(), vec.end(), ostream_iterator<int>(cout, " "));
}
```

Ispis:

```
5 10 3 4 8
```

</blockquote>

**Ključni pojmovi:** std::transform na mjestu, lambda umjesto preopterećene funkcije abs, parametar po referenci, zadani main, ostream_iterator

**Ideja rješenja**

Zadani `main` poziva `transform_to_abs(vec)` i **ignorira povratnu vrijednost**, a zatim ispisuje sam `vec`. To znači da funkcija mora mijenjati vektor na mjestu, pa parametar ide po ne-const referenci. Da bi ujedno "vraćala vektor" kako zadatak kaže, vraća referencu na taj isti vektor (`vector<int>&`), slično kao što `operator=` vraća `*this` – rezultat se može odmah dalje iskoristiti, a nema nepotrebnog kopiranja. Sam posao radi `transform(v.begin(), v.end(), v.begin(), [](int x){ return abs(x); })`: ulaz je cijeli raspon, izlaz opet od `begin()`, pa se rezultati upisuju preko starih vrijednosti. Lambda se koristi umjesto samog imena `abs` jer je `abs` preopterećen (`int`, `long`, `double`, ...) i prevoditelj ga ne bi mogao jednoznačno proslijediti kao argument algoritma. Zadani `main` je preuzet doslovno i daje traženi ispis `5 10 3 4 8`.

**Rješenje** — datoteka `05_STL/S20_transform_to_abs.cpp`

```cpp
// ============================================================
// Zadatak S20 - transform_to_abs   (STL, zadatak 20)
// Tezina: * (lako)
// Pojmovi: std::transform na mjestu, lambda umjesto preopterecene funkcije abs,
//          parametar po referenci, ostream_iterator, zadani main
// ------------------------------------------------------------
// Funkcija transform_to_abs prima vektor cijelih brojeva i sve negativne
// brojeve zamijeni njihovim apsolutnim vrijednostima pomocu std::transform.
// Zadani main nakon poziva ispisuje sam vektor: 5 10 3 4 8
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>   // transform, copy
#include <iterator>    // ostream_iterator
#include <cstdlib>     // abs(int)
using namespace std;

// Zadani main poziva transform_to_abs(vec) i zatim ispisuje sam vec, dakle
// funkcija mora mijenjati vektor NA MJESTU - parametar po (ne-const) referenci.
// Da bi ujedno "vracala vektor" kako zadatak trazi, vraca referencu na taj
// isti vektor (pa se rezultat moze odmah iskoristiti, npr. za ispis).
vector<int>& transform_to_abs(vector<int>& v) {
    // transform: ulaz [begin, end), izlaz opet od begin -> upisuje preko
    // starih vrijednosti. Koristimo lambdu umjesto samog imena abs, jer je
    // abs preopterecen (int, long, double, ...) pa ga prevoditelj ne bi
    // mogao jednoznacno proslijediti kao argument algoritma.
    transform(v.begin(), v.end(), v.begin(), [](int x) { return abs(x); });
    return v;
}

int main() {
    vector<int> vec = {-5, 10, -3, 4, -8};
    transform_to_abs(vec);
    copy(vec.begin(), vec.end(), ostream_iterator<int>(cout, " "));
}
```

**Ispis programa**

```text
5 10 3 4 8
```

**Na što paziti (česte greške na kolokviju)**

- Vratiti novi vektor po vrijednosti, a parametar primiti po vrijednosti ili `const&` – zadani `main` ignorira rezultat pa bi ispisao nepromijenjeni `-5 10 -3 4 -8`.
- Proslijediti golo ime `abs` u `transform` – uz `using namespace std;` poziv je dvosmislen zbog preopterećenja; rješenje koristi lambdu (alternativa je `static_cast<int(*)(int)>(abs)`).
- Zaboraviti `#include <iterator>` za `ostream_iterator` ili `<cstdlib>` za `abs`.
- Kod `transform` navesti isti iterator za ulaz i izlaz je ispravno i uobičajeno – nije greška, ali student mora znati da se stari podaci gube.

**Napomene uz tekst zadatka**

Zadatak kaže da funkcija "vraća vektor", ali zadani `main` ne koristi povratnu vrijednost nego ispisuje sam `vec`; izabrano je da funkcija mijenja vektor na mjestu i vraća referencu na njega. Zadani `main` je korišten doslovno (nema `return 0;`, što je u C++ dopušteno za `main`). Ispis ima završni razmak zbog `ostream_iterator<int>(cout, " ")`, kao i u primjeru iz zadatka.

---

<a id="s21"></a>

### S21 · Okretanje znakova svake riječi  <span class="badge d1">★ lako</span>

**Zadatak** (STL, 21.) · **Težina:** ★☆☆ lako
 — Jedna funkcija s dva koncepta (rastavljanje stringa na riječi i std::reverse), bez složenih rubnih slučajeva.

<blockquote markdown="1">

Dan je string u kojem se nalazi više riječi razdvojenih razmacima. Napišite funkciju okreće redoslijed znakova svake riječi, dok redoslijed riječi u stringu ostaje isti.

Primjer:

```
Unos: "programiranje u C++ je zabavno"
Ispis: "eniramargorp u ++C ej onavbaz"
```

</blockquote>

**Ključni pojmovi:** std::reverse, istringstream, std::find / std::find_if na stringu, getline, iteratori stringa

**Ideja rješenja**

Glavna funkcija `okreniRijeci(const string&)` rastavlja string na riječi pomoću `istringstream` i `operator>>` (koji sam preskače razmake), svaku riječ okrene s `reverse(rijec.begin(), rijec.end())` i sastavi rezultat dodajući po jedan razmak između riječi. Riječi se ne mijenjaju po redoslijedu jer se obrađuju redom kako se čitaju. Kao dodatak dana je i varijanta "na mjestu" `okreniRijeciNaMjestu(string&)`: s `find_if` preskoči razmake do početka riječi, s `find` nađe sljedeći razmak (kraj riječi) i pozove `reverse` izravno na tom rasponu iteratora stringa – tako se čuva točan broj razmaka, što prva varijanta ne radi (višestruke razmake svodi na jedan). `main` provjeri primjer iz zadatka, a zatim s `getline` pročita rečenicu korisnika (getline jer rečenica sadrži razmake) i ispiše obje varijante.

**Rješenje** — datoteka `05_STL/S21_okretanje_rijeci.cpp`

```cpp
// ============================================================
// Zadatak S21 - Okretanje znakova svake rijeci   (STL, zadatak 21)
// Tezina: * (lako)
// Pojmovi: std::reverse, istringstream (rastavljanje na rijeci),
//          std::find / std::find_if na iteratorima stringa, getline
// ------------------------------------------------------------
// Funkcija prima string s vise rijeci razdvojenih razmacima i okrene
// redoslijed znakova svake rijeci, a redoslijed rijeci ostaje isti.
// Primjer: "programiranje u C++ je zabavno" -> "ejnarimargorp u ++C ej onvabaz"
// NAPOMENA: u zadatku ispis pise "eniramargorp u ++C ej onavbaz" - to su
// tipfeleri; doslovno okretanje "programiranje" daje "ejnarimargorp",
// a "zabavno" daje "onvabaz".
// ============================================================
#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>
using namespace std;

// Varijanta 1: rastavimo string na rijeci (operator>> preskace razmake),
// svaku okrenemo sa std::reverse i sastavimo natrag s jednim razmakom.
// (Visestruki razmaci se pritom svode na jedan.)
string okreniRijeci(const string& s) {
    istringstream ulaz(s);
    string rijec, rezultat;
    while (ulaz >> rijec) {
        reverse(rijec.begin(), rijec.end());
        if (!rezultat.empty()) rezultat += ' ';
        rezultat += rijec;
    }
    return rezultat;
}

// Varijanta 2: okretanje "na mjestu" - reverse radi izravno na dijelu
// stringa [pocetak, kraj), pa se razmaci cuvaju tocno kakvi jesu.
void okreniRijeciNaMjestu(string& s) {
    auto pocetak = s.begin();
    while (pocetak != s.end()) {
        pocetak = find_if(pocetak, s.end(), [](char c) { return c != ' '; }); // preskoci razmake
        auto kraj = find(pocetak, s.end(), ' ');   // kraj rijeci (ili kraj stringa)
        reverse(pocetak, kraj);
        pocetak = kraj;
    }
}

int main() {
    string primjer = "programiranje u C++ je zabavno";
    cout << "Unos:  \"" << primjer << "\"" << endl;
    cout << "Ispis: \"" << okreniRijeci(primjer) << "\"" << endl;

    string kopija = primjer;
    okreniRijeciNaMjestu(kopija);
    cout << "Na mjestu: \"" << kopija << "\"" << endl;

    // Korisnikov unos: getline jer recenica sadrzi razmake
    cout << "Unesite recenicu: ";
    string linija;
    if (getline(cin, linija)) {
        cout << "Ispis: \"" << okreniRijeci(linija) << "\"" << endl;
        okreniRijeciNaMjestu(linija);
        cout << "Na mjestu: \"" << linija << "\"" << endl;
    }
    return 0;
}
```

**Ispis programa** (ulaz: `Dobar  dan svima\n`)

```text
Unos:  "programiranje u C++ je zabavno"
Ispis: "ejnarimargorp u ++C ej onvabaz"
Na mjestu: "ejnarimargorp u ++C ej onvabaz"
Unesite recenicu: Ispis: "raboD nad amivs"
Na mjestu: "raboD  nad amivs"
```

**Na što paziti (česte greške na kolokviju)**

- Okrenuti cijeli string (`reverse` na cijelom `s`) – tada se okrene i redoslijed riječi; treba okretati svaku riječ zasebno.
- Čitati rečenicu s `cin >> s` umjesto `getline` – uzme se samo prva riječ.
- Zaboraviti razmak između riječi pri sastavljanju rezultata ili dodati suvišan razmak na kraju; rješenje dodaje razmak samo ako rezultat već nije prazan.
- Kod varijante na mjestu: ne preskočiti vodeće razmake pa `find` odmah vrati isti iterator i petlja se vrti beskonačno.

**Napomene uz tekst zadatka**

Očekivani ispis u zadatku "eniramargorp u ++C ej onavbaz" sadrži tipfelere: doslovno okretanje riječi "programiranje" daje "ejnarimargorp", a "zabavno" daje "onvabaz". Program ispisuje ispravno "ejnarimargorp u ++C ej onvabaz" (označeno NAPOMENOM u zaglavlju). Zadatak ne traži unos s tipkovnice; dodan je opcionalni getline unos za isprobavanje.

---

<a id="s22"></a>

### S22 · Zadaci s <algorithm> (a–e)  <span class="badge d2">★★ srednje</span>

**Zadatak** (STL, 22.) · **Težina:** ★★☆ srednje
 — Pet podzadataka s pet različitih STL algoritama i lambdama s hvatanjem; svaki je kratak, ali treba znati točan algoritam (copy_if umjesto copy, remove_if umjesto remove) i erase-remove idiom.

<blockquote markdown="1">

Koristeći standardnu C++ biblioteku `<algorithm>`, izvršite sljedeće zadatke na vektorima. Svaki podzadatak treba biti riješen koristeći odgovarajuću funkciju iz biblioteke.

- a) Neka je zadan vektor prirodnih brojeva vec. Koristeći funkciju std::transform, svakom elementu dodajte n.
- b) Koristeći funkciju std::copy, kopirajte elemente iz vektora vec u vektor vec2, ali samo one elemente koji su manji od k.
- c) Pronađite prvi element u vektoru vec koji je djeljiv s m koristeći funkciju std::find_if. Ispišite vrijednost tog elementa. Ako nema takvog elementa ispišite -1.
- d) Uklonite sve elemente iz vektora vec koji su prosti koristeći funkciju std::remove. Skratite vektor nakon uklanjanja. Ispišite vektor koristeći copy.
- e) Za svaki element u vektoru vec2 ispišite njegov kvadrat koristeći funkciju std::for_each.

</blockquote>

**Ključni pojmovi:** std::transform, std::copy_if + back_inserter, std::find_if, erase-remove idiom (remove_if), std::for_each, lambda s hvatanjem [n]

**Ideja rješenja**

Svaki podzadatak je zasebna funkcija koju `main` demonstrira s oznakom a)–e) na vektoru `vec = {3, 8, 5, 12, 7, 10, 2, 9}`, `n = 2`, `k = 10`, `m = 7`. a) `dodajN` koristi `transform` s izlazom na `vec.begin()` (rezultat se piše na isto mjesto) i lambdom koja hvata `n` po vrijednosti. b) `kopirajManjeOd` – zadatak kaže `std::copy`, ali `copy` kopira sve elemente; kopiranje uz uvjet radi `copy_if` s `back_inserter(vec2)` i vraća `vec2` po vrijednosti. c) `prviDjeljivS` koristi `find_if` s lambdom `x % m == 0`; ako je iterator `end()`, vraća -1 – demonstrirano i za `m = 13` gdje nema takvog elementa. d) `ukloniProste` – zadatak kaže `std::remove`, ali `remove` uklanja elemente jednake zadanoj vrijednosti; za uvjet "prost" treba `remove_if` s predikatom `jeProst`, a skraćivanje vektora radi `erase` (erase-remove idiom); ispis je s `copy` u `ostream_iterator`. e) `ispisiKvadrate` s `for_each` i lambdom koja ispisuje `x * x`. Podzadaci se primjenjuju redom na isti vektor, pa b) i c) rade na vektoru već uvećanom za n.

**Rješenje** — datoteka `05_STL/S22_algorithm_zadaci.cpp`

```cpp
// ============================================================
// Zadatak S22 - Zadaci s <algorithm> (a-e)   (STL, zadatak 22)
// Tezina: ** (srednje)
// Pojmovi: std::transform, std::copy_if + back_inserter, std::find_if,
//          erase-remove idiom (remove_if), std::for_each, lambda s hvatanjem
// ------------------------------------------------------------
// Na vektoru prirodnih brojeva vec: a) svakom elementu dodaj n (transform),
// b) elemente manje od k kopiraj u vec2 (copy_if), c) prvi element djeljiv
// s m (find_if, -1 ako ga nema), d) ukloni proste i skrati vektor
// (remove_if + erase, ispis s copy), e) kvadrati elemenata vec2 (for_each).
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>    // back_inserter, ostream_iterator
using namespace std;

// Ispis vektora pomocu std::copy u ostream_iterator
void ispisi(const vector<int>& v) {
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
}

// a) transform: rezultat upisujemo na isto mjesto (izlaz = vec.begin()).
//    Lambda hvata n po vrijednosti [n] da ga moze koristiti unutar tijela.
void dodajN(vector<int>& vec, int n) {
    transform(vec.begin(), vec.end(), vec.begin(), [n](int x) { return x + n; });
}

// b) NAPOMENA: u zadatku pise std::copy, ali copy kopira SVE elemente;
//    kopiranje uz uvjet ("samo manji od k") radi std::copy_if.
//    back_inserter siri vec2 push_back-om, pa vec2 ne treba unaprijed dimenzionirati.
vector<int> kopirajManjeOd(const vector<int>& vec, int k) {
    vector<int> vec2;
    copy_if(vec.begin(), vec.end(), back_inserter(vec2), [k](int x) { return x < k; });
    return vec2;
}

// c) find_if vraca iterator na prvi element koji zadovoljava predikat,
//    ili end() ako takvog nema - obavezno provjeriti prije dereferenciranja!
int prviDjeljivS(const vector<int>& vec, int m) {
    auto it = find_if(vec.begin(), vec.end(), [m](int x) { return x % m == 0; });
    return (it != vec.end()) ? *it : -1;
}

bool jeProst(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}

// d) NAPOMENA: u zadatku pise std::remove, ali remove uklanja elemente
//    JEDNAKE zadanoj vrijednosti; za uvjet "prost" treba std::remove_if.
//    remove_if ne mijenja velicinu vektora - vraca novi logicki kraj,
//    a "skracivanje" radi erase (erase-remove idiom).
void ukloniProste(vector<int>& vec) {
    vec.erase(remove_if(vec.begin(), vec.end(), jeProst), vec.end());
}

// e) for_each poziva lambdu za svaki element
void ispisiKvadrate(const vector<int>& vec2) {
    for_each(vec2.begin(), vec2.end(), [](int x) { cout << x * x << " "; });
    cout << endl;
}

int main() {
    vector<int> vec = {3, 8, 5, 12, 7, 10, 2, 9};
    int n = 2, k = 10, m = 7;

    cout << "Pocetni vec: ";
    ispisi(vec);

    // a)
    dodajN(vec, n);
    cout << "a) vec + " << n << ": ";
    ispisi(vec);

    // b)
    vector<int> vec2 = kopirajManjeOd(vec, k);
    cout << "b) vec2 (elementi < " << k << "): ";
    ispisi(vec2);

    // c)
    cout << "c) prvi djeljiv s " << m << ": " << prviDjeljivS(vec, m) << endl;
    cout << "c) prvi djeljiv s 13: " << prviDjeljivS(vec, 13) << endl;   // nema -> -1

    // d)
    ukloniProste(vec);
    cout << "d) vec bez prostih (velicina " << vec.size() << "): ";
    ispisi(vec);

    // e)
    cout << "e) kvadrati vec2: ";
    ispisiKvadrate(vec2);
    return 0;
}
```

**Ispis programa**

```text
Pocetni vec: 3 8 5 12 7 10 2 9 
a) vec + 2: 5 10 7 14 9 12 4 11 
b) vec2 (elementi < 10): 5 7 9 4 
c) prvi djeljiv s 7: 7
c) prvi djeljiv s 13: -1
d) vec bez prostih (velicina 5): 10 14 9 12 4 
e) kvadrati vec2: 25 49 81 16
```

**Na što paziti (česte greške na kolokviju)**

- Koristiti `std::copy` za b) – kopira sve elemente; potreban je `copy_if`.
- Koristiti `std::remove(vec.begin(), vec.end(), ...)` za d) – remove prima vrijednost, ne predikat; treba `remove_if`.
- Zaboraviti `erase` nakon `remove_if` (vektor ostaje iste veličine) – zadatak izričito traži skraćivanje.
- U lambdi koristiti `n`, `k` ili `m` bez hvatanja (`[]`) – greška pri prevođenju; rješenje hvata `[n]`, `[k]`, `[m]`.
- Dereferencirati rezultat `find_if` bez provjere `!= end()`; rješenje vraća -1 u tom slučaju.

**Napomene uz tekst zadatka**

b) u zadatku piše `std::copy` – korišten `std::copy_if` (copy ne može filtrirati). d) u zadatku piše `std::remove` – korišten `std::remove_if` jer se uklanja po predikatu. Oboje označeno NAPOMENOM u kodu. Vrijednosti vektora i n, k, m nisu zadane, odabrane su tako da svaki podzadatak ima vidljiv učinak (uključujući slučaj -1 u c).

---

## 6. Datoteke

`ifstream`/`ofstream`, `getline`, `istream_iterator`/`ostream_iterator`, provjera otvaranja i bacanje iznimke, `operator>>`/`operator<<` za vlastite klase.

<a id="d01"></a>

### D01 · dat.txt: učitavanje, umetanje u sredinu, spremanje  <span class="badge d2">★★ srednje</span>

**Zadatak** (Datoteke, 1.) · **Težina:** ★★☆ srednje
 — Tri kratke funkcije bez rubnih slučajeva, ali zadatak kombinira više koncepata: ifstream/ofstream, iznimku pri otvaranju, insert s iteratorskom aritmetikom i pisanje natrag u istu datoteku.

<blockquote markdown="1">

Dana je datoteka dat.txt u kojoj se nalaze stringovi odvojeni razmacima. Implementirajte sljedeće funkcije:

- funkciju koja učitava stringove iz datoteke i sprema ih u vektor. Funkcija baca iznimku ako datoteka ne postoji.
- funkciju koja umetne novi string u sredinu vektora.
- funkciju koja ažurirani vektor sprema u istu datoteku.

</blockquote>

**Ključni pojmovi:** ifstream/ofstream, iznimke (runtime_error), vector::insert, iteratorska aritmetika, spremanje u istu datoteku

**Ideja rješenja**

Funkcija `ucitaj(naziv)` otvara `ifstream`, odmah provjerava `if (!dat)` i baca `runtime_error` ako datoteka ne postoji; zatim petljom `while (dat >> s)` čita riječ po riječ u `vector<string>` (operator `>>` sam preskače razmake i nove retke). `umetniUSredinu` koristi `v.insert(v.begin() + v.size()/2, s)` – `insert` prima iterator pozicije, pa se indeks sredine pretvara u iterator zbrajanjem s `begin()`. `spremi` otvara `ofstream` na isti naziv; `ofstream` bez zastavice `app` briše stari sadržaj, što je ovdje baš željeno jer ažurirani vektor zamjenjuje stari, a razmak se piše samo IZMEĐU riječi. Sve funkcije primaju `const string&` odnosno `const vector<string>&` gdje ne mijenjaju podatke. U `main` se učita, umetne "mandarina", spremi i ponovno učita za provjeru; drugi `try` blok pokazuje iznimku za nepostojeću datoteku, uhvaćenu kao `const exception&` i ispisanu preko `e.what()`.

**Rješenje** — datoteka `06_Datoteke/D01_dat_txt_umetanje.cpp`

```cpp
// ============================================================
// Zadatak D01 - dat.txt: ucitavanje, umetanje u sredinu, spremanje   (Datoteke, zadatak 1)
// Tezina: ** (srednje)
// Pojmovi: ifstream/ofstream, iznimke (runtime_error), vector::insert, iteratori
// ------------------------------------------------------------
// Datoteka dat.txt sadrzi stringove odvojene razmacima. Napisati funkciju
// koja ih ucitava u vektor (baca iznimku ako datoteka ne postoji), funkciju
// koja umece novi string u sredinu vektora i funkciju koja azurirani vektor
// sprema natrag u istu datoteku.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// Ucitava sve stringove iz datoteke u vektor.
// Ako se datoteka ne moze otvoriti (ne postoji), baca runtime_error.
vector<string> ucitaj(const string& naziv) {
    ifstream dat(naziv);
    if (!dat)                                   // provjera ODMAH nakon otvaranja
        throw runtime_error("Datoteka '" + naziv + "' ne postoji!");

    vector<string> v;
    string s;
    while (dat >> s)                            // operator>> preskace razmake i nove retke
        v.push_back(s);
    return v;
}

// Umece novi string u sredinu vektora (na indeks size()/2).
// insert prima iterator pozicije, pa se indeks pretvara u begin() + indeks.
void umetniUSredinu(vector<string>& v, const string& s) {
    v.insert(v.begin() + v.size() / 2, s);
}

// Sprema vektor u datoteku. ofstream bez dodatnih zastavica BRISE stari sadrzaj
// i pise ispocetka - upravo to zelimo (azurirani vektor zamjenjuje stari).
void spremi(const vector<string>& v, const string& naziv) {
    ofstream dat(naziv);
    if (!dat)
        throw runtime_error("Datoteku '" + naziv + "' nije moguce otvoriti za pisanje!");

    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) dat << ' ';                  // razmak samo IZMEDJU rijeci
        dat << v[i];
    }
    dat << '\n';
}

// Pomocni ispis vektora u konzolu.
void ispisi(const vector<string>& v) {
    for (const string& s : v)
        cout << s << ' ';
    cout << '\n';
}

int main() {
    const string naziv = "dat.txt";

    try {
        vector<string> v = ucitaj(naziv);
        cout << "Ucitano iz datoteke: ";
        ispisi(v);

        umetniUSredinu(v, "mandarina");
        cout << "Nakon umetanja:      ";
        ispisi(v);

        spremi(v, naziv);
        cout << "Vektor je spremljen u datoteku " << naziv << ".\n";

        // provjera: ponovno ucitavanje iz iste datoteke
        vector<string> provjera = ucitaj(naziv);
        cout << "Ponovno ucitano:     ";
        ispisi(provjera);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke - datoteka koja ne postoji
    try {
        vector<string> v = ucitaj("nepostojeca.txt");
        ispisi(v);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano iz datoteke: jabuka kruska sljiva banana naranca limun kivi ananas 
Nakon umetanja:      jabuka kruska sljiva banana mandarina naranca limun kivi ananas 
Vektor je spremljen u datoteku dat.txt.
Ponovno ucitano:     jabuka kruska sljiva banana mandarina naranca limun kivi ananas 
Greska: Datoteka 'nepostojeca.txt' ne postoji!
```

**Na što paziti (česte greške na kolokviju)**

- Provjera uspješnosti otvaranja tek nakon čitanja (ili nikad): iznimka se mora baciti odmah nakon `ifstream dat(naziv)`, a tek onda `while (dat >> s)`.
- `v.insert(v.size()/2, s)` ne prevodi se – `insert` traži iterator, ne indeks; rješenje je `v.begin() + v.size()/2`.
- Otvaranje `ofstream` s `ios::app` dodalo bi novi sadržaj iza starog i udvostručilo riječi; ovdje se datoteka namjerno prepisuje.
- Neuhvaćena iznimka ruši program – u `main` se hvata `const exception&` (a ne po vrijednosti) i ispisuje `e.what()`.
- Pisanje razmaka iza svake riječi ostavlja suvišni razmak na kraju retka; petlja piše razmak samo između riječi.

**Napomene uz tekst zadatka**

Nije zadano koji se string umeće – u `main` se umeće "mandarina". "Sredina" je interpretirana kao indeks `size()/2` (kod 8 riječi nova riječ dolazi iza 4. riječi, tj. na 5. mjesto). Program prepisuje `dat.txt` u mapi cjeline; nakon svakog testa datoteka je vraćena na izvorni sadržaj (provjereno s `cmp` i `git status`).

---

<a id="d02"></a>

### D02 · names.txt: Person, sortiranje po prezimenu  <span class="badge d2">★★ srednje</span>

**Zadatak** (Datoteke, 2.) · **Težina:** ★★☆ srednje
 — Klasa s dva friend operatora toka plus tri STL idioma (istream_iterator + copy + back_inserter, sort s lambdom, ostream_iterator + copy); nema rubnih slučajeva, ali traži poznavanje detalja poput obaveznog default konstruktora.

<blockquote markdown="1">

Napravite datoteku names.txt u kojoj su zapisana imena i prezimena, svako na zasebnom retku. Implementirajte sljedeće funkcije:

- funkciju koja koristi std::copy za učitavanje imena i prezimena iz datoteke u vektor objekata klase Person. Klasa Person treba sadržavati svojstva za ime i prezime te odgovarajuće metode (operator<< i operator>>).
- funkciju koja sortira vektor objekata klase Person prema prezimenu koristeći std::sort.
- funkciju koja ispisuje ažurirani vektor u konzolu koristeći std::copy.

</blockquote>

**Ključni pojmovi:** klasa Person, operator>> i operator<< (friend), std::copy + istream_iterator, std::sort s lambdom, ostream_iterator + back_inserter, iznimke (runtime_error)

**Ideja rješenja**

Klasa `Person` ima privatna svojstva `ime` i `prezime`, gettere i dva friend operatora toka: `operator>>(istream&, Person&)` čita dva stringa (`Ime Prezime`), a `operator<<(ostream&, const Person&)` ih ispisuje. Friend su jer je lijevi operand tok, a ne `Person`, a trebaju pristup privatnim članovima. `Person() = default;` je nužan jer `istream_iterator<Person>` interno drži privremeni objekt koji mora biti default-konstruktibilan (korisnički konstruktor s dva argumenta inače bi ugasio implicitni default konstruktor). `ucitaj` otvara `ifstream`, baca `runtime_error` ako ne uspije i puni vektor s `copy(istream_iterator<Person>(dat), istream_iterator<Person>(), back_inserter(osobe))` – istream_iterator zove `operator>>` dok čitanje ne zakaže na kraju datoteke, a prazni `istream_iterator<Person>()` je end-iterator. `sortirajPoPrezimenu` koristi `std::sort` s lambdom koja uspoređuje prezimena (a kod jednakih prezimena imena, da redoslijed bude determinističan). `ispisi` koristi `copy(..., ostream_iterator<Person>(cout, "\n"))` – separator se piše iza SVAKOG elementa, zato svaka osoba završi u svom retku.

**Rješenje** — datoteka `06_Datoteke/D02_names_person_sort.cpp`

```cpp
// ============================================================
// Zadatak D02 - names.txt: Person, sortiranje po prezimenu   (Datoteke, zadatak 2)
// Tezina: ** (srednje)
// Pojmovi: klasa Person, operator>> i operator<< (friend), istream_iterator/ostream_iterator, std::copy, std::sort s lambdom
// ------------------------------------------------------------
// Datoteka names.txt sadrzi u svakom retku ime i prezime. Ucitati osobe u
// vector<Person> pomocu std::copy i istream_iterator, sortirati ih po
// prezimenu pomocu std::sort te ispisati vektor u konzolu pomocu std::copy
// i ostream_iterator.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <stdexcept>

using namespace std;

class Person {
    string ime;
    string prezime;
public:
    Person() = default;                         // potreban za istream_iterator (stvara privremeni objekt)
    Person(const string& i, const string& p) : ime(i), prezime(p) {}

    const string& getIme() const { return ime; }
    const string& getPrezime() const { return prezime; }

    // Operatori su friend jer je lijevi operand tok (ne Person), a trebaju
    // pristup privatnim clanovima. operator>> prima Person& jer ga puni,
    // operator<< prima const Person& jer ga samo cita.
    friend istream& operator>>(istream& is, Person& p) {
        return is >> p.ime >> p.prezime;        // "Ime Prezime" - dva stringa odvojena razmakom
    }
    friend ostream& operator<<(ostream& os, const Person& p) {
        return os << p.ime << ' ' << p.prezime;
    }
};

// Ucitava osobe iz datoteke pomocu std::copy + istream_iterator<Person>.
// Baca iznimku ako datoteku nije moguce otvoriti.
vector<Person> ucitaj(const string& naziv) {
    ifstream dat(naziv);
    if (!dat)
        throw runtime_error("Datoteka '" + naziv + "' ne postoji!");

    vector<Person> osobe;
    // istream_iterator<Person> poziva operator>> sve dok citanje ne zakaze (kraj datoteke);
    // istream_iterator<Person>() je "end" iterator. back_inserter dodaje push_back-om.
    copy(istream_iterator<Person>(dat), istream_iterator<Person>(), back_inserter(osobe));
    return osobe;
}

// Sortira vektor po prezimenu pomocu std::sort i lambde; kod jednakih
// prezimena odlucuje ime (deterministican redoslijed).
void sortirajPoPrezimenu(vector<Person>& osobe) {
    sort(osobe.begin(), osobe.end(), [](const Person& a, const Person& b) {
        if (a.getPrezime() != b.getPrezime())
            return a.getPrezime() < b.getPrezime();
        return a.getIme() < b.getIme();
    });
}

// Ispisuje vektor u konzolu pomocu std::copy + ostream_iterator<Person>
// (drugi argument je separator koji se pise iza SVAKOG elementa).
void ispisi(const vector<Person>& osobe) {
    copy(osobe.begin(), osobe.end(), ostream_iterator<Person>(cout, "\n"));
}

int main() {
    try {
        vector<Person> osobe = ucitaj("names.txt");
        cout << "Ucitano " << osobe.size() << " osoba:\n";
        ispisi(osobe);

        sortirajPoPrezimenu(osobe);
        cout << "\nSortirano po prezimenu:\n";
        ispisi(osobe);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke - datoteka koja ne postoji
    try {
        vector<Person> osobe = ucitaj("nepostojeca.txt");
        ispisi(osobe);
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano 6 osoba:
Ana Kovac
Marko Babic
Ivana Horvat
Petar Novak
Lucija Juric
Josip Maric

Sortirano po prezimenu:
Marko Babic
Ivana Horvat
Lucija Juric
Ana Kovac
Josip Maric
Petar Novak
Greska: Datoteka 'nepostojeca.txt' ne postoji!
```

**Na što paziti (česte greške na kolokviju)**

- Bez default konstruktora `istream_iterator<Person>` se ne može instancirati (greška prevođenja); rješenje `Person() = default;`.
- `operator>>` deklariran s `const Person&` ne može puniti objekt – mora primiti `Person&`, dok `operator<<` prima `const Person&`.
- Čitanje retka s `getline` unutar `operator>>` loše se slaže s `istream_iterator`; jednostavnije i ispravno je `is >> p.ime >> p.prezime` jer su ime i prezime odvojeni razmakom.
- Komparator sa `<=` nije strogi slabi poredak i daje nedefinirano ponašanje u `std::sort`; koristi se `<`.
- `copy` u prazan vektor bez `back_inserter` je nedefinirano ponašanje; potreban je `#include <iterator>` za `back_inserter`, `istream_iterator` i `ostream_iterator`.

**Napomene uz tekst zadatka**

Zadatak kaže "Napravite datoteku names.txt" – datoteka već postoji u mapi (6 osoba, po retku 'Ime Prezime'), pa je program samo čita i ne stvara je. Nije rečeno što raditi kod jednakih prezimena – dodan je sekundarni kriterij po imenu. Dodan je i prikaz iznimke za nepostojeću datoteku iako je zadatak izričito ne traži.

---

<a id="d03"></a>

### D03 · Book (operator<<, čitanje iz datoteke)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Datoteke, 3.) · **Težina:** ★★☆ srednje
 — Kombinira tri teme: klasu s preopterećenim operatorom <<, čitanje datoteke po retcima uz razdvajanje na ';' te bacanje i hvatanje iznimke kad se datoteka ne može otvoriti.

<blockquote markdown="1">

Napišite program koji koristi preopterećeni operator << za ispis objekta klase Book, koja sadrži podatke o naslovu i autoru knjige. Podaci o knjigama se nalaze u datoteci. Ako datoteka ne može biti otvorena, program treba baciti iznimku i ispisati odgovarajuću poruku.

</blockquote>

**Ključni pojmovi:** preopterećenje operator<<, friend funkcija, ifstream + getline, string::find / substr, iznimke (runtime_error), std::vector

**Ideja rješenja**

Klasa `Book` čuva `naslov` i `autor` (oba `string`, konstruktor ih prima po `const&`). Ispis radi `friend ostream& operator<<(ostream&, const Book&)` – mora biti slobodna funkcija jer je lijevi operand `ostream`, a `friend` je da smije čitati privatne članove; vraća referencu na stream radi ulančavanja.

Čitanje je izdvojeno u funkciju `vector<Book> ucitajKnjige(const string& imeDatoteke)`. Otvara `ifstream` i odmah provjerava `if (!dat)` – ako otvaranje nije uspjelo, baca `runtime_error` s porukom koja sadrži ime datoteke. Svaki redak čita se s `getline` (jer naslov i autor sadrže razmake, pa `>>` ne bi radio), zatim se `find(';')` pronađe separator i `substr` razdvoji redak na naslov (prije `;`) i autora (poslije `;`). Prazni retci i retci bez `;` se preskaču.

`main` u prvom `try` bloku učitava `knjige.txt` i ispisuje sve knjige preko `operator<<`, a u drugom pokušava otvoriti nepostojeću datoteku `ne_postoji.txt` – funkcija baca iznimku, `catch (const runtime_error& e)` je hvata i ispisuje `e.what()`. Datoteka se zatvara automatski u destruktoru `ifstream`-a.

**Rješenje** — datoteka `06_Datoteke/D03_book_operator.cpp`

```cpp
// ============================================================
// Zadatak D03 - Book (operator<<, citanje iz datoteke)   (Datoteke, zadatak 3)
// Tezina: ** (srednje)
// Pojmovi: ifstream, getline, string::find/substr, preopterecenje operator<<,
//          friend funkcija, iznimke (runtime_error), vector
// ------------------------------------------------------------
// Klasa Book cuva naslov i autora knjige i ispisuje se preopterecenim
// operatorom <<. Funkcija ucitajKnjige() cita knjige iz datoteke u kojoj je
// svaki redak oblika "Naslov;Autor" i vraca vector<Book>. Ako se datoteka
// ne moze otvoriti, baca se iznimka koju main hvata i ispisuje poruku.
// ============================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

class Book {
private:
    string naslov;
    string autor;

public:
    // string primamo po const referenci da se izbjegne nepotrebno kopiranje
    Book(const string& naslov = "", const string& autor = "")
        : naslov(naslov), autor(autor) {}

    const string& getNaslov() const { return naslov; }
    const string& getAutor() const { return autor; }

    // operator<< mora biti slobodna (ne-clanska) funkcija jer je lijevi
    // operand ostream, a ne Book; friend je da smije citati privatne clanove.
    // Vraca referencu na stream kako bi se ispisi mogli ulancavati.
    friend ostream& operator<<(ostream& os, const Book& b) {
        os << "\"" << b.naslov << "\", " << b.autor;
        return os;
    }
};

// Cita knjige iz datoteke (redak = "Naslov;Autor") i vraca ih u vektoru.
// Ako datoteku nije moguce otvoriti, baca runtime_error - pozivatelj
// odlucuje sto ce s greskom (ovdje main ispisuje poruku).
vector<Book> ucitajKnjige(const string& imeDatoteke) {
    ifstream dat(imeDatoteke);
    if (!dat)
        throw runtime_error("Datoteka '" + imeDatoteke + "' ne moze biti otvorena!");

    vector<Book> knjige;
    string redak;
    // getline citamo cijeli redak jer naslov i autor sadrze razmake,
    // pa citanje s >> ne bi radilo
    while (getline(dat, redak)) {
        if (redak.empty()) continue;              // preskoci prazne retke

        size_t pos = redak.find(';');
        if (pos == string::npos) continue;        // neispravan redak - preskoci

        string naslov = redak.substr(0, pos);     // dio prije ';'
        string autor  = redak.substr(pos + 1);    // dio poslije ';'
        knjige.push_back(Book(naslov, autor));
    }
    return knjige;   // ifstream se automatski zatvara u destruktoru
}

int main() {
    // 1) uspjesno citanje postojece datoteke
    try {
        vector<Book> knjige = ucitajKnjige("knjige.txt");
        cout << "Ucitano knjiga: " << knjige.size() << endl;
        for (const Book& b : knjige)
            cout << "  " << b << endl;   // koristi preopterecen operator<<
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    cout << endl;

    // 2) datoteka koja ne postoji -> funkcija baca iznimku, ovdje je hvatamo
    try {
        vector<Book> knjige = ucitajKnjige("ne_postoji.txt");
        cout << "Ucitano knjiga: " << knjige.size() << endl;
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano knjiga: 4
  "Na Drini cuprija", Ivo Andric
  "Zlatarovo zlato", August Senoa
  "Povratak Filipa Latinovicza", Miroslav Krleza
  "Kiklop", Ranko Marinkovic

Greska: Datoteka 'ne_postoji.txt' ne moze biti otvorena!
```

**Na što paziti (česte greške na kolokviju)**

- Čitanje s `dat >> naslov >> autor` puca na razmacima u naslovu ("Na Drini cuprija") – zato se koristi `getline` po retku pa ručno razdvajanje na `;`.
- Zaboravljena provjera je li datoteka otvorena: petlja bi se samo tiho preskočila i program bi ispisao 0 knjiga bez ikakve poruke. Rješenje odmah nakon otvaranja radi `if (!dat) throw ...`.
- Iznimka bačena a nigdje uhvaćena → program se ruši s `terminate`. Poziv je u `try` bloku, a hvata se po `const&` da se izbjegne kopiranje i slicing.
- `operator<<` napisan kao članska funkcija ne može se pozvati kao `cout << b` (lijevi operand bi morao biti `Book`) – zato je friend/slobodna funkcija koja vraća `ostream&`.
- `find` vraća `string::npos` ako `;` ne postoji; bez provjere `substr(pos+1)` bi bacio `out_of_range`.

**Napomene uz tekst zadatka**

Zadatak ne zadaje format datoteke ni main; prema uputi voditelja korišten je format 'Naslov;Autor' po retku iz postojeće datoteke knjige.txt. Odabrano je da se retci bez ';' preskaču (umjesto da izazovu grešku). Ispis knjige je u obliku "Naslov", Autor.

---

<a id="d04"></a>

### D04 · Complex (operatori, čitanje iz datoteke)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Datoteke, 4.) · **Težina:** ★★☆ srednje
 — Više preopterećenih operatora (+, -, *, <<, >>) uz čitanje iz datoteke i iznimku pri neuspjelom otvaranju; sama aritmetika kompleksnih brojeva je jednostavna, ali treba ispravno posložiti potpise svih operatora.

<blockquote markdown="1">

Napišite C++ klasu Complex koja predstavlja kompleksne brojeve. Preopteretite operatore +, - i * kako biste omogućili zbrajanje, oduzimanje i množenje kompleksnih brojeva. Napišite funkciju koja čita kompleksne brojeve iz datoteke. Ako datoteka ne može biti otvorena, program treba baciti iznimku i ispisati odgovarajuću poruku.

</blockquote>

**Ključni pojmovi:** preopterećenje operatora +, -, *, operator<< i operator>>, friend funkcija, ifstream + iznimke (runtime_error), std::vector, const-correctness

**Ideja rješenja**

Klasa `Complex` čuva `re` i `im` (`double`) s konstruktorom koji ima podrazumijevane vrijednosti pa radi i `Complex()` i `Complex(1.0)`. Binarni operatori `+`, `-` i `*` su `friend` funkcije koje oba operanda primaju po `const&` i vraćaju **novi** objekt po vrijednosti (operandi se ne mijenjaju); množenje koristi formulu `(a+bi)(c+di) = (ac−bd) + (ad+bc)i`.

`operator<<` ispisuje broj u obliku `3 - 4i` (predznak se bira prema `im`, a ispisuje se `fabs(im)`), a `operator>>` čita `re` i `im` iz bilo kojeg `istream`-a – zato isti operator radi i za `cin` i za `ifstream`. Oba vraćaju referencu na stream radi ulančavanja i provjere uspjeha.

Funkcija `vector<Complex> ucitajKompleksne(const string&)` otvara datoteku, provjerava `if (!dat)` i baca `runtime_error` ako otvaranje nije uspjelo. Petlja `while (dat >> z)` koristi `operator>>` – stream se u uvjetu pretvara u `bool`, pa petlja stane na kraju datoteke ili kod neispravnog podatka.

`main` učitava `kompleksni.txt`, ispisuje sve brojeve, demonstrira `z1+z2`, `z1-z2`, `z1*z2` te računa zbroj (početna vrijednost `0+0i`) i umnožak (početna vrijednost `1+0i`) svih učitanih brojeva. Drugi `try` blok pokušava otvoriti nepostojeću datoteku i ispisuje poruku uhvaćene iznimke.

**Rješenje** — datoteka `06_Datoteke/D04_complex_datoteka.cpp`

```cpp
// ============================================================
// Zadatak D04 - Complex (operatori, citanje iz datoteke)   (Datoteke, zadatak 4)
// Tezina: ** (srednje)
// Pojmovi: preopterecenje operatora +, -, *, operator<< i operator>>,
//          friend funkcija, ifstream, iznimke (runtime_error), vector
// ------------------------------------------------------------
// Klasa Complex predstavlja kompleksni broj re + im*i s preopterecenim
// operatorima +, -, * te << i >>. Funkcija ucitajKompleksne() cita brojeve
// iz datoteke (redak = "re im") i vraca vector<Complex>. Ako se datoteka
// ne moze otvoriti, baca se iznimka koju main hvata i ispisuje poruku.
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>

using namespace std;

class Complex {
private:
    double re;   // realni dio
    double im;   // imaginarni dio

public:
    // podrazumijevane vrijednosti: radi i Complex() i Complex(3)
    Complex(double re = 0.0, double im = 0.0) : re(re), im(im) {}

    double getRe() const { return re; }
    double getIm() const { return im; }

    // Binarni operatori kao friend funkcije: oba operanda su const referenca,
    // rezultat je NOVI objekt vracen po vrijednosti - operandi se ne mijenjaju.
    friend Complex operator+(const Complex& a, const Complex& b) {
        return Complex(a.re + b.re, a.im + b.im);
    }

    friend Complex operator-(const Complex& a, const Complex& b) {
        return Complex(a.re - b.re, a.im - b.im);
    }

    // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    friend Complex operator*(const Complex& a, const Complex& b) {
        return Complex(a.re * b.re - a.im * b.im,
                       a.re * b.im + a.im * b.re);
    }

    // Ispis u obliku "3 + 4i" odnosno "1 - 2i".
    // friend (a ne clan) jer je lijevi operand ostream; vraca referencu
    // na stream radi ulancavanja (cout << z1 << z2).
    friend ostream& operator<<(ostream& os, const Complex& z) {
        os << z.re << (z.im < 0 ? " - " : " + ") << fabs(z.im) << "i";
        return os;
    }

    // Citanje iz streama u obliku "re im" (isti format kao u datoteci).
    // Complex se prima po NE-const referenci jer ga punimo.
    // Radi i s cin i s ifstream jer je parametar opceniti istream.
    friend istream& operator>>(istream& is, Complex& z) {
        is >> z.re >> z.im;
        return is;
    }
};

// Cita kompleksne brojeve iz datoteke i vraca ih u vektoru.
// Ako datoteku nije moguce otvoriti, baca runtime_error - main hvata
// iznimku i ispisuje poruku.
vector<Complex> ucitajKompleksne(const string& imeDatoteke) {
    ifstream dat(imeDatoteke);
    if (!dat)
        throw runtime_error("Datoteka '" + imeDatoteke + "' ne moze biti otvorena!");

    vector<Complex> brojevi;
    Complex z;
    // operator>> vraca stream; u uvjetu petlje stream se pretvara u bool
    // (false na kraju datoteke ili kod neispravnog podatka)
    while (dat >> z)
        brojevi.push_back(z);

    return brojevi;   // ifstream se automatski zatvara u destruktoru
}

int main() {
    // 1) uspjesno citanje postojece datoteke i demonstracija operatora
    try {
        vector<Complex> brojevi = ucitajKompleksne("kompleksni.txt");

        cout << "Ucitano kompleksnih brojeva: " << brojevi.size() << endl;
        for (size_t i = 0; i < brojevi.size(); ++i)
            cout << "  z" << i + 1 << " = " << brojevi[i] << endl;

        if (brojevi.size() >= 2) {
            const Complex& z1 = brojevi[0];
            const Complex& z2 = brojevi[1];
            cout << "\nOperacije nad z1 i z2:" << endl;
            cout << "  z1 + z2 = " << z1 + z2 << endl;
            cout << "  z1 - z2 = " << z1 - z2 << endl;
            cout << "  z1 * z2 = " << z1 * z2 << endl;
        }

        // zbroj i umnozak svih ucitanih brojeva
        Complex zbroj;            // 0 + 0i - neutralni element za zbrajanje
        Complex umnozak(1.0);     // 1 + 0i - neutralni element za mnozenje
        for (const Complex& z : brojevi) {
            zbroj = zbroj + z;
            umnozak = umnozak * z;
        }
        cout << "\nZbroj svih:   " << zbroj << endl;
        cout << "Umnozak svih: " << umnozak << endl;
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    cout << endl;

    // 2) datoteka koja ne postoji -> funkcija baca iznimku, ovdje je hvatamo
    try {
        vector<Complex> brojevi = ucitajKompleksne("ne_postoji.txt");
        cout << "Ucitano kompleksnih brojeva: " << brojevi.size() << endl;
    }
    catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa**

```text
Ucitano kompleksnih brojeva: 4
  z1 = 1 + 2i
  z2 = 3 - 4i
  z3 = -2.5 + 0.5i
  z4 = 0 + 1i

Operacije nad z1 i z2:
  z1 + z2 = 4 - 2i
  z1 - z2 = -2 + 6i
  z1 * z2 = 11 + 2i

Zbroj svih:   1.5 - 0.5i
Umnozak svih: -0.5 - 28.5i

Greska: Datoteka 'ne_postoji.txt' ne moze biti otvorena!
```

**Na što paziti (česte greške na kolokviju)**

- Krivi potpis binarnog operatora (vraćanje reference ili mijenjanje operanda) – rješenje vraća `Complex` po vrijednosti i prima `const Complex&`.
- `operator>>` mora primati `Complex&` (ne `const`) jer puni objekt, a `operator<<` mora primati `const Complex&` – zamjena tih dvoje je česta greška.
- Umnožak inicijaliziran s `Complex()` (0+0i) daje uvijek 0 – neutralni element za množenje je `Complex(1.0)`.
- Nedostatak provjere otvaranja datoteke: `while (dat >> z)` bi se tiho preskočio i program bi ispisao 0 brojeva; zato se odmah baca `runtime_error`, a `main` ga hvata po `const&`.
- Ispis `re << " + " << im << "i"` daje ružno `3 + -4i`; rješenje bira predznak prema `im` i ispisuje `fabs(im)`.

**Napomene uz tekst zadatka**

Zadatak ne zadaje format datoteke ni main; prema uputi voditelja korišten je format 're im' po retku iz kompleksni.txt, a funkcija za čitanje vraća vector<Complex>. Osim traženih +, - i * dodani su operator<< (za ispis) i operator>> (za čitanje iz streama), što je u duhu zadatka i olakšava čitanje datoteke.

---

<a id="d05"></a>

### D05 · dat.txt: umetanje riječi koju unosi korisnik  <span class="badge d2">★★ srednje</span>

**Zadatak** (Datoteke, 5.) · **Težina:** ★★☆ srednje
 — Ista jezgra kao D01 (datoteke, iznimka, insert u sredinu) uz interaktivni unos s `cin`; dodatna zamka je redoslijed operacija da neuspjeli unos ne obriše datoteku.

<blockquote markdown="1">

Dana je datoteka dat.txt u kojoj su napisane riječi. Napisati funkciju u kojoj se čita datoteka, te riječi zapisuju u vektor. U slučaju da datoteka ne postoji funkcija baca iznimku. Napisati drugu funkciju u kojoj će se na sredinu vektora umetnuti riječ koju korisnik unosi, te se cijeli promijenjeni vektor zapisuje nazad u datoteku.

Nakon obrade, program treba ispisati transformirani vektor.

Napomena: Korisnik unosi brojeve u datoteku, a program ih zatim učitava iz te datoteke za daljnju obradu.

</blockquote>

**Ključni pojmovi:** ifstream/ofstream, iznimke (runtime_error), vector::insert, unos s cin i provjera uspjeha, std::copy + ostream_iterator

**Ideja rješenja**

`ucitajRijeci` je ista kao u D01: otvori `ifstream`, `if (!dat) throw runtime_error(...)`, pa `while (dat >> r)` puni `vector<string>`. Druga funkcija `umetniISpremi` sama traži riječ od korisnika (`cin >> nova`), kako doslovno piše u zadatku; provjerava uspjeh unosa i baca iznimku ako je unos propao (npr. kraj ulaza), zatim riječ umeće na `rijeci.begin() + rijeci.size()/2` i cijeli vektor zapisuje natrag u istu datoteku preko `ofstream` (stari sadržaj se prepisuje) koristeći `copy` na `ostream_iterator<string>(dat, " ")`. Bitan detalj: `ofstream` se otvara tek NAKON uspješnog unosa i umetanja, jer samo otvaranje `ofstream`-a isprazni datoteku – tako neuspjeli unos ne može oštetiti `dat.txt`. `main` učitava, poziva umetanje, ispisuje transformirani vektor i za provjeru ponovno čita datoteku; drugi `try` blok pokazuje iznimku za nepostojeću datoteku.

**Rješenje** — datoteka `06_Datoteke/D05_dat_txt_unos_korisnika.cpp`

```cpp
// ============================================================
// Zadatak D05 - dat.txt: umetanje rijeci koju unosi korisnik   (Datoteke, zadatak 5)
// Tezina: ** (srednje)
// Pojmovi: ifstream/ofstream, iznimke (runtime_error), vector::insert, unos s cin, std::copy + ostream_iterator
// ------------------------------------------------------------
// Datoteka dat.txt sadrzi rijeci. Jedna funkcija ucitava rijeci u vektor
// (iznimka ako datoteka ne postoji). Druga funkcija na sredinu vektora umece
// rijec koju unosi korisnik i cijeli promijenjeni vektor zapisuje natrag u
// datoteku. Na kraju program ispisuje transformirani vektor.
// ============================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <iterator>
#include <algorithm>

using namespace std;

// Cita datoteku i rijeci sprema u vektor; baca iznimku ako datoteka ne postoji.
vector<string> ucitajRijeci(const string& naziv) {
    ifstream dat(naziv);
    if (!dat)
        throw runtime_error("Datoteka '" + naziv + "' ne postoji!");

    vector<string> rijeci;
    string r;
    while (dat >> r)                            // rijec po rijec, razmaci i novi redovi se preskacu
        rijeci.push_back(r);
    return rijeci;
}

// Trazi od korisnika rijec, umece je na sredinu vektora i cijeli vektor
// zapisuje natrag u ISTU datoteku (ofstream prepisuje stari sadrzaj).
void umetniISpremi(vector<string>& rijeci, const string& naziv) {
    cout << "Unesite rijec za umetanje: ";
    string nova;
    if (!(cin >> nova))                         // npr. kraj unosa (Ctrl+Z / Ctrl+D)
        throw runtime_error("Neuspjesan unos rijeci!");

    rijeci.insert(rijeci.begin() + rijeci.size() / 2, nova);   // sredina = indeks size()/2

    ofstream dat(naziv);
    if (!dat)
        throw runtime_error("Datoteku '" + naziv + "' nije moguce otvoriti za pisanje!");
    // ostream_iterator iza svake rijeci pise separator " " (zavrsni razmak ne smeta citanju)
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(dat, " "));
    dat << '\n';
}

// Pomocni ispis vektora u konzolu.
void ispisi(const vector<string>& rijeci) {
    copy(rijeci.begin(), rijeci.end(), ostream_iterator<string>(cout, " "));
    cout << '\n';
}

int main() {
    const string naziv = "dat.txt";

    try {
        vector<string> rijeci = ucitajRijeci(naziv);
        cout << "Ucitano iz datoteke: ";
        ispisi(rijeci);

        umetniISpremi(rijeci, naziv);
        cout << "Transformirani vektor: ";
        ispisi(rijeci);

        // provjera da je datoteka stvarno azurirana - ponovno ucitavanje
        cout << "Sadrzaj datoteke nakon spremanja: ";
        ispisi(ucitajRijeci(naziv));
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    // demonstracija iznimke - datoteka koja ne postoji
    try {
        ucitajRijeci("nepostojeca.txt");
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << '\n';
    }

    return 0;
}
```

**Ispis programa** (ulaz: `mandarina\n`)

```text
Ucitano iz datoteke: jabuka kruska sljiva banana naranca limun kivi ananas 
Unesite rijec za umetanje: Transformirani vektor: jabuka kruska sljiva banana mandarina naranca limun kivi ananas 
Sadrzaj datoteke nakon spremanja: jabuka kruska sljiva banana mandarina naranca limun kivi ananas 
Greska: Datoteka 'nepostojeca.txt' ne postoji!
```

**Na što paziti (česte greške na kolokviju)**

- Otvaranje `ofstream` prije nego što je unos uspio: `ofstream` odmah isprazni datoteku, pa neuspjeli unos gubi sve podatke; rješenje – prvo `cin`, pa `insert`, pa tek onda otvori za pisanje.
- Neprovjeren `cin >> nova` (npr. Ctrl+D/Ctrl+Z) ostavlja prazan string koji bi se upisao u datoteku; ovdje se baca i hvata iznimka.
- `insert` s indeksom umjesto iteratora ne prevodi se; koristi se `begin() + size()/2`.
- Otvaranje s `ios::app` umjesto prepisivanja udvostručilo bi riječi u datoteci.
- Ostavljanje `dat.txt` promijenjene nakon testiranja – svako sljedeće pokretanje dodaje još jednu riječ; nakon testa treba vratiti original.

**Napomene uz tekst zadatka**

Završna "Napomena: Korisnik unosi brojeve u datoteku, a program ih zatim učitava..." je copy-paste greška iz drugog zadatka (dat.txt sadrži riječi, ne brojeve) – ignorirana. Zadatak ne kaže gdje se čita unos; odabrano je da druga funkcija sama traži riječ od korisnika preko `cin` (kako piše u zadatku) i baca iznimku ako unos ne uspije. Testirano s ulazom "mandarina" preko cijevi te s praznim ulazom (iznimka, datoteka ostaje netaknuta). Program prepisuje `dat.txt`; nakon svakog testa vraćen je izvorni sadržaj.

---

<a id="d06"></a>

### D06 · Brojevi iz datoteke (validacija, find_if)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Datoteke, 6.) · **Težina:** ★★☆ srednje
 — Kombinira citanje datoteke uz dvije vrste iznimki (nepostojeca datoteka, neispravan sadrzaj), rucnu validaciju tokena i std::find_if s lambdom. Nema slozene semantike, ali ima vise rubnih slucajeva (predznak, prazan token, broj izvan raspona int, k = 0).

<blockquote markdown="1">

Napišite C++ program koji čita brojeve iz datoteke i pohranjuje ih u std::vector. Program treba omogućiti:

- Bacanje iznimke ako datoteka ne postoji.
- Bacanje iznimke ako datoteka sadrži znakove koji nisu brojevi.
- Korištenje funkcije std::find_if kako bi pronašao prvi element u nizu koji je djeljiv s k. Ako takav element ne postoji, program treba ispisati poruku da nije pronađen nijedan element.

</blockquote>

**Ključni pojmovi:** ifstream + iznimke, validacija ulaza (string token), std::find_if + lambda, stoi + out_of_range, runtime_error / invalid_argument, vector<int>

**Ideja rješenja**

Funkcija `ucitajBrojeve(const string&)` otvara `ifstream`; ako otvaranje ne uspije, baca `runtime_error`. Tokeni se citaju s `dat >> token` kao `string`, a ne odmah kao `int`, jer tako pomocna funkcija `jeCijeliBroj` moze provjeriti svaki token (opcionalni predznak + samo znamenke) i u iznimci `invalid_argument` tocno reci koji je podatak neispravan. Provjeren token se pretvara sa `stoi` unutar try/catch: ako je broj prevelik za `int`, `stoi` baca `std::out_of_range` s beskorisnom porukom "stoi", pa se ona zamjenjuje iznimkom `invalid_argument` koja imenuje datoteku i token ('sadrzi broj koji ne stane u int: ...'). Funkcija `pronadjiDjeljiv(const vector<int>&, int k)` prvo odbija `k == 0` (dijeljenje s nulom), a zatim poziva `find_if` s lambdom `[k](int x){ return x % k == 0; }` - lambda hvata `k` po vrijednosti. Ako `find_if` vrati `end()`, ispisuje se poruka da element nije pronadjen, inace vrijednost i indeks (`distance`). `main` ucitava `k` od korisnika (uz provjeru `cin`), pa istu obradu `obradiDatoteku` pokrece redom za `brojevi.txt` (ispravna), `ne_postoji.txt` (iznimka), `D06_brojevi_los.txt` (sadrzi `abc` -> iznimka) i `D06_brojevi_prevelik.txt` (sadrzi 99999999999999999 -> iznimka s imenom tokena); sve hvata jedan `catch (const exception&)` jer sve iznimke nasljedjuju `std::exception`.

**Rješenje** — datoteka `06_Datoteke/D06_brojevi_find_if.cpp`

```cpp
// ============================================================
// Zadatak D06 - Brojevi iz datoteke (validacija, find_if)   (Datoteke, zadatak 6)
// Tezina: ** (srednje)
// Pojmovi: ifstream, validacija ulaza (string token), stoi, iznimke
//          (runtime_error, invalid_argument, out_of_range), std::find_if,
//          lambda, vector
// ------------------------------------------------------------
// Program cita cijele brojeve iz datoteke u vector<int>. Ako datoteka ne
// postoji ili sadrzi nesto sto nije broj, baca se iznimka. Zatim se pomocu
// std::find_if trazi prvi element djeljiv s brojem k koji unosi korisnik;
// ako takav ne postoji, ispisuje se odgovarajuca poruka.
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cctype>

using namespace std;

// Provjerava je li token ispravan cijeli broj: opcionalni predznak (+/-)
// iza kojeg slijedi barem jedna znamenka. Sve ostalo ("abc", "3.5", "12x")
// nije broj. Cast na unsigned char je nuzan jer isdigit ne smije primiti
// negativan char.
bool jeCijeliBroj(const string& s) {
    size_t i = 0;
    if (!s.empty() && (s[0] == '+' || s[0] == '-'))
        i = 1;
    if (i == s.size())               // prazan string ili samo predznak
        return false;
    for (; i < s.size(); ++i)
        if (!isdigit(static_cast<unsigned char>(s[i])))
            return false;
    return true;
}

// Cita brojeve iz datoteke i vraca ih u vektoru.
// - datoteka se ne moze otvoriti -> runtime_error
// - token koji nije broj         -> invalid_argument
// - broj koji ne stane u int     -> invalid_argument
// Tokene citamo kao string (a ne odmah kao int) da mozemo tocno reci
// koji je podatak neispravan; s "dat >> broj" samo bismo znali da je
// stream presao u stanje greske.
vector<int> ucitajBrojeve(const string& imeDatoteke) {
    ifstream dat(imeDatoteke);
    if (!dat)
        throw runtime_error("Datoteka '" + imeDatoteke + "' ne postoji ili se ne moze otvoriti!");

    vector<int> brojevi;
    string token;
    while (dat >> token) {           // >> preskace razmake i prijelaze u novi red
        if (!jeCijeliBroj(token))
            throw invalid_argument("Datoteka '" + imeDatoteke +
                                   "' sadrzi znak koji nije broj: '" + token + "'");
        try {
            brojevi.push_back(stoi(token));   // token je vec provjeren, ali moze biti prevelik
        }
        catch (const out_of_range&) {
            // stoi za prevelik broj baca out_of_range s porukom samo "stoi", koja
            // korisniku nista ne govori - zato je zamjenjujemo iznimkom koja
            // imenuje datoteku i neispravan podatak, kao i za ostale greske.
            throw invalid_argument("Datoteka '" + imeDatoteke +
                                   "' sadrzi broj koji ne stane u int: '" + token + "'");
        }
    }
    return brojevi;                  // ifstream se zatvara u destruktoru
}

// Pomocu std::find_if trazi PRVI element djeljiv s k i ispisuje rezultat.
// Lambda hvata k po vrijednosti ([k]) jer joj treba za provjeru ostatka.
void pronadjiDjeljiv(const vector<int>& brojevi, int k) {
    if (k == 0)
        throw invalid_argument("k ne smije biti 0 (dijeljenje s nulom)!");

    auto it = find_if(brojevi.begin(), brojevi.end(),
                      [k](int x) { return x % k == 0; });

    if (it == brojevi.end())         // find_if vraca end() ako nema pogotka
        cout << "Nije pronadjen nijedan element djeljiv s " << k << "." << endl;
    else
        cout << "Prvi element djeljiv s " << k << " je " << *it
             << " (indeks " << distance(brojevi.begin(), it) << ")." << endl;
}

// Cijela obrada jedne datoteke: ucitavanje, ispis i pretraga.
// Iznimke se ne hvataju ovdje nego u main-u, da se vidi tko odlucuje o greskama.
void obradiDatoteku(const string& imeDatoteke, int k) {
    cout << "Datoteka: " << imeDatoteke << endl;
    vector<int> brojevi = ucitajBrojeve(imeDatoteke);

    cout << "Ucitani brojevi (" << brojevi.size() << "): ";
    for (int x : brojevi)
        cout << x << ' ';
    cout << endl;

    pronadjiDjeljiv(brojevi, k);
}

int main() {
    int k;
    cout << "Unesite k: ";
    if (!(cin >> k)) {
        cout << "Neispravan unos broja k!" << endl;
        return 1;
    }
    cout << endl;

    // Sve situacije prolaze kroz isti try/catch: catch (const exception&)
    // hvata i runtime_error i invalid_argument jer obje nasljedjuju std::exception.
    const string datoteke[] = { "brojevi.txt",              // ispravna datoteka
                                "ne_postoji.txt",           // datoteka ne postoji
                                "D06_brojevi_los.txt",      // sadrzi tekst umjesto broja
                                "D06_brojevi_prevelik.txt" };// sadrzi broj izvan raspona int
    for (const string& ime : datoteke) {
        try {
            obradiDatoteku(ime, k);
        }
        catch (const exception& e) {
            cout << "Greska: " << e.what() << endl;
        }
        cout << endl;
    }

    return 0;
}
```

**Ispis programa** (ulaz: `6\n`)

```text
Unesite k: 
Datoteka: brojevi.txt
Ucitani brojevi (8): 7 12 5 18 21 9 14 30 
Prvi element djeljiv s 6 je 12 (indeks 1).

Datoteka: ne_postoji.txt
Greska: Datoteka 'ne_postoji.txt' ne postoji ili se ne moze otvoriti!

Datoteka: D06_brojevi_los.txt
Greska: Datoteka 'D06_brojevi_los.txt' sadrzi znak koji nije broj: 'abc'

Datoteka: D06_brojevi_prevelik.txt
Greska: Datoteka 'D06_brojevi_prevelik.txt' sadrzi broj koji ne stane u int: '99999999999999999'

Unesite k: 
Datoteka: brojevi.txt
Ucitani brojevi (8): 7 12 5 18 21 9 14 30 
Nije pronadjen nijedan element djeljiv s 11.

Datoteka: ne_postoji.txt
Greska: Datoteka 'ne_postoji.txt' ne postoji ili se ne moze otvoriti!

Datoteka: D06_brojevi_los.txt
Greska: Datoteka 'D06_brojevi_los.txt' sadrzi znak koji nije broj: 'abc'

Datoteka: D06_brojevi_prevelik.txt
Greska: Datoteka 'D06_brojevi_prevelik.txt' sadrzi broj koji ne stane u int: '99999999999999999'
```

**Na što paziti (česte greške na kolokviju)**

- Citanje s `dat >> broj` (int) i ignoriranje stanja toka: petlja tiho stane na prvom ne-broju i program "uspije" s pola podataka. Rjesenje cita tokene kao string i validira ih.
- Token koji prodje validaciju (samo znamenke) ali ne stane u int: `stoi` baca `std::out_of_range` ciji je `what()` samo "stoi", pa bi korisnik vidio neinformativno 'Greska: stoi'. Rjesenje hvata `out_of_range` i baca `invalid_argument` s imenom datoteke i tokena.
- Provjera samo `isdigit` bez predznaka bi odbila `-5`; provjera s `isdigit(char)` bez casta na `unsigned char` je nedefinirano ponasanje za znakove izvan ASCII-ja.
- Zaboraviti provjeriti `it == end()` prije `*it` - dereferenciranje `end()` je UB; rjesenje uvijek prvo provjerava rezultat `find_if`.
- `x % k` uz `k == 0` rusi program (dijeljenje s nulom) - rjesenje baca `invalid_argument` prije poziva `find_if`.
- Lambda bez zahvata `[k]` ne kompajlira; hvatanje po vrijednosti je ispravno jer se `k` ne mijenja.

**Napomene uz tekst zadatka**

Zadatak ne kaze odakle dolazi k - odabrano je da ga unosi korisnik (cin), uz provjeru neispravnog unosa. Nije zadan format datoteke; pretpostavljeni su cijeli brojevi odvojeni razmacima/redovima (kao u brojevi.txt), a decimalni broj poput 3.5 tretira se kao neispravan. Dodana je provjera k = 0 koja nije u zadatku, ali sprjecava rusenje. Broj koji ne stane u int tretira se kao neispravan podatak (ista vrsta iznimke kao za ne-broj), a ne kao tiho odbacen ili skracen. Teoretski slucaj INT_MIN % -1 (prekoracenje) namjerno nije posebno obradjen - reviewer ga je oznacio kao zanemariv, a poseban slucaj bi samo zakomplicirao ispitno rjesenje.

---

<a id="d07"></a>

### D07 · Brojanje riječi u tekstu (posebna riječ)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Datoteke, 7.) · **Težina:** ★★☆ srednje
 — Čitanje datoteke uz dvije iznimke (nepostojeća datoteka i vlastita iznimka za posebnu riječ) i normalizacija riječi (mala slova, uklanjanje interpunkcije). Više povezanih zahtjeva, ali svaki je jednostavan.

<blockquote markdown="1">

Napišite C++ program koji čita tekst iz datoteke i broji koliko puta se određena riječ pojavljuje u tekstu. Program treba tražiti riječ od korisnika i ispisati broj pojavljivanja te riječi. Osim toga, korisnik unosi i ”posebnu” riječ koju želi izbjeći. Ako program pronađe tu riječ u tekstu, treba baciti iznimku i prikazati odgovarajuću poruku.

Program treba:

- Baciti iznimku ako datoteka ne postoji.
- Baciti iznimku ako datoteka sadrži ”posebnu” riječ.
- Ispisati broj pojavljivanja pretražene riječi ako se ”posebna” riječ ne pronađe.

</blockquote>

**Ključni pojmovi:** ifstream + iznimke, vlastita klasa iznimke (nasljeđuje runtime_error), normalizacija riječi (tolower, isalnum), čitanje riječi s >>, try/catch po tipu

**Ideja rješenja**

Klasa `PosebnaRijecException` nasljeđuje `runtime_error` i u konstruktoru sastavlja poruku s pronađenom riječi – tako `main` može uhvatiti posebnu riječ zasebno, a i dalje je hvata svaki `catch (const exception&)`. Pomoćna funkcija `ocisti(const string&)` iz riječi zadržava samo slova i znamenke pretvorene u mala slova (`isalnum`/`tolower` uz cast na `unsigned char`), pa `Tekst,`, `tekst!` i `tekst` postaju ista riječ. Funkcija `prebrojiRijec(imeDatoteke, trazena, posebna)` otvara `ifstream` (neuspjeh → `runtime_error`), normalizira oba korisnikova unosa, zatim čita riječ po riječ s `dat >> rijec`; svaku očišćenu riječ prvo uspoređuje s posebnom (odmah baca iznimku, brojanje se prekida) pa s traženom (`++brojac`). Broj pojavljivanja se vraća i ispisuje samo ako posebna riječ nije pronađena, jer iznimka prekida funkciju prije `return`. `main` čita obje riječi s `cin`, poziva funkciju na `tekst.txt` u `try` bloku sa dva `catch` grane (specifičnija `PosebnaRijecException` prije `runtime_error`), a zatim demonstrira i iznimku za nepostojeću datoteku.

**Rješenje** — datoteka `06_Datoteke/D07_brojanje_rijeci.cpp`

```cpp
// ============================================================
// Zadatak D07 - Brojanje rijeci u tekstu (posebna rijec)   (Datoteke, zadatak 7)
// Tezina: ** (srednje)
// Pojmovi: ifstream, citanje rijeci s >>, normalizacija rijeci (tolower,
//          isalnum), vlastita klasa iznimke, runtime_error, try/catch
// ------------------------------------------------------------
// Program cita tekst iz datoteke i broji koliko se puta pojavljuje rijec
// koju unese korisnik. Korisnik unosi i "posebnu" rijec: ako se ona nadje
// u tekstu, baca se iznimka i ispisuje poruka. Iznimka se baca i ako
// datoteka ne postoji. Usporedba rijeci ne ovisi o velicini slova ni o
// interpunkciji ("Tekst," == "tekst").
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cctype>

using namespace std;

// Vlastita iznimka za pronadjenu posebnu rijec. Nasljedjuje runtime_error
// pa je main moze uhvatiti i posebno (po tipu) i opcenito kao std::exception.
class PosebnaRijecException : public runtime_error {
public:
    explicit PosebnaRijecException(const string& rijec)
        : runtime_error("Datoteka sadrzi posebnu (zabranjenu) rijec '" + rijec + "'!") {}
};

// Normalizira rijec: zadrzava samo slova i znamenke, pretvorene u mala slova.
// Tako "Tekst," "tekst!" i "tekst" postaju ista rijec "tekst".
// Cast na unsigned char je obavezan jer isalnum/tolower ne smiju dobiti
// negativan char (npr. znak izvan ASCII raspona).
string ocisti(const string& rijec) {
    string rezultat;
    for (char c : rijec) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (isalnum(uc))
            rezultat += static_cast<char>(tolower(uc));
    }
    return rezultat;
}

// Broji pojavljivanja trazene rijeci u datoteci.
// - datoteka se ne moze otvoriti -> runtime_error
// - u tekstu se nadje posebna rijec -> PosebnaRijecException
// Rijeci citamo s >> (razdvaja ih bilo koji razmak/novi red), a svaku
// ociscenu rijec usporedjujemo s ociscenim unosom korisnika.
int prebrojiRijec(const string& imeDatoteke, const string& trazena, const string& posebna) {
    ifstream dat(imeDatoteke);
    if (!dat)
        throw runtime_error("Datoteka '" + imeDatoteke + "' ne postoji ili se ne moze otvoriti!");

    const string trazenaN = ocisti(trazena);
    const string posebnaN = ocisti(posebna);

    int brojac = 0;
    string rijec;
    while (dat >> rijec) {
        string r = ocisti(rijec);
        if (r.empty())                   // token je bio samo interpunkcija, npr. "-"
            continue;
        if (r == posebnaN)               // posebna rijec -> odmah prekid iznimkom
            throw PosebnaRijecException(posebna);
        if (r == trazenaN)
            ++brojac;
    }
    return brojac;                       // vraca se samo ako posebna rijec NIJE nadjena
}

int main() {
    const string imeDatoteke = "tekst.txt";
    string trazena, posebna;

    cout << "Unesite rijec koju trazite: ";
    cin >> trazena;
    cout << "Unesite posebnu rijec koju zelite izbjeci: ";
    cin >> posebna;
    cout << endl;

    // 1) glavni dio: ovisno o unosu ispisuje broj pojavljivanja ili poruku iznimke
    try {
        int n = prebrojiRijec(imeDatoteke, trazena, posebna);
        cout << "Rijec '" << trazena << "' pojavljuje se " << n
             << " puta u datoteci '" << imeDatoteke << "'." << endl;
    }
    catch (const PosebnaRijecException& e) {   // specificnija iznimka ide prva
        cout << "Greska: " << e.what() << endl;
    }
    catch (const runtime_error& e) {           // npr. datoteka ne postoji
        cout << "Greska: " << e.what() << endl;
    }

    // 2) demonstracija iznimke za nepostojecu datoteku
    try {
        prebrojiRijec("ne_postoji.txt", trazena, posebna);
    }
    catch (const exception& e) {
        cout << "Greska: " << e.what() << endl;
    }

    return 0;
}
```

**Ispis programa** (ulaz: `tekst\nkruska\n`)

```text
Unesite rijec koju trazite: Unesite posebnu rijec koju zelite izbjeci: 
Rijec 'tekst' pojavljuje se 5 puta u datoteci 'tekst.txt'.
Greska: Datoteka 'ne_postoji.txt' ne postoji ili se ne moze otvoriti!
Unesite rijec koju trazite: Unesite posebnu rijec koju zelite izbjeci: 
Greska: Datoteka sadrzi posebnu (zabranjenu) rijec 'banana'!
Greska: Datoteka 'ne_postoji.txt' ne postoji ili se ne moze otvoriti!
```

**Na što paziti (česte greške na kolokviju)**

- Usporedba sirovih tokena: `Tekst,` i `tekst!` se ne bi brojali, pa bi rezultat bio 3 umjesto 5. Rješenje normalizira riječi (mala slova + samo alfanumerički znakovi).
- Provjera posebne riječi tek nakon ispisa broja pojavljivanja – zadatak traži da se broj ispiše samo ako posebna riječ NIJE nađena; ovdje se iznimka baca tijekom čitanja, prije bilo kakvog ispisa.
- Redoslijed `catch` grana: `catch (const runtime_error&)` prije izvedene klase bi "progutao" specifičnu iznimku; specifičnija grana mora ići prva.
- `tolower(c)` / `isalnum(c)` s običnim `char` je UB za negativne vrijednosti – uvijek cast na `unsigned char`.
- Korisnikov unos treba isto normalizirati (`BANANA` mora odgovarati `banana`), inače se pretraga ponaša drukčije od brojanja.

**Napomene uz tekst zadatka**

Hint predlaže test 'tekst'/'jabuka' s očekivanim brojem 5 ili 6, ali riječ 'jabuka' postoji u tekst.txt ("ali jabuka nije zabranjena"), pa prema zadatku program ispravno baca iznimku za posebnu riječ. Za uspješan put korištena je posebna riječ 'kruska' koje nema u datoteci; rezultat za 'tekst' je 5 (riječ 'tekstu' se ne broji jer je različita riječ). Ime datoteke nije zadano – fiksirano na tekst.txt. Riječi razdvojene crticom (npr. 'ja-ti') tretiraju se kao jedan token bez interpunkcije ('jati').

---

## 7. Ostale teme

Pametni pokazivači (`std::unique_ptr`), kombinacija datoteka i STL algoritama.

<a id="o01"></a>

### O01 · Document (unique_ptr)  <span class="badge d1">★ lako</span>

**Zadatak** (Ostale teme, 1.) · **Težina:** ★☆☆ lako
 — Jedna mala klasa s konstruktorom i jednom const metodom; jedini novi pojam je std::unique_ptr u vektoru i potreba za std::move jer se unique_ptr ne može kopirati.

<blockquote markdown="1">

Napišite program koji koristi std::unique_ptr za dinamičku alokaciju objekata klase Document. Klasa Document treba sadržavati:

- Metodu void print() koja ispisuje sadržaj dokumenta.
- Konstruktor koji prima string i sprema ga kao sadržaj dokumenta.

U main funkciji napravite vektor dinamički stvorenih objekata, te ih iteracijom kroz vektor ispišite.

</blockquote>

**Ključni pojmovi:** std::unique_ptr, std::make_unique, vektor pametnih pokazivača, std::move (zabrana kopiranja), RAII / automatsko oslobađanje, const metoda

**Ideja rješenja**

Klasa `Document` čuva `string sadrzaj`, ima `explicit` konstruktor koji prima `const string&` i `void print() const` koji ispisuje sadržaj. U `main`-u se deklarira `vector<unique_ptr<Document>>` — svaki `unique_ptr` je **jedini vlasnik** svog objekta na heapu. Objekti se stvaraju s `make_unique<Document>("...")` (nema golog `new`) i dodaju s `push_back`; privremeni `unique_ptr` se implicitno premješta. Dodatno je prikazan slučaj kad `unique_ptr` već postoji u lokalnoj varijabli `d`: tada u vektor ide `std::move(d)`, jer se `unique_ptr` ne može kopirati, a nakon toga `d` je `nullptr`. Iteracija ide preko `for (const auto& dok : dokumenti) dok->print();` — referenca, ne kopija. Na kraju `main`-a vektor uništava svoje `unique_ptr`-ove, a svaki od njih automatski poziva `delete` — u kodu nema ni `new` ni `delete`, što je i poanta zadatka.

**Rješenje** — datoteka `07_Ostale_teme/O01_unique_ptr_document.cpp`

```cpp
// ============================================================
// Zadatak O01 - Document (unique_ptr)   (Ostale teme, zadatak 1)
// Tezina: * (lako)
// Pojmovi: std::unique_ptr, std::make_unique, vector pametnih pokazivaca,
//          std::move (unique_ptr se ne moze kopirati), RAII / automatsko
//          oslobadjanje memorije, const metoda
// ------------------------------------------------------------
// Klasa Document ima konstruktor koji prima string (sadrzaj) i metodu
// print() koja ga ispisuje. U main-u se dinamicki stvara vise dokumenata
// preko std::unique_ptr, spremaju se u vector i ispisuju iteracijom.
// Memorija se oslobadja automatski - nema new/delete u kodu.
// ============================================================
#include <iostream>
#include <memory>    // unique_ptr, make_unique
#include <string>
#include <utility>   // move
#include <vector>
using namespace std;

class Document {
    string sadrzaj;

public:
    // explicit: sprjecava tihu pretvorbu string -> Document
    explicit Document(const string& s) : sadrzaj(s) {}

    // const: ispis ne mijenja dokument
    void print() const {
        cout << "Dokument: " << sadrzaj << endl;
    }
};

int main() {
    // vector pametnih pokazivaca: svaki unique_ptr je JEDINI vlasnik
    // svog Document objekta na heapu
    vector<unique_ptr<Document>> dokumenti;

    // make_unique = new Document(...) umotan u unique_ptr (bez golog new)
    dokumenti.push_back(make_unique<Document>("Ugovor o radu"));
    dokumenti.push_back(make_unique<Document>("Zapisnik sa sastanka"));
    dokumenti.push_back(make_unique<Document>("Izvjestaj za rujan"));

    // unique_ptr se NE moze kopirati (samo jedan vlasnik), pa se u vector
    // prebacuje sa std::move - nakon toga je 'd' prazan (nullptr)
    unique_ptr<Document> d = make_unique<Document>("Ponuda br. 17");
    dokumenti.push_back(std::move(d));

    cout << "Broj dokumenata: " << dokumenti.size() << endl;

    // const auto&: ne kopiramo unique_ptr (ne bi ni proslo), samo ga citamo
    for (const auto& dok : dokumenti)
        dok->print();

    // Na kraju main-a vector unistava svoje unique_ptr-ove, a svaki od njih
    // automatski poziva delete nad svojim Document objektom - nema curenja
    // memorije i nema rucnog delete.
    return 0;
}
```

**Ispis programa**

```text
Broj dokumenata: 4
Dokument: Ugovor o radu
Dokument: Zapisnik sa sastanka
Dokument: Izvjestaj za rujan
Dokument: Ponuda br. 17
```

**Na što paziti (česte greške na kolokviju)**

- Pisanje `for (auto dok : dokumenti)` — to pokušava KOPIRATI `unique_ptr` i ne prevodi se; treba `const auto&`.
- `push_back(d)` s postojećim `unique_ptr d` ne prolazi; potrebno je `push_back(std::move(d))`.
- Neqvalificirani `move(d)` uz `using namespace std` clang (od v15) prijavljuje kao grešku uz `-Werror`; zato je u rješenju eksplicitno `std::move`.
- Ručno pozivanje `delete` nad `unique_ptr`-om ili nad `dok.get()` — dvostruko oslobađanje; `unique_ptr` to radi sam.
- Zaboravljen `const` na `print()` — metoda koja ništa ne mijenja treba biti `const`.

**Napomene uz tekst zadatka**

Zadatak ne zadaje main niti sadržaj dokumenata, pa su odabrana četiri proizvoljna dokumenta (tri preko make_unique izravno u push_back, jedan preko lokalne varijable + std::move radi demonstracije). Ispravljen jedini nedostatak postojeće datoteke: `move(d)` -> `std::move(d)` (clang -Wunqualified-std-cast-call uz -Werror).

---

<a id="o02"></a>

### O02 · Cijene proizvoda (copy_if, max_element)  <span class="badge d2">★★ srednje</span>

**Zadatak** (Ostale teme, 2.) · **Težina:** ★★☆ srednje
 — Kombinacija rada s datotekama (ifstream/ofstream), tri STL algoritma s iteratorima toka (copy s istream_iterator, copy_if s back_inserter, max_element) te iznimke std::runtime_error uz unos korisnika i rubni slučaj praznog vektora.

<blockquote markdown="1">

Učitajte popis proizvoda iz tekstualne datoteke u kojoj svaki redak predstavlja cijenu i spremite rezultat u vektor koristeći std::copy.

Primjer:

```
1.49
1.09
2.99
```

- Ako se datoteka ne može otvoriti, baciti std::runtime_error.
- Zatražiti prag cijene t od korisnika; filtrirati proizvode s cijenom > t u novi vektor pomoću std::copy_if.
- Spremiti filtrirane proizvode u skuplji.txt koristeći std::copy.

Ispisati na ekran: ukupan broj proizvoda, broj filtriranih i najvišu cijenu (koristite std::max_element).

</blockquote>

**Ključni pojmovi:** std::copy + istream_iterator, std::copy_if + back_inserter, std::max_element, ostream_iterator za zapis u datoteku, std::runtime_error, ifstream / ofstream

**Ideja rješenja**

Funkcija `ucitajCijene(const string&)` otvara `ifstream`; ako `!in`, baca `runtime_error` s porukom. Cijene se učitavaju jednim pozivom `copy(istream_iterator<double>(in), istream_iterator<double>(), back_inserter(cijene))` — prazan `istream_iterator` označava kraj toka, a `back_inserter` radi `push_back` u prazan vektor. U `main`-u se prvo namjerno pokuša otvoriti `nepostojeca.txt` i iznimka se uhvati i ispiše (demonstracija), a zatim se učita `cijene.txt`. Korisnik unosi prag `t` (neispravan unos također baca `runtime_error`). Filtriranje: `copy_if(cijene.begin(), cijene.end(), back_inserter(skuplji), [t](double c){ return c > t; })` — lambda hvata `t` po vrijednosti. Rezultat se zapisuje u `skuplji.txt` s `copy(..., ostream_iterator<double>(out, "\n"))`, pa je opet jedna cijena po retku. `max_element` vraća **iterator**, pa se dereferencira `*max_element(...)`; prazan vektor je isključen ranije, jer bi tada vratio `end()`. Ispis je uz `fixed << setprecision(2)` da se 4.50 ne ispiše kao 4.5.

**Rješenje** — datoteka `07_Ostale_teme/O02_cijene_copy_if.cpp`

```cpp
// ============================================================
// Zadatak O02 - Cijene proizvoda (copy_if, max_element)   (Ostale teme, zadatak 2)
// Tezina: ** (srednje)
// Pojmovi: ifstream/ofstream, std::copy s istream_iterator i ostream_iterator,
//          std::copy_if + back_inserter, lambda, std::max_element,
//          std::runtime_error, fixed/setprecision
// ------------------------------------------------------------
// Iz datoteke cijene.txt (jedna cijena po retku) ucitati cijene u vector
// pomocu std::copy. Ako se datoteka ne moze otvoriti - baciti
// std::runtime_error. Od korisnika zatraziti prag t, cijene > t kopirati
// (std::copy_if) u novi vector i spremiti ga u skuplji.txt (std::copy).
// Ispisati ukupan broj cijena, broj filtriranih i najvisu cijenu
// (std::max_element).
// ============================================================
#include <algorithm>   // copy, copy_if, max_element
#include <fstream>
#include <iomanip>     // fixed, setprecision
#include <iostream>
#include <iterator>    // istream_iterator, ostream_iterator, back_inserter
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

// Ucitava sve cijene iz datoteke. Baca runtime_error ako se ne moze otvoriti.
vector<double> ucitajCijene(const string& imeDatoteke) {
    ifstream in(imeDatoteke);
    if (!in)
        throw runtime_error("Ne mogu otvoriti datoteku '" + imeDatoteke + "'!");

    vector<double> cijene;
    // std::copy iz toka: istream_iterator cita double po double (razmaci i
    // novi redovi su separatori), prazan istream_iterator oznacava kraj
    // datoteke, a back_inserter radi push_back u vector.
    copy(istream_iterator<double>(in), istream_iterator<double>(),
         back_inserter(cijene));
    return cijene;
}

int main() {
    cout << fixed << setprecision(2);   // cijene s dvije decimale (4.50, ne 4.5)

    // 1) Demonstracija iznimke: datoteka koja ne postoji
    try {
        ucitajCijene("nepostojeca.txt");
    } catch (const runtime_error& e) {
        cout << "Greska: " << e.what() << endl;
    }

    // 2) Pravi rad s cijene.txt
    try {
        vector<double> cijene = ucitajCijene("cijene.txt");
        if (cijene.empty())
            throw runtime_error("Datoteka ne sadrzi nijednu cijenu!");

        cout << "Unesite prag cijene t: ";
        double t;
        if (!(cin >> t))
            throw runtime_error("Neispravan unos praga!");
        cout << "Prag t = " << t << endl;

        // copy_if kopira samo elemente za koje je uvjet istinit; lambda
        // hvata t po vrijednosti. back_inserter jer je 'skuplji' prazan
        // (obicni skuplji.begin() bi pisao u nepostojece elemente!).
        vector<double> skuplji;
        copy_if(cijene.begin(), cijene.end(), back_inserter(skuplji),
                [t](double c) { return c > t; });

        // spremanje u datoteku: ostream_iterator iza svakog elementa
        // ispisuje "\n" pa je opet jedna cijena po retku
        ofstream out("skuplji.txt");
        if (!out)
            throw runtime_error("Ne mogu otvoriti datoteku 'skuplji.txt' za pisanje!");
        out << fixed << setprecision(2);
        copy(skuplji.begin(), skuplji.end(), ostream_iterator<double>(out, "\n"));

        // max_element vraca ITERATOR na najveci element - zato * ;
        // na praznom vectoru vratio bi end(), ali to smo gore iskljucili
        double najvisa = *max_element(cijene.begin(), cijene.end());

        cout << "Ukupan broj proizvoda: " << cijene.size() << endl;
        cout << "Broj proizvoda skupljih od " << t << ": " << skuplji.size()
             << " (spremljeno u skuplji.txt)" << endl;
        cout << "Najvisa cijena: " << najvisa << endl;
    } catch (const exception& e) {
        cout << "Greska: " << e.what() << endl;
        return 1;
    }

    return 0;
}
```

**Ispis programa** (ulaz: `2\n`)

```text
Greska: Ne mogu otvoriti datoteku 'nepostojeca.txt'!
Unesite prag cijene t: Prag t = 2.00
Ukupan broj proizvoda: 7
Broj proizvoda skupljih od 2.00: 4 (spremljeno u skuplji.txt)
Najvisa cijena: 7.25
--- skuplji.txt ---
2.99
4.50
7.25
3.10
```

**Na što paziti (česte greške na kolokviju)**

- `copy_if` u prazan vektor preko `skuplji.begin()` umjesto `back_inserter(skuplji)` — piše u nepostojeće elemente (UB); rješenje koristi `back_inserter`.
- Zaboraviti da `max_element` vraća iterator, a ne vrijednost — potrebna je zvjezdica; i nikad ga ne dereferencirati nad praznim vektorom (provjera `cijene.empty()`).
- Provjera otvaranja datoteke tek nakon čitanja ili uopće ne — `if (!in) throw runtime_error(...)` odmah nakon otvaranja.
- Lambda bez hvatanja praga (`[](double c){ return c > t; }`) se ne prevodi; treba `[t]`.
- Ispis bez `fixed/setprecision(2)` daje 4.5 i 0.99 pomiješano; postavljen je i na `cout` i na `ofstream`.

**Napomene uz tekst zadatka**

Zadatak kaže 'proizvodi' ali datoteka sadrži samo cijene (jedan double po retku), pa je vektor `vector<double>`. Ime izlazne datoteke `skuplji.txt` zadržano doslovno prema zadatku i uputi voditelja (a ne O02_skuplji.txt). Prag se čita s cin, ali se za determinističan ispis odmah i ispisuje ('Prag t = ...'). Za filtriranje je uzeto strogo `> t` kako piše u zadatku.

---

## Brzi podsjetnik za kolokvij

### Preopterećenje operatora – tipični potpisi

```cpp
class T {
public:
    T operator+(const T& o) const;            // binarni aritmeticki: clan, vraca NOVI objekt
    T& operator+=(const T& o);                 // slozeno pridruzivanje: vraca *this
    bool operator<(const T& o) const;          // usporedbe: const clan (ili globalne)
    bool operator==(const T& o) const;
    T operator-() const;                       // unarni minus
    T& operator++();                           // prefiksni ++ (vraca referencu)
    T operator++(int);                         // postfiksni ++ (vraca kopiju)
    friend std::ostream& operator<<(std::ostream& os, const T& t);  // ispis: GLOBALNA (friend)
    friend std::istream& operator>>(std::istream& is, T& t);        // unos
};
```

- `operator<<` i `operator>>` **moraju** biti globalne funkcije (lijevi operand je tok, ne naš objekt); `friend` im daje pristup privatnim članovima.
- Binarni operator kao član ima **jedan** parametar (desni operand); kao globalna funkcija ima dva.
- Vraćaj `const` reference gdje ne mijenjaš, kopije gdje stvaraš novi objekt.

### Nasljeđivanje i polimorfizam

```cpp
class Base {
public:
    virtual ~Base() {}                          // OBAVEZNO kad se brise preko Base*
    virtual double area() const = 0;            // cisto virtualna -> klasa je apstraktna
    virtual void print() const { ... }          // virtualna s implementacijom
};
class Derived : public Base {
public:
    double area() const override { ... }        // override hvata greske u potpisu
};
std::vector<Base*> v = { new Derived(...) };    // upcasting: Derived* -> Base*
for (Base* p : v) p->print();                   // dinamicko vezanje
for (Base* p : v) delete p;                     // ili koristi std::unique_ptr<Base>
```

- Apstraktnu klasu ne možeš instancirati; izvedena klasa mora implementirati sve čisto virtualne metode.
- **Dijamant** (`A <- B, A <- C, D : B, C`): koristi `class B : virtual public A` da postoji samo jedan podobjekt `A`.
- Statički član: `static int brojac;` u klasi + definicija `int T::brojac = 0;` izvan klase; `static const std::string` može se inicijalizirati izvan klase.

### Predlošci (template)

```cpp
template <typename T> class Box { T v; public: void set(const T& x) { v = x; } T get() const { return v; } };
template <typename T, std::size_t N> class SafeArray { T data[N]; ... };   // non-type parametar
template <typename It> auto maxElement(It first, It last) { return *std::max_element(first, last); }
template <> void f<char>(std::vector<char>&, char) { throw std::invalid_argument("krivi tip"); } // specijalizacija
```

- Cijeli predložak (deklaracija + definicija) ide u isti prijevodni modul / zaglavlje.
- Tip se dedukira iz argumenata funkcije; kod klasa ga navodiš eksplicitno: `Box<int> b;`.

### Iznimke

| Situacija | Što baciti |
|---|---|
| neispravan argument / format | `std::invalid_argument` |
| indeks izvan raspona | `std::out_of_range` |
| datoteka se ne može otvoriti, greška pri izvođenju | `std::runtime_error` |
| operacija nad praznim skupom, logička greška | `std::logic_error` |
| pun / prazan spremnik | `std::overflow_error` / `std::underflow_error` |

```cpp
try { ... } catch (const std::exception& e) { std::cout << "Greska: " << e.what() << '\n'; }
```

### Najčešći STL algoritmi

| Zadatak | Idiom |
|---|---|
| ukloni elemente po uvjetu | `v.erase(std::remove_if(v.begin(), v.end(), pred), v.end());` |
| promijeni svaki element | `std::transform(v.begin(), v.end(), v.begin(), f);` |
| kopiraj po uvjetu | `std::copy_if(v.begin(), v.end(), std::back_inserter(w), pred);` |
| prebroji po uvjetu | `std::count_if(v.begin(), v.end(), pred)` |
| nađi prvi po uvjetu | `auto it = std::find_if(...); if (it != v.end()) ...` |
| zamijeni po uvjetu | `std::replace_if(v.begin(), v.end(), pred, novaVrijednost);` |
| sortiraj s kriterijem | `std::sort(v.begin(), v.end(), [](const T& a, const T& b){ return ...; });` |
| zbroj | `std::accumulate(v.begin(), v.end(), 0)` (iz `<numeric>`) |
| napuni generiranim vrijednostima | `std::generate(v.begin(), v.end(), funkcijskiObjekt);` |
| najveći element | `*std::max_element(v.begin(), v.end())` |
| ukloni duplikate | `std::sort(...); v.erase(std::unique(v.begin(), v.end()), v.end());` |
| čitaj iz toka u vektor | `std::copy(std::istream_iterator<int>(in), std::istream_iterator<int>(), std::back_inserter(v));` |
| ispiši vektor | `std::copy(v.begin(), v.end(), std::ostream_iterator<int>(std::cout, " "));` |

- `std::remove` / `remove_if` **ne mijenja veličinu** vektora – uvijek nakon njega dolazi `erase` (idiom *erase–remove*).
- Funkcijski objekt = struktura s `operator()`; lambda `[zarobljeno](param){ ... }` je kraći zapis.
- Komparator za `sort` mora biti **strogo slabo uređenje**: za jednake elemente vraća `false`.

### Datoteke

```cpp
std::ifstream in("dat.txt");
if (!in) throw std::runtime_error("Ne mogu otvoriti dat.txt");
std::string rijec; while (in >> rijec) v.push_back(rijec);       // po rijecima
std::string redak; while (std::getline(in, redak)) { ... }        // po redcima
std::ofstream out("izlaz.txt"); std::copy(v.begin(), v.end(), std::ostream_iterator<std::string>(out, "\n"));
```
