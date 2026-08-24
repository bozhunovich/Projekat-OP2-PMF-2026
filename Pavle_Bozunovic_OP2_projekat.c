#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

typedef struct Susjed {
    int destinacija;
    int udaljenost;
    struct Susjed *sljedeci;
} Susjed;

typedef struct {
    Susjed *pocetak;
} Lista;

typedef struct {
    char naziv[100];
    int brojLokacija;
    float gustina;
    Lista *listaSusjeda;
} Mapa;
typedef struct {
    char naziv[100];
    int brojCvorova;
    float gustina;
} Konfiguracija;

int optimalniRedoslijed[10];
int najboljaDuzina = INT_MAX;

Susjed *napraviSusjeda(int odrediste, int tezina)
{
    Susjed *novi = (Susjed *)malloc(sizeof(Susjed));

    if (novi == NULL)
    {
        printf("Greska!\n");
        exit(1);
    }

    novi->destinacija = odrediste;
    novi->udaljenost = tezina;
    novi->sljedeci = NULL;

    return novi;
}

void dodajSusjeda(Lista *lista, int odrediste, int tezina)
{
    Susjed *novi = napraviSusjeda(odrediste, tezina);

    novi->sljedeci = lista->pocetak;
    lista->pocetak = novi;
}

void obrisiListu(Susjed *pocetak)
{
    while (pocetak != NULL)
    {
        Susjed *b = pocetak;
        pocetak = pocetak->sljedeci;
        free(b);
    }
}

Mapa *kreirajMapu(const char *naziv, int brojCvorova, float gustina)
{
    Mapa *novaMapa = (Mapa *)malloc(sizeof(Mapa));

    if (novaMapa == NULL)
    {
        printf("Greska!\n");
        exit(1);
    }

    strcpy(novaMapa->naziv, naziv);
    novaMapa->brojLokacija = brojCvorova;
    novaMapa->gustina = gustina;
    novaMapa->listaSusjeda = (Lista *)malloc(brojCvorova * sizeof(Lista));

    if (novaMapa->listaSusjeda == NULL)
    {
        printf("Greska!\n");
        exit(1);
    }

    for (int i = 0; i < brojCvorova; i++)
    {
        novaMapa->listaSusjeda[i].pocetak = NULL;
    }

    return novaMapa;
}

void obrisiMapu(Mapa *mapa)
{
    if (mapa == NULL)
        return;

    for (int i = 0; i < mapa->brojLokacija; i++) {
        obrisiListu(mapa->listaSusjeda[i].pocetak);
    }

    free(mapa->listaSusjeda);
    free(mapa);
}

void generisiMapu(Mapa *mapa, unsigned int seed)
{
    int n = mapa->brojLokacija;

    srand(seed);

    long long maksimalnoGrana = ((long long)n * (n - 1)) / 2;
    long long zeljenoGrana = (long long)(maksimalnoGrana * mapa->gustina);
    long long kreirano = 0;
    long long obradjeno = 0;

    for (int i = 0; i < n; i++) {

        for (int j = i + 1; j < n; j++) {

            long long preostaloParova = maksimalnoGrana - obradjeno;
            long long preostaloGrana = zeljenoGrana - kreirano;

            if (preostaloGrana <= 0)
                break;

            if (rand() % preostaloParova < preostaloGrana)
            {
                int tezina = 20 + rand() % 481;

                dodajSusjeda(&mapa->listaSusjeda[i],j,tezina);
                dodajSusjeda(&mapa->listaSusjeda[j],i,tezina);
                kreirano++;
            }
            obradjeno++;
        }
    }
}

int pronadjiNajbliziCvor(int *posjecen,int *udaljenost,int brojCvorova)

{
    int najmanja = INT_MAX;
    int indeks = -1;

    for (int i = 0; i < brojCvorova; i++)
    {
        if (!posjecen[i] && udaljenost[i] < najmanja)
        {
            najmanja = udaljenost[i];
            indeks = i;
        }
    }
    return indeks;
}

