#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MaxPilkarzy 20
#define MaxDruzyn 4
#define MaxMeczow 6
#define MaxPilkarzyWDruzynie 5
#define DlugoscTekstu 64
#define DlugoscPowodu 128

typedef enum {
    BrakKategorii = 0,
    Trampkarz,
    Junior,
    Senior
} KategoriaWieku;

typedef enum {
    Zaplanowany = 0,
    Rozegrany,
    Odwolany
} StanMeczu;

typedef enum {
    BrakRezultatu = 0,
    Wygrana,
    Przegrana,
    Remis
} RezultatMeczu;

typedef struct {
    int GoleGospodarzy;
    int GoleGosci;
} WynikMeczu;

typedef union {
    WynikMeczu Wynik;
    char PowodOdwolania[DlugoscPowodu];
} DaneMeczu;

typedef struct {
    int Id;
    char Imie[DlugoscTekstu];
    char Nazwisko[DlugoscTekstu];
    int Wiek;
    KategoriaWieku Kategoria;
    int Aktywny;
    int IdDruzyny;
} Pilkarz;

typedef struct {
    int Id;
    char Nazwa[DlugoscTekstu];
    KategoriaWieku Kategoria;
    int IdsPilkarzy[MaxPilkarzyWDruzynie];
    int LiczbaPilkarzy;
    int Aktywna;
} Druzyna;

typedef struct {
    int Id;
    int IdGospodarza;
    int IdGoscia;
    StanMeczu Stan;
    RezultatMeczu RezultatGospodarza;
    DaneMeczu Dane;
    int Aktywny;
} Mecz;

typedef struct {
    char Nazwa[DlugoscTekstu];
    KategoriaWieku Kategoria;
    int IdsDruzyn[MaxDruzyn];
    int LiczbaDruzyn;
    Mecz Mecze[MaxMeczow];
    int LiczbaMeczow;
    int Aktywna;
} Liga;

void WyczyscBufor(void) {
    int Znak;
    while ((Znak = getchar()) != '\n' && Znak != EOF) {
    }
}

void WczytajLinie(char *Bufor, int Rozmiar) {
    if (fgets(Bufor, Rozmiar, stdin) != NULL) {
        size_t Dlugosc = strlen(Bufor);
        if (Dlugosc > 0 && Bufor[Dlugosc - 1] == '\n') {
            Bufor[Dlugosc - 1] = '\0';
        } else {
            WyczyscBufor();
        }
    }
}

int WczytajLiczbe(int *Wyjscie) {
    int Wynik = scanf("%d", Wyjscie);
    WyczyscBufor();
    return Wynik == 1;
}

KategoriaWieku WyznaczKategorie(int Wiek) {
    if (Wiek >= 10 && Wiek <= 14) {
        return Trampkarz;
    }
    if (Wiek >= 15 && Wiek <= 18) {
        return Junior;
    }
    if (Wiek >= 19) {
        return Senior;
    }
    return BrakKategorii;
}

const char *NazwaKategorii(KategoriaWieku Kategoria) {
    switch (Kategoria) {
        case Trampkarz:
            return "TRAMPKARZ";
        case Junior:
            return "JUNIOR";
        case Senior:
            return "SENIOR";
        default:
            return "BRAK";
    }
}

const char *NazwaStanuMeczu(StanMeczu Stan) {
    switch (Stan) {
        case Zaplanowany:
            return "ZAPLANOWANY";
        case Rozegrany:
            return "ROZEGRANY";
        case Odwolany:
            return "ODWOLANY";
        default:
            return "NIEZNANY";
    }
}

const char *NazwaRezultatu(RezultatMeczu Rezultat) {
    switch (Rezultat) {
        case Wygrana:
            return "WYGRANA";
        case Przegrana:
            return "PRZEGRANA";
        case Remis:
            return "REMIS";
        default:
            return "BRAK";
    }
}

int ZnajdzIndeksPilkarza(const Pilkarz Tablica[], int Liczba, int Id) {
    int i;
    for (i = 0; i < Liczba; i++) {
        if (Tablica[i].Aktywny && Tablica[i].Id == Id) {
            return i;
        }
    }
    return -1;
}

int ZnajdzIndeksDruzyny(const Druzyna Tablica[], int Liczba, int Id) {
    int i;
    for (i = 0; i < Liczba; i++) {
        if (Tablica[i].Aktywna && Tablica[i].Id == Id) {
            return i;
        }
    }
    return -1;
}

int LiczbaAktywnychPilkarzy(const Pilkarz Tablica[], int Liczba) {
    int i;
    int Suma = 0;
    for (i = 0; i < Liczba; i++) {
        if (Tablica[i].Aktywny) {
            Suma++;
        }
    }
    return Suma;
}

