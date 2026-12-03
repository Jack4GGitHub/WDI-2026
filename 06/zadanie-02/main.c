#include <stdio.h>

int main(void) {
    int tablica[3][3];
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            scanf("%d", &tablica[i][j]);
        }
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", tablica[j][i]);
        }
        printf("\n");
    }

    return 0;
}
