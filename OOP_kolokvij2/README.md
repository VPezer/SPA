# OOP – 2. kolokvij: riješeni zadaci sa starih kolokvija

92 zadatka iz vježbi za 2. kolokvij, svaki riješen kao samostalna C++17 datoteka i označen težinom.

- **[SKRIPTA.md](SKRIPTA.md)** – cijela skripta: tekst zadatka, težina, ideja rješenja, kod, ispis, česte greške, podsjetnik za kolokvij.
- **[SKRIPTA.pdf](SKRIPTA.pdf)** – ista skripta u PDF-u za ispis / čitanje na mobitelu.
- Mape `01_Klase` … `07_Ostale_teme` – rješenja (`.cpp`) i probne datoteke (`.txt`) po cjelinama.

Težina: ★☆☆ lako · ★★☆ srednje · ★★★ teško (kriteriji su opisani na početku skripte).

## Kompajliranje

```bash
cd OOP_kolokvij2/01_Klase
g++ -std=c++17 -Wall -Wextra -pedantic K08_timespan.cpp -o k08 && ./k08
```

Programi koji čitaju datoteke pokreću se iz mape svoje cjeline. U Visual Studiju: novi prazan projekt, dodaj `.cpp`, a `.txt` datoteke kopiraj u mapu projekta.

## Popis zadataka

### Klase

| ID | Zadatak | Težina | Datoteka |
|---|---|---|---|
| K01 | Razlomak (operator+, operator<<) | ★★☆ | [K01_razlomak.cpp](01_Klase/K01_razlomak.cpp) |
| K02 | Fraction | ★★☆ | [K02_fraction.cpp](01_Klase/K02_fraction.cpp) |
| K03 | ComplexNumber | ★☆☆ | [K03_complex_number.cpp](01_Klase/K03_complex_number.cpp) |
| K04 | Rational | ★★☆ | [K04_rational.cpp](01_Klase/K04_rational.cpp) |
| K05 | Currency | ★☆☆ | [K05_currency.cpp](01_Klase/K05_currency.cpp) |
| K06 | Osoba / Zaposlenik / Student (višestruko nasljeđivanje) | ★★☆ | [K06_osoba_visestruko_nasljedjivanje.cpp](01_Klase/K06_osoba_visestruko_nasljedjivanje.cpp) |
| K07 | ZaposleniStudent (ukupni sati, vektor pokazivača na baznu klasu) | ★★★ | [K07_zaposleni_student.cpp](01_Klase/K07_zaposleni_student.cpp) |
| K08 | TimeSpan | ★★★ | [K08_timespan.cpp](01_Klase/K08_timespan.cpp) |
| K09 | StatisticsInt | ★★☆ | [K09_statistics_int.cpp](01_Klase/K09_statistics_int.cpp) |
| K10 | Date | ★★★ | [K10_date.cpp](01_Klase/K10_date.cpp) |
| K11 | Domino | ★★★ | [K11_domino.cpp](01_Klase/K11_domino.cpp) |
| K12 | Dog i Owner (statička varijabla) | ★☆☆ | [K12_dog_owner_static.cpp](01_Klase/K12_dog_owner_static.cpp) |
| K13 | GeoPoint | ★★☆ | [K13_geopoint.cpp](01_Klase/K13_geopoint.cpp) |
| K14 | Pet / Dog / Cat / Owner | ★★☆ | [K14_pet_owner.cpp](01_Klase/K14_pet_owner.cpp) |
| K15 | Vozilo (usporedba po registraciji) | ★★☆ | [K15_vozilo_registracija.cpp](01_Klase/K15_vozilo_registracija.cpp) |
| K16 | Flight / InternationalFlight / DomesticFlight / Airport | ★★☆ | [K16_flight_airport.cpp](01_Klase/K16_flight_airport.cpp) |
| K17 | StudentManager | ★☆☆ | [K17_student_manager.cpp](01_Klase/K17_student_manager.cpp) |
| K18 | Employee / FullTimeEmployee / PartTimeEmployee | ★★☆ | [K18_employee_hierarchy.cpp](01_Klase/K18_employee_hierarchy.cpp) |
| K19 | ResourceManager (RAII, unique_ptr) | ★☆☆ | [K19_resource_manager_unique_ptr.cpp](01_Klase/K19_resource_manager_unique_ptr.cpp) |
| K20 | ArrayManager (RAII, int*) | ★★☆ | [K20_array_manager_raii.cpp](01_Klase/K20_array_manager_raii.cpp) |
| K21 | Rectangle / Manager (statička metoda) | ★☆☆ | [K21_rectangle_static.cpp](01_Klase/K21_rectangle_static.cpp) |

