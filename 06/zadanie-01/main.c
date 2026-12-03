#include <stdio.h>

int wczytaj_wymiar(char nazwa[]) {
    int wymiar;
    char bufor[64];
    wymiar = 0;

    while (wymiar < 1 || wymiar > 6) {
        printf("Podaj liczbe %s (od 1 do 6): ", nazwa);
        if (fgets(bufor, 64, stdin) == NULL) {
            return 1;
        }
        if (sscanf(bufor, "%d", &wymiar) != 1 || wymiar < 1 || wymiar > 6) {
            printf("Blad: Wpisz liczbe calkowita z zakresu 1-6!\n");
            wymiar = 0;
        }
    }
    return wymiar;
}

void wczytaj_macierz(int macierz[6][6], int wiersze, int kolumny) {
    int i;
    int j;
    int poprawna;
    char bufor[64];

    printf("\nPodaj wartosci elementow macierzy (%dx%d):\n", wiersze, kolumny);
    for (i = 0; i < wiersze; i++) {
        for (j = 0; j < kolumny; j++) {
            poprawna = 0;
            while (poprawna == 0) {
                printf("Element [%d][%d]: ", i + 1, j + 1);
                if (fgets(bufor, 64, stdin) == NULL) {
                    macierz[i][j] = 0;
                    poprawna = 1;
                } else if (sscanf(bufor, "%d", &macierz[i][j]) == 1) {
                    poprawna = 1;
                } else {
                    printf("Blad: To nie jest poprawna liczba calkowita! Sprobuj ponownie.\n");
                }
            }
        }
    }
}

void wyswietl_macierz(int macierz[6][6], int wiersze, int kolumny) {
    int i;
    int j;

    printf("\nMacierz (%dx%d):\n", wiersze, kolumny);
    for (i = 0; i < wiersze; i++) {
        printf("|");
        for (j = 0; j < kolumny; j++) {
            printf("%5d ", macierz[i][j]);
        }
        printf("|\n");
    }
}

int pomnoz_macierze(int A[6][6], int wA, int kA, int B[6][6], int wB, int kB, int W[6][6]) {
    int i;
    int j;
    int k;

    if (kA != wB) {
        return -1;
    }

    for (i = 0; i < wA; i++) {
        for (j = 0; j < kB; j++) {
            W[i][j] = 0;
            for (k = 0; k < kA; k++) {
                W[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return 0;
}

int main(void) {
    int macierzP[6][6];
    int macierzD[6][6];
    int macierzW[6][6];
    int wierszeP;
    int kolumnyP;
    int wierszeD;
    int kolumnyD;
    int wynik;
    int wybor;
    char bufor[64];

    wybor = 1;

    while (wybor == 1) {
        printf("\n--- Pierwsza macierz (A) ---\n");
        wierszeP = wczytaj_wymiar("wierszy");
        kolumnyP = wczytaj_wymiar("kolumn");
        wczytaj_macierz(macierzP, wierszeP, kolumnyP);

        printf("\n--- Druga macierz (B) ---\n");
        wierszeD = wczytaj_wymiar("wierszy");
        kolumnyD = wczytaj_wymiar("kolumn");
        wczytaj_macierz(macierzD, wierszeD, kolumnyD);

        wyswietl_macierz(macierzP, wierszeP, kolumnyP);
        wyswietl_macierz(macierzD, wierszeD, kolumnyD);

        wynik = pomnoz_macierze(macierzP, wierszeP, kolumnyP, macierzD, wierszeD, kolumnyD, macierzW);

        if (wynik == -1) {
            printf("\nBlad: Mnozenie niemozliwe! Liczba kolumn pierwszej macierzy (%d) musi byc rowna liczbie wierszy drugiej macierzy (%d).\n", kolumnyP, wierszeD);
        } else {
            printf("\nWynik mnozenia (macierz %dx%d):", wierszeP, kolumnyD);
            wyswietl_macierz(macierzW, wierszeP, kolumnyD);
        }

        printf("\nCzy chcesz wykonac kolejne mnozenie? (1 - Tak, 0 - Koniec): ");
        if (fgets(bufor, 64, stdin) == NULL || sscanf(bufor, "%d", &wybor) != 1) {
            wybor = 0;
        }
    }

    return 0;
}
