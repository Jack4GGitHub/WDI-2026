#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int wylosowanaLiczba;
    char sekretnyKod[5];
    char probaGracza[5];
    int uzyteWKodzie[4];
    int uzyteWProbie[4];
    int liczbaProb;
    int trafioneNaMiejscu;
    int trafioneInneMiejsce;
    int i;
    int j;

    srand((unsigned)time(NULL));
    wylosowanaLiczba = rand() % 10000;

    sekretnyKod[0] = (char)('0' + (wylosowanaLiczba / 1000) % 10);
    sekretnyKod[1] = (char)('0' + (wylosowanaLiczba / 100) % 10);
    sekretnyKod[2] = (char)('0' + (wylosowanaLiczba / 10) % 10);
    sekretnyKod[3] = (char)('0' + wylosowanaLiczba % 10);
    sekretnyKod[4] = '\0';

    liczbaProb = 0;

    while (1) {
        printf("Podaj czterocyfrowy kod: ");
        scanf("%4s", probaGracza);
        liczbaProb++;

        trafioneNaMiejscu = 0;
        trafioneInneMiejsce = 0;

        for (i = 0; i < 4; i++) {
            uzyteWKodzie[i] = 0;
            uzyteWProbie[i] = 0;
        }

        for (i = 0; i < 4; i++) {
            if (probaGracza[i] == sekretnyKod[i]) {
                trafioneNaMiejscu++;
                uzyteWKodzie[i] = 1;
                uzyteWProbie[i] = 1;
            }
        }

        for (i = 0; i < 4; i++) {
            if (uzyteWProbie[i] == 1) {
                continue;
            }
            for (j = 0; j < 4; j++) {
                if (uzyteWKodzie[j] == 0 && probaGracza[i] == sekretnyKod[j]) {
                    trafioneInneMiejsce++;
                    uzyteWKodzie[j] = 1;
                    uzyteWProbie[i] = 1;
                    break;
                }
            }
        }

        printf("%d | %d\n", trafioneNaMiejscu, trafioneInneMiejsce);

        if (trafioneNaMiejscu == 4) {
            printf("Wygrana! Liczba prob: %d\n", liczbaProb);
            break;
        }
    }

    return 0;
}
