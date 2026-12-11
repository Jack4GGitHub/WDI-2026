#include <stdio.h>

int main(void) {
    int liczbaOsob;
    int cel;
    int czyObecna[31];
    int kolejnoscOdpadania[30];
    int krok;
    int indeks;
    int pozostalo;
    int licznikKroku;
    int indeksOdpadajacych;
    int i;
    int znaleziono;

    printf("Podaj liczbe osób, od 2 do 30; oraz numer osoby, która ma pozostać, od 1 do n. \n");
    
    if (scanf("%d %d", &liczbaOsob, &cel) != 2) {
        return 1;
    }

    if (liczbaOsob < 2 || liczbaOsob > 30 || cel < 1 || cel > liczbaOsob) {
        printf("Niepoprawne dane.\n");
        return 1;
    }

    znaleziono = 0;

    for (krok = 1; krok <= liczbaOsob; krok++) {
        for (i = 1; i <= liczbaOsob; i++) {
            czyObecna[i] = 1;
        }

        indeks = 1;
        pozostalo = liczbaOsob;
        indeksOdpadajacych = 0;

        while (pozostalo > 1) {
            licznikKroku = 0;

            while (1) {
                if (czyObecna[indeks] == 1) {
                    licznikKroku++;
                    if (licznikKroku == krok) {
                        break;
                    }
                }
                indeks++;
                if (indeks > liczbaOsob) {
                    indeks = 1;
                }
            }

            czyObecna[indeks] = 0;
            kolejnoscOdpadania[indeksOdpadajacych] = indeks;
            indeksOdpadajacych++;
            pozostalo--;

            while (czyObecna[indeks] == 0) {
                indeks++;
                if (indeks > liczbaOsob) {
                    indeks = 1;
                }
            }
        }

        if (indeks == cel) {
            printf("Krok: %d\n", krok);
            printf("Odpadaja:");
            for (i = 0; i < liczbaOsob - 1; i++) {
                printf(" %d", kolejnoscOdpadania[i]);
            }
            printf("\n");
            printf("Pozostaje: %d\n", indeks);
            znaleziono = 1;
            break;
        }
    }

    if (!znaleziono) {
        printf("brak\n");
    }

    return 0;
}