int LiczbaAktywnychDruzyn(const Druzyna Tablica[], int Liczba) {
    int i;
    int Suma = 0;
    for (i = 0; i < Liczba; i++) {
        if (Tablica[i].Aktywna) {
            Suma++;
        }
    }
    return Suma;
}

void WypiszPilkarza(const Pilkarz *P) {
    printf("[ID %d] %s %s | wiek: %d | kategoria: %s | druzyna ID: %d\n",
           P->Id,
           P->Imie,
           P->Nazwisko,
           P->Wiek,
           NazwaKategorii(P->Kategoria),
           P->IdDruzyny);
}

void WypiszDruzyne(const Druzyna *D, const Pilkarz Pilkarze[], int LiczbaPilkarzy) {
    int i;
    printf("[ID %d] %s | kategoria: %s | pilkarze: %d/%d\n",
           D->Id,
           D->Nazwa,
           NazwaKategorii(D->Kategoria),
           D->LiczbaPilkarzy,
           MaxPilkarzyWDruzynie);
    for (i = 0; i < D->LiczbaPilkarzy; i++) {
        int Indeks = ZnajdzIndeksPilkarza(Pilkarze, LiczbaPilkarzy, D->IdsPilkarzy[i]);
        if (Indeks != -1) {
            printf("   - %s %s (ID %d, wiek %d)\n",
                   Pilkarze[Indeks].Imie,
                   Pilkarze[Indeks].Nazwisko,
                   Pilkarze[Indeks].Id,
                   Pilkarze[Indeks].Wiek);
        }
    }
}

void WypiszMecz(const Mecz *M, const Druzyna Druzyny[], int LiczbaDruzyn) {
    int IdxGosp = ZnajdzIndeksDruzyny(Druzyny, LiczbaDruzyn, M->IdGospodarza);
    int IdxGosc = ZnajdzIndeksDruzyny(Druzyny, LiczbaDruzyn, M->IdGoscia);
    const char *NazwaGosp = (IdxGosp != -1) ? Druzyny[IdxGosp].Nazwa : "Nieznana";
    const char *NazwaGosc = (IdxGosc != -1) ? Druzyny[IdxGosc].Nazwa : "Nieznana";

    printf("[Mecz ID %d] %s vs %s | stan: %s",
           M->Id,
           NazwaGosp,
           NazwaGosc,
           NazwaStanuMeczu(M->Stan));

    if (M->Stan == Rozegrany) {
        printf(" | wynik: %d:%d | rezultat gospodarza: %s",
               M->Dane.Wynik.GoleGospodarzy,
               M->Dane.Wynik.GoleGosci,
               NazwaRezultatu(M->RezultatGospodarza));
    } else if (M->Stan == Odwolany) {
        printf(" | powod: %s", M->Dane.PowodOdwolania);
    }
    printf("\n");
}

void DodajPilkarza(Pilkarz Pilkarze[], int *LiczbaPilkarzy, int *NastepneId) {
    Pilkarz Nowy;
    if (LiczbaAktywnychPilkarzy(Pilkarze, *LiczbaPilkarzy) >= MaxPilkarzy || *LiczbaPilkarzy >= MaxPilkarzy) {
        printf("Osiagnieto limit %d pilkarzy.\n", MaxPilkarzy);
        return;
    }

    printf("Podaj imie: ");
    WczytajLinie(Nowy.Imie, DlugoscTekstu);
    printf("Podaj nazwisko: ");
    WczytajLinie(Nowy.Nazwisko, DlugoscTekstu);
    printf("Podaj wiek (min. 10): ");
    if (!WczytajLiczbe(&Nowy.Wiek)) {
        printf("Niepoprawny wiek.\n");
        return;
    }

    Nowy.Kategoria = WyznaczKategorie(Nowy.Wiek);
    if (Nowy.Kategoria == BrakKategorii) {
        printf("Wiek musi wynosic co najmniej 10 lat.\n");
        return;
    }

    Nowy.Id = (*NastepneId)++;
    Nowy.Aktywny = 1;
    Nowy.IdDruzyny = 0;

    Pilkarze[*LiczbaPilkarzy] = Nowy;
    (*LiczbaPilkarzy)++;
    printf("Dodano pilkarza:\n");
    WypiszPilkarza(&Nowy);
}

