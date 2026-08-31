# Analiza ispitnih rokova — Strukture podataka i algoritmi (SRC113)

Analiza pet ispitnih rokova s potpunim rješenjima, postupcima korak-po-korak i C kodom:

| Datoteka | Rok | Datum |
|---|---|---|
| [ispit-2025-09-09-4rok-jesen.md](ispit-2025-09-09-4rok-jesen.md) | 4. rok (jesen), ak. 2024./25. | 9.9.2025. |
| [ispit-2025-08-26-3rok-jesen.md](ispit-2025-08-26-3rok-jesen.md) | 3. rok (jesen), ak. 2024./25. | 26.8.2025. |
| [ispit-2024-09-11-4rok.md](ispit-2024-09-11-4rok.md) | 4. rok, ak. 2023./24. | 11.9.2024. |
| [ispit-2024-08-28-3rok.md](ispit-2024-08-28-3rok.md) | 3. rok, ak. 2023./24. | 28.8.2024. |
| [ispit-2023-09-28-dekanski.md](ispit-2023-09-28-dekanski.md) | Dekanski rok, ak. 2022./23. | 28.9.2023. |

C kod svih programskih zadataka (kompajliran i testiran s `gcc -std=c99 -Wall -Wextra`) je u [kod/](kod/), slike grafova u [slike/](slike/).

## Struktura ispita — uvijek ista!

Svaki od pet rokova ima **identičnu strukturu od 6 zadataka**. Za prolaz treba **po 25 bodova iz prva tri (zad 1–3) i iz zadnja tri (zad 4–6)** — dakle ne smije se u potpunosti preskočiti nijedna polovica ispita.

| # | Tip zadatka | Bodovi | Što se traži |
|---|---|---|---|
| 1 | Vremenska složenost O() | 10 | Analiza 2–3 varijante istog algoritma, složenost po koracima |
| 2 | Vezana lista — provjera svojstva | 15 | C funkcija koja nešto provjerava i vraća 1/0 |
| 3 | Vezana lista — izmjena liste | 25 | C funkcija koja mijenja listu (brisanje/umetanje čvorova) |
| 4 | Heapsort | 10 | Prikaz algoritma korak po korak na nizu od 9 brojeva |
| 5 | AVL stablo | 20 | Umetanje 8–9 brojeva s rotacijama + brisanje korijena (obje varijante) |
| 6 | Pretrage grafa | 5+15 | BFS ili DFS (5 b) + A* ili Dijkstra (15 b) na mreži 7×5 |

## Usporedba zadataka po rokovima

| Zadatak | 9.9.2025 | 26.8.2025 | 11.9.2024 | 28.8.2024 | 28.9.2023 (dekanski) |
|---|---|---|---|---|---|
| 1 — složenost | presjek 2 skupa + traženje 0 | podskup u 3 skupa | čitanje iz datoteke + duplikati (2 varijante) | broj koji se ponavlja >3× | najčešći broj, raspon [1,K] |
| 2 — lista (provjera) | prva lista sadrži sve iz druge | Fibonaccijevo svojstvo (zbroj prethodna dva) | svi elementi različiti | spajanje dviju lista | svi elementi jedinstveni |
| 3 — lista (izmjena) | obriši sve s vrijednošću x | umetni 0 ispred svakog x | umetni iza najvećeg | zadrži samo prvi i zadnji | **obriši srednji element** |
| 4 — heapsort | {5,4,6,3,9,8,2,1,4} | {4,3,5,2,8,7,9,1,8} | {2,3,1,5,6,8,7,4,9} | {2,3,1,5,4,8,7,6,9} | {3,5,2,7,4,1,6,2,8} |
| 5 — AVL | 60,75,40,25,45,35,80,65 | 65,80,35,45,15,40,75,60 | 20,30,40,10,25,70,60,50 | 10,50,60,70,40,80,20,90,30 | 55,30,80,90,75,60,40,45 |
| 6 — graf | BFS + A* (graf 1) | BFS + A* (graf 2) | DFS + **Dijkstra** (graf 2) | DFS + A* (graf 3) | DFS + A* (graf 3 — identičan zadatak kao 28.8.2024!) |

Zanimljivosti koje vrijedi iskoristiti pri učenju:

- **Grafovi se ponavljaju.** Postoje samo 3 različita grafa u 5 rokova; dekanski rok 2023. i 3. rok 2024. imaju *identičan* zadatak 6 (isti graf, iste pretrage). Rokovi 26.8.2025. i 11.9.2024. dijele isti graf, samo s različitim algoritmima.
- **Zadaci 2 se ponavljaju gotovo doslovno**: "svi elementi različiti" (11.9.2024.) i "nijedan broj se ne ponavlja" (dekanski) su isti zadatak.
- **Heapsort i AVL su uvijek isti postupak, samo drugi brojevi** — tko jednom savlada mehaniku, ima sigurnih 30 bodova iz druge polovice.
- Dijkstra se pojavila samo jednom (11.9.2024.); u njenom tekstu je copy-paste greška ("kao heuristiku uzeti Manhattan udaljenost" — Dijkstra nema heuristiku).

## Je li dekanski rok (28.9.2023.) teži od ostalih?

**Ukratko: nije — uz jednu iznimku.** Po tipovima zadataka potpuno prati ostale rokove, a zadatak 6 mu je doslovno recikliran na 3. roku 2024.:

- Zadatak 1 je čak *ilustrativniji* nego inače (tri pristupa: O(N²) brute-force, O(N log N) sortiranje, O(N·K) brojanje po rasponu) — jedina novost je da se složenost izražava i kroz raspon vrijednosti K.
- Zadatak 2 (jedinstvenost elemenata) je među najlakšim zadacima tipa 2 u svih pet rokova.
- **Zadatak 3 je najteži "zadatak 3" u ovih pet rokova**: brisanje *srednjeg* elementa liste (uz garantiran neparan broj elemenata). Traži ili tehniku *sporog i brzog pokazivača* (spori ide 1 korak, brzi 2 — kad brzi dođe do kraja, spori je na sredini), ili dva prolaza (prebroji pa hodaj n/2−1 koraka). Kod oba pristupa treba paziti na poseban slučaj liste od jednog elementa (briše se glava!). Ostali rokovi u zadatku 3 traže jednostavnije obrasce (brisanje po vrijednosti, umetanje ispred/iza).
- Heapsort, AVL i graf-zadaci su potpuno standardni.

## Što uvježbati (poredano po isplativosti)

1. **Mehanika heapsorta i AVL rotacija** (30 sigurnih bodova) — postupci su deterministički, bez ikakvih varijacija među rokovima.
2. **Šablona za vezane liste u C-u** — svih 10 zadataka tipa 2/3 rješava se istim alatima: pokazivač `prije`/`trenutni`, poseban tretman glave liste, `malloc`/`free`, vraćanje (potencijalno novog) pokazivača na glavu.
3. **A\*/BFS/DFS tablice** — naučiti uredno voditi otvorenu/zatvorenu listu odnosno red/stog; pola bodova nosi uredna evidencija koraka.
4. **Analiza složenosti po koracima** — uvijek: složenost svakog koraka posebno, pa dominantni član.