### Apstraktne klase i interface

| ID | Zadatak | Težina | Datoteka |
|---|---|---|---|
| A01 | Animal / Dog / Cat | ★★☆ | [A01_animal.cpp](02_Apstraktne_klase/A01_animal.cpp) |
| A02 | Vehicle / Car / Truck (potrošnja goriva) | ★★☆ | [A02_vehicle_fuel.cpp](02_Apstraktne_klase/A02_vehicle_fuel.cpp) |
| A03 | Appliance / WashingMachine / Refrigerator | ★★☆ | [A03_appliance.cpp](02_Apstraktne_klase/A03_appliance.cpp) |
| A04a | Measurement / Temperature / Distance | ★★☆ | [A04a_measurement.cpp](02_Apstraktne_klase/A04a_measurement.cpp) |
| A04b | BankAccount / SavingsAccount / CheckingAccount | ★★☆ | [A04b_bank_account.cpp](02_Apstraktne_klase/A04b_bank_account.cpp) |
| A05 | Storage / CloudStorage / LocalStorage | ★★☆ | [A05_storage.cpp](02_Apstraktne_klase/A05_storage.cpp) |
| A06a | Employee / Engineer / Manager (for_each) | ★★☆ | [A06a_employee_for_each.cpp](02_Apstraktne_klase/A06a_employee_for_each.cpp) |
| A06b | Animal / Dog / Cat (ime i glas) | ★☆☆ | [A06b_animal_glas.cpp](02_Apstraktne_klase/A06b_animal_glas.cpp) |
| A07 | Vehicle / Car (range, refuel, consume) | ★★☆ | [A07_vehicle_range.cpp](02_Apstraktne_klase/A07_vehicle_range.cpp) |
| A08 | Device / Laptop / Desktop | ★★☆ | [A08_device_laptop_desktop.cpp](02_Apstraktne_klase/A08_device_laptop_desktop.cpp) |
| A09 | Measurement (unique_ptr, sort) | ★★☆ | [A09_measurement_unique_ptr.cpp](02_Apstraktne_klase/A09_measurement_unique_ptr.cpp) |
| A10 | Vehicle / Car / Bicycle / Truck (getMaxSpeed) | ★★☆ | [A10_vehicle_maxspeed.cpp](02_Apstraktne_klase/A10_vehicle_maxspeed.cpp) |
| A11 | ElectronicDevice / Laptop / Smartphone / Tablet | ★★☆ | [A11_electronic_device.cpp](02_Apstraktne_klase/A11_electronic_device.cpp) |
| A12 | Vehicle / Car / Bike (interface) | ★★☆ | [A12_vehicle_car_bike.cpp](02_Apstraktne_klase/A12_vehicle_car_bike.cpp) |
| A13 | Pet / Dog / Cat (interface) | ★★☆ | [A13_pet_interface.cpp](02_Apstraktne_klase/A13_pet_interface.cpp) |
| A14 | Vehicle / Car / Bike (displayInfo, operator<<) | ★★☆ | [A14_vehicle_display_info.cpp](02_Apstraktne_klase/A14_vehicle_display_info.cpp) |

### Template