void EdytujPilkarza(Pilkarz Pilkarze[], int LiczbaPilkarzy) {
    int Id;
    int Indeks;
    int NowyWiek;
    KategoriaWieku NowaKategoria;

    printf("Podaj ID pilkarza do edycji: ");
    if (!WczytajLiczbe(&Id)) {
        printf("Niepoprawne ID.\n");
        return;
    }

    Indeks = ZnajdzIndeksPilkarza(Pilkarze, LiczbaPilkarzy, Id);
    if (Indeks == -1) {
        printf("Nie znaleziono pilkarza.\n");
        return;
    }

    if (Pilkarze[Indeks].IdDruzyny != 0) {
        printf("Uwaga: pilkarz nalezy do druzyny (ID %d). Zmiana wieku moze zmienic kategorie.\n",
               Pilkarze[Indeks].IdDruzyny);
    }

    printf("Nowe imie (%s): ", Pilkarze[Indeks].Imie);
    WczytajLinie(Pilkarze[Indeks].Imie, DlugoscTekstu);
    printf("Nowe nazwisko (%s): ", Pilkarze[Indeks].Nazwisko);
    WczytajLinie(Pilkarze[Indeks].Nazwisko, DlugoscTekstu);
    printf("Nowy wiek (%d): ", Pilkarze[Indeks].Wiek);
    if (!WczytajLiczbe(&NowyWiek)) {
        printf("Niepoprawny wiek.\n");
        return;
    }

    NowaKategoria = WyznaczKategorie(NowyWiek);
    if (NowaKategoria == BrakKategorii) {
        printf("Wiek musi wynosic co najmniej 10 lat.\n");
        return;
    }

    Pilkarze[Indeks].Wiek = NowyWiek;
    Pilkarze[Indeks].Kategoria = NowaKategoria;
    printf("Zaktualizowano dane pilkarza.\n");
}

void UsunPilkarza(Pilkarz Pilkarze[], int LiczbaPilkarzy) {
    int Id;
    int Indeks;

    printf("Podaj ID pilkarza do usuniecia: ");
    if (!WczytajLiczbe(&Id)) {
        printf("Niepoprawne ID.\n");
        return;
    }

    Indeks = ZnajdzIndeksPilkarza(Pilkarze, LiczbaPilkarzy, Id);
    if (Indeks == -1) {
        printf("Nie znaleziono pilkarza.\n");
        return;
    }

    if (Pilkarze[Indeks].IdDruzyny != 0) {
        printf("Blad: pilkarz jest przypisany do druzyny ID %d. Najpierw usun go z druzyny.\n",
               Pilkarze[Indeks].IdDruzyny);
        return;
    }

    Pilkarze[Indeks].Aktywny = 0;
    printf("Usunieto pilkarza.\n");
}

void ListaPilkarzy(const Pilkarz Pilkarze[], int LiczbaPilkarzy) {
    int i;
    int Licznik = 0;
    printf("--- Lista pilkarzy ---\n");
    for (i = 0; i < LiczbaPilkarzy; i++) {
        if (Pilkarze[i].Aktywny) {
            WypiszPilkarza(&Pilkarze[i]);
            Licznik++;
        }
    }
    if (Licznik == 0) {
        printf("Brak pilkarzy.\n");
    }
}

void MenuPilkarzy(Pilkarz Pilkarze[], int *LiczbaPilkarzy, int *NastepneId) {
    int Wybor;
    do {
        printf("\n=== Ewidencja pilkarzy ===\n");
        printf("1. Dodaj pilkarza\n");
        printf("2. Edytuj pilkarza\n");
        printf("3. Usun pilkarza\n");
        printf("4. Wyswietl wszystkich pilkarzy\n");
        printf("0. Powrot\n");
        printf("Wybor: ");
        if (!WczytajLiczbe(&Wybor)) {
            printf("Niepoprawny wybor.\n");
            continue;
        }
        switch (Wybor) {
            case 1:
                DodajPilkarza(Pilkarze, LiczbaPilkarzy, NastepneId);
                break;
            case 2:
                EdytujPilkarza(Pilkarze, *LiczbaPilkarzy);
                break;
            case 3:
                UsunPilkarza(Pilkarze, *LiczbaPilkarzy);
                break;
            case 4:
                ListaPilkarzy(Pilkarze, *LiczbaPilkarzy);
                break;
            case 0:
                break;
            default:
                printf("Nieznana opcja.\n");
        }
    } while (Wybor != 0);
}

KategoriaWieku WybierzKategorieZMenu(void) {
    int Wybor;
    printf("Wybierz kategorie:\n");
    printf("1. TRAMPKARZ (10-14 lat)\n");
    printf("2. JUNIOR (15-18 lat)\n");
    printf("3. SENIOR (od 19 lat)\n");
    printf("Wybor: ");
    if (!WczytajLiczbe(&Wybor)) {
        return BrakKategorii;
    }
    if (Wybor == 1) {
        return Trampkarz;
    }
    if (Wybor == 2) {
        return Junior;
    }
    if (Wybor == 3) {
        return Senior;
    }
    return BrakKategorii;
}

