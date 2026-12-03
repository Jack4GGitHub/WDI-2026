#include <stdio.h>
#include <stdlib.h>

struct Punkt {
    int x;
    int y;
};

int odleglosc_miejska(struct Punkt p1, struct Punkt p2) {
    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}

int main(void) {
    struct Punkt p1, p2;
    int wynik;

    scanf("%d %d", &p1.x, &p1.y);
    scanf("%d %d", &p2.x, &p2.y);

    wynik = odleglosc_miejska(p1, p2);
    printf("%d\n", wynik);

    return 0;
}
