#include <stdio.h>

int main() {
    int masaPrzedmiotu;
    int odwazniki[4];
    int pozycja[4];
    int i;
    int reszta;
    int czyPierwszy;
    int liczbaUzytych;

    odwazniki[0] = 1;
    odwazniki[1] = 3;
    odwazniki[2] = 9;
    odwazniki[3] = 27;

    printf("Podaj mase przedmiotu (od 1 do 40): ");
    if (scanf("%d", &masaPrzedmiotu) != 1 || masaPrzedmiotu < 1 || masaPrzedmiotu > 40) {
        printf("Niepoprawna masa przedmiotu.\n");
        return 1;
    }

    reszta = masaPrzedmiotu;
    liczbaUzytych = 0;

    for (i = 0; i < 4; i++) {
        if (reszta % 3 == 0) {
            pozycja[i] = 0;
            reszta = reszta / 3;
        } else if (reszta % 3 == 1) {
            pozycja[i] = 1;
            reszta = (reszta - 1) / 3;
            liczbaUzytych++;
        } else {
            pozycja[i] = -1;
            reszta = (reszta + 1) / 3;
            liczbaUzytych++;
        }
    }

    printf("Lewa: ");
    czyPierwszy = 1;
    for (i = 0; i < 4; i++) {
        if (pozycja[i] == -1) {
            if (!czyPierwszy) {
                printf(", ");
            }
            printf("%d", odwazniki[i]);
            czyPierwszy = 0;
        }
    }
    if (czyPierwszy) {
        printf("brak");
    }
    printf("\n");

    printf("Prawa: ");
    czyPierwszy = 1;
    for (i = 0; i < 4; i++) {
        if (pozycja[i] == 1) {
            if (!czyPierwszy) {
                printf(", ");
            }
            printf("%d", odwazniki[i]);
            czyPierwszy = 0;
        }
    }
    if (czyPierwszy) {
        printf("brak");
    }
    printf("\n");

    printf("Liczba odwaznikow: %d\n", liczbaUzytych);

    return 0;
}