void DodajDruzyne(Druzyna Druzyny[], int *LiczbaDruzyn, int *NastepneId) {
    Druzyna Nowa;
    if (LiczbaAktywnychDruzyn(Druzyny, *LiczbaDruzyn) >= MaxDruzyn || *LiczbaDruzyn >= MaxDruzyn) {
        printf("Osiagnieto limit %d druzyn.\n", MaxDruzyn);
        return;
    }

    printf("Podaj nazwe druzyny: ");
    WczytajLinie(Nowa.Nazwa, DlugoscTekstu);
    Nowa.Kategoria = WybierzKategorieZMenu();
    if (Nowa.Kategoria == BrakKategorii) {
        printf("Niepoprawna kategoria.\n");
        return;
    }

    Nowa.Id = (*NastepneId)++;
    Nowa.LiczbaPilkarzy = 0;
    Nowa.Aktywna = 1;

    Druzyny[*LiczbaDruzyn] = Nowa;
    (*LiczbaDruzyn)++;
    printf("Utworzono druzyne %s (%s).\n", Nowa.Nazwa, NazwaKategorii(Nowa.Kategoria));
}

void DopiszPilkarzaDoDruzyny(Druzyna Druzyny[], int LiczbaDruzyn, Pilkarz Pilkarze[], int LiczbaPilkarzy) {
    int IdDruzyny;
    int IdPilkarza;
    int IdxD;
    int IdxP;

    printf("Podaj ID druzyny: ");
    if (!WczytajLiczbe(&IdDruzyny)) {
        printf("Niepoprawne ID.\n");
        return;
    }
    IdxD = ZnajdzIndeksDruzyny(Druzyny, LiczbaDruzyn, IdDruzyny);
    if (IdxD == -1) {
        printf("Nie znaleziono druzyny.\n");
        return;
    }
    if (Druzyny[IdxD].LiczbaPilkarzy >= MaxPilkarzyWDruzynie) {
        printf("Druzyna ma juz maksymalna liczbe pilkarzy (%d).\n", MaxPilkarzyWDruzynie);
        return;
    }

    printf("Podaj ID pilkarza: ");
    if (!WczytajLiczbe(&IdPilkarza)) {
        printf("Niepoprawne ID.\n");
        return;
    }
    IdxP = ZnajdzIndeksPilkarza(Pilkarze, LiczbaPilkarzy, IdPilkarza);
    if (IdxP == -1) {
        printf("Nie znaleziono pilkarza.\n");
        return;
    }
    if (Pilkarze[IdxP].IdDruzyny != 0) {
        printf("Pilkarz nalezy juz do druzyny ID %d.\n", Pilkarze[IdxP].IdDruzyny);
        return;
    }
    if (Pilkarze[IdxP].Kategoria != Druzyny[IdxD].Kategoria) {
        printf("Niezgodnosc kategorii: pilkarz ma %s, druzyna ma %s.\n",
               NazwaKategorii(Pilkarze[IdxP].Kategoria),
               NazwaKategorii(Druzyny[IdxD].Kategoria));
        return;
    }

    Druzyny[IdxD].IdsPilkarzy[Druzyny[IdxD].LiczbaPilkarzy] = Pilkarze[IdxP].Id;
    Druzyny[IdxD].LiczbaPilkarzy++;
    Pilkarze[IdxP].IdDruzyny = Druzyny[IdxD].Id;
    printf("Dopisano pilkarza do druzyny.\n");
}

