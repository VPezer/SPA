#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
void z1();
int mystrlen(char*);
void z2();
char* mystrcpy(char*, char*);
void z3();
int mystrcmp(char*, char*);
void z4();
char* mystrcat(char*, char*);
char* mystrstr(char*, char*)
char* reverse(char*, char*);

int main() {
	//z1();
	//z2();
	//z3();
	//z4();
	//z5();
	z6();
	return 0;
}
void z1() {
	char s[] = "Ana voli Milovana!";
	printf("Duljina stringa je: %d\n", mystrlen(s));
}

int mystrlen(char* str) {
	int i = 0;
	while (str[i] != '\0') {
		i++;
	}
	return i;
}

void z2() {
	char original[] = "Ovo je string koji ce se kopirati!";
	char kopija[100];
	mystrcpy(kopija, original);
	printf("Kopirani string: %s", kopija);

}

char* mystrcpy(char* dst, char* src) {
	int lenS = mystrlen(src);
	int i;
	for (i = 0; i < lenS; i++) {
		dst[i] = src[i];
	}
	dst[i] = '\0';
	return dst;
}

void z3() {
	char str1[] = "Ana";
	char str2[] = "Milovana";
	printf("Funkcija mystrcmp vraca: %d\n", mystrcmp(str1, str2));

}

int mystrcmp(char* s1, char* s2) {
	int i = 0;
	while (s1[i] != '\0'&&s2[i] != '\0') {
		if (s1[i] < s2[i]) {
			return -1;
		}
		else if (s1[i] > s2[i]) {
			return 1;
		}
		i++;
	}
	if (s1[i] == '\0'&&s2[i] != '\0') {
		return -1;
	} else if (s1[i] != '\0'&&s2[i] == '\0') {
		return 1;
	}
	return 0; //jednaki
}

void z4() {
	char dest[50] = "Ana voli ";
	char src[] = "Milovana";
	mystrcat(dest, src);
	printf("Ukupno: %s", dest);
}


char* mystrcat(char* dst, char* src) {
	//fja dodaje drugi string na kraj prvog
	int i = 0;
	int j = 0;
	while (dst[i] != '\0') i++;
	while (src[j] != '\0') dst[i++] = src[j++];
	dst[i] = '\0';
	return dst;

}

void z5() {
	char kraci1[]="ba";
    char duzi1[]="abcabbaan";
    char duzi2[]="xxxabaaaaabaa";
    char kraci2[]="aaab";
    printf("novi string: %s\n", mystrstr(kraci1, duzi1));
    printf("novi string: %s\n", mystrstr(kraci2, duzi2));
    //vraca string od tog mjesta do kraja
}

char* mystrstr(char* sub, char* str) {
	int sub_len = mystrlen(sub);
	int str_len = mystrlen(str);
	for (int i = 0; i < str_len - sub_len; i++) {
		int j;
		for (j = 0; j < sub_len; j++) {
			if (str[i + j] != sub[j]) break;	
		}
		if (j == sub_len) return str + i;
		//ako je j dosao do kraja podstringa vratiti pointer na pocetak tog podstringa
	
	}
	return 0;
}

void z6(){
	char str1[]="Ivana";
    char str2[mystrlen(str1)+1];
    printf("%s\n", reverse(str1, str2));
}

char* reverse(char* stari, char* novi){
//destination mora biti obrnuti source
    int i = mystrlen(stari); //krece od kraja prvog stringa
    int j;
    for (j = 0; j < i; j++){ //za j = 0 prepisi i-1, j=1 i-2
        novi[j]=stari[i-j-1];
    }
    novi[++j]='\0'; //treba prefiksni jer je pozicija zadnjeg slova strlen-1
    return novi;
}