int dijkstra(Mapa *mapa,int pocetak,int kraj,int *rezultatPut,int *velicinaPuta)
{
    int n = mapa->brojLokacija;

    int *udaljenost = (int *)malloc(n * sizeof(int));

    int *posjecen = (int *)malloc(n * sizeof(int));

    int *prethodnik = (int *)malloc(n * sizeof(int));

    if (udaljenost == NULL || posjecen == NULL || prethodnik == NULL)
    {
        printf("Greska!\n");
        exit(1);
    }

    for (int i = 0; i < n; i++)
    {
        udaljenost[i] = INT_MAX;
        posjecen[i] = 0;
        prethodnik[i] = -1;
    }

    udaljenost[pocetak] = 0;

    for (int korak = 0; korak < n; korak++)
    {

        int trenutni = pronadjiNajbliziCvor(posjecen, udaljenost, n);

        if (trenutni == -1)
            break;
        if (trenutni == kraj)
            break;

        posjecen[trenutni] = 1;

        Susjed *p = mapa->listaSusjeda[trenutni].pocetak;

        while (p != NULL)
        {
            int susjed = p->destinacija;

            if (!posjecen[susjed] && udaljenost[trenutni] != INT_MAX)
            {
                int novaUdaljenost = udaljenost[trenutni] + p->udaljenost;

                if (novaUdaljenost < udaljenost[susjed])
                {
                    udaljenost[susjed] = novaUdaljenost;
                    prethodnik[susjed] = trenutni;
                }
            }
            p = p->sljedeci;
        }
    }

    if (udaljenost[kraj] == INT_MAX)
    {

        if (velicinaPuta != NULL)
            *velicinaPuta = 0;

        free(udaljenost);
        free(posjecen);
        free(prethodnik);

        return INT_MAX;
    }

    if (rezultatPut != NULL && velicinaPuta != NULL)
    {
        int *privremeni = (int *)malloc(n * sizeof(int));

        int broj = 0;
        int trenutni = kraj;

        while (trenutni != -1)
        {
            privremeni[broj++] = trenutni;
            trenutni = prethodnik[trenutni];
        }

        for (int i = 0; i < broj; i++)
            rezultatPut[i] = privremeni[broj - 1 - i];

        *velicinaPuta = broj;
        free(privremeni);
    }

    int rezultat = udaljenost[kraj];

    free(udaljenost);
    free(posjecen);
    free(prethodnik);

    return rezultat;
}

void ispisiDionicu(Mapa *mapa, int pocetak, int kraj)
{
    int *put =(int *)malloc(mapa->brojLokacija * sizeof(int));
    int duzinaPuta;

    int udaljenost =dijkstra(mapa, pocetak, kraj, put, &duzinaPuta);

    if (udaljenost == INT_MAX)
    {
        printf("Put od %d do %d ne postoji.\n", pocetak, kraj);
        free(put);
        return;
    }
    printf("Put: ");

    for (int i = 0; i < duzinaPuta; i++)
    {
        printf("%d", put[i]);
        if (i < duzinaPuta - 1)
            printf(" -> ");
    }
    printf("\nDuzina: %d\n", udaljenost);
    free(put);
}

void zamijeniLokacije(int *a, int *b)
{
    int p = *a;
    *a = *b;
    *b = p;
}

void pronadjiOptimalniRedoslijed(Mapa *mapa, int *lokacije, int lijevo, int desno, int pocetak, int kraj)
{
    if (lijevo == desno)
    {
        int ukupno = 0;
        int trenutna = pocetak;

        for (int i = 0; i <= desno; i++)
        {
            int duzina =dijkstra(mapa, trenutna, lokacije[i], NULL, NULL);

            if (duzina == INT_MAX)
                return;

            ukupno += duzina;
            trenutna = lokacije[i];

            if (ukupno >= najboljaDuzina)
                return;
        }

        int zadnjaDuzina =dijkstra(mapa, trenutna, kraj, NULL, NULL);

        if (zadnjaDuzina == INT_MAX)
            return;

        ukupno += zadnjaDuzina;

        if (ukupno < najboljaDuzina)
        {
            najboljaDuzina = ukupno;

            for (int i = 0; i <= desno; i++)
                optimalniRedoslijed[i] = lokacije[i];
        }
        return;
    }

    for (int i = lijevo; i <= desno; i++)
    {
        zamijeniLokacije(&lokacije[lijevo], &lokacije[i]);
        pronadjiOptimalniRedoslijed(mapa, lokacije, lijevo + 1, desno, pocetak, kraj);
        zamijeniLokacije(&lokacije[lijevo], &lokacije[i]);
    }
}