| ID | Zadatak | Težina | Datoteka |
|---|---|---|---|
| T01 | Vektor (2D, skalarni produkt) | ★☆☆ | [T01_vektor_2d.cpp](03_Template/T01_vektor_2d.cpp) |
| T02 | Calculator (množenje, dijeljenje) | ★★☆ | [T02_calculator_mul_div.cpp](03_Template/T02_calculator_mul_div.cpp) |
| T03 | Calculator (+, -, *, /) | ★★☆ | [T03_calculator_full.cpp](03_Template/T03_calculator_full.cpp) |
| T04 | Stack | ★★☆ | [T04_stack.cpp](03_Template/T04_stack.cpp) |
| T05 | VectorOperations | ★★☆ | [T05_vector_operations.cpp](03_Template/T05_vector_operations.cpp) |
| T06a | MatLista | ★☆☆ | [T06a_matlista.cpp](03_Template/T06a_matlista.cpp) |
| T06b | SafeArray<T, N> | ★★☆ | [T06b_safe_array.cpp](03_Template/T06b_safe_array.cpp) |
| T07 | Matrix (unos, ispis, operator+) | ★★☆ | [T07_matrix_basic.cpp](03_Template/T07_matrix_basic.cpp) |
| T08 | Matrix<T> (at, transpose, operator<<) | ★★☆ | [T08_matrix_full.cpp](03_Template/T08_matrix_full.cpp) |
| T09 | Matrix (+, -, *) | ★★☆ | [T09_matrix_arithmetic.cpp](03_Template/T09_matrix_arithmetic.cpp) |
| T10 | Queue | ★★☆ | [T10_queue.cpp](03_Template/T10_queue.cpp) |
| T11 | BoundedQueue<T, N> (kružni red) | ★★★ | [T11_bounded_queue_circular.cpp](03_Template/T11_bounded_queue_circular.cpp) |
| T12 | Red s ograničenom veličinom | ★★★ | [T12_queue_bounded.cpp](03_Template/T12_queue_bounded.cpp) |
| T13 | point i tangens | ★☆☆ | [T13_point_tg.cpp](03_Template/T13_point_tg.cpp) |
| T14 | double_gt_k (specijalizacija za char) | ★★☆ | [T14_double_gt_k.cpp](03_Template/T14_double_gt_k.cpp) |
| T15 | maxElement (iteratori) | ★☆☆ | [T15_max_element.cpp](03_Template/T15_max_element.cpp) |
| T16 | Box | ★☆☆ | [T16_box.cpp](03_Template/T16_box.cpp) |
| T17 | Pair (usporedba) | ★☆☆ | [T17_pair_compare.cpp](03_Template/T17_pair_compare.cpp) |
| T18 | Pair (getFirst, getSecond) | ★☆☆ | [T18_pair_get.cpp](03_Template/T18_pair_get.cpp) |
| T19 | Point (udaljenost od ishodišta) | ★☆☆ | [T19_point_distance.cpp](03_Template/T19_point_distance.cpp) |
| T20 | vektor (operator<<, operator*) | ★☆☆ | [T20_vektor_skalarni.cpp](03_Template/T20_vektor_skalarni.cpp) |

### Iznimke

| ID | Zadatak | Težina | Datoteka |
|---|---|---|---|
| I01 | Unos pozitivnih brojeva uz iznimke | ★☆☆ | [I01_unos_brojeva.cpp](04_Iznimke/I01_unos_brojeva.cpp) |

### STL

