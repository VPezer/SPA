
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	float x;
	float y;
} Tocka;

typedef struct {
	Tocka *vrh;
	int n;
} Poligon;


void z1();
int* podniz(int *, int, int);
void ispisniza(int, int*);
void z2();
int* filtriraj(int *, int, int, int *);
void z3();
int** podijeli(int *, int);
void z4();
void ispisTocke(Tocka);
void ispisPoligona(Poligon);
Poligon* novi_poligon(float*, float*, int);
Tocka** pozitivni(Poligon*, int*);



int main() {
	//z1();
	//z2();
	//z3();
	z4();
	return 0;
}

void z1() {
	int niz[] = { 0,1,2,3,4,5 };
	int start = 2;
	int stop = 4;

	int* rezultat = podniz(niz, start, stop);
	ispisniza(stop - start + 1, rezultat);
}

int* podniz(int *niz, int start, int stop) {
	if (start < 0 || stop < start) return NULL;
	int d = stop - start + 1;
	int *novi = (int*)malloc(d * sizeof(int));
	/*for (int i = 0; i < d; i++) {
		novi[i] = niz[start + i];
	}*/
	novi = niz + start;
	return novi;
}

void ispisniza(int d, int* niz) {
	for (int i = 0; i < d; i++) printf("%d ", niz[i]);
	printf("\n");
}

void z2() {
	int niz[] = { 1,2,3,4,5,6,7,8,9,10 };
	int d = sizeof(niz) / (sizeof(niz[0]));
	int br = 7;
	int dNew;
	int* noviNiz = filtriraj(niz, d, br, &dNew);
	ispisniza(dNew, noviNiz);
	free(noviNiz);
}


int* filtriraj(int *niz, int n, int th, int *nth) {
	int* noviniz = (int *)malloc(n * sizeof(int));
	*nth = 0;	//nova duljina niza
	for (int i = 0; i < n; i++) {
		if (niz[i] < th) {
			noviniz[*nth] = niz[i];
			(*nth)++;
		}
	}
	noviniz = (int*)realloc(noviniz, (*nth) * sizeof(int));
	return noviniz;
}

void z3() {
	int niz[] = { 1,2,3,4,5,6,7,8,9,10,11 };
	int d = sizeof(niz) / sizeof(niz[0]);
	int **nizDP = podijeli(niz, d);
	if (nizDP != NULL) {
		ispisniza(d / 2, nizDP[0]);
		ispisniza(d / 2 + (d % 2), nizDP[1]);

		free(nizDP[0]);
		free(nizDP[1]);
		free(nizDP);
	}
	else {
		printf("Nije dobro!\n");
	}
	printf("gotov treci!\n");
}

int** podijeli(int *niz, int n) {
	//br elemenata niza mora biti paran da bi podijelilo na dva jednaka niza
	int **rezultat; //niz nizova, ima 2 elementa jer vraca 2 niza
	rezultat = (int**)malloc(2 * sizeof(int*));
	if (rezultat == NULL) {
		printf("Greška pri alokaciji memorije za glavni niz!\n");
		return NULL;
	}


	rezultat[0] = (int*)malloc((n / 2) * sizeof(int));
	rezultat[1] = (int*)malloc(((n / 2) + (n % 2)) * sizeof(int));

	if (rezultat[0] == NULL || rezultat[1] == NULL) {
		printf("Greška pri alokaciji podnizova!\n");
		free(rezultat[0]);
		free(rezultat[1]);
		free(rezultat);
		return NULL;
	}

	/*for (int i = 0; i < n; i++) {
		rezultat[0][i] = niz[i];
		rezultat[1][i] = niz[i + n / 2];
	}*/

	for (int i = 0; i < n; i++) {
		if (i < n / 2) rezultat[0][i] = niz[i];
		else rezultat[1][i - n / 2] = niz[i];
	}

	return rezultat;
}

void z4() {
	float niz1[] = { 1,2,-3,4,-5,6 };
	float niz2[] = { -6,5,-4,3,2,1 };

	Poligon* pol = novi_poligon(niz1, niz2, 6);
	ispisPoligona(*pol); //dereferenciranje pokazivaca pol
	Tocka **npok;
	int brojpoz; //ovdje se cuva koliko je pozitivnih tocaka i adresa ovoga se proslijedjuje funkciji
	npok = pozitivni(pol, &brojpoz);

	printf("Pozitivni vrhovi su:\n");
	for (int i = 0; i < brojpoz; i++) {
		ispisTocke(*npok[i]); //operator dereferenciranja jer je clan niza pointer na Tocku jer printaTocke fja prima Tocku a ne pokazivac na Tocku
		printf("\n");
	}
	printf("\n");

	printf("Hello World\n");

}

void ispisTocke(Tocka T) {
	printf("(%f, %f)", T.x, T.y);
}

void ispisPoligona(Poligon P) {
	printf("Poligon je %d-kut\n", P.n);
	for (int i = 0; i < P.n; i++) {
		printf("Vrh%d: ", i + 1);
		ispisTocke(P.vrh[i]);
		printf("\n");
	}
	printf("\n");
}

Poligon* novi_poligon(float *niz_x, float *niz_y, int duz) {
	Poligon *mnogokut = NULL;
	mnogokut = (Poligon*)malloc(sizeof(Poligon));
	mnogokut->vrh = (Tocka*)malloc(duz * sizeof(Tocka));
	for (int i = 0; i < duz; i++) {
		mnogokut->vrh[i].x = niz_x[i];
		mnogokut->vrh[i].y = niz_y[i];
	}
	mnogokut->n = duz;
	return mnogokut;
}

Tocka** pozitivni(Poligon* mnogokut, int *np) {
    *np = 0;
    Tocka** nizpok = (Tocka**)malloc(mnogokut->n * sizeof(Tocka*));

    for (int i = 0; i < mnogokut->n; i++) {
        if (mnogokut->vrh[i].x > 0 && mnogokut->vrh[i].y > 0) {
            nizpok[*np] = &mnogokut->vrh[i];  //ovdje bila viška malloc
            (*np)++;
        }
    }

    nizpok = (Tocka**)realloc(nizpok, sizeof(Tocka*) * (*np));  //broj pozitivnih tocaka
    return nizpok;
}