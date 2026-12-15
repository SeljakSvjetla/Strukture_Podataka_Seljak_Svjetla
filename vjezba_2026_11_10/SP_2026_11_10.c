#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikal {
	char ime[50];
	int kolicina;
	double cijena;
	struct Artikal* next;
} Artikal;
typedef struct Racun {
	char datum[50];
	Artikal* prviArtikal;
	struct Racun* next;
} Racun;
typedef struct Finalno {
	int finalnaKolicina;
	double finalnaCijena;
}Finalno;


int lokacijeRacuna(const char*, Racun**);
Racun* racuni(const char*);
int artikli(FILE*, Racun*);
int sortiraniArtikli(Racun*, Artikal*);
int sortiraniRacuni(Racun**, Racun*);
int rasponDatuma(const char*,const char*, const char*);
int artikli_Kolicina(Racun*,const char*);
double cijena_Iznos(Racun*, const char*);
Finalno finalniRezultat(Racun*, const char*, const char*, const char* );

int main() {
	Racun* head = NULL;
	lokacijeRacuna("./racuni.txt",&head);

	char imeArtikla[50];
	char pocetniDatum[50];
	char zavrsniDatum[50];
	printf("Naziv artikla:"); scanf("%s",imeArtikla);
	printf("\nPocetni datum (YYYY-MM-DD):"); scanf("%s", pocetniDatum);
	printf("Krajnji datum (YYYY-MM-DD):"); scanf("%s", zavrsniDatum);
	Finalno result;
	result = finalniRezultat(head,imeArtikla,pocetniDatum,zavrsniDatum);
	
	printf("\nUkupno kupljeno artikla: %d \n", result.finalnaKolicina);
	printf("Ukupno potroseno novca: %.2lf eura \n\n",result.finalnaCijena);

	head = NULL;
	getchar();
	return 0;
}

int lokacijeRacuna(const char* dat,Racun**head) {
	char buffer[50];
	FILE* file = fopen(dat,"r");
	if (!file) return -1;
	while (fgets(buffer,50,file)!=NULL) {
		buffer[strcspn(buffer, "\n")] = 0;

		Racun* noviRacun = racuni(buffer);
		if (noviRacun!=NULL) sortiraniRacuni(head,noviRacun);
	}
	fclose(file);
	return 0;
}

Racun* racuni(const char* dat) {
	FILE* file = fopen(dat, "r");
	if (!file) return NULL;
	Racun* racunn = (Racun*)malloc(sizeof(Racun));
	if (!racunn) {
		fclose(file);
		return NULL;
	}
	fgets(racunn->datum, 50, file);
	racunn->datum[strcspn(racunn->datum, "\n")] = 0;
	racunn->prviArtikal = NULL;
	racunn->next = NULL;

	if (artikli(file, racunn) != 0) {
		fclose(file);
		return 0;
	}

	fclose(file);
	return racunn;
}

int artikli(FILE* file, Racun* racunn) {
	char buffer[50];
	while (fgets(buffer, 50, file) != NULL) {
		Artikal* noviArtikal = (Artikal*)malloc(sizeof(Artikal));
		if (!noviArtikal)
			return -1;
		sscanf(buffer, "%[^,],%d,%lf", noviArtikal->ime, &noviArtikal->kolicina, &noviArtikal->cijena);
		sortiraniArtikli(racunn,noviArtikal);
		
	}
	return 0;
}

int sortiraniArtikli(Racun* racunn, Artikal* noviArtikal) {
	Artikal* current = racunn->prviArtikal;
	if (current==NULL || strcmp(noviArtikal->ime,current->ime) <0) {
		noviArtikal->next = current;
		racunn->prviArtikal = noviArtikal;
		return 0;
	}
	while (current->next!=NULL && strcmp(noviArtikal->ime, current->next->ime)>0) current = current->next;
	noviArtikal->next = current->next;
	current->next = noviArtikal;
	return 0;
}

int sortiraniRacuni(Racun** head, Racun* noviRacun) {
	Racun* current = *head;
	if (current == NULL || strcmp(noviRacun->datum, current->datum) < 0) {
		noviRacun->next = current;
		*head=noviRacun;
		return 0;
	}
	while (current->next!=NULL && strcmp(noviRacun->datum, current->next->datum)>0) current = current->next;
	noviRacun->next = current->next;
	current->next = noviRacun;
	return 0;
}

int rasponDatuma(const char* datum, const char* pocetniDatum, const char* zavrsniDatum) {
	return strcmp(datum,pocetniDatum)>=0 && strcmp(datum, zavrsniDatum) <= 0;
}

int artikli_Kolicina(Racun* racunn, const char* imeArtikla) {
	int kolicina = 0;
	Artikal* current = racunn->prviArtikal;
	while (current!=NULL) {
		if (strcmp(current->ime, imeArtikla) == 0) kolicina +=current->kolicina;
		current =current->next ;
	}
	return kolicina;
}

double cijena_Iznos(Racun* racunn, const char* imeArtikla) {
	double novac = 0;
	Artikal* current = racunn->prviArtikal;
	while (current != NULL) {
		if (strcmp(current->ime, imeArtikla) == 0) {
			novac += current->kolicina * current->cijena;
		}
		current = current->next;
	}
	return novac;
}

Finalno finalniRezultat(Racun* head, const char* imeArtikla, const char* pocetniDatum, const char* zavrsniDatum) {
	Finalno result;
	result.finalnaCijena = 0.0;
	result.finalnaKolicina = 0;
	Racun* current = head;
	while (current != NULL) {
		if (rasponDatuma(current->datum, pocetniDatum,zavrsniDatum)) {
			result.finalnaCijena += cijena_Iznos(current,imeArtikla);
			result.finalnaKolicina += artikli_Kolicina(current, imeArtikla);
		}
		current = current->next;
	}

	return result;
}