void ispisiKompletnuRutu(Mapa *mapa, int pocetak, int kraj, int brojMedjulokacija)
{
    int trenutni = pocetak;

    printf("\n================================================\n");
    printf("KOMPLETAN PUT\n");
    printf("================================================\n");

    for (int i = 0; i < brojMedjulokacija; i++)
    {
        printf("\nDionica %d -> %d\n", trenutni, optimalniRedoslijed[i]);

        ispisiDionicu(mapa, trenutni, optimalniRedoslijed[i]);
        trenutni = optimalniRedoslijed[i];
    }
    printf("\nDionica %d -> %d\n", trenutni, kraj);

    ispisiDionicu(mapa, trenutni, kraj);
    printf("================================================\n");
}

void pokreniNavigaciju(Mapa *mapa)
{
    int pocetak;
    int kraj;
    int brojStanica;

    printf("\n--- NAVIGACIJA: %s ---\n", mapa->naziv);
    printf("Pocetna lokacija (0 - %d): ", mapa->brojLokacija - 1);
    scanf("%d", &pocetak);
    printf("Krajnja lokacija (0 - %d): ",mapa->brojLokacija - 1);
    scanf("%d", &kraj);

    if (pocetak < 0 || pocetak >= mapa->brojLokacija || kraj < 0 || kraj >= mapa->brojLokacija)
    {
        printf("\nGRESKA: Unijeli ste nepostojecu lokaciju!\n");
        return;
    }

    printf("Broj dodatnih lokacija koje zelite obici (0-5): ");
    scanf("%d", &brojStanica);

    if (brojStanica < 0 ||brojStanica > 5)
    {
        printf("Dozvoljeno je najvise 5 dodatnih lokacija.\n");
        return;
    }

    if (brojStanica == 0)
    {
        printf("\nNAJKRACI PUT\n");
        ispisiDionicu(mapa, pocetak, kraj);
        return;
    }

    int stanice[5];

    for (int i = 0; i < brojStanica; i++)
    {
        printf("Unesite %d. dodatnu lokaciju: ", i + 1);
        scanf("%d", &stanice[i]);

        if (stanice[i] < 0 || stanice[i] >= mapa->brojLokacija)
        {
            printf("Lokacija ne postoji!\n");
            return;
        }
    }

    najboljaDuzina = INT_MAX;

    pronadjiOptimalniRedoslijed(mapa,stanice,0,brojStanica - 1,pocetak,kraj);

    if (najboljaDuzina == INT_MAX) {

        printf("\nNije moguce pronaci rutu.\n");
        return;
    }

    printf("\n================================================\n");
    printf("OPTIMALNA RUTA\n");
    printf("================================================\n");
    printf("Pocetak: %d\n", pocetak);
    printf("Redoslijed obilaska: ");

    for (int i = 0; i < brojStanica; i++)
    {
        printf("%d",optimalniRedoslijed[i]);

        if (i < brojStanica - 1)
            printf(" -> ");
    }
    printf("\nKraj: %d\n", kraj);
    printf("Ukupna udaljenost: %d\n", najboljaDuzina);

    ispisiKompletnuRutu(mapa, pocetak, kraj, brojStanica);
}

void izvrsiMjerenje(Mapa *mapa)
{
    double vrijemeDirektno[5];
    double vrijemeSaStanicama[5];

    printf("\n================================================\n");
    printf("MJERENJE VREMENA - %s\n", mapa->naziv);
    printf("================================================\n");

    srand((unsigned int)time(NULL));

    for (int mjerenje = 0; mjerenje < 5; mjerenje++)
    {
        int pocetak = rand() % mapa->brojLokacija;
        int kraj = rand() % mapa->brojLokacija;

        clock_t vrijemePocetak = clock();

        dijkstra(mapa,pocetak,kraj,NULL,NULL);

        clock_t vrijemeKraj = clock();

        vrijemeDirektno[mjerenje] =((double)(vrijemeKraj - vrijemePocetak) / CLOCKS_PER_SEC) * 1000.0;

        int stanice[3];

        for (int i = 0; i < 3; i++)
            stanice[i] = rand() % mapa->brojLokacija;

        najboljaDuzina = INT_MAX;

        vrijemePocetak = clock();

        pronadjiOptimalniRedoslijed(mapa, stanice, 0, 2, pocetak, kraj);

        vrijemeKraj = clock();

        vrijemeSaStanicama[mjerenje] =((double)(vrijemeKraj - vrijemePocetak) / CLOCKS_PER_SEC) * 1000.0;
    }

    printf("\n");
    printf("---------------------------------------------------------------\n");
    printf("Mjerenje | Direktan put | Put sa 3 dodatne lokacije\n");
    printf("---------------------------------------------------------------\n");

    double sumaDirektno = 0;
    double sumaStanice = 0;


    for (int i = 0; i < 5; i++)
    {
        printf("%8d | %10.4f ms | %10.4f ms\n",i + 1,vrijemeDirektno[i],vrijemeSaStanicama[i]);

        sumaDirektno += vrijemeDirektno[i];
        sumaStanice += vrijemeSaStanicama[i];
    }

    printf("---------------------------------------------------------------\n");
    printf("PROSJEK   | %10.4f ms | %10.4f ms\n",sumaDirektno / 5.0,sumaStanice / 5.0);
    printf("---------------------------------------------------------------\n");
}

