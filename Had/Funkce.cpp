#include <stdio.h>
#include <stdlib.h>   // srand, rand
#include <conio.h>   // _kbhit, _getch
#include <windows.h> // Sleep, system("cls")
#include <time.h>    //time(null)
#include "Funkce.h"  //nase fce

#define SIRKA 25
#define VYSKA 15
#define MAX_DELKA 100


// Funkce pro vygenerovani jidla mimo telo 
souradnice noveJidlo(souradnice had[], int delka) {
    souradnice jidlo;
    int srazka;
    do {
        srazka = 0;
        jidlo.x = rand() % SIRKA;
        jidlo.y = rand() % VYSKA;
        for (int i = 0; i < delka; i++) {
            if (had[i].x == jidlo.x && had[i].y == jidlo.y) {
                srazka = 1;
                break;
            }
        }
    } while (srazka);
    return jidlo;
}

// Funkce pro vykreslení hraci plochy
void plocha(souradnice had[], int delka, souradnice jidlo, int skore) {
    system("cls"); // restart obrazovky

    // okraj
    for (int i = 0; i < SIRKA + 2; i++) printf("#");
    printf("\n");

    // vnitrek
    for (int y = 0; y < VYSKA; y++) {
        printf("#"); // Levy okraj
        for (int x = 0; x < SIRKA; x++) {
            if (x == had[0].x && y == had[0].y) {
                printf("O"); // Hlava 
            }
            else if (x == jidlo.x && y == jidlo.y) {
                printf("*"); // Jidlo
            }
            else {
                int jeTelo = 0;
                for (int k = 1; k < delka; k++) {
                    if (had[k].x == x && had[k].y == y) {
                        printf("o"); // Telo
                        jeTelo = 1;
                        break;
                    }
                }
                if (!jeTelo) printf(" "); // Prazdno
            }
        }
        printf("#\n"); // Pravy okraj
    }

    // Dolni okraj
    for (int i = 0; i < SIRKA + 2; i++) printf("#");
    printf("\nSkore: %d Ovladani: W, A, S, D Konec: Q\n", skore);
}
void noveTop10(const char* soubor, tabulka novyHrac) {
    tabulka zebricek[11]; // 10 hracu a 1 rezerva
    int pocet = 0;
    FILE* f;

    // Nacteni vysledku
    if (fopen_s(&f, soubor, "r") == 0) {
        while (pocet < 10 && fscanf_s(f, "%29s %d", zebricek[pocet].jmeno, (unsigned)sizeof(zebricek[pocet].jmeno), &zebricek[pocet].skore) == 2) {
            pocet++;
        }
        fclose(f);
    }

    // Pridani hrace
    zebricek[pocet] = novyHrac;
    pocet++;

    // Bublinkovy algoritmus
    for (int i = 0; i < pocet - 1; i++) {
        for (int j = 0; j < pocet - i - 1; j++) {
            if (zebricek[j].skore < zebricek[j + 1].skore) {
                tabulka temp = zebricek[j];
                zebricek[j] = zebricek[j + 1];
                zebricek[j + 1] = temp;
            }
        }
    }

  // Max 10 hracu
    if (pocet > 10) pocet = 10;

    // Zapis do souboru
    if (fopen_s(&f, soubor, "w") == 0) {
        printf("\nTOP 10:\n");
        for (int i = 0; i < pocet; i++) {
            fprintf(f, "%s %d\n", zebricek[i].jmeno, zebricek[i].skore);
            printf("%2d. %-15s %d b.\n", i + 1, zebricek[i].jmeno, zebricek[i].skore);
        }
        fclose(f);
    }
    else {
        printf("Chyba pri ukladani souboru %s\n", soubor);
    }
}