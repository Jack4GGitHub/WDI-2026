#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int sekretnaLiczba;
    int propozycjaGracza;
    int liczbaProb;
    int wynikWczytania;

    srand((unsigned)time(NULL));
    sekretnaLiczba = rand() % 100 + 1;
    liczbaProb = 0;

    while (1) {
        printf("Podaj liczbe (od 1 do 100): ");
        wynikWczytania = scanf("%d", &propozycjaGracza);

        if (wynikWczytania != 1) {
            printf("To nie jest poprawna liczba.\n");
            while (getchar() != '\n');
            continue;
        }

        if (propozycjaGracza < 1 || propozycjaGracza > 100) {
            printf("liczba poza zakresem\n");
            continue;
        }

        liczbaProb++;

        if (propozycjaGracza < sekretnaLiczba) {
            printf("wieksza\n");
        } else if (propozycjaGracza > sekretnaLiczba) {
            printf("mniejsza\n");
        } else {
            printf("trafiono; liczba prob: %d\n", liczbaProb);
            break;
        }
    }

    return 0;
}