void UsunPilkarzaZDruzyny(Druzyna Druzyny[], int LiczbaDruzyn, Pilkarz Pilkarze[], int LiczbaPilkarzy) {
    int IdDruzyny;
    int IdPilkarza;
    int IdxD;
    int IdxP;
    int i;
    int Znaleziono = 0;

    printf("Podaj ID druzyny: ");
    if (!WczytajLiczbe(&IdDruzyny)) {
        printf("Niepoprawne ID.\n");
        return;
    }
    IdxD = ZnajdzIndeksDruzyny(Druzyny, LiczbaDruzyn, IdDruzyny);
    if (IdxD == -1) {
        printf("Nie znaleziono druzyny.\n");
        return;
    }

    printf("Podaj ID pilkarza do usuniecia z druzyny: ");
    if (!WczytajLiczbe(&IdPilkarza)) {
        printf("Niepoprawne ID.\n");
        return;
    }

    for (i = 0; i < Druzyny[IdxD].LiczbaPilkarzy; i++) {
        if (Druzyny[IdxD].IdsPilkarzy[i] == IdPilkarza) {
            int j;
            for (j = i; j < Druzyny[IdxD].LiczbaPilkarzy - 1; j++) {
                Druzyny[IdxD].IdsPilkarzy[j] = Druzyny[IdxD].IdsPilkarzy[j + 1];
            }
            Druzyny[IdxD].LiczbaPilkarzy--;
            Znaleziono = 1;
            break;
        }
    }

    if (!Znaleziono) {
        printf("Pilkarz nie nalezy do tej druzyny.\n");
        return;
    }

    IdxP = ZnajdzIndeksPilkarza(Pilkarze, LiczbaPilkarzy, IdPilkarza);
    if (IdxP != -1) {
        Pilkarze[IdxP].IdDruzyny = 0;
    }
    printf("Usunieto pilkarza z druzyny.\n");
}

void ListaDruzyn(const Druzyna Druzyny[], int LiczbaDruzyn, const Pilkarz Pilkarze[], int LiczbaPilkarzy) {
    int i;
    int Licznik = 0;
    printf("--- Lista druzyn ---\n");
    for (i = 0; i < LiczbaDruzyn; i++) {
        if (Druzyny[i].Aktywna) {
            WypiszDruzyne(&Druzyny[i], Pilkarze, LiczbaPilkarzy);
            Licznik++;
        }
    }
    if (Licznik == 0) {
        printf("Brak druzyn.\n");
    }
}

void MenuDruzyn(Druzyna Druzyny[], int *LiczbaDruzyn, int *NastepneId,
                Pilkarz Pilkarze[], int LiczbaPilkarzy) {
    int Wybor;
    do {
        printf("\n=== Druzyny ===\n");
        printf("1. Utworz druzyne\n");
        printf("2. Dopisz pilkarza do druzyny\n");
        printf("3. Usun pilkarza z druzyny\n");
        printf("4. Wyswietl druzyny\n");
        printf("0. Powrot\n");
        printf("Wybor: ");
        if (!WczytajLiczbe(&Wybor)) {
            printf("Niepoprawny wybor.\n");
            continue;
        }
        switch (Wybor) {
            case 1:
                DodajDruzyne(Druzyny, LiczbaDruzyn, NastepneId);
                break;
            case 2:
                DopiszPilkarzaDoDruzyny(Druzyny, *LiczbaDruzyn, Pilkarze, LiczbaPilkarzy);
                break;
            case 3:
                UsunPilkarzaZDruzyny(Druzyny, *LiczbaDruzyn, Pilkarze, LiczbaPilkarzy);
                break;
            case 4:
                ListaDruzyn(Druzyny, *LiczbaDruzyn, Pilkarze, LiczbaPilkarzy);
                break;
            case 0:
                break;
            default:
                printf("Nieznana opcja.\n");
        }
    } while (Wybor != 0);
}

RezultatMeczu WyznaczRezultatGospodarza(int GoleGosp, int GoleGosc) {
    if (GoleGosp > GoleGosc) {
        return Wygrana;
    }
    if (GoleGosp < GoleGosc) {
        return Przegrana;
    }
    return Remis;
}

void DodajMeczDoLigi(Liga *L, const Druzyna Druzyny[], int LiczbaDruzyn, int *NastepneIdMecz) {
    int IdGosp;
    int IdGosc;
    int IdxGosp;
    int IdxGosc;
    Mecz Nowy;

    if (!L->Aktywna) {
        printf("Najpierw utworz lige.\n");
        return;
    }
    if (L->LiczbaMeczow >= MaxMeczow) {
        printf("Osiagnieto limit %d meczow w lidze.\n", MaxMeczow);
        return;
    }

    printf("Podaj ID gospodarza: ");
    if (!WczytajLiczbe(&IdGosp)) {
        printf("Niepoprawne ID.\n");
        return;
    }
    printf("Podaj ID goscia: ");
    if (!WczytajLiczbe(&IdGosc)) {
        printf("Niepoprawne ID.\n");
        return;
    }

    if (IdGosp == IdGosc) {
        printf("Druzyna nie moze grac sama ze soba.\n");
        return;
    }

    IdxGosp = ZnajdzIndeksDruzyny(Druzyny, LiczbaDruzyn, IdGosp);
    IdxGosc = ZnajdzIndeksDruzyny(Druzyny, LiczbaDruzyn, IdGosc);
    if (IdxGosp == -1 || IdxGosc == -1) {
        printf("Nie znaleziono jednej z druzyn.\n");
        return;
    }

    if (Druzyny[IdxGosp].Kategoria != L->Kategoria || Druzyny[IdxGosc].Kategoria != L->Kategoria) {
        printf("Obie druzyny musza nalezec do kategorii ligi (%s).\n", NazwaKategorii(L->Kategoria));
        return;
    }

    Nowy.Id = (*NastepneIdMecz)++;
    Nowy.IdGospodarza = IdGosp;
    Nowy.IdGoscia = IdGosc;
    Nowy.Stan = Zaplanowany;
    Nowy.RezultatGospodarza = BrakRezultatu;
    Nowy.Dane.Wynik.GoleGospodarzy = 0;
    Nowy.Dane.Wynik.GoleGosci = 0;
    Nowy.Aktywny = 1;

    L->Mecze[L->LiczbaMeczow] = Nowy;
    L->LiczbaMeczow++;
    printf("Dodano mecz ID %d.\n", Nowy.Id);
}

