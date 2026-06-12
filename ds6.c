#include <stdio.h>
#include <stdlib.h>

#define N 7

typedef struct _clan
{
	void* ptr;
	int prioritet;
}clan;

typedef struct _gomila
{
	clan* niz;
	int zadnji;
}gomila;

typedef gomila* heap;

heap stvaranje()
{
	heap gom = (heap)malloc(sizeof(gomila));
	if (!gom)
		return NULL;
	gom->niz = (clan*)malloc(sizeof(clan) * (N));
	if (!gom->niz)
	{
		free(gom);
		return NULL;
	}
	gom->zadnji = 0;
	return gom;
}

void popravi_prema_vrhu(heap h, int trenutni)
{
	trenutni++;
	if (trenutni == 1)
		return;
	int tmp = trenutni / 2;
	if (h->niz[trenutni - 1].prioritet > h->niz[tmp - 1].prioritet)
	{
		clan tmp2 = h->niz[trenutni - 1];
		h->niz[trenutni - 1] = h->niz[tmp - 1];
		h->niz[tmp - 1] = tmp2;
		popravi_prema_vrhu(h, tmp - 1);
	}
}

void popravi_prema_vrhu_iterativno(heap h, int trenutni)
{
	trenutni++;
	while (trenutni)
	{
		int tmp = trenutni / 2;
		if (h->niz[trenutni - 1].prioritet > h->niz[tmp - 1].prioritet)
		{
			clan tmp2 = h->niz[trenutni - 1];
			h->niz[trenutni - 1] = h->niz[tmp - 1];
			h->niz[tmp - 1] = tmp2;
			trenutni = tmp;
		}
		else
			break;
	}
}

heap add_c(heap heap, int n)
{
	if (heap->zadnji == N)
	{
		printf("Gomila je puna!\n");
		return heap;
	}
	clan child;
	child.prioritet = n;
	heap->niz[heap->zadnji] = child;
	heap->zadnji++;
	popravi_prema_vrhu(heap, heap->zadnji - 1);
	return heap;
}

void ispis(heap heap)
{
	int donja = 1;
	int gornja = 2;
	while (donja <= heap->zadnji)
	{
		for (int i = donja - 1; i < gornja - 1 && i <= heap->zadnji - 1; i++)
		{
			printf("%d\t", heap->niz[i].prioritet);
		}
		donja = gornja;
		gornja *= 2;
		printf("\n");
	}
}

void popravi_prema_dnu(heap h, int trenutni)
{
	if (trenutni == h->zadnji - 1)
		return;
	int c1 = trenutni * 2 + 1;
	int c2 = trenutni * 2 + 2;
	int max = trenutni;
	if (c2 < h->zadnji)
	{
		if (h->niz[c1].prioritet<h->niz[c2].prioritet && h->niz[c2].prioritet > h->niz[max].prioritet)
			max = c2;
		else if (h->niz[c1].prioritet > h->niz[c2].prioritet && h->niz[c1].prioritet > h->niz[max].prioritet)
			max = c1;
	}
	else if (c1 < h->zadnji)
		if (h->niz[c1].prioritet > h->niz[max].prioritet)
			max = c1;

	if (h->niz[trenutni].prioritet != h->niz[max].prioritet)
	{
		int temp = h->niz[trenutni].prioritet;
		h->niz[trenutni].prioritet = h->niz[max].prioritet;
		h->niz[max].prioritet = temp;
		popravi_prema_dnu(h, max);
	}
}

void popravi_prema_dnu_iterativno(heap h, int trenutni)
{
	while (trenutni < h->zadnji - 1)
	{
		int c1 = trenutni * 2 + 1;
		int c2 = trenutni * 2 + 2;
		int max = trenutni;
		if (c2 < h->zadnji)
		{
			if (h->niz[c1].prioritet<h->niz[c2].prioritet && h->niz[c2].prioritet > h->niz[max].prioritet)
				max = c2;
			else if (h->niz[c1].prioritet > h->niz[c2].prioritet && h->niz[c1].prioritet > h->niz[max].prioritet)
				max = c1;
		}
		else if (c1 < h->zadnji)
			if (h->niz[c1].prioritet > h->niz[max].prioritet)
				max = c1;

		if (h->niz[trenutni].prioritet != h->niz[max].prioritet)
		{
			int temp = h->niz[trenutni].prioritet;
			h->niz[trenutni].prioritet = h->niz[max].prioritet;
			h->niz[max].prioritet = temp;
		}
		else
			return;
		trenutni = max;
	}
}

heap makni_s_vrha(heap heap)
{
	if (heap->zadnji == 0)
		return heap;
	heap->zadnji--;
	heap->niz[0] = heap->niz[heap->zadnji];
	popravi_prema_dnu_iterativno(heap, 0);
	return heap;
}

void brisanje(heap heap)
{
	free(heap->niz);
	free(heap);
}



int main()
{
	heap heap = stvaranje();
	heap = add_c(heap, 5);
	heap = add_c(heap, 3);
	heap = add_c(heap, 7);
	heap = add_c(heap, 8);
	heap = add_c(heap, 10);
	heap = add_c(heap, 2);
	heap = add_c(heap, 1);
	ispis(heap);
	heap = makni_s_vrha(heap);
	ispis(heap);
	brisanje(heap);
	return 0;
}