| ID | Zadatak | Težina | Datoteka |
|---|---|---|---|
| S01 | remove_if, transform, copy | ★☆☆ | [S01_vector_remove_abs_copy.cpp](05_STL/S01_vector_remove_abs_copy.cpp) |
| S02 | Riječi iz datoteke (copy, remove_if, transform) | ★★☆ | [S02_datoteka_rijeci.cpp](05_STL/S02_datoteka_rijeci.cpp) |
| S03 | replace_if, count_if, for_each | ★☆☆ | [S03_replace_count_foreach.cpp](05_STL/S03_replace_count_foreach.cpp) |
| S04 | Riječi iz datoteke u novu datoteku | ★★☆ | [S04_datoteka_rijeci_spremi.cpp](05_STL/S04_datoteka_rijeci_spremi.cpp) |
| S05 | fill, count_if, sort, replace_if | ★☆☆ | [S05_fill_count_sort_replace.cpp](05_STL/S05_fill_count_sort_replace.cpp) |
| S06a | Proizvodi iz datoteke (filtriranje po cijeni) | ★★☆ | [S06a_proizvodi_filter.cpp](05_STL/S06a_proizvodi_filter.cpp) |
| S06b | Imena studenata (replace, find_if, transform) | ★★☆ | [S06b_imena_studenata.cpp](05_STL/S06b_imena_studenata.cpp) |
| S07 | Lista brojeva (remove_if, sort, count) | ★☆☆ | [S07_lista_brojeva.cpp](05_STL/S07_lista_brojeva.cpp) |
| S08 | Zbroj neparnih, zbroj različitih, množenje | ★☆☆ | [S08_accumulate_transform.cpp](05_STL/S08_accumulate_transform.cpp) |
| S09a | Brojevi iz datoteke (istream_iterator, ostream_iterator) | ★★☆ | [S09a_brojevi_datoteka_iteratori.cpp](05_STL/S09a_brojevi_datoteka_iteratori.cpp) |
| S09b | Riječi iz datoteke (interpunkcija, duplikati, sortiranje po duljini) | ★★★ | [S09b_rijeci_datoteka_obrada.cpp](05_STL/S09b_rijeci_datoteka_obrada.cpp) |
| S10 | FillAscending (generate, funkcijski objekt) | ★☆☆ | [S10_fill_ascending_generate.cpp](05_STL/S10_fill_ascending_generate.cpp) |
| S11 | Lista sa standardnog ulaza (replace_if, transform) | ★☆☆ | [S11_lista_stdin.cpp](05_STL/S11_lista_stdin.cpp) |
| S12 | BiasedSort (sort, funkcijski objekt) | ★☆☆ | [S12_biased_sort.cpp](05_STL/S12_biased_sort.cpp) |
| S13 | Zamjena * i + | ★☆☆ | [S13_zamjena_zvjezdica_plus.cpp](05_STL/S13_zamjena_zvjezdica_plus.cpp) |
| S14 | Riječi (sortiranje po duljini, funkcijski objekti) | ★★☆ | [S14_rijeci_funkcijski_objekti.cpp](05_STL/S14_rijeci_funkcijski_objekti.cpp) |
| S15 | Zamjena brojeva manjih od m (iznimka) | ★☆☆ | [S15_zamjena_manjih_od_m.cpp](05_STL/S15_zamjena_manjih_od_m.cpp) |
| S16 | Izbacivanje prostih, kopiranje parnih | ★★☆ | [S16_prosti_parni.cpp](05_STL/S16_prosti_parni.cpp) |
| S17 | Prvi negativni (find_if, replace_if, iznimke) | ★★☆ | [S17_negativni_find_if.cpp](05_STL/S17_negativni_find_if.cpp) |
| S18 | sort, transform, accumulate | ★☆☆ | [S18_sort_transform_accumulate.cpp](05_STL/S18_sort_transform_accumulate.cpp) |
| S19 | Uklanjanje negativnih (remove_if) | ★☆☆ | [S19_remove_if_negativni.cpp](05_STL/S19_remove_if_negativni.cpp) |
| S20 | transform_to_abs | ★☆☆ | [S20_transform_to_abs.cpp](05_STL/S20_transform_to_abs.cpp) |
| S21 | Okretanje znakova svake riječi | ★☆☆ | [S21_okretanje_rijeci.cpp](05_STL/S21_okretanje_rijeci.cpp) |
| S22 | Zadaci s <algorithm> (a–e) | ★★☆ | [S22_algorithm_zadaci.cpp](05_STL/S22_algorithm_zadaci.cpp) |

### Datoteke

| ID | Zadatak | Težina | Datoteka |
|---|---|---|---|
| D01 | dat.txt: učitavanje, umetanje u sredinu, spremanje | ★★☆ | [D01_dat_txt_umetanje.cpp](06_Datoteke/D01_dat_txt_umetanje.cpp) |
| D02 | names.txt: Person, sortiranje po prezimenu | ★★☆ | [D02_names_person_sort.cpp](06_Datoteke/D02_names_person_sort.cpp) |
| D03 | Book (operator<<, čitanje iz datoteke) | ★★☆ | [D03_book_operator.cpp](06_Datoteke/D03_book_operator.cpp) |
| D04 | Complex (operatori, čitanje iz datoteke) | ★★☆ | [D04_complex_datoteka.cpp](06_Datoteke/D04_complex_datoteka.cpp) |
| D05 | dat.txt: umetanje riječi koju unosi korisnik | ★★☆ | [D05_dat_txt_unos_korisnika.cpp](06_Datoteke/D05_dat_txt_unos_korisnika.cpp) |
| D06 | Brojevi iz datoteke (validacija, find_if) | ★★☆ | [D06_brojevi_find_if.cpp](06_Datoteke/D06_brojevi_find_if.cpp) |
| D07 | Brojanje riječi u tekstu (posebna riječ) | ★★☆ | [D07_brojanje_rijeci.cpp](06_Datoteke/D07_brojanje_rijeci.cpp) |

### Ostale teme

| ID | Zadatak | Težina | Datoteka |
|---|---|---|---|
| O01 | Document (unique_ptr) | ★☆☆ | [O01_unique_ptr_document.cpp](07_Ostale_teme/O01_unique_ptr_document.cpp) |
| O02 | Cijene proizvoda (copy_if, max_element) | ★★☆ | [O02_cijene_copy_if.cpp](07_Ostale_teme/O02_cijene_copy_if.cpp) |