int ZnajdzIndeksMeczuWLidze(const Liga *L, int IdMeczu) {
    int i;
    for (i = 0; i < L->LiczbaMeczow; i++) {
        if (L->Mecze[i].Aktywny && L->Mecze[i].Id == IdMeczu) {
            return i;
        }
    }
    return -1;
}

void RozegrajMeczWLidze(Liga *L) {
    int IdMeczu;
    int Idx;
    int GoleGosp;
    int GoleGosc;

    if (!L->Aktywna) {
        printf("Liga nie jest aktywna.\n");
        return;
    }

    printf("Podaj ID meczu do rozegrania: ");
    if (!WczytajLiczbe(&IdMeczu)) {
        printf("Niepoprawne ID.\n");
        return;
    }
    Idx = ZnajdzIndeksMeczuWLidze(L, IdMeczu);
    if (Idx == -1) {
        printf("Nie znaleziono meczu.\n");
        return;
    }
    if (L->Mecze[Idx].Stan != Zaplanowany) {
        printf("Mecz ma juz ustalony stan koncowy (%s).\n", NazwaStanuMeczu(L->Mecze[Idx].Stan));
        return;
    }

    printf("Gole gospodarzy: ");
    if (!WczytajLiczbe(&GoleGosp) || GoleGosp < 0) {
        printf("Niepoprawna liczba goli.\n");
        return;
    }
    printf("Gole gosci: ");
    if (!WczytajLiczbe(&GoleGosc) || GoleGosc < 0) {
        printf("Niepoprawna liczba goli.\n");
        return;
    }

    L->Mecze[Idx].Stan = Rozegrany;
    L->Mecze[Idx].Dane.Wynik.GoleGospodarzy = GoleGosp;
    L->Mecze[Idx].Dane.Wynik.GoleGosci = GoleGosc;
    L->Mecze[Idx].RezultatGospodarza = WyznaczRezultatGospodarza(GoleGosp, GoleGosc);
    printf("Zapisano wynik. Rezultat gospodarza: %s\n", NazwaRezultatu(L->Mecze[Idx].RezultatGospodarza));
}

void OdwolajMeczWLidze(Liga *L) {
    int IdMeczu;
    int Idx;

    if (!L->Aktywna) {
        printf("Liga nie jest aktywna.\n");
        return;
    }

    printf("Podaj ID meczu do odwolania: ");
    if (!WczytajLiczbe(&IdMeczu)) {
        printf("Niepoprawne ID.\n");
        return;
    }
    Idx = ZnajdzIndeksMeczuWLidze(L, IdMeczu);
    if (Idx == -1) {
        printf("Nie znaleziono meczu.\n");
        return;
    }
    if (L->Mecze[Idx].Stan != Zaplanowany) {
        printf("Mecz ma juz ustalony stan koncowy (%s).\n", NazwaStanuMeczu(L->Mecze[Idx].Stan));
        return;
    }

    printf("Podaj powod odwolania: ");
    WczytajLinie(L->Mecze[Idx].Dane.PowodOdwolania, DlugoscPowodu);
    L->Mecze[Idx].Stan = Odwolany;
    L->Mecze[Idx].RezultatGospodarza = BrakRezultatu;
    printf("Odwolano mecz.\n");
}

void TasujMecze(Mecz Mecze[], int Liczba) {
    int i;
    for (i = Liczba - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Mecz Temp = Mecze[i];
        Mecze[i] = Mecze[j];
        Mecze[j] = Temp;
    }
}

