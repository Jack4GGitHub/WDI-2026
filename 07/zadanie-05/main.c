#include <stdio.h>

int liczby[13];
int wybranaGrupa[7];
int liczbaElementow;
int celLiczebnosci;
int celSumy;
int znaleziono;

void szukajPodzialu(int startIndeks, int ileWybrano, int biezacaSuma) {
    int i;

    if (znaleziono) {
        return;
    }

    if (ileWybrano == celLiczebnosci) {
        if (biezacaSuma == celSumy) {
            znaleziono = 1;
            for (i = 0; i < celLiczebnosci; i++) {
                if (i > 0) {
                    printf(" ");
                }
                printf("%d", wybranaGrupa[i]);
            }
            printf("\n");
        }
        return;
    }

    for (i = startIndeks; i <= liczbaElementow; i++) {
        if (liczbaElementow - i + 1 < celLiczebnosci - ileWybrano) {
            break;
        }
        wybranaGrupa[ileWybrano] = i;
        szukajPodzialu(i + 1, ileWybrano + 1, biezacaSuma + liczby[i]);
        if (znaleziono) {
            return;
        }
    }
}

int main(void) {
    int i;
    int sumaCalkowita;

    printf("Podaj parzystą liczbę n od 2 do 12: \n");
    if (scanf("%d", &liczbaElementow) != 1) {
        return 1;
    }

    if (liczbaElementow < 2 || liczbaElementow > 12 || liczbaElementow % 2 != 0) {
        printf("Niepoprawna liczba elementow.\n");
        return 1;
    }

    printf("Podaj liczby od ; \n");
    
    sumaCalkowita = 0;
    for (i = 1; i <= liczbaElementow; i++) {
        if (scanf("%d", &liczby[i]) != 1) {
            return 1;
        }
        sumaCalkowita += liczby[i];
    }

    if (sumaCalkowita % 2 != 0) {
        printf("brak\n");
        return 0;
    }

    celLiczebnosci = liczbaElementow / 2;
    celSumy = sumaCalkowita / 2;
    znaleziono = 0;

    wybranaGrupa[0] = 1;
    szukajPodzialu(2, 1, liczby[1]);

    if (!znaleziono) {
        printf("brak\n");
    }

    return 0;
}