void testirajSveMape(Konfiguracija *konfiguracije, int brojMapa)
{
    printf("\n===============================================\n");
    printf("AUTOMATSKO TESTIRANJE SVIH MAPA\n");
    printf("===============================================\n");

    for (int i = 0; i < brojMapa; i++)
    {
        printf("\nKreiranje mape: %s\n", konfiguracije[i].naziv);

        Mapa *mapa =kreirajMapu(konfiguracije[i].naziv, konfiguracije[i].brojCvorova, konfiguracije[i].gustina);

        generisiMapu(mapa,(unsigned int)(100 + i));
        izvrsiMjerenje(mapa);
        obrisiMapu(mapa);

        printf("\nMapa %s je oslobodjena iz memorije.\n", konfiguracije[i].naziv);
    }
}



int main()
{
    Konfiguracija mape[9] = {

        {"Slovenija", 620, 0.3},
        {"Austrija", 810, 0.3},
        {"Portugal", 980, 0.3},

        {"Hrvatska", 1700, 0.6},
        {"Norveska", 3100, 0.6},
        {"Argentina", 4600, 0.6},

        {"Indija", 6100, 0.8},
        {"Japan", 7900, 0.8},
        {"Australija", 9700, 0.8}
    };

    int izbor = -1;
    while (izbor != 0)
    {
        printf("\n");
        printf("================================================\n");
        printf("               PROJEKTNI ZADATAK\n");
        printf("================================================\n\n");

        for (int i = 0; i < 9; i++)
        {
            printf("%d. %s (%d cvorova, gustina %.1f)\n",i + 1,mape[i].naziv,mape[i].brojCvorova,mape[i].gustina);
        }

        printf("\n10. Izvrsi mjerenje vremena za sve mape\n");
        printf("0. Izlaz\n");
        printf("\nIzaberite opciju: ");

        scanf("%d", &izbor);

        if (izbor == 0)
            break;

        if (izbor == 10)
        {
            testirajSveMape(mape, 9);
            continue;
        }

        if (izbor < 1 || izbor > 9)
        {
            printf("\nNepostojeca opcija!\n");
            continue;
        }


        int indeks = izbor - 1;

        printf("\nKreiranje mape %s...\n",mape[indeks].naziv);

        Mapa *trenutnaMapa =
            kreirajMapu(mape[indeks].naziv, mape[indeks].brojCvorova, mape[indeks].gustina);

        generisiMapu(trenutnaMapa, (unsigned int)(indeks + 1) );

        printf("Mapa je uspjesno kreirana.\n");


        int opcija = -1;

        while (opcija != 0)
        {
            printf("\n");
            printf("------------- OPCIJE -------------\n");
            printf("1. Pronadji najkraci put\n");
            printf("2. Izmjeri vrijeme izvrsavanja\n");
            printf("0. Vrati se na glavni meni\n");

            printf("Izbor: ");
            scanf("%d", &opcija);

            switch (opcija)
            {
                case 1:
                    pokreniNavigaciju(trenutnaMapa);
                    break;

                case 2:
                    izvrsiMjerenje(trenutnaMapa);
                    break;

                case 0:
                    break;

                default:
                    printf("Nepostojeca opcija!\n");
            }
        }

        obrisiMapu(trenutnaMapa);

        printf("\nMapa je uklonjena iz memorije.\n");
    }

    printf("\nKraj programa.\n");

    return 0;
}