void UtworzLigeIGenerujTerminarz(Liga *L, const Druzyna Druzyny[], int LiczbaDruzyn, int *NastepneIdMecz) {
    KategoriaWieku Kat;
    int i;
    int j;
    int LicznikDruzyn = 0;
    int LicznikMeczow = 0;

    printf("Podaj nazwe ligi: ");
    WczytajLinie(L->Nazwa, DlugoscTekstu);
    Kat = WybierzKategorieZMenu();
    if (Kat == BrakKategorii) {
        printf("Niepoprawna kategoria.\n");
        return;
    }

    L->Kategoria = Kat;
    L->LiczbaDruzyn = 0;
    L->LiczbaMeczow = 0;

    for (i = 0; i < LiczbaDruzyn; i++) {
        if (Druzyny[i].Aktywna && Druzyny[i].Kategoria == Kat) {
            if (LicznikDruzyn < MaxDruzyn) {
                L->IdsDruzyn[LicznikDruzyn++] = Druzyny[i].Id;
            }
        }
    }
    L->LiczbaDruzyn = LicznikDruzyn;

    if (L->LiczbaDruzyn < 2) {
        printf("Potrzeba co najmniej 2 druzyn w kategorii %s, aby utworzyc lige.\n", NazwaKategorii(Kat));
        L->Aktywna = 0;
        return;
    }

    for (i = 0; i < L->LiczbaDruzyn; i++) {
        for (j = i + 1; j < L->LiczbaDruzyn; j++) {
            if (LicznikMeczow < MaxMeczow) {
                Mecz M;
                M.Id = (*NastepneIdMecz)++;
                M.IdGospodarza = L->IdsDruzyn[i];
                M.IdGoscia = L->IdsDruzyn[j];
                M.Stan = Zaplanowany;
                M.RezultatGospodarza = BrakRezultatu;
                M.Dane.Wynik.GoleGospodarzy = 0;
                M.Dane.Wynik.GoleGosci = 0;
                M.Aktywny = 1;
                L->Mecze[LicznikMeczow++] = M;
            }
        }
    }
    L->LiczbaMeczow = LicznikMeczow;
    TasujMecze(L->Mecze, L->LiczbaMeczow);
    L->Aktywna = 1;

    printf("Utworzono lige \"%s\" (%s). Wygenerowano %d meczow.\n",
           L->Nazwa,
           NazwaKategorii(L->Kategoria),
           L->LiczbaMeczow);
}

void WyswietlTerminarzIWyniki(const Liga *L, const Druzyna Druzyny[], int LiczbaDruzyn) {
    int i;
    if (!L->Aktywna) {
        printf("Brak aktywnej ligi.\n");
        return;
    }

    printf("\n=== Liga: %s | Kategoria: %s ===\n", L->Nazwa, NazwaKategorii(L->Kategoria));
    printf("--- Terminarz i mecze (%d) ---\n", L->LiczbaMeczow);
    for (i = 0; i < L->LiczbaMeczow; i++) {
        if (L->Mecze[i].Aktywny) {
            WypiszMecz(&L->Mecze[i], Druzyny, LiczbaDruzyn);
        }
    }

    printf("--- Wyniki rozegranych spotkan ---\n");
    for (i = 0; i < L->LiczbaMeczow; i++) {
        if (L->Mecze[i].Aktywny && L->Mecze[i].Stan == Rozegrany) {
            WypiszMecz(&L->Mecze[i], Druzyny, LiczbaDruzyn);
        }
    }
}

void MenuLigi(Liga *L, const Druzyna Druzyny[], int LiczbaDruzyn, int *NastepneIdMecz) {
    int Wybor;
    do {
        printf("\n=== Zarzadzanie liga i meczami ===\n");
        printf("1. Utworz lige i wygeneruj mecze (losowa kolejnosc)\n");
        printf("2. Dodaj pojedynczy mecz do ligi\n");
        printf("3. Wpisz wynik meczu\n");
        printf("4. Odwolaj mecz\n");
        printf("5. Wyswietl terminarz i wyniki\n");
        printf("0. Powrot\n");
        printf("Wybor: ");
        if (!WczytajLiczbe(&Wybor)) {
            printf("Niepoprawny wybor.\n");
            continue;
        }
        switch (Wybor) {
            case 1:
                UtworzLigeIGenerujTerminarz(L, Druzyny, LiczbaDruzyn, NastepneIdMecz);
                break;
            case 2:
                DodajMeczDoLigi(L, Druzyny, LiczbaDruzyn, NastepneIdMecz);
                break;
            case 3:
                RozegrajMeczWLidze(L);
                break;
            case 4:
                OdwolajMeczWLidze(L);
                break;
            case 5:
                WyswietlTerminarzIWyniki(L, Druzyny, LiczbaDruzyn);
                break;
            case 0:
                break;
            default:
                printf("Nieznana opcja.\n");
        }
    } while (Wybor != 0);
}

void DemonstracjaEtapow1I2(Druzyna Druzyny[], int *LiczbaDruzyn, int *NastepneIdDruzyny,
                           Pilkarz Pilkarze[], int *LiczbaPilkarzy, int *NastepneIdPilkarza,
                           int *NastepneIdMecz) {
    Pilkarz P1;
    Druzyna D1;
    Mecz MRozegrany;
    Mecz MOdwolany;

    P1.Id = (*NastepneIdPilkarza)++;
    strcpy(P1.Imie, "Jan");
    strcpy(P1.Nazwisko, "Kowalski");
    P1.Wiek = 16;
    P1.Kategoria = WyznaczKategorie(P1.Wiek);
    P1.Aktywny = 1;
    P1.IdDruzyny = 0;

    D1.Id = (*NastepneIdDruzyny)++;
    strcpy(D1.Nazwa, "Orly");
    D1.Kategoria = Junior;
    D1.LiczbaPilkarzy = 0;
    D1.Aktywna = 1;

    Pilkarze[*LiczbaPilkarzy] = P1;
    (*LiczbaPilkarzy)++;
    Druzyny[*LiczbaDruzyn] = D1;
    (*LiczbaDruzyn)++;

    MRozegrany.Id = (*NastepneIdMecz)++;
    MRozegrany.IdGospodarza = D1.Id;
    MRozegrany.IdGoscia = D1.Id;
    MRozegrany.Stan = Rozegrany;
    MRozegrany.Dane.Wynik.GoleGospodarzy = 3;
    MRozegrany.Dane.Wynik.GoleGosci = 1;
    MRozegrany.RezultatGospodarza = WyznaczRezultatGospodarza(3, 1);
    MRozegrany.Aktywny = 1;

    MOdwolany.Id = (*NastepneIdMecz)++;
    MOdwolany.IdGospodarza = D1.Id;
    MOdwolany.IdGoscia = D1.Id;
    MOdwolany.Stan = Odwolany;
    strcpy(MOdwolany.Dane.PowodOdwolania, "Ulewa i zalane boisko");
    MOdwolany.RezultatGospodarza = BrakRezultatu;
    MOdwolany.Aktywny = 1;

    printf("=== Etap 1: przykladowy pilkarz i druzyna ===\n");
    WypiszPilkarza(&P1);
    WypiszDruzyne(&D1, Pilkarze, *LiczbaPilkarzy);

    printf("\n=== Etap 2: przykladowy mecz rozegrany i odwolany ===\n");
    WypiszMecz(&MRozegrany, Druzyny, *LiczbaDruzyn);
    WypiszMecz(&MOdwolany, Druzyny, *LiczbaDruzyn);
}

int main(void) {
    Pilkarz Pilkarze[MaxPilkarzy];
    Druzyna Druzyny[MaxDruzyn];
    Liga LigaGlowna;
    int LiczbaPilkarzy = 0;
    int LiczbaDruzyn = 0;
    int NastepneIdPilkarza = 1;
    int NastepneIdDruzyny = 1;
    int NastepneIdMecz = 1;
    int Wybor;

    srand((unsigned int)time(NULL));
    memset(&LigaGlowna, 0, sizeof(LigaGlowna));

    DemonstracjaEtapow1I2(Druzyny, &LiczbaDruzyn, &NastepneIdDruzyny,
                           Pilkarze, &LiczbaPilkarzy, &NastepneIdPilkarza,
                           &NastepneIdMecz);

    do {
        printf("\n=== System ewidencji ligi pilkarskiej ===\n");
        printf("1. Ewidencja pilkarzy\n");
        printf("2. Ewidencja druzyn\n");
        printf("3. Liga i mecze\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");
        if (!WczytajLiczbe(&Wybor)) {
            printf("Niepoprawny wybor.\n");
            continue;
        }

        switch (Wybor) {
            case 1:
                MenuPilkarzy(Pilkarze, &LiczbaPilkarzy, &NastepneIdPilkarza);
                break;
            case 2:
                MenuDruzyn(Druzyny, &LiczbaDruzyn, &NastepneIdDruzyny, Pilkarze, LiczbaPilkarzy);
                break;
            case 3:
                MenuLigi(&LigaGlowna, Druzyny, LiczbaDruzyn, &NastepneIdMecz);
                break;
            case 0:
                break;
            default:
                printf("Nieznana opcja.\n");
        }
    } while (Wybor != 0);

    return 0;
